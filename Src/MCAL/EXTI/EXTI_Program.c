/**
 * @file    EXTI_Program.c
 * @brief   Implementation of the EXTI driver APIs for the ATmega32.
 *
 * @author  Automated Parking Lot Team
 * @date    2026
 */

#include "EXTI_Interface.h"

/**
 * Indices follow EXTI0/EXTI1/EXTI2 (0/1/2) from EXTI_Private.h.
 */
static EXTI_CallbackFunc_t EXTI_CallbackArr[3] = { NULL, NULL, NULL };

/*API's*/

void EXTI_Init(uint8_t InterruptNumber, uint8_t SensControl)
{
    if (InterruptNumber == EXTI0) /* MCUCR: ISC00 / ISC01 */
    {
        if (SensControl == EXTI_LowLevel)
        {
            CLR_BIT(MCUCR_Reg, Bit_ISC00);
            CLR_BIT(MCUCR_Reg, Bit_ISC01);
        }
        else if (SensControl == EXTI_AnyLogic)
        {
            SET_BIT(MCUCR_Reg, Bit_ISC00);
            CLR_BIT(MCUCR_Reg, Bit_ISC01);
        }
        else if (SensControl == EXTI_Falling)
        {
            CLR_BIT(MCUCR_Reg, Bit_ISC00);
            SET_BIT(MCUCR_Reg, Bit_ISC01);
        }
        else if (SensControl == EXTI_Rising)
        {
            SET_BIT(MCUCR_Reg, Bit_ISC00);
            SET_BIT(MCUCR_Reg, Bit_ISC01);
        }
        else
        {
            /* Invalid SensControl: ignored on purpose */
        }
        /* Enable INT0 -> GICR bit 6 */
        SET_BIT(GICR_Reg, Bit_INT0);
    }
    else if (InterruptNumber == EXTI1) /* MCUCR: ISC10 / ISC11 */
    {
        if (SensControl == EXTI_LowLevel)
        {
            CLR_BIT(MCUCR_Reg, Bit_ISC10);
            CLR_BIT(MCUCR_Reg, Bit_ISC11);
        }
        else if (SensControl == EXTI_AnyLogic)
        {
            SET_BIT(MCUCR_Reg, Bit_ISC10);
            CLR_BIT(MCUCR_Reg, Bit_ISC11);
        }
        else if (SensControl == EXTI_Falling)
        {
            CLR_BIT(MCUCR_Reg, Bit_ISC10);
            SET_BIT(MCUCR_Reg, Bit_ISC11);
        }
        else if (SensControl == EXTI_Rising)
        {
            SET_BIT(MCUCR_Reg, Bit_ISC10);
            SET_BIT(MCUCR_Reg, Bit_ISC11);
        }
        else
        {
            /* Invalid SensControl: ignored on purpose */
        }
        /* Enable INT1 -> GICR bit 7 */
        SET_BIT(GICR_Reg, Bit_INT1);
    }
    else if (InterruptNumber == EXTI2) /* MCUCSR: ISC2 only - edge-only, no level modes */
    {
        if (SensControl == EXTI_Falling)
        {
            CLR_BIT(MCUCSR_Reg, Bit_ISC2);
        }
        else if (SensControl == EXTI_Rising)
        {
            SET_BIT(MCUCSR_Reg, Bit_ISC2);
        }
        else
        {
            /* EXTI_LowLevel / EXTI_AnyLogic / anything else: not
               supported by INT2 hardware, ignored on purpose. */
        }
        /* Enable INT2 -> GICR bit 5 */
        SET_BIT(GICR_Reg, Bit_INT2);
    }
    else
    {
        /* @todo return the Error Code Wrong InterruptNumber */
    }
}

void EXTI_Disable(uint8_t InterruptNumber)
{
    if (InterruptNumber == EXTI0)
    {
        CLR_BIT(GICR_Reg, Bit_INT0);
    }
    else if (InterruptNumber == EXTI1)
    {
        CLR_BIT(GICR_Reg, Bit_INT1);
    }
    else if (InterruptNumber == EXTI2)
    {
        CLR_BIT(GICR_Reg, Bit_INT2);
    }
    else
    {
        /* Invalid InterruptNumber: ignored on purpose */
    }
}

void EXTI_SetCallback(uint8_t InterruptNumber, EXTI_CallbackFunc_t CallbackFunc)
{
    if (InterruptNumber <= EXTI2)
    {
        EXTI_CallbackArr[InterruptNumber] = CallbackFunc;
    }
}

void EXTI_EnableGlobalInterrupt(void)
{
    SET_BIT(SREG_Reg, Bit_I);
}

void EXTI_DisableGlobalInterrupt(void)
{
    CLR_BIT(SREG_Reg, Bit_I);
}

/*ISR*/

/*EXTI0*/
void __vector_1(void)
{
    if (EXTI_CallbackArr[EXTI0] != NULL)
    {
        EXTI_CallbackArr[EXTI0]();
    }
}

/*EXTI1*/
void __vector_2(void)
{
    if (EXTI_CallbackArr[EXTI1] != NULL)
    {
        EXTI_CallbackArr[EXTI1]();
    }
}

/*EXTI2*/
void __vector_3(void)
{
    if (EXTI_CallbackArr[EXTI2] != NULL)
    {
        EXTI_CallbackArr[EXTI2]();
    }
}
