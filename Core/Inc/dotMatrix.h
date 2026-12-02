#ifndef DOT_MATRIX_H
#define DOT_MATRIX_H

#include "stm32l4xx_hal.h"

/* Pin Definitions for PC5, PC6, and PC8 */
#define DOTMATRIX_CS_PORT   GPIOC
#define DOTMATRIX_CS_PIN    GPIO_PIN_5

#define DOTMATRIX_CLK_PORT  GPIOC
#define DOTMATRIX_CLK_PIN   GPIO_PIN_6

#define DOTMATRIX_DIN_PORT  GPIOC
#define DOTMATRIX_DIN_PIN   GPIO_PIN_8

/* Function Prototypes */
void dotMatrix_Init(void);
void dotMatrix_Write(uint8_t reg, uint8_t data);
void dotMatrix_Clear(void);
void dotMatrix_SetRow(uint8_t row, uint8_t value);
void dotMatrix_DisplayBitmap(const uint8_t *matrix);

#endif