#include "wifi_board.h"
#include "application.h"
#include "codecs/es8311_audio_codec.h"
#include "display/lcd_display.h"
#include <cstring>
#include <algorithm>
#include <atomic>
#include "settings.h"
#include <esp_log.h>

extern "C" {
esp_lcd_panel_handle_t pro_panel_init(void);
i2c_master_bus_handle_t pro_bus(void);
void pro_speaker(bool enabled);
}

namespace {
constexpr int kDefaultVolume = 70;
constexpr int kVolumeX = 426;
constexpr int kVolumeY = 240;
constexpr int kButtonOffset = 78;
std::atomic<int> volume{kDefaultVolume};

class ProAudio final : public Es8311AudioCodec {
public:
    ProAudio() : Es8311AudioCodec(pro_bus(), I2C_NUM_0, 16000, 16000,
        GPIO_NUM_40, GPIO_NUM_41, GPIO_NUM_42, GPIO_NUM_2, GPIO_NUM_1,
        GPIO_NUM_NC, 0x30) {  // esp_codec_dev uses 0x18 << 1.
        input_gain_ = 42.0f;  // Same gain as the Pro recording self-test.
        output_volume_ = kDefaultVolume;
    }

    void Start() override {
        // Preserve a deliberately muted device across reboots.
        Settings settings("audio");
        output_volume_ = std::clamp<int>(settings.GetInt("output_volume", kDefaultVolume), 0, 100);
        volume.store(output_volume_);
        ESP_LOGI("ProAudio", "Playback volume %d%%", output_volume_);
    }

    void SetOutputVolume(int value) override {
        value = std::clamp(value, 0, 100);
        Es8311AudioCodec::SetOutputVolume(value);
        volume.store(value);
    }

    void EnableOutput(bool enabled) override {
        if (!enabled) pro_speaker(false);
        Es8311AudioCodec::EnableOutput(enabled);
        if (enabled) pro_speaker(true);
    }
};

class ProDisplay final : public RgbLcdDisplay {
    lv_obj_t *eyes_[2]{}, *mouth_ = nullptr, *halo_ = nullptr;
    lv_obj_t* level_ = nullptr;
    int shown_ = -1;
    bool joyful_ = false;
    uint32_t last_color_ = 0;

    static lv_obj_t* Shape(lv_obj_t* parent, int x, int y, int w, int h, uint32_t color) {
        auto obj = lv_obj_create(parent);
        lv_obj_remove_style_all(obj);
        lv_obj_set_size(obj, w, h);
        lv_obj_set_style_radius(obj, LV_RADIUS_CIRCLE, 0);
        lv_obj_set_style_bg_color(obj, lv_color_hex(color), 0);
        lv_obj_set_style_bg_opa(obj, LV_OPA_COVER, 0);
        lv_obj_align(obj, LV_ALIGN_CENTER, x, y);
        return obj;
    }

    void StylePanel() {
        // Keep upstream status, notifications, onboarding and scrolling subtitles.
        lv_obj_add_flag(emoji_box_, LV_OBJ_FLAG_HIDDEN);
        lv_obj_set_style_bg_color(container_, lv_color_hex(0x081223), 0);
        for (auto bar : {top_bar_, status_bar_, bottom_bar_}) {
            lv_obj_set_style_bg_color(bar, lv_color_hex(0x081223), 0);
        }
        for (auto label : {status_label_, notification_label_, network_label_,
                           mute_label_, battery_label_, chat_message_label_}) {
            lv_obj_set_style_text_color(label, lv_color_hex(0xEDF6FF), 0);
        }
    }

    void Animate() {
        int value = volume.load();
        if (shown_ != value) {
            shown_ = value;
            lv_label_set_text_fmt(level_, "%d%%", value);
        }
        const auto state = Application::GetInstance().GetDeviceState();
        const bool speaking = state == kDeviceStateSpeaking;
        const bool listening = state == kDeviceStateListening;
        const auto t = lv_tick_get();
        const bool blink = t % 4100 < 150;
        const uint32_t color = listening ? 0x50F4CD : speaking ? 0xBCABFF : 0x80DFFF;
        if (color != last_color_) {
            last_color_ = color;
            for (auto eye : eyes_) lv_obj_set_style_bg_color(eye, lv_color_hex(color), 0);
            lv_obj_set_style_border_color(halo_, lv_color_hex(color), 0);
        }
        for (auto eye : eyes_) {
            lv_obj_set_height(eye, blink ? 7 : joyful_ ? 24 : listening ? 80 : 62);
        }
        lv_obj_set_width(mouth_, joyful_ ? 74 : speaking ? 38 : 46);
        lv_obj_set_height(mouth_, speaking ? 10 + 8 * ((t / 150) % 4) : 10);
    }

public:
    explicit ProDisplay(esp_lcd_panel_handle_t panel)
        : RgbLcdDisplay(nullptr, panel, 480, 480, 0, 0, false, false, false) {}

    void SetTheme(Theme* theme) override {
        LcdDisplay::SetTheme(theme);
        DisplayLockGuard guard(this);
        if (halo_) StylePanel();
    }

    void SetupUI() override {
        if (IsSetupUICalled()) return;
        LcdDisplay::SetupUI();
        DisplayLockGuard guard(this);
        StylePanel();
        halo_ = Shape(container_, 0, 0, 264, 264, 0x10243C);
        lv_obj_set_style_border_width(halo_, 2, 0);
        lv_obj_set_style_border_opa(halo_, LV_OPA_50, 0);
        Shape(halo_, 0, 0, 236, 236, 0x0A192D);
        eyes_[0] = Shape(halo_, -57, -13, 32, 62, 0x80DFFF);
        eyes_[1] = Shape(halo_, 57, -13, 32, 62, 0x80DFFF);
        mouth_ = Shape(halo_, 0, 47, 46, 10, 0xDFF9FF);
        auto strip = Shape(container_, kVolumeX - 240, kVolumeY - 240, 88, 228, 0x112942);
        for (int y : {-kButtonOffset, kButtonOffset}) {
            auto button = Shape(strip, 0, y, 64, 64, 0x204461);
            Shape(button, 0, 0, 24, 4, 0x95EEFF);
            if (y < 0) Shape(button, 0, 0, 4, 24, 0x95EEFF);
        }
        level_ = lv_label_create(strip);
        lv_obj_set_style_text_color(level_, lv_color_hex(0xEDF6FF), 0);
        lv_obj_center(level_);
        Animate();
        lv_timer_create([](lv_timer_t* timer) {
            static_cast<ProDisplay*>(lv_timer_get_user_data(timer))->Animate();
        }, 100, this);
    }

    void SetChatMessage(const char* role, const char* content) override {
        // The activation service sends the URL and code on separate lines.
        std::string text = content ? content : "";
        const bool two_lines = text.find("xiaozhi.me") != std::string::npos &&
                               text.find_first_of("\r\n") != std::string::npos;
        const auto split = text.find_first_of("\r\n");
        if (split != std::string::npos) {
            const auto next = text.find_first_not_of("\r\n", split);
            text.replace(split, next - split, two_lines ? "\n" : " ");
            std::replace_if(text.begin() + split + 1, text.end(),
                            [](char c) { return c == '\r' || c == '\n'; }, ' ');
        }
        LcdDisplay::SetChatMessage(role, text.c_str());
        DisplayLockGuard guard(this);
        if (!halo_ || !bottom_bar_ || !chat_message_label_) return;
        lv_obj_set_height(bottom_bar_, two_lines ? 112 : 68);
        lv_obj_align(bottom_bar_, LV_ALIGN_BOTTOM_MID, 0, 0);
        lv_obj_align(halo_, LV_ALIGN_CENTER, 0, two_lines ? -20 : 0);
        lv_label_set_long_mode(chat_message_label_, two_lines ? LV_LABEL_LONG_WRAP
                                                             : LV_LABEL_LONG_SCROLL_CIRCULAR);
        lv_obj_set_style_text_line_space(chat_message_label_, two_lines ? 4 : 0, 0);
        if (two_lines) {
            lv_obj_update_layout(bottom_bar_);
            lv_area_t box, label;
            lv_obj_get_coords(bottom_bar_, &box);
            lv_obj_get_coords(chat_message_label_, &label);
            ESP_LOGI("ProDisplay", "Two-line label y=%d..%d, bar y=%d..%d",
                     (int)label.y1, (int)label.y2, (int)box.y1, (int)box.y2);
        }
    }

    bool SetEmotion(const char* emotion) override {
        DisplayLockGuard guard(this);
        joyful_ = emotion && (!strcmp(emotion, "happy") || !strcmp(emotion, "laughing"));
        return true;
    }
};

class OsptekPro final : public WifiBoard {
    ProDisplay display_;
    i2c_master_dev_handle_t touch_ = nullptr;

    static void PollTouch(void* arg) {
        auto self = static_cast<OsptekPro*>(arg);
        bool down = false;
        int released = 0;
        for (;;) {
            const uint8_t reg = 0x02;  // FT6336U TD_STATUS
            uint8_t data[5]{};
            if (i2c_master_transmit_receive(self->touch_, &reg, 1, data, sizeof(data), 50) == ESP_OK) {
                const int points = data[0] & 15;
                if (points == 0) {
                    if (released < 3) ++released;
                    if (released == 3) down = false;
                } else if (points <= 2) {
                    released = 0;
                    if (!down && points == 1) {
                        int x = ((data[1] & 15) << 8) | data[2];
                        int y = ((data[3] & 15) << 8) | data[4];
                        if (x < kVolumeX - 52 && y < 420) {
                            Application::GetInstance().ToggleChatState();
                        } else if (std::abs(x - kVolumeX) <= 52 &&
                                   std::abs(std::abs(y - kVolumeY) - kButtonOffset) <= 40) {
                            const int step = y < kVolumeY ? 5 : -5;
                            Application::GetInstance().Schedule([self, step]() {
                                int current = volume.load();
                                int next = std::clamp(current + step, 0, 100);
                                if (next != current) self->GetAudioCodec()->SetOutputVolume(next);
                            });
                        }
                    }
                    down = true;
                }
            }
            vTaskDelay(pdMS_TO_TICKS(40));
        }
    }

public:
    OsptekPro() : display_(pro_panel_init()) {
        i2c_device_config_t cfg{};
        cfg.dev_addr_length = I2C_ADDR_BIT_LEN_7;
        cfg.device_address = 0x38;
        cfg.scl_speed_hz = 100000;
        if (i2c_master_probe(pro_bus(), 0x38, 100) == ESP_OK &&
            i2c_master_bus_add_device(pro_bus(), &cfg, &touch_) == ESP_OK &&
            xTaskCreate(PollTouch, "ft6336", 3072, this, 2, nullptr) == pdPASS) return;
        ESP_LOGW("OSPTEK", "Touch unavailable, use voice wake-up");
    }

    AudioCodec* GetAudioCodec() override {
        static ProAudio codec;
        return &codec;
    }
    Display* GetDisplay() override { return &display_; }
};
}  // namespace

DECLARE_BOARD(OsptekPro);
