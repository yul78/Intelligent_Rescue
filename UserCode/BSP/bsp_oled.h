#ifndef BSP_OLED_H
#define BSP_OLED_H

#include <stdbool.h>
#include <stdint.h>

/* 128 x 64 pixels. Drawing changes RAM only until a refresh. */
bool BSP_OLED_Init(void);
void BSP_OLED_Clear(void);
void BSP_OLED_DrawText(uint8_t x, uint8_t y, const char *text);
void BSP_OLED_DrawNumber(uint8_t x, uint8_t y, int32_t value);
bool BSP_OLED_Refresh(void);
bool BSP_OLED_RefreshArea(uint8_t x, uint8_t y, uint8_t width, uint8_t height);

#endif
