#include "bsp_key.h"
#include "main.h"

typedef struct {
    GPIO_TypeDef *port;
    uint16_t pin;
    bool raw, pressed, pending;
    uint32_t changed;
} KeyState;

static KeyState keys[] = {
    {KEY1_GPIO_Port, KEY1_Pin, false, false, false, 0},
    {KEY2_GPIO_Port, KEY2_Pin, false, false, false, 0},
    {KEY3_GPIO_Port, KEY3_Pin, false, false, false, 0},
    {KEY4_GPIO_Port, KEY4_Pin, false, false, false, 0}
};

void BSP_Key_Update(void)
{
    uint32_t now = HAL_GetTick();
    unsigned i;
    for (i = 0; i < sizeof(keys) / sizeof(keys[0]); ++i) {
        KeyState *k = &keys[i];
        bool down = HAL_GPIO_ReadPin(k->port, k->pin) == GPIO_PIN_RESET;
        if (down != k->raw) {
            k->raw = down;
            k->changed = now;
        } else if (down != k->pressed && now - k->changed >= 20U) {
            k->pressed = down;
            if (down) k->pending = true;
        }
    }
}

bool BSP_Key_IsPressed(BSP_Key key)
{
    return (unsigned)key <= BSP_KEY_4 && keys[key].pressed;
}

bool BSP_Key_TakePress(BSP_Key key)
{
    if ((unsigned)key > BSP_KEY_4 || !keys[key].pending) return false;
    keys[key].pending = false;
    return true;
}
