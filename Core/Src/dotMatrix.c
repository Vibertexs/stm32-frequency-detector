#include "dotMatrix.h"

/* MAX7219 Register Addresses */
#define REG_NO_OP         0x00
#define REG_DIGIT0        0x01
#define REG_DECODE_MODE   0x09
#define REG_INTENSITY     0x0A
#define REG_SCAN_LIMIT    0x0B
#define REG_SHUTDOWN      0x0C
#define REG_DISPLAY_TEST  0x0F

static void dotMatrix_SendByte(uint8_t data) {
    for (int i = 7; i >= 0; i--) {
        // Pull CLK low
        DOTMATRIX_CLK_PORT->BSRR = (uint32_t)DOTMATRIX_CLK_PIN << 16;
        
        // Set DIN based on bit value
        if ((data >> i) & 0x01) {
            DOTMATRIX_DIN_PORT->BSRR = DOTMATRIX_DIN_PIN;
        } else {
            DOTMATRIX_DIN_PORT->BSRR = (uint32_t)DOTMATRIX_DIN_PIN << 16;
        }
        
        // Pull CLK high (rising edge shifts data in)
        DOTMATRIX_CLK_PORT->BSRR = DOTMATRIX_CLK_PIN;
    }
}

void dotMatrix_Write(uint8_t reg, uint8_t data) {
    // Pull CS low to begin transmission
    DOTMATRIX_CS_PORT->BSRR = (uint32_t)DOTMATRIX_CS_PIN << 16;
    
    dotMatrix_SendByte(reg);
    dotMatrix_SendByte(data);
    
    // Pull CS high to latch data
    DOTMATRIX_CS_PORT->BSRR = DOTMATRIX_CS_PIN;
}

void dotMatrix_Init(void) {
    // 1. Enable GPIOC clock for PC5, PC6, and PC8
    RCC->AHB2ENR |= RCC_AHB2ENR_GPIOCEN;

    // 2. Configure PC5, PC6, and PC8 as General Purpose Outputs (MODER = 01 for output)
    GPIOC->MODER &= ~((3U << (5 * 2)) | (3U << (6 * 2)) | (3U << (8 * 2)));
    GPIOC->MODER |=  ((1U << (5 * 2)) | (1U << (6 * 2)) | (1U << (8 * 2)));

    // Set Output Type to Push-Pull (OTYPER = 0 for push-pull)
    GPIOC->OTYPER &= ~((1U << 5) | (1U << 6) | (1U << 8));

    // Set Speed to High Speed (OSPEEDR = 10)
    GPIOC->OSPEEDR |= ((2U << (5 * 2)) | (2U << (6 * 2)) | (2U << (8 * 2)));

    // No Pull-up, Pull-down (PUPDR = 00)
    GPIOC->PUPDR &= ~((3U << (5 * 2)) | (3U << (6 * 2)) | (3U << (8 * 2)));

    // 3. Set safe initial pin states using BSRR (Bit Set/Reset Register)
    DOTMATRIX_CS_PORT->BSRR = DOTMATRIX_CS_PIN;                   // CS high (inactive)
    DOTMATRIX_CLK_PORT->BSRR = (uint32_t)DOTMATRIX_CLK_PIN << 16; // CLK low
    DOTMATRIX_DIN_PORT->BSRR = (uint32_t)DOTMATRIX_DIN_PIN << 16; // DIN low

    // 4. Send MAX7219 configuration sequence
    dotMatrix_Write(REG_SHUTDOWN, 0x01);      // Normal operation mode
    dotMatrix_Write(REG_DISPLAY_TEST, 0x00);  // Disable display test
    dotMatrix_Write(REG_DECODE_MODE, 0x00);   // No decode (dot matrix mode)
    dotMatrix_Write(REG_SCAN_LIMIT, 0x07);    // Scan all 8 digits/rows
    dotMatrix_Write(REG_INTENSITY, 0x05);     // Set medium brightness (0-15)
    dotMatrix_Clear();
}

void dotMatrix_Clear(void) {
    for (uint8_t i = 0; i < 8; i++) {
        dotMatrix_Write(REG_DIGIT0 + i, 0x00);
    }
}

void dotMatrix_SetRow(uint8_t row, uint8_t value) {
    if (row < 8) {
        dotMatrix_Write(REG_DIGIT0 + row, value);
    }
}

void dotMatrix_DisplayBitmap(const uint8_t *matrix) {
    for (uint8_t i = 0; i < 8; i++) {
        dotMatrix_Write(REG_DIGIT0 + i, matrix[i]);
    }
}