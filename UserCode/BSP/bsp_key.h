#ifndef BSP_KEY_H
#define BSP_KEY_H

#include <stdbool.h>

typedef enum { BSP_KEY_1, BSP_KEY_2, BSP_KEY_3, BSP_KEY_4 } BSP_Key;

/* Poll every 1..5 ms. State changes after 20 ms of stable input. */
void BSP_Key_Update(void);
bool BSP_Key_IsPressed(BSP_Key key);
/* Consume one pending press. Holding a key does not repeat. */
bool BSP_Key_TakePress(BSP_Key key);

#endif
