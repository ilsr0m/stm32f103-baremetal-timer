#ifndef ENCODER_H
#define ENCODER_H

#include "stm32f10x.h"

#define PA0_INPUT_MODE ((uint32_t) 0x00000008)
#define PA1_INPUT_MODE ((uint32_t) 0x00000080)
#define PA3_INPUT_MODE ((uint32_t) 0x00008000)

int ENCODER_Init(void);

#endif // ENCODER_H
