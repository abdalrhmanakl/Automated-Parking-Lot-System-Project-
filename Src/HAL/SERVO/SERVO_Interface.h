/**
 * @file    SERVO_Interface.h
 * @brief   Public API of the Servo driver, part of the HAL layer.
 *
 * @note    DESIGN DECISION - kept sensor/application-agnostic on
 *          purpose, same reasoning as EXTI and TIMER: this module
 *          knows how to point a servo at an ANGLE. It does NOT know
 *          the word "gate", "open", or "closed" - that mapping
 *          (e.g. 0deg = closed, 90deg = open) belongs in
 *          APP/Gate_Controller.c, which will call Servo_SetAngle()
 *          with whichever angle it has decided means what. This
 *          keeps the driver reusable for anything servo-controlled,
 *          per the Readme's own "Code Reusability" requirement, and
 *          mirrors exactly how TIMER1_PWM_SetPulseWidth_us() doesn't
 *          know about servos or angles either - each layer only
 *          knows the concept one level below it.
 *
 * @note    Servo_SetAngle() is NON-BLOCKING: it updates the PWM
 *          compare register and returns immediately. The physical
 *          servo horn takes real time to actually get there
 *          (typically on the order of 100-200ms for a full 0-180
 *          sweep, less for smaller moves) - this driver does not
 *          wait for that, and Gate_Controller/the state machine
 *          (APP layer) should account for it if a step needs to know
 *          the gate has physically finished moving before proceeding.
 *
 * @author  Automated Parking Lot Team
 * @date    2026
 */

#ifndef SERVO_INTERFACE
#define SERVO_INTERFACE

#include <stdint.h>
#include "../../MCAL/TIMER/TIMER_Interface.h"

#include "SERVO_Private.h"
#include "SERVO_Config.h"

/**
 * @brief   Initialize the servo's PWM output (via TIMER1) and drive
 *          it to SERVO_INITIAL_ANGLE (see SERVO_Config.h) so it
 *          starts in a known, safe position.
 * @return  void
 */
void Servo_Init(void);

/**
 * @brief   Point the servo at the given angle.
 * @param   Angle  Desired angle in degrees. Values outside
 *                 [SERVO_MIN_ANGLE, SERVO_MAX_ANGLE] are clamped
 *                 into that range rather than ignored.
 * @return  void
 */
void Servo_SetAngle(uint8_t Angle);

#endif /* SERVO_INTERFACE */
