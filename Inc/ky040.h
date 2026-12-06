#ifndef KY040_H
#define KY040_H

#include "stm32f10x.h"
#include <stdint.h>

#define KY040_CLK_INPUT_MODE ((uint32_t) 0x00000008)
#define KY040_DT_INPUT_MODE  ((uint32_t) 0x00000080)
#define KY040_SW_INPUT_MODE  ((uint32_t) 0x00008000)

#define KY040_ARR_MAX_VALUE 0xFFFFU

#define KY040_CNT_OFFSET ((uint16_t) 4U)

void KY040_Init(void);

#endif // KY040_H
