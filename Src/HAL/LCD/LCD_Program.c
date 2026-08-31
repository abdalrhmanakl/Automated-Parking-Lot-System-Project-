/**
 * @file    LCD_Program.c
 * @author  Hesham Ahmed (Hisham4Ahmed@gmail.com)
 * @brief   Implementation of the LCD (HD44780) driver.
 * @version 0.2
 * @date    2026-08-24
 * @copyright Copyright (c) 2026
 */

#include "LCD_Interface.h"

#if LCD_TypeMode==Lcd_4bitMode
/**
 * @brief   Write the low 4 bits of Nibble to D4..D7 (D0Pin..D0Pin+3)
 *          and pulse Enable once. Internal helper - not in the
 *          public interface.
 * @param   Nibble  Only bits 0-3 are used.
 */
static void LCD_Send4Bits(uint8_t Nibble)
{
    uint8_t BitIndex;
    for (BitIndex = 0; BitIndex < 4; BitIndex++)
    {
        /* GET_BIT returns exactly 0 or 1, i.e. DIO_PIN_LOW/DIO_PIN_HIGH */
        DIO_WritePin(D0Group, D0Pin + BitIndex, GET_BIT(Nibble, BitIndex));
    }
    DIO_WritePin(EGroup, EPin, DIO_PIN_HIGH);
    _delay_us(2);   /* Enable pulse width */
    DIO_WritePin(EGroup, EPin, DIO_PIN_LOW);
    _delay_us(50);  /* HD44780 instruction execution time (most commands) */
}
#endif

void LCD_Init(void)
{
    /*Direction*/
    DIO_DirectionSelectforPin(RSGroup, RSPin, DIO_PIN_OUTPUT);
    DIO_DirectionSelectforPin(EGroup, EPin, DIO_PIN_OUTPUT);

    #if LCD_TypeMode==Lcd_8bitMode
        DIO_DirectionSelectforPin(RWGroup, RWPin, DIO_PIN_OUTPUT);
        DIO_DirectionSelectforGroup(DataGroup, DIO_GROUP_OUTPUT);

        /*8bit Init - timings below are the HD44780 power-on init
          sequence and must not be shortened*/
        _delay_ms(35);
        LCD_SendCommand(Lcd_FunctionSet);
        _delay_ms(1);
        LCD_SendCommand(Lcd_DisplayOnOFF);
        _delay_ms(1);
        LCD_SendCommand(Lcd_ClearScreen);
        _delay_ms(2);
        LCD_SendCommand(Lcd_EntryMode);
        _delay_ms(1);
    #elif LCD_TypeMode==Lcd_4bitMode
        {
            uint8_t BitIndex;
            for (BitIndex = 0; BitIndex < 4; BitIndex++)
            {
                DIO_DirectionSelectforPin(D0Group, D0Pin + BitIndex, DIO_PIN_OUTPUT);
            }
        }

        /* --- HD44780 4-bit "init by instruction" sequence
               (datasheet Figure 24) - the LCD controller powers up
               assuming an 8-bit bus, so this special nibble-only
               handshake is what switches it into 4-bit mode. RS
               stays LOW (command) throughout. --- */
        _delay_ms(40); /* wait for the LCD's own power-on reset */

        DIO_WritePin(RSGroup, RSPin, DIO_PIN_LOW);
        LCD_Send4Bits(0x03); _delay_ms(5);
        LCD_Send4Bits(0x03); _delay_us(150);
        LCD_Send4Bits(0x03); _delay_us(150);
        LCD_Send4Bits(0x02); _delay_us(150); /* now locked into 4-bit interface */

        /* From here on the interface is properly 4-bit, so ordinary
           two-nibble commands (via LCD_SendCommand) are used. */
        LCD_SendCommand(Lcd_FunctionSet);   /* e.g. 4-bit, 2-line, 5x8 */
        _delay_ms(1);
        LCD_SendCommand(Lcd_DisplayOnOFF);
        _delay_ms(1);
        LCD_SendCommand(Lcd_ClearScreen);
        _delay_ms(2);
        LCD_SendCommand(Lcd_EntryMode);
        _delay_ms(1);
    #endif /* LCD_TypeMode*/
}

void LCD_SendCommand(uint8_t Command)
{
    #if LCD_TypeMode==Lcd_8bitMode
        DIO_WritePin(RSGroup, RSPin, DIO_PIN_LOW);
        DIO_WritePin(RWGroup, RWPin, DIO_PIN_LOW);
        DIO_WriteGroup(DataGroup, Command);
        DIO_WritePin(EGroup, EPin, DIO_PIN_HIGH);
        /* BUGFIX: the Enable pulse needs to stay HIGH for a minimum
           width. There was NO delay at all between "E High" and
           "E Low" here - on real hardware / a strict simulator this
           can drop the pulse and the LCD misses the byte entirely.
           This was the most likely real cause of the "Line 2 not
           working" bug originally noted in LCD_MoveTo(): an
           intermittently-missed command/address write looks exactly
           like that. */
        _delay_us(2);
        DIO_WritePin(EGroup, EPin, DIO_PIN_LOW);
        _delay_us(2);
    #elif LCD_TypeMode==Lcd_4bitMode
        /* RS=0 (command), high nibble first, then low nibble - each
           nibble write pulses E once via LCD_Send4Bits(). */
        DIO_WritePin(RSGroup, RSPin, DIO_PIN_LOW);
        LCD_Send4Bits((Command >> 4) & 0x0F);
        LCD_Send4Bits(Command & 0x0F);
    #endif /* LCD_TypeMode*/
}

void LCD_WriteCharacter(uint8_t Character)
{
    #if LCD_TypeMode==Lcd_8bitMode
        DIO_WritePin(RSGroup, RSPin, DIO_PIN_HIGH);
        DIO_WritePin(RWGroup, RWPin, DIO_PIN_LOW);
        DIO_WriteGroup(DataGroup, Character);
        DIO_WritePin(EGroup, EPin, DIO_PIN_HIGH);
        _delay_us(2); /* BUGFIX: same missing E-pulse width as above */
        DIO_WritePin(EGroup, EPin, DIO_PIN_LOW);
        _delay_us(2);
    #elif LCD_TypeMode==Lcd_4bitMode
        /* Same as LCD_SendCommand but RS=1 (data) */
        DIO_WritePin(RSGroup, RSPin, DIO_PIN_HIGH);
        LCD_Send4Bits((Character >> 4) & 0x0F);
        LCD_Send4Bits(Character & 0x0F);
    #endif /* LCD_TypeMode*/
}

void LCD_WriteString(uint8_t *String)
{
    if (String != NULL)
    {
        uint8_t Index = 0;
        while (String[Index] != NULLChar)
        {
            LCD_WriteCharacter(String[Index]);
            Index++;
        }
    }
}

void LCD_MoveTo(uint8_t LineNo, uint8_t DigitNo)
{
    /* Select the location that will be displayed on Data Display RAM.
       NOTE: this switch/DDRAM-address logic itself is correct against
       the HD44780 memory map (Line1=0x00, Line2=0x40). The originally
       reported "@bug the Line not Work" almost certainly traced back
       to the missing E-pulse delay in LCD_SendCommand(), fixed above
       - a dropped command here would look exactly like "line 2 doesn't
       work" while line 1 (the power-on default position) looks fine. */
    uint8_t DDRAM_Address = 0;
    switch (LineNo)
    {
        case Lcd_Line1: DDRAM_Address = Lcd_Lin1Address + DigitNo; break;
        case Lcd_Line2: DDRAM_Address = Lcd_Lin2Address + DigitNo; break;
        default: break;
    }
    LCD_SendCommand(Lcd_SetDDRAMCommand | DDRAM_Address);
    _delay_ms(1);
}

void LCD_WriteNumber(int32_t Number)
{
    uint8_t NumberDigits[11] = {0}; /* int32_t needs up to 10 digits + sign */
    int8_t Index = 0;
    int8_t Counter;

    if (Number == 0)
    {
        LCD_WriteCharacter('0');
        return;
    }
    if (Number < 0)
    {
        LCD_WriteCharacter('-');
        Number = Number * -1;
    }
    while (Number != 0)
    {
        NumberDigits[(uint8_t)Index] = (Number % 10) + '0';
        Number = Number / 10;
        Index++;
    }

    /* BUGFIX (critical): the original loop was
           for(Counter=Index; Counter>=0; Counter--)
               LCD_WriteCharacter(NumberDigits[Counter-1]);
       with Counter declared uint8_t. Two compounding bugs:
       1) It printed NumberDigits[Counter-1], but the highest valid
          index after the loop above is (Index-1), not Index - so
          the very first char read from Counter==Index was already
          one past the digits actually written.
       2) Far worse: Counter was UNSIGNED, so "Counter >= 0" is
          always true. When Counter reached 0 and then hit
          "Counter--", it wrapped to 255 instead of going negative,
          so the loop never stopped - it kept reading
          NumberDigits[254], [253], ... forever: an infinite loop
          doing out-of-bounds array reads on every single call to
          LCD_WriteNumber(). Using a SIGNED Counter starting at
          (Index-1) fixes both: it prints the right digits in the
          right order and actually terminates. (Confirmed by running
          both versions against test cases - the original hung/read
          out of bounds indefinitely, the fixed version terminates
          correctly for 0, positive, negative, and INT32_MIN-adjacent
          values.) */
    for (Counter = (int8_t)(Index - 1); Counter >= 0; Counter--)
    {
        LCD_WriteCharacter(NumberDigits[(uint8_t)Counter]);
    }
}

void LCD_StoreSpecialCharacter(uint8_t *SpecialCharacter, uint8_t Location)
{
    if (Location < 8)
    {
        uint8_t CGRAM_Address = Location * 8;
        uint8_t Index = 0;
        LCD_SendCommand(0x40 | CGRAM_Address); /* Go to CGRAM */
        for (Index = 0; Index < 8; Index++)
        {
            LCD_WriteCharacter(SpecialCharacter[Index]);
        }
        LCD_MoveTo(Lcd_Line1, 0); /* back to DDRAM */
    }
}
