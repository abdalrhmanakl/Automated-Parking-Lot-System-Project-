/**
 * @file    SERVO_Program.c
 * @brief   Implementation of the Servo driver.
 *
 * @author  Automated Parking Lot Team
 * @date    2026
 */

#include "SERVO_Interface.h"

void Servo_Init(void)
{
    /* TIMER1_PWM_Init() (MCAL) does the actual hardware setup: sets
       PD5/OC1A as output, configures Timer1 for Fast-PWM at 50Hz, and
       starts the timer clock - see TIMER_Program.c. Servo_Init() just
       has to call it once and then command a safe starting angle. */
    TIMER1_PWM_Init();
    Servo_SetAngle(SERVO_INITIAL_ANGLE);
}

void Servo_SetAngle(uint8_t Angle)
{
    uint32_t PulseWidth_us;

    /* Clamp instead of ignoring out-of-range input - same convention
       already used by TIMER1_PWM_SetPulseWidth_us() for ticks past
       the PWM frame's TOP value. */
    if (Angle > SERVO_MAX_ANGLE)
    {
        Angle = SERVO_MAX_ANGLE;
    }

    /* Linear map: Angle in [SERVO_MIN_ANGLE, SERVO_MAX_ANGLE] (0-180)
       -> PulseWidth_us in [SERVO_MIN_PULSE_US, SERVO_MAX_PULSE_US]
       (1000-2000), i.e. the standard formula
           pulse = min_pulse + (angle - min_angle) * (max_pulse - min_pulse) / (max_angle - min_angle)
       simplified here because SERVO_MIN_ANGLE is 0.
       WORKED EXAMPLE at Angle=90 (the midpoint):
           PulseWidth_us = 1000 + (90 * (2000-1000)) / 180
                         = 1000 + (90 * 1000) / 180
                         = 1000 + 90000 / 180
                         = 1000 + 500
                         = 1500us   <- exactly the expected center pulse
       OVERFLOW NOTE: (Angle * (SERVO_MAX_PULSE_US - SERVO_MIN_PULSE_US))
       is computed in uint32_t on purpose. Angle maxes out at 180 and
       the pulse range is 1000, so the largest intermediate product is
       180 * 1000 = 180,000 - that alone is already bigger than
       uint16_t's 65,535 limit, so doing this math in anything smaller
       than uint32_t would silently wrap around and point the servo
       at completely the wrong angle. This mirrors the same overflow
       reasoning already documented in TIMER1_PWM_SetPulseWidth_us(). */
    PulseWidth_us = SERVO_MIN_PULSE_US +
                    ((uint32_t)Angle * (SERVO_MAX_PULSE_US - SERVO_MIN_PULSE_US)) / SERVO_MAX_ANGLE;

    /* Hand the computed pulse width down to MCAL - TIMER1_PWM_SetPulseWidth_us()
       itself clamps against the PWM frame's TOP value, so there's no
       need to re-check that here too. */
    TIMER1_PWM_SetPulseWidth_us((uint16_t)PulseWidth_us);
}
