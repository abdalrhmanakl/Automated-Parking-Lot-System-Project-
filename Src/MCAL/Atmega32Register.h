/**
 * @file Atmega32Register.h
 * @author Hesham Ahmed (Hisham4Ahmed@gmail.com)
 * @brief 
 * @version 0.1
 * @date 2026-08-20
 * 
 * @copyright Copyright (c) 2026
 * 
 */
#ifndef _MCAL_ATMEGA32REGISTER_H
#define _MCAL_ATMEGA32REGISTER_H
#include <stdint.h>
/*IO- Memory Map Address*/

#define SREG_Reg *((volatile uint8_t*)0x5F)
/*Stack Pointer */
#define SPH_Reg *((volatile uint8_t*)0x5E)
#define SPL_Reg *((volatile uint8_t*)0x5D)
#define SP_Reg  *((volatile uint16_t*)0x5D)


/*DIO-GroupA*/
#define DDRA_Reg  *((volatile uint8_t*)0x3A)
#define PORTA_Reg *((volatile uint8_t*)0x3B)
#define PINA_Reg  *((volatile uint8_t*)0x39)


/*DIO-GroupB*/
#define DDRB_Reg  *((volatile uint8_t*)0x37)
#define PORTB_Reg *((volatile uint8_t*)0x38)
#define PINB_Reg  *((volatile uint8_t*)0x36)

/*DIO-GroupC*/
#define DDRC_Reg  *((volatile uint8_t*)0x34)
#define PORTC_Reg *((volatile uint8_t*)0x35)
#define PINC_Reg  *((volatile uint8_t*)0x33)

/*DIO-GroupD*/
#define DDRD_Reg  *((volatile uint8_t*)0x31)
#define PORTD_Reg *((volatile uint8_t*)0x32)
#define PIND_Reg  *((volatile uint8_t*)0x30)

/*EXTI - External Interrupt Control/Status Registers*/

#define MCUCSR_Reg *((volatile uint8_t*)0x54) //type of event (falling edge or rising edge or low level )
#define MCUCR_Reg  *((volatile uint8_t*)0x55)
#define GIFR_Reg   *((volatile uint8_t*)0x5A)
#define GICR_Reg   *((volatile uint8_t*)0x5B) //(INT0/INT1/INT2)

/*TIMER1 - 16-bit Timer/Counter (used for Fast-PWM on OC1A / PD5)*/
   
#define TCCR1A_Reg *((volatile uint8_t*)0x4F)
#define TCCR1B_Reg *((volatile uint8_t*)0x4E)
#define ICR1_Reg   *((volatile uint16_t*)0x46)
#define OCR1A_Reg  *((volatile uint16_t*)0x4A)
#define TCNT1_Reg  *((volatile uint16_t*)0x4C)

#endif /*_MCAL_ATMEGA32REGISTER_H*/