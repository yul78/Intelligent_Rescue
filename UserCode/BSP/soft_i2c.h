#ifndef SOFT_I2C_H
#define SOFT_I2C_H

#include <stdbool.h>
#include <stdint.h>

typedef struct SoftI2C SoftI2C;
extern const SoftI2C imu_bus, oled_bus;

/* Blocking transactions, 7-bit address. Call after MX_GPIO_Init. */
bool SoftI2C_Write(const SoftI2C *bus, uint8_t addr, uint8_t reg,
                   const uint8_t *data, uint16_t size);
bool SoftI2C_Read(const SoftI2C *bus, uint8_t addr, uint8_t reg,
                  uint8_t *data, uint16_t size);

#endif
