/**
 * @file    LCD_Interface.h
 * @author  Hesham Ahmed (Hisham4Ahmed@gmail.com)
 * @brief   Public API of the LCD (HD44780) driver, part of the HAL layer.
 * @note    This Driver supports control of 1 LCD.
 * @version 0.1
 * @date    2026-08-24
 * @copyright Copyright (c) 2026
 */
#ifndef LCD_INTERFACE
#define LCD_INTERFACE

#include <stdint.h>
#include "../../LIB/PLATFORM_CONFIG.h" /* BUGFIX: must define F_CPU BEFORE
                                           util/delay.h, or avr-libc either
                                           errors or silently assumes the
                                           wrong clock speed - which would
                                           throw off every _delay_ms/us()
                                           call below and break the LCD's
                                           strict HD44780 init timing */
#include <util/delay.h>
#include "../../LIB/BIT_MATH.h"
#include "../../MCAL/DIO/DIO_Interface.h"

#include "LCD_Private.h"
#include "LCD_Config.h"

void LCD_Init(void);
void LCD_SendCommand(uint8_t Command);
void LCD_WriteCharacter(uint8_t Character);

void LCD_WriteString(uint8_t *String);
void LCD_MoveTo(uint8_t LineNo, uint8_t DigitNo);

void LCD_WriteNumber(int32_t Number);
void LCD_StoreSpecialCharacter(uint8_t *SpecialCharacter, uint8_t Location);

#endif /* LCD_INTERFACE */
