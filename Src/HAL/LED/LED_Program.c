/**
 * @file    LED_Program.c
 * @brief   Implementation of the LED driver APIs.
 * @author  Automated Parking Lot Team
 * @date    2026
 */

#include "LED_Interface.h"

void Led_Init(uint8_t LedGroup, uint8_t LedPin)
{
   
    DIO_DirectionSelectforPin(LedGroup, LedPin, DIO_PIN_OUTPUT);
}

void Led_On(uint8_t LedGroup, uint8_t LedPin, uint8_t ConnectionType)
{
    if (ConnectionType == LED_SourceConnection)
    {
        DIO_WritePin(LedGroup, LedPin, DIO_PIN_HIGH);
    }
    else if (ConnectionType == LED_SinkConnection)
    {
        DIO_WritePin(LedGroup, LedPin, DIO_PIN_LOW);
    }
    else
    {
        /* Invalid ConnectionType: ignored on purpose */
    }
}

void Led_Off(uint8_t LedGroup, uint8_t LedPin, uint8_t ConnectionType)
{
    if (ConnectionType == LED_SourceConnection)
    {
        DIO_WritePin(LedGroup, LedPin, DIO_PIN_LOW);
    }
    else if (ConnectionType == LED_SinkConnection)
    {
        DIO_WritePin(LedGroup, LedPin, DIO_PIN_HIGH);
    }
    else
    {
        /* Invalid ConnectionType: ignored on purpose */
    }
}

void Led_Toggle(uint8_t LedGroup, uint8_t LedPin)
{
    DIO_TogglePin(LedGroup, LedPin);
}
