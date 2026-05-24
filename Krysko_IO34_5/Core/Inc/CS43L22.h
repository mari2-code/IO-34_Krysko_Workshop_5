#ifndef CS43L22_H
#define CS43L22_H

#include "stm32f4xx_hal.h"

#define CS43L22_I2C_ADDR        (0x4A << 1)

#define CS43L22_REG_PWR_CTL1   0x02
#define CS43L22_REG_PWR_CTL2   0x04
#define CS43L22_REG_CLK_CTL    0x05
#define CS43L22_REG_IF_CTL1    0x06
#define CS43L22_REG_MISC_CTL   0x0E
#define CS43L22_REG_PLAYBACK1  0x0D
#define CS43L22_REG_VOL_MASTER_A 0x20
#define CS43L22_REG_VOL_MASTER_B 0x21
#define CS43L22_REG_BEEP_FREQ  0x1C
#define CS43L22_REG_BEEP_VOL   0x1E
#define CS43L22_REG_BEEP_CFG   0x1F

typedef enum {
    NOTE_C4  = 0x0,
    NOTE_C5  = 0x1,
    NOTE_D5  = 0x2,
    NOTE_E5  = 0x3,
    NOTE_F5  = 0x4,
    NOTE_G5  = 0x5,
    NOTE_A5  = 0x6,
    NOTE_B5  = 0x7,
    NOTE_C6  = 0x8,
    NOTE_D6  = 0x9,
    NOTE_E6  = 0xA,
    NOTE_F6  = 0xB,
    NOTE_G6  = 0xC,
    NOTE_A6  = 0xD,
    NOTE_B6  = 0xE,
    NOTE_C7  = 0xF,
    NOTE_REST = 0xFF
} BeepNote_t;

void CS43L22_Init(I2C_HandleTypeDef *hi2c, I2S_HandleTypeDef *hi2s);
void CS43L22_WriteReg(I2C_HandleTypeDef *hi2c, uint8_t reg, uint8_t value);
void CS43L22_BeepSingle(I2C_HandleTypeDef *hi2c, BeepNote_t note, uint32_t duration_ms);
void CS43L22_BeepStop(I2C_HandleTypeDef *hi2c);

#endif
