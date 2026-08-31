/**
 * @file    LCD_Config.h
 * @author  Hesham Ahmed (Hisham4Ahmed@gmail.com)
 * @brief   Compile-time configuration for the LCD driver: which mode
 *          (8-bit/4-bit), which pins, and which display options.
 *
 * @note    PIN MAP: matches the Readme's Hardware Pin Assignment table
 *          exactly (team decision - follow the Readme as the project
 *          spec): RS=PC2, EN=PC3, D4-D7=PC4-PC7, 4-BIT interface, RW
 *          hard-wired to GND on the board (no MCU pin for it, so none
 *          is defined here - LCD_Program.c never touches RW in 4-bit
 *          mode). PORTB is NOT used by the LCD.
 *
 * @version 0.2
 * @date    2026-08-24
 * @copyright Copyright (c) 2026
 */
#ifndef LCD_CONFIG
#define LCD_CONFIG

#define LCD_TypeMode Lcd_4bitMode

// PreConfiguration -> Compile time
#include "../../MCAL/DIO/DIO_Interface.h"
#include "LCD_Private.h" /* needed for Lcd_8bitMode/Lcd_4bitMode and the
                             Lcd_FunctionSet/DisplayOnOFF/EntryMode option
                             values used below - this file used to rely on
                             LCD_Interface.h happening to include Private.h
                             BEFORE Config.h, which is fragile if anyone
                             ever includes this file on its own */

#define RSPin         DIO_Pin2
#define RSGroup       DIO_GroupC

#define EPin          DIO_Pin3
#define EGroup        DIO_GroupC

/* RW: hard-wired to GND on the board per the Readme pin table - no
   MCU pin is spent on it, so there is intentionally no RWPin/RWGroup
   here. (Only relevant if LCD_TypeMode is ever switched back to
   Lcd_8bitMode below, which still expects one - see that branch.) */

#if LCD_TypeMode==Lcd_8bitMode
    #define RWPin         DIO_Pin1
    #define RWGroup       DIO_GroupB
    #define DataGroup     DIO_GroupC
#elif LCD_TypeMode==Lcd_4bitMode
    /* Only the upper nibble (D4-D7) is wired, matching the Readme:
       D0Pin is the FIRST of four CONSECUTIVE pins (D0Pin, D0Pin+1,
       D0Pin+2, D0Pin+3) = PC4, PC5, PC6, PC7 = D4, D5, D6, D7. */
    #define D0Group   DIO_GroupC
    #define D0Pin     DIO_Pin4
#endif
/**
Lcd_4Bit2Line5x8F
Lcd_4Bit2Line5x11F
Lcd_4Bit1Line5x8F
Lcd_4Bit1Line5x11F
Lcd_8Bit2Line5x8F
Lcd_8Bit2Line5x11F
Lcd_8Bit1Line5x8F
Lcd_8Bit1Line5x11F
*/
#define Lcd_FunctionSet  Lcd_4Bit2Line5x8F   /* 16x2 LCD -> 2-line mode */
/**
Lcd_DisplayOff
Lcd_DisplayOnCursorOff
Lcd_DisplayOnCursorOnBlinkOff
Lcd_DisplayOnCursorOnBlinkOn
*/
#define Lcd_DisplayOnOFF Lcd_DisplayOnCursorOnBlinkOn

/**
Lcd_EntryMode_DecNoShift
Lcd_EntryMode_DecShift
Lcd_EntryMode_IncNoShift
Lcd_EntryMode_IncShift
*/
#define Lcd_EntryMode    Lcd_EntryMode_IncNoShift
#endif /* LCD_CONFIG */
