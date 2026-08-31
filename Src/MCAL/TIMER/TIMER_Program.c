/**
 * @file    TIMER_Program.c
 * @brief   Implementation of the TIMER1 Fast-PWM driver for the ATmega32.
 * @author  Automated Parking Lot Team
 * @date    2026
 */

#include "TIMER_Interface.h"

void TIMER1_PWM_Init(void)
{
    SET_BIT(DDRD_Reg, 5);

    /* Fast PWM, TOP = ICR1 (WGM13:0 = 1110):
       WGM11=1, WGM10=0 (TCCR1A) ; WGM13=1, WGM12=1 (TCCR1B) */
    SET_BIT(TCCR1A_Reg, Bit_WGM11);
    CLR_BIT(TCCR1A_Reg, Bit_WGM10);
    SET_BIT(TCCR1B_Reg, Bit_WGM13);
    SET_BIT(TCCR1B_Reg, Bit_WGM12);

    /* OC1A non-inverting mode: COM1A1=1, COM1A0=0
       (pin set at BOTTOM, cleared on compare match - larger
       OCR1A means a wider high pulse) */
    SET_BIT(TCCR1A_Reg, Bit_COM1A1);
    CLR_BIT(TCCR1A_Reg, Bit_COM1A0);

    /* Frame length (TOP), computed from TIMER_Config.h */
    ICR1_Reg = TIMER1_ICR1_TOP;

    /* No pulse inatialy */
    OCR1A_Reg = 0;

    /* Start the timer clock with prescaler = 64: CS12=0, CS11=1, CS10=1
       (must match TIMER1_PRESCALER in TIMER_Config.h) */
    CLR_BIT(TCCR1B_Reg, Bit_CS12);
    SET_BIT(TCCR1B_Reg, Bit_CS11);
    SET_BIT(TCCR1B_Reg, Bit_CS10);
}

void TIMER1_PWM_SetPulseWidth_us(uint16_t PulseWidth_us)
{
    /* ticks = PulseWidth_us * (F_CPU / Prescaler) / 1,000,000 */
    uint32_t TicksPerSecond = F_CPU / TIMER1_PRESCALER;
    uint32_t Ticks = ((uint32_t)PulseWidth_us * TicksPerSecond) / 1000000UL;

    if (Ticks > TIMER1_ICR1_TOP)
    {
        Ticks = TIMER1_ICR1_TOP; /* never exceed the PWM frame */
    }

    OCR1A_Reg = (uint16_t)Ticks;
}

void TIMER1_PWM_Stop(void)
{
    /* Disconnect OC1A so it stops toggling the pin */
    CLR_BIT(TCCR1A_Reg, Bit_COM1A1);
    CLR_BIT(TCCR1A_Reg, Bit_COM1A0);

    /* Stop the timer clock (CS12:0 = 000) */
    CLR_BIT(TCCR1B_Reg, Bit_CS12);
    CLR_BIT(TCCR1B_Reg, Bit_CS11);
    CLR_BIT(TCCR1B_Reg, Bit_CS10);
}
