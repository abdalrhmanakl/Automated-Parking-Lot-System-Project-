/**
 * @file    DIO_program.c
 * @brief   Implementation of the DIO driver APIs for the ATmega32.
 *
 * @note    Register names (DDRx_Reg / PORTx_Reg / PINx_Reg) come from
 *          the project's own MCAL/Atmega32Register.h, matching the
 *          naming already used across the driver.
 *
 * @author  Automated Parking Lot Team
 * @date    2026
 */

#include "DIO_Interface.h"

/* Direction (0 = input, 1 = output) --------------------------------- */

void DIO_DirectionSelectforPin(uint8_t GroupName, uint8_t PinNo, uint8_t DirectionState)
{
    if ((GroupName <= DIO_GroupD) && (PinNo <= DIO_Pin7))
    {
        if (DirectionState == DIO_PIN_OUTPUT)
        {
            switch (GroupName)
            {
                case DIO_GroupA: SET_BIT(DDRA_Reg, PinNo); break;
                case DIO_GroupB: SET_BIT(DDRB_Reg, PinNo); break;
                case DIO_GroupC: SET_BIT(DDRC_Reg, PinNo); break;
                case DIO_GroupD: SET_BIT(DDRD_Reg, PinNo); break;
                default: break;
            }
        }
        else if (DirectionState == DIO_PIN_INPUT)
        {
            switch (GroupName)
            {
                case DIO_GroupA: CLR_BIT(DDRA_Reg, PinNo); break;
                case DIO_GroupB: CLR_BIT(DDRB_Reg, PinNo); break;
                case DIO_GroupC: CLR_BIT(DDRC_Reg, PinNo); break;
                case DIO_GroupD: CLR_BIT(DDRD_Reg, PinNo); break;
                default: break;
            }
        }
        else
        {
            /* Invalid DirectionState value: ignored on purpose */
        }
    }
    else
    {
        /* Invalid GroupName or PinNo: ignored on purpose */
    }
}

void DIO_DirectionSelectforGroup(uint8_t GroupName, uint8_t DirectionState)
{
    switch (GroupName)
    {
        case DIO_GroupA: DDRA_Reg = DirectionState; break;
        case DIO_GroupB: DDRB_Reg = DirectionState; break;
        case DIO_GroupC: DDRC_Reg = DirectionState; break;
        case DIO_GroupD: DDRD_Reg = DirectionState; break;
        default: break;
    }
}

/* Output Value (0 = low, 1 = high) ----------------------------------- */

void DIO_WritePin(uint8_t GroupName, uint8_t PinNo, uint8_t OutputValue)
{
    if ((GroupName <= DIO_GroupD) && (PinNo <= DIO_Pin7))
    {
        if (OutputValue == DIO_PIN_HIGH)
        {
            switch (GroupName)
            {
                case DIO_GroupA: SET_BIT(PORTA_Reg, PinNo); break;
                case DIO_GroupB: SET_BIT(PORTB_Reg, PinNo); break;
                case DIO_GroupC: SET_BIT(PORTC_Reg, PinNo); break;
                case DIO_GroupD: SET_BIT(PORTD_Reg, PinNo); break;
                default: break;
            }
        }
        else if (OutputValue == DIO_PIN_LOW)
        {
            switch (GroupName)
            {
                case DIO_GroupA: CLR_BIT(PORTA_Reg, PinNo); break;
                case DIO_GroupB: CLR_BIT(PORTB_Reg, PinNo); break;
                case DIO_GroupC: CLR_BIT(PORTC_Reg, PinNo); break;
                case DIO_GroupD: CLR_BIT(PORTD_Reg, PinNo); break;
                default: break;
            }
        }
        else
        {
            /* Invalid OutputValue: ignored on purpose */
        }
    }
    else
    {
        /* Invalid GroupName or PinNo: ignored on purpose */
    }
}

void DIO_WriteGroup(uint8_t GroupName, uint8_t OutputValue)
{
    switch (GroupName)
    {
        case DIO_GroupA: PORTA_Reg = OutputValue; break;
        case DIO_GroupB: PORTB_Reg = OutputValue; break;
        case DIO_GroupC: PORTC_Reg = OutputValue; break;
        case DIO_GroupD: PORTD_Reg = OutputValue; break;
        default: break; 
    }
}

/* Input State*/

void DIO_ReadPin(uint8_t GroupName, uint8_t PinNo, uint8_t *InputState)
{
    if (InputState == NULL)
    {
        return;
    }

    if ((GroupName > DIO_GroupD) || (PinNo > DIO_Pin7))
    {
        *InputState = 0xFF;
        return;
    }

    switch (GroupName)
    {
        case DIO_GroupA: *InputState = GET_BIT(PINA_Reg, PinNo); break;
        case DIO_GroupB: *InputState = GET_BIT(PINB_Reg, PinNo); break;
        case DIO_GroupC: *InputState = GET_BIT(PINC_Reg, PinNo); break;
        case DIO_GroupD: *InputState = GET_BIT(PIND_Reg, PinNo); break;
        default: *InputState = 0xFF; break;
    }
}

void DIO_ReadGroup(uint8_t GroupName, uint8_t *InputState)
{
    if (InputState == NULL)
    {
        return;
    }

    switch (GroupName)
    {
        case DIO_GroupA: *InputState = PINA_Reg; break;
        case DIO_GroupB: *InputState = PINB_Reg; break;
        case DIO_GroupC: *InputState = PINC_Reg; break;
        case DIO_GroupD: *InputState = PIND_Reg; break;
        default: *InputState = 0xFF; break;
    }
}

/* Toggle */

void DIO_TogglePin(uint8_t GroupName, uint8_t PinNo)
{
    if ((GroupName <= DIO_GroupD) && (PinNo <= DIO_Pin7))
    {
        switch (GroupName)
        {
            case DIO_GroupA: TOG_BIT(PORTA_Reg, PinNo); break;
            case DIO_GroupB: TOG_BIT(PORTB_Reg, PinNo); break;
            case DIO_GroupC: TOG_BIT(PORTC_Reg, PinNo); break;
            case DIO_GroupD: TOG_BIT(PORTD_Reg, PinNo); break;
            default: break;
        }
    }
}

void DIO_ToggleGroup(uint8_t GroupName)
{
    switch (GroupName)
    {
        case DIO_GroupA: PORTA_Reg ^= 0xFF; break;
        case DIO_GroupB: PORTB_Reg ^= 0xFF; break;
        case DIO_GroupC: PORTC_Reg ^= 0xFF; break;
        case DIO_GroupD: PORTD_Reg ^= 0xFF; break;
        default: break;
    }
}
