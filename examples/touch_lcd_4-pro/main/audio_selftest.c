#include "audio_selftest.h"

#include <stdint.h>
#include <string.h>

#include "app_init.h"
#include "driver/i2c_master.h"
#include "driver/i2s_std.h"
#include "esp_codec_dev.h"
#include "esp_codec_dev_defaults.h"
#include "esp_check.h"
#include "esp_heap_caps.h"
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "pca9557.h"

/*
 * ES8311 is the I2S slave. ESP32-S3 is the master.
 * MCLK GPIO40, BCLK GPIO41, LRCK GPIO42,
 * DOUT GPIO2 -> ES8311 DSDIN, DIN GPIO1 <- ES8311 ASDOUT.
 * NS4150B STD is PCA9557 P5 (PA_CTRL). High enables the amplifier,
 * matching the IDF i2s_es8311 example. Flip AUDIO_PA_ON_LEVEL if the
 * speaker stays quiet while the log says the tone was written.
 */
#define AUDIO_PA_ON_LEVEL 1

/* Schematic address is 7-bit 0x18. esp_codec_dev stores the 8-bit form 0x30 and shifts it back. */
#define AUDIO_I2C_ADDR_7BIT  0x18
#define AUDIO_SAMPLE_RATE    16000
#define AUDIO_MCLK_MULTIPLE  256
#define AUDIO_VOICE_VOLUME   100
#define AUDIO_MIC_GAIN_DB    42.0f
#define AUDIO_PLAY_TARGET_PEAK 30000
#define AUDIO_PLAY_MAX_GAIN    12
#define AUDIO_REC_MS         3000
#define AUDIO_CHUNK_FRAMES   256
#define AUDIO_FRAME_BYTES    (sizeof(int16_t) * 2)
#define AUDIO_REC_BYTES      ((AUDIO_SAMPLE_RATE * AUDIO_REC_MS / 1000) * AUDIO_FRAME_BYTES)
#define AUDIO_ES8311_ID1     0x83
#define AUDIO_ES8311_ID2     0x11

static const char *TAG = "audio_test";

static i2s_chan_handle_t s_tx;
static i2s_chan_handle_t s_rx;
static const audio_codec_ctrl_if_t *s_ctrl_if;
static const audio_codec_data_if_t *s_data_if;
static const audio_codec_gpio_if_t *s_gpio_if;
static const audio_codec_if_t *s_codec_if;
static esp_codec_dev_handle_t s_codec;
static bool s_codec_open;
static bool s_hw_ready;
static bool s_pa_ready;
static uint8_t *s_clip;

static audio_selftest_status_cb_t s_status_cb;
static TaskHandle_t s_task;
static volatile bool s_busy;
static portMUX_TYPE s_busy_lock = portMUX_INITIALIZER_UNLOCKED;

static void publish(const char *status)
{
    ESP_LOGI(TAG, "%s", status);
    if (s_status_cb) {
        s_status_cb(status);
    }
}

static esp_err_t pa_set(bool on)
{
    esp_io_expander_handle_t expander = app_get_io_expander();
    if (!expander) {
        return ESP_ERR_INVALID_STATE;
    }
    if (!s_pa_ready) {
        esp_err_t err = esp_io_expander_set_dir(expander, PCA9557_PA_CTRL, IO_EXPANDER_OUTPUT);
        if (err != ESP_OK) {
            return err;
        }
        s_pa_ready = true;
    }
    const uint8_t level = on ? AUDIO_PA_ON_LEVEL : !AUDIO_PA_ON_LEVEL;
    return esp_io_expander_set_level(expander, PCA9557_PA_CTRL, level);
}

static esp_err_t es8311_probe(i2c_master_bus_handle_t bus)
{
    esp_err_t err = i2c_master_probe(bus, AUDIO_I2C_ADDR_7BIT, 50);
    if (err != ESP_OK) {
        ESP_LOGE(TAG, "ES8311 0x%02X no ACK (%s). CE is pulled down by R48; the chip enables only when CE is high",
                 AUDIO_I2C_ADDR_7BIT, esp_err_to_name(err));
        return err;
    }

    i2c_master_dev_handle_t dev = NULL;
    const i2c_device_config_t dev_cfg = {
        .dev_addr_length = I2C_ADDR_BIT_LEN_7,
        .device_address = AUDIO_I2C_ADDR_7BIT,
        .scl_speed_hz = 100000,
    };
    err = i2c_master_bus_add_device(bus, &dev_cfg, &dev);
    if (err != ESP_OK) {
        return err;
    }

    uint8_t id1 = 0;
    uint8_t id2 = 0;
    uint8_t reg = 0xFD;
    err = i2c_master_transmit_receive(dev, &reg, 1, &id1, 1, 100);
    if (err == ESP_OK) {
        reg = 0xFE;
        err = i2c_master_transmit_receive(dev, &reg, 1, &id2, 1, 100);
    }
    i2c_master_bus_rm_device(dev);
    if (err != ESP_OK) {
        ESP_LOGE(TAG, "ES8311 chip-id read failed: %s", esp_err_to_name(err));
        return err;
    }
    if (id1 != AUDIO_ES8311_ID1 || id2 != AUDIO_ES8311_ID2) {
        ESP_LOGE(TAG, "ES8311 chip-id %02X %02X, expected %02X %02X",
                 id1, id2, AUDIO_ES8311_ID1, AUDIO_ES8311_ID2);
        return ESP_ERR_INVALID_RESPONSE;
    }
    ESP_LOGI(TAG, "ES8311 ACK, chip-id %02X %02X", id1, id2);
    return ESP_OK;
}

static esp_err_t i2s_init(void)
{
    i2s_chan_config_t chan_cfg = I2S_CHANNEL_DEFAULT_CONFIG(I2S_NUM_0, I2S_ROLE_MASTER);
    chan_cfg.auto_clear = true;
    ESP_RETURN_ON_ERROR(i2s_new_channel(&chan_cfg, &s_tx, &s_rx), TAG, "new i2s channel");

    i2s_std_config_t std_cfg = {
        .clk_cfg = I2S_STD_CLK_DEFAULT_CONFIG(AUDIO_SAMPLE_RATE),
        .slot_cfg = I2S_STD_PHILIPS_SLOT_DEFAULT_CONFIG(I2S_DATA_BIT_WIDTH_16BIT, I2S_SLOT_MODE_STEREO),
        .gpio_cfg = {
            .mclk = GPIO_NUM_40,
            .bclk = GPIO_NUM_41,
            .ws = GPIO_NUM_42,
            .dout = GPIO_NUM_2,
            .din = GPIO_NUM_1,
            .invert_flags = {
                .mclk_inv = false,
                .bclk_inv = false,
                .ws_inv = false,
            },
        },
    };
    std_cfg.clk_cfg.mclk_multiple = AUDIO_MCLK_MULTIPLE;
    ESP_RETURN_ON_ERROR(i2s_channel_init_std_mode(s_tx, &std_cfg), TAG, "init tx");
    ESP_RETURN_ON_ERROR(i2s_channel_init_std_mode(s_rx, &std_cfg), TAG, "init rx");
    ESP_RETURN_ON_ERROR(i2s_channel_enable(s_tx), TAG, "enable tx");
    ESP_RETURN_ON_ERROR(i2s_channel_enable(s_rx), TAG, "enable rx");
    return ESP_OK;
}

static esp_err_t codec_open(void)
{
    i2c_master_bus_handle_t bus = app_get_i2c_bus();
    if (!bus) {
        return ESP_ERR_INVALID_STATE;
    }

    if (!s_ctrl_if) {
        audio_codec_i2c_cfg_t i2c_cfg = {
            .port = I2C_NUM_0,
            .addr = ES8311_CODEC_DEFAULT_ADDR,
            .bus_handle = bus,
        };
        s_ctrl_if = audio_codec_new_i2c_ctrl(&i2c_cfg);
        if (!s_ctrl_if) {
            return ESP_FAIL;
        }
    }
    if (!s_data_if) {
        audio_codec_i2s_cfg_t i2s_cfg = {
            .port = I2S_NUM_0,
            .rx_handle = s_rx,
            .tx_handle = s_tx,
        };
        s_data_if = audio_codec_new_i2s_data(&i2s_cfg);
        if (!s_data_if) {
            return ESP_FAIL;
        }
    }
    if (!s_gpio_if) {
        s_gpio_if = audio_codec_new_gpio();
        if (!s_gpio_if) {
            return ESP_FAIL;
        }
    }
    if (!s_codec_if) {
        es8311_codec_cfg_t es8311_cfg = {
            .ctrl_if = s_ctrl_if,
            .gpio_if = s_gpio_if,
            .codec_mode = ESP_CODEC_DEV_WORK_MODE_BOTH,
            .master_mode = false,
            .use_mclk = true,
            .pa_pin = -1,
            .pa_reverted = false,
            .hw_gain = {
                .pa_voltage = 3.3,
                .codec_dac_voltage = 3.3,
            },
            .no_dac_ref = true,
            .mclk_div = AUDIO_MCLK_MULTIPLE,
        };
        s_codec_if = es8311_codec_new(&es8311_cfg);
        if (!s_codec_if) {
            return ESP_FAIL;
        }
    }
    if (!s_codec) {
        esp_codec_dev_cfg_t dev_cfg = {
            .dev_type = ESP_CODEC_DEV_TYPE_IN_OUT,
            .codec_if = s_codec_if,
            .data_if = s_data_if,
        };
        s_codec = esp_codec_dev_new(&dev_cfg);
        if (!s_codec) {
            return ESP_FAIL;
        }
    }
    if (!s_codec_open) {
        esp_codec_dev_sample_info_t sample_cfg = {
            .bits_per_sample = I2S_DATA_BIT_WIDTH_16BIT,
            .channel = 2,
            .channel_mask = 0x03,
            .sample_rate = AUDIO_SAMPLE_RATE,
        };
        if (esp_codec_dev_open(s_codec, &sample_cfg) != ESP_CODEC_DEV_OK) {
            ESP_LOGE(TAG, "open ES8311 failed");
            return ESP_FAIL;
        }
        s_codec_open = true;
    }
    if (esp_codec_dev_set_out_vol(s_codec, AUDIO_VOICE_VOLUME) != ESP_CODEC_DEV_OK) {
        ESP_LOGW(TAG, "set volume failed");
    }
    if (esp_codec_dev_set_in_gain(s_codec, AUDIO_MIC_GAIN_DB) != ESP_CODEC_DEV_OK) {
        ESP_LOGW(TAG, "set mic gain failed");
    }
    return ESP_OK;
}

static esp_err_t i2s_transfer_check(void)
{
    int16_t buf[AUDIO_CHUNK_FRAMES * 2];
    memset(buf, 0, sizeof(buf));

    size_t written = 0;
    esp_err_t err = i2s_channel_write(s_tx, buf, sizeof(buf), &written, pdMS_TO_TICKS(1000));
    if (err != ESP_OK || written != sizeof(buf)) {
        ESP_LOGE(TAG, "I2S write failed: %s, %u bytes", esp_err_to_name(err), (unsigned)written);
        return err == ESP_OK ? ESP_FAIL : err;
    }

    size_t nread = 0;
    err = i2s_channel_read(s_rx, buf, sizeof(buf), &nread, pdMS_TO_TICKS(1000));
    if (err != ESP_OK || nread != sizeof(buf)) {
        ESP_LOGE(TAG, "I2S read failed: %s, %u bytes", esp_err_to_name(err), (unsigned)nread);
        return err == ESP_OK ? ESP_FAIL : err;
    }
    return ESP_OK;
}

static esp_err_t transfer_bytes(bool playback, uint8_t *data, size_t bytes)
{
    size_t done = 0;
    while (done < bytes) {
        size_t chunk = bytes - done;
        const size_t max_chunk = AUDIO_CHUNK_FRAMES * AUDIO_FRAME_BYTES;
        if (chunk > max_chunk) {
            chunk = max_chunk;
        }
        size_t transferred = 0;
        esp_err_t err = playback
                            ? i2s_channel_write(s_tx, data + done, chunk, &transferred, pdMS_TO_TICKS(1000))
                            : i2s_channel_read(s_rx, data + done, chunk, &transferred, pdMS_TO_TICKS(1000));
        if (err != ESP_OK || transferred != chunk) {
            ESP_LOGE(TAG, "%s failed: %s", playback ? "play" : "record", esp_err_to_name(err));
            return err == ESP_OK ? ESP_FAIL : err;
        }
        done += transferred;
    }
    return ESP_OK;
}

static void discard_rx(int duration_ms)
{
    uint8_t buf[AUDIO_CHUNK_FRAMES * AUDIO_FRAME_BYTES];
    size_t left = (size_t)(AUDIO_SAMPLE_RATE * duration_ms / 1000) * AUDIO_FRAME_BYTES;
    while (left > 0) {
        size_t chunk = left > sizeof(buf) ? sizeof(buf) : left;
        size_t nread = 0;
        if (i2s_channel_read(s_rx, buf, chunk, &nread, pdMS_TO_TICKS(1000)) != ESP_OK || nread == 0) {
            return;
        }
        left -= nread;
    }
}

static esp_err_t ensure_hw(void)
{
    if (s_hw_ready) {
        return ESP_OK;
    }

    i2c_master_bus_handle_t bus = app_get_i2c_bus();
    if (!bus) {
        return ESP_ERR_INVALID_STATE;
    }
    ESP_RETURN_ON_ERROR(es8311_probe(bus), TAG, "probe");
    if (!s_tx) {
        ESP_RETURN_ON_ERROR(i2s_init(), TAG, "i2s");
    }
    ESP_RETURN_ON_ERROR(codec_open(), TAG, "codec");
    ESP_RETURN_ON_ERROR(i2s_transfer_check(), TAG, "transfer");
    s_hw_ready = true;
    return ESP_OK;
}

static void fold_to_both_channels(int16_t *samples, size_t frames)
{
    int left_peak = 0;
    int right_peak = 0;
    for (size_t i = 0; i < frames; ++i) {
        int left = samples[i * 2];
        int right = samples[i * 2 + 1];
        if (left < 0) {
            left = -left;
        }
        if (right < 0) {
            right = -right;
        }
        if (left > left_peak) {
            left_peak = left;
        }
        if (right > right_peak) {
            right_peak = right;
        }
    }
    const int source = right_peak > left_peak ? 1 : 0;
    const int peak = left_peak > right_peak ? left_peak : right_peak;
    int gain = 1;
    if (peak > 0 && peak < AUDIO_PLAY_TARGET_PEAK) {
        gain = AUDIO_PLAY_TARGET_PEAK / peak;
        if (gain > AUDIO_PLAY_MAX_GAIN) {
            gain = AUDIO_PLAY_MAX_GAIN;
        }
    }
    for (size_t i = 0; i < frames; ++i) {
        int32_t sample = (int32_t)samples[i * 2 + source] * gain;
        if (sample > INT16_MAX) {
            sample = INT16_MAX;
        } else if (sample < INT16_MIN) {
            sample = INT16_MIN;
        }
        samples[i * 2] = (int16_t)sample;
        samples[i * 2 + 1] = (int16_t)sample;
    }
    ESP_LOGI(TAG, "mic peak L=%d R=%d, playback gain x%d", left_peak, right_peak, gain);
}

static void record_and_play(void)
{
    if (ensure_hw() != ESP_OK) {
        publish("FAIL");
        return;
    }
    if (!s_clip) {
        s_clip = heap_caps_malloc(AUDIO_REC_BYTES, MALLOC_CAP_SPIRAM | MALLOC_CAP_8BIT);
        if (!s_clip) {
            s_clip = heap_caps_malloc(AUDIO_REC_BYTES, MALLOC_CAP_8BIT);
        }
        if (!s_clip) {
            ESP_LOGE(TAG, "no memory for %u byte clip", (unsigned)AUDIO_REC_BYTES);
            publish("FAIL");
            return;
        }
    }

    pa_set(false);
    publish("REC 3s");
    discard_rx(100);
    if (transfer_bytes(false, s_clip, AUDIO_REC_BYTES) != ESP_OK) {
        publish("REC FAIL");
        return;
    }
    fold_to_both_channels((int16_t *)s_clip, AUDIO_REC_BYTES / AUDIO_FRAME_BYTES);

    publish("PLAY");
    if (pa_set(true) != ESP_OK) {
        publish("PA FAIL");
        return;
    }
    vTaskDelay(pdMS_TO_TICKS(30));
    const esp_err_t play_err = transfer_bytes(true, s_clip, AUDIO_REC_BYTES);
    uint8_t silence[AUDIO_CHUNK_FRAMES * AUDIO_FRAME_BYTES] = {0};
    size_t written = 0;
    i2s_channel_write(s_tx, silence, sizeof(silence), &written, pdMS_TO_TICKS(200));
    pa_set(false);
    publish(play_err == ESP_OK ? "READY" : "PLAY FAIL");
}

static void audio_task(void *arg)
{
    (void)arg;
    publish(ensure_hw() == ESP_OK && pa_set(false) == ESP_OK ? "READY" : "FAIL");
    taskENTER_CRITICAL(&s_busy_lock);
    s_busy = false;
    taskEXIT_CRITICAL(&s_busy_lock);

    for (;;) {
        ulTaskNotifyTake(pdTRUE, portMAX_DELAY);
        record_and_play();
        taskENTER_CRITICAL(&s_busy_lock);
        s_busy = false;
        taskEXIT_CRITICAL(&s_busy_lock);
    }
}

void audio_selftest_set_status_cb(audio_selftest_status_cb_t cb)
{
    s_status_cb = cb;
}

void audio_selftest_start(void)
{
    if (s_task) {
        return;
    }
    s_busy = true;
    if (xTaskCreate(audio_task, "audio_test", 8192, NULL, 4, &s_task) != pdPASS) {
        ESP_LOGE(TAG, "create audio task failed");
        s_task = NULL;
        s_busy = false;
    }
}

bool audio_selftest_request(void)
{
    bool accepted = false;
    taskENTER_CRITICAL(&s_busy_lock);
    if (s_task && !s_busy) {
        s_busy = true;
        accepted = true;
    }
    taskEXIT_CRITICAL(&s_busy_lock);
    if (accepted) {
        xTaskNotifyGive(s_task);
    }
    return accepted;
}
