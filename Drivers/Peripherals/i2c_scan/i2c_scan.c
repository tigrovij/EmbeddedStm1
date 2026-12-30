#include "i2c_scan.h"

enum
{
    FIRST_DEVICE_ADDRESS = 0x08,
    LAST_DEVICE_ADDRESS = 0x77,
    PROBE_TRIALS = 3,
    PROBE_TIMEOUT_MS = 5,
};

// Skips reserved addresses and passes unshifted 7-bit addresses to the caller.
void i2c_scan_run(I2C_HandleTypeDef *i2c, i2c_scan_device_callback_t on_device, void *context)
{
    for (uint8_t address = FIRST_DEVICE_ADDRESS; address <= LAST_DEVICE_ADDRESS; ++address)
    {
        const uint16_t hal_address = (uint16_t)(address << 1);
        if (HAL_I2C_IsDeviceReady(i2c, hal_address, PROBE_TRIALS, PROBE_TIMEOUT_MS) == HAL_OK)
        {
            on_device(address, context);
        }
    }
}
