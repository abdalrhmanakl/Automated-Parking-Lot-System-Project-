/**
 * @file    TIMER_Config.h
 * @brief   Compile-time configuration for the TIMER1 Fast-PWM driver.
 *
 * @note    F_CPU here MUST match the crystal/clock actually used in
 *          Proteus/SimulIDE. The team confirmed 8 MHz. If the clock
 *          source is ever changed (e.g. switching to the internal
 *          1 MHz RC oscillator, or a different crystal), this is the
 *          ONLY value that needs updating - TIMER1_ICR1_TOP below is
 *          computed automatically from it.
 *
 * @author  Automated Parking Lot Team
 * @date    2026
 */

#ifndef TIMER_CONFIG
#define TIMER_CONFIG

#include "../../LIB/PLATFORM_CONFIG.h"   /* for F_CPU */


#define TIMER1_PRESCALER     64UL

/** Desired PWM frequency for OC1A. Standard hobby-servo signal = 50 Hz
 *  (one 20 ms frame). */
#define TIMER1_PWM_FREQ_HZ   50UL

/** TOP value loaded into ICR1 for Fast-PWM Mode 14, derived from the
 *  three settings above:
 *  f_pwm = F_CPU / (Prescaler * (1 + TOP))  =>  TOP = F_CPU/(Prescaler*f_pwm) - 1
 *  With the defaults above: 8,000,000 / (64 * 50) - 1 = 2499. */
#define TIMER1_ICR1_TOP      ((uint16_t)((F_CPU / (TIMER1_PRESCALER * TIMER1_PWM_FREQ_HZ)) - 1UL))

#endif /* TIMER_CONFIG */
