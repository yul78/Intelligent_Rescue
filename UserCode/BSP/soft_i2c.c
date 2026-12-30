#include "soft_i2c.h"
#include "main.h"

struct SoftI2C {
    GPIO_TypeDef *scl_port, *sda_port;
    uint16_t scl, sda;
};

const SoftI2C imu_bus = {IMU_SCL_GPIO_Port, IMU_SDA_GPIO_Port, IMU_SCL_Pin, IMU_SDA_Pin};
const SoftI2C oled_bus = {OLED_SCL_GPIO_Port, OLED_SDA_GPIO_Port, OLED_SCL_Pin, OLED_SDA_Pin};

/* SysTick counts down at HCLK. Read only, including across a reload. */
static void delay_us(uint32_t us)
{
    uint32_t ticks = us * (SystemCoreClock / 1000000U);
    uint32_t start = SysTick->VAL;
    uint32_t now;
    do {
        now = SysTick->VAL;
    } while ((start >= now ? start - now : start + SysTick->LOAD + 1U - now) < ticks);
}

static void sda(const SoftI2C *b, bool high)
{
    HAL_GPIO_WritePin(b->sda_port, b->sda, high ? GPIO_PIN_SET : GPIO_PIN_RESET);
    delay_us(1);
}

static bool high(const SoftI2C *b)
{
    unsigned retry;
    HAL_GPIO_WritePin(b->scl_port, b->scl, GPIO_PIN_SET);
    for (retry = 0; retry < 50; ++retry) {
        delay_us(1);
        if (HAL_GPIO_ReadPin(b->scl_port, b->scl)) return true;
    }
    return false;
}

static void low(const SoftI2C *b)
{
    HAL_GPIO_WritePin(b->scl_port, b->scl, GPIO_PIN_RESET);
    delay_us(1);
}

static bool start(const SoftI2C *b)
{
    sda(b, true);
    if (!high(b) || !HAL_GPIO_ReadPin(b->sda_port, b->sda)) return false;
    sda(b, false);
    low(b);
    return true;
}

static bool stop(const SoftI2C *b, bool ok)
{
    low(b);
    sda(b, false);
    if (!high(b)) ok = false;
    sda(b, true);
    return ok && HAL_GPIO_ReadPin(b->sda_port, b->sda);
}

static bool send_byte(const SoftI2C *b, uint8_t value)
{
    unsigned mask;
    bool ack;
    for (mask = 0x80; mask; mask >>= 1) {
        sda(b, (value & mask) != 0);
        if (!high(b)) return false;
        low(b);
    }
    sda(b, true);
    if (!high(b)) return false;
    ack = !HAL_GPIO_ReadPin(b->sda_port, b->sda);
    low(b);
    return ack;
}

static bool read_byte(const SoftI2C *b, uint8_t *value, bool last)
{
    unsigned i;
    uint8_t byte = 0;
    sda(b, true);
    for (i = 0; i < 8; ++i) {
        if (!high(b)) return false;
        byte = (uint8_t)((byte << 1) | HAL_GPIO_ReadPin(b->sda_port, b->sda));
        low(b);
    }
    sda(b, last); /* NACK the last byte. */
    if (!high(b)) return false;
    low(b);
    *value = byte;
    return true;
}

static bool select_register(const SoftI2C *b, uint8_t addr, uint8_t reg)
{
    return start(b) && send_byte(b, (uint8_t)(addr << 1)) && send_byte(b, reg);
}

bool SoftI2C_Write(const SoftI2C *b, uint8_t addr, uint8_t reg,
                   const uint8_t *data, uint16_t size)
{
    bool ok = select_register(b, addr, reg);
    while (ok && size) {
        ok = send_byte(b, *data++);
        --size;
    }
    return stop(b, ok);
}

bool SoftI2C_Read(const SoftI2C *b, uint8_t addr, uint8_t reg,
                  uint8_t *data, uint16_t size)
{
    bool ok = select_register(b, addr, reg) && start(b)
           && send_byte(b, (uint8_t)((addr << 1) | 1U));
    while (ok && size) {
        ok = read_byte(b, data++, size == 1);
        --size;
    }
    return stop(b, ok);
}
