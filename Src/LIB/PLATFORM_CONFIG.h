/**
 * @file    PLATFORM_CONFIG.h
 * @brief   Single, project-wide source of truth for the CPU clock
 *          frequency (F_CPU).
 *
 * @note    why this file exists: TIMER_Config.h needs the clock speed
 *          to compute PWM timing, and LCD_Interface.h needs it
 *          because avr-libc's <util/delay.h> reads the F_CPU macro to
 *          generate its busy-wait loops (_delay_ms/_delay_us). If
 *          each module defines its own copy of "8000000" and someone
 *          later changes the crystal, it's easy to update one copy
 *          and forget the other - the LCD init timing would then be
 *          silently wrong (HD44780 init requires exact >=35ms/1ms/etc
 *          waits) even though the PWM frequency still looked correct,
 *           One value, included everywhere that needs it.
 *
 * @author  Automated Parking Lot Team
 * @date    2026
 */

#ifndef PLATFORM_CONFIG_H
#define PLATFORM_CONFIG_H

#ifndef F_CPU
#define F_CPU 8000000UL   /* we use 8 MHz for this project */
#endif

#endif /* PLATFORM_CONFIG_H */
