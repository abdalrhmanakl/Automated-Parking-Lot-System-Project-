/**
 * @file    LCD_Private.h
 * @brief   Private HD44780 command bytes and option codes.
 *
 * @note    All command values below verified against the standard
 *          HD44780 instruction set - no changes needed here.
 *
 * @author  Hesham Ahmed (Hisham4Ahmed@gmail.com)
 * @date    2026-08-24
 */
#ifndef LCD_PRIVATE
#define LCD_PRIVATE

#define Lcd_ClearScreen 0x01

/**
    DisplayOnOFF
    D=1, display on; D=0, display off
    C=1, cursor on; C=0, cursor off
    B=1, cursor blinking on; B=0, cursor blinking off
    0 0 0 0 1 D C B
*/
#define Lcd_DisplayOff                0x08
#define Lcd_DisplayOnCursorOff        0x0C
#define Lcd_DisplayOnCursorOnBlinkOff 0x0E
#define Lcd_DisplayOnCursorOnBlinkOn  0x0F

/*Function Set Options
    DL=1, 8-bit interface; DL=0, 4-bit interface
    N=1, 2-line display; N=0, 1-line display
    F=1, 5x11 dots font; F=0, 5x8 dots font
    0 0 1 DL N F x x
*/
#define Lcd_4Bit2Line5x8F  0x28
#define Lcd_4Bit2Line5x11F 0x2C
#define Lcd_4Bit1Line5x8F  0x20
#define Lcd_4Bit1Line5x11F 0x24
#define Lcd_8Bit2Line5x8F  0x38
#define Lcd_8Bit2Line5x11F 0x3C
#define Lcd_8Bit1Line5x8F  0x30
#define Lcd_8Bit1Line5x11F 0x34

/*Entry Mode Set Options
    I/D=1, Increment AC (Cursor moves right)
    I/D=0, Decrement AC (Cursor moves left)
    S=1, screen shifting on
    S=0, screen shifting off
    0 0 0 0 0 1 I/D S
*/
#define Lcd_EntryMode_DecNoShift  0x04
#define Lcd_EntryMode_DecShift    0x05
#define Lcd_EntryMode_IncNoShift  0x06
#define Lcd_EntryMode_IncShift    0x07

/* Cursor or Display Shift Options
    S/C=1, shift screen; S/C=0, shift cursor
    R/L=1, to right-side; R/L=0, to left side
    0 0 0 1 S/C R/L x x
*/
#define Lcd_ShiftCursorLeft       0x10
#define Lcd_ShiftCursorRight      0x14
#define Lcd_ShiftDisplayLeft      0x18
#define Lcd_ShiftDisplayRight     0x1C

#define Lcd_8bitMode     1
#define Lcd_4bitMode     2

#define Lcd_Line1        0
#define Lcd_Line2        1

#define Lcd_Lin1Address 0x00
#define Lcd_Lin2Address 0x40

#define Lcd_SetDDRAMCommand 0x80

/** ASCII NUL - end of a C-string. Was referenced as "NULLChar" in
 *  LCD_Program.c but never defined anywhere (it used to come from a
 *  "Common/Definition.h" file that doesn't exist in this project) -
 *  that would have been an undefined-identifier compile error. */
#define NULLChar '\0'

#endif /* LCD_PRIVATE */
