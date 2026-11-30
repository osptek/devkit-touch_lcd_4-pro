/*
 * SPDX-FileCopyrightText: 2023-2024 Espressif Systems (Shanghai) CO LTD
 *
 * SPDX-License-Identifier: CC0-1.0
 */

#pragma once

#include "driver/i2c_master.h"
#include "esp_io_expander.h"

#ifdef __cplusplus
extern "C" {
#endif

void app_init(void);

i2c_master_bus_handle_t app_get_i2c_bus(void);
esp_io_expander_handle_t app_get_io_expander(void);

#ifdef __cplusplus
}
#endif
