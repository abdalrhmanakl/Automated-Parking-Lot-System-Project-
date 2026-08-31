/**
 * @file    TIMER_Interface.h
 * @brief   Public API of the TIMER1 Fast-PWM driver for the ATmega32,
 *          part of the MCAL layer.
 *
 * @note    Kept generic on purpose, per the project's layering rule
 *          (MCAL -> HAL -> APP): this module only knows how to hold
 *          OC1A (PD5) high for a given number of MICROSECONDS at a
 *          fixed 50 Hz frame rate - it has no concept of "servo" or
 *          "angle". The angle-to-pulse-width mapping (e.g. 0deg =
 *          1000us, 180deg = 2000us) belongs in the HAL Servo driver,
 *          which will call TIMER1_PWM_SetPulseWidth_us().
 *
 * @author  Automated Parking Lot Team
 * @date    2026
 */

#ifndef TIMER_INTERFACE
#define TIMER_INTERFACE

#include <stdint.h>
#include "../../LIB/STD_TYPES.h"
#include "../../LIB/BIT_MATH.h"
#include "../Atmega32Register.h"
#include "TIMER_Private.h"
#include "TIMER_Config.h"

/**
 * @brief   Configure Timer1 for Fast-PWM (Mode 14, TOP = ICR1) on OC1A
 *          at the frequency set in TIMER_Config.h (50 Hz by default).
 * @return  void
 */
void TIMER1_PWM_Init(void);

/**
 * @brief   Set how long OC1A stays HIGH within each PWM frame.
 * @param   PulseWidth_us  Desired high-time in microseconds. Clamped
 *                         internally to the configured frame length
 *                         (20 ms @ 50 Hz) if a larger value is passed.
 * @return  void
 */
void TIMER1_PWM_SetPulseWidth_us(uint16_t PulseWidth_us);

/**
 * @brief   Stop driving OC1A and stop the Timer1 clock (low power /
 *          safe state - e.g. for admin override or emergency stop).
 * @return  void
 */
void TIMER1_PWM_Stop(void);

#endif /* TIMER_INTERFACE */
