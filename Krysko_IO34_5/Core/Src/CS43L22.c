#include "CS43L22.h"

void CS43L22_WriteReg(I2C_HandleTypeDef *hi2c, uint8_t reg, uint8_t value)
{
    uint8_t buf[2];
    buf[0] = reg;
    buf[1] = value;
    HAL_I2C_Master_Transmit(hi2c, CS43L22_I2C_ADDR, buf, 2, 1000);
}

void CS43L22_Init(I2C_HandleTypeDef *hi2c, I2S_HandleTypeDef *hi2s)
{
    /* Reset */
    HAL_GPIO_WritePin(GPIOD, GPIO_PIN_4, GPIO_PIN_RESET);
    HAL_Delay(10);
    HAL_GPIO_WritePin(GPIOD, GPIO_PIN_4, GPIO_PIN_SET);
    HAL_Delay(10);

    /* Power down під час конфігурації */
    CS43L22_WriteReg(hi2c, CS43L22_REG_PWR_CTL1, 0x01);

    /* Headphone увімкнено, Speaker вимкнено */
    CS43L22_WriteReg(hi2c, CS43L22_REG_PWR_CTL2, 0xAF);

    /* Clock auto-detect */
    CS43L22_WriteReg(hi2c, CS43L22_REG_CLK_CTL, 0x81);

    /* I2S 16-bit */
    CS43L22_WriteReg(hi2c, CS43L22_REG_IF_CTL1, 0x04);

    /* Passthrough вимкнено */
    CS43L22_WriteReg(hi2c, 0x08, 0x00);
    CS43L22_WriteReg(hi2c, 0x09, 0x00);

    /* Beep мікшується у вихід */
    CS43L22_WriteReg(hi2c, CS43L22_REG_MISC_CTL, 0x02);

    /* Headphone gain */
    CS43L22_WriteReg(hi2c, CS43L22_REG_PLAYBACK1, 0x60);

    /* Гучність 0 dB */
    CS43L22_WriteReg(hi2c, CS43L22_REG_VOL_MASTER_A, 0x00);
    CS43L22_WriteReg(hi2c, CS43L22_REG_VOL_MASTER_B, 0x00);

    /* Вийти з power-down */
    CS43L22_WriteReg(hi2c, CS43L22_REG_PWR_CTL1, 0x9E);

    /* Запустити I2S DMA — потрібен для тактування DAC */
    static uint16_t dummyBuf[512] = {0};
    HAL_I2S_Transmit_DMA(hi2s, dummyBuf, 512);
}

void CS43L22_BeepStop(I2C_HandleTypeDef *hi2c)
{
    CS43L22_WriteReg(hi2c, CS43L22_REG_BEEP_CFG, 0x00);
}

void CS43L22_BeepSingle(I2C_HandleTypeDef *hi2c, BeepNote_t note, uint32_t duration_ms)
{
    if (note == NOTE_REST) {
        CS43L22_BeepStop(hi2c);
        HAL_Delay(duration_ms);
        return;
    }

    /* FREQ[7:4] | ONTIME[3:0] = максимальний */
    uint8_t freqOnTime = ((note & 0x0F) << 4) | 0x0F;
    CS43L22_WriteReg(hi2c, CS43L22_REG_BEEP_FREQ, freqOnTime);

    /* Гучність beep + offtime */
    CS43L22_WriteReg(hi2c, CS43L22_REG_BEEP_VOL, (0x04 << 3) | 0x00);

    /* Continuous beep + mix до виходу */
    CS43L22_WriteReg(hi2c, CS43L22_REG_BEEP_CFG, 0xC0 | (1 << 5));

    HAL_Delay(duration_ms);

    CS43L22_BeepStop(hi2c);
}
