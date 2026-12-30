#include "bsp_oled.h"
#include "OLED/OLED.h"
#include <stdio.h>

bool BSP_OLED_Init(void)
{
    return OLED_Init();
}

void BSP_OLED_Clear(void)
{
    OLED_Clear();
}

void BSP_OLED_DrawText(uint8_t x, uint8_t y, const char *text)
{
    if (text && x < 128 && y < 64) OLED_ShowString(x, y, text, OLED_8X16);
}

void BSP_OLED_DrawNumber(uint8_t x, uint8_t y, int32_t value)
{
    char text[12];
    snprintf(text, sizeof(text), "%ld", (long)value);
    BSP_OLED_DrawText(x, y, text);
}

bool BSP_OLED_Refresh(void)
{
    return OLED_Update();
}

bool BSP_OLED_RefreshArea(uint8_t x, uint8_t y, uint8_t width, uint8_t height)
{
    return OLED_UpdateArea(x, y, width, height);
}
