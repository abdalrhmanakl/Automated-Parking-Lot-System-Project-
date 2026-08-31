/**
 * @file    Button_Program.c
 * @author  Team2
 * @brief   Implementation of the Button driver.
 *
 * @date    2026
 */

#include "Button_Interface.h"

void Btn_Init(uint8_t ButtonGroup, uint8_t ButtonPin, uint8_t Connection)
{
    DIO_DirectionSelectforPin(ButtonGroup, ButtonPin, DIO_PIN_INPUT);

    if (Connection == Button_InternalPullUp)
    {
        DIO_WritePin(ButtonGroup, ButtonPin, DIO_PIN_HIGH); /* enable internal pull-up */
    }
    else if (Connection == Button_ExternalPullUp || Connection == Button_ExternalPullDown)
    {
        DIO_WritePin(ButtonGroup, ButtonPin, DIO_PIN_LOW); /* internal pull-up not needed */
    }
    else
    {
        /* Invalid Connection: ignored on purpose */
    }
}

uint8_t Btn_ReadState(uint8_t ButtonGroup, uint8_t ButtonPin, uint8_t Connection)
{
    uint8_t RawPinState = 0xFF;

    if (Connection != Button_InternalPullUp &&
        Connection != Button_ExternalPullUp &&
        Connection != Button_ExternalPullDown)
    {
        return 0xFF; /* invalid Connection */
    }

    DIO_ReadPin(ButtonGroup, ButtonPin, &RawPinState);

    if (RawPinState == 0xFF)
    {
        return 0xFF; /* DIO_ReadPin itself reported an error */
    }

    if (Connection == Button_ExternalPullDown)
    {
        /* active HIGH: pressed when the pin reads 1 */
        return (RawPinState == DIO_PIN_HIGH) ? Button_Pressed : Button_NotPressed;
    }
    else
    {
        /* Button_InternalPullUp or Button_ExternalPullUp: active LOW,
           pressed when the pin reads 0 */
        return (RawPinState == DIO_PIN_LOW) ? Button_Pressed : Button_NotPressed;
    }
}
