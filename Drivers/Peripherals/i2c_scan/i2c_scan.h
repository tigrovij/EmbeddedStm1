#ifndef I2C_SCAN_H
#define I2C_SCAN_H

#include <stdint.h>

#include "stm32f4xx_hal.h"

typedef void (*i2c_scan_device_callback_t)(uint8_t address, void *context);

// Invokes on_device synchronously for each responding 7-bit address on an initialized bus.
void i2c_scan_run(I2C_HandleTypeDef *i2c, i2c_scan_device_callback_t on_device, void *context);

#endif
