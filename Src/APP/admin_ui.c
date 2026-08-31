/**
 * @file    admin_ui.c
 * @brief   Implementation of the Admin UI.
 *
 * @author  Automated Parking Lot Team
 * @date    2026
 */

#include <string.h>
#include "admin_ui.h"
#include "../LIB/PLATFORM_CONFIG.h" /* F_CPU before util/delay.h */
#include <util/delay.h>
#include "../HAL/LCD/LCD_Interface.h"
#include "../HAL/KEYPAD/KeyPad_Interface.h"
#include "gate_controller.h"
#include "spot_tracker.h"

/**
 * @brief   Blocks until a key is pressed AND released, so one
 *          physical button press = exactly one logical key event.
 * @return  The key that was pressed.
 */
static uint8_t AdminUI_WaitForKeyPress(void)
{
    uint8_t Key;

    do
    {
        Key = KPD_GetPressedKey();
    } while (Key == KPD_NotPressed);

    while (KPD_GetPressedKey() != KPD_NotPressed)
    {
        /* still held down - wait for release */
    }

    return Key;
}

/**
 * @brief   Prompts for and checks the admin PIN against ADMIN_UI_PIN.
 * @return  1 if it matches, 0 if it doesn't (or '*' cancelled).
 */
static uint8_t AdminUI_CheckPassword(void)
{
    uint8_t Entered[ADMIN_UI_PIN_MAX_LEN + 1];
    uint8_t Index = 0;
    uint8_t Key;

    LCD_MoveTo(Lcd_Line1, 0);
    LCD_WriteString((uint8_t *)"Enter PIN:      ");
    LCD_MoveTo(Lcd_Line2, 0);
    LCD_WriteString((uint8_t *)"                ");
    LCD_MoveTo(Lcd_Line2, 0);

    while (1)
    {
        Key = AdminUI_WaitForKeyPress();

        if (Key == '#') /* confirm */
        {
            break;
        }
        else if (Key == '*') /* cancel */
        {
            return 0;
        }
        else if (Index < ADMIN_UI_PIN_MAX_LEN)
        {
            Entered[Index] = Key;
            Index++;
            LCD_WriteCharacter('*'); /* mask the digit - don't echo it back */
        }
    }
    Entered[Index] = NULLChar; /* from LCD_Private.h, see LCD_WriteString */

    return (Index == ADMIN_UI_PIN_MAX_LEN) &&
           (strncmp((const char *)Entered, ADMIN_UI_PIN, ADMIN_UI_PIN_MAX_LEN) == 0);
}

/**
 * @brief   Prompts for a new numeric max capacity and applies it via
 *          SpotTracker_SetMaxCapacity(). '*' cancels without changing
 *          anything.
 */
static void AdminUI_ChangeMaxCapacity(void)
{
    uint8_t Key;
    uint16_t NewCapacity = 0; /* uint16_t while accumulating so typing
                                  e.g. "999" can't wrap around a uint8_t
                                  before we get a chance to clamp it */

    LCD_MoveTo(Lcd_Line1, 0);
    LCD_WriteString((uint8_t *)"New Max Cap:    ");
    LCD_MoveTo(Lcd_Line2, 0);
    LCD_WriteString((uint8_t *)"                ");
    LCD_MoveTo(Lcd_Line2, 0);

    while (1)
    {
        Key = AdminUI_WaitForKeyPress();

        if (Key == '#')
        {
            break;
        }
        else if (Key == '*')
        {
            return; /* cancelled - leave capacity unchanged */
        }
        else if ((Key >= '0') && (Key <= '9'))
        {
            if (NewCapacity <= 99U) /* stop accepting more digits past 2 -
                                        SPOT_TRACKER_ABSOLUTE_MAX_CAPACITY is 99 */
            {
                NewCapacity = (uint16_t)((NewCapacity * 10U) + (uint16_t)(Key - '0'));
                LCD_WriteCharacter(Key);
            }
        }
    }

    if (NewCapacity > 255U)
    {
        NewCapacity = 255U; 
                                further down to 99 anyway, this just
                                avoids the cast itself wrapping first */
    }
    SpotTracker_SetMaxCapacity((uint8_t)NewCapacity);

    LCD_MoveTo(Lcd_Line1, 0);
    LCD_WriteString((uint8_t *)"Capacity Set!   ");
    _delay_ms(1000);
}

void AdminUI_Run(void)
{
    uint8_t Key;
    uint8_t ExitMenu = 0;

    if (!AdminUI_CheckPassword())
    {
        LCD_MoveTo(Lcd_Line1, 0);
        LCD_WriteString((uint8_t *)"Wrong PIN!      ");
        LCD_MoveTo(Lcd_Line2, 0);
        LCD_WriteString((uint8_t *)"                ");
        _delay_ms(1500);
        return;
    }

    while (!ExitMenu)
    {
        LCD_MoveTo(Lcd_Line1, 0);
        LCD_WriteString((uint8_t *)"1)Gate 2)Reset  ");
        LCD_MoveTo(Lcd_Line2, 0);
        LCD_WriteString((uint8_t *)"3)MaxCap 4)Exit ");

        Key = AdminUI_WaitForKeyPress();

        switch (Key)
        {
            case '1': /* manual gate override - toggles current state */
                if (GateController_IsOpen())
                {
                    GateController_Close();
                }
                else
                {
                    GateController_Open();
                }
                break;

            case '2':
                SpotTracker_Reset();
                LCD_MoveTo(Lcd_Line1, 0);
                LCD_WriteString((uint8_t *)"Counter Reset!  ");
                _delay_ms(1000);
                break;

            case '3':
                AdminUI_ChangeMaxCapacity();
                break;

            case '4':
                ExitMenu = 1;
                break;

            default:
                /* any other key (5,6,7,8,9,0,*,#) is ignored on the
                   menu screen - only 1-4 select an option */
                break;
        }
    }

    LCD_MoveTo(Lcd_Line1, 0);
    LCD_WriteString((uint8_t *)"                ");
    LCD_MoveTo(Lcd_Line2, 0);
    LCD_WriteString((uint8_t *)"                ");
}
