/**
 * @file    SERVO_Config.h
 * @brief   Compile-time configuration for the Servo driver: the
 *          angle range this driver accepts, and the pulse-width
 *          range it maps that angle onto.
 * @author  Automated Parking Lot Team
 * @date    2026
 */

#ifndef SERVO_CONFIG
#define SERVO_CONFIG

/** Lowest angle the driver will accept/produce. */
#define SERVO_MIN_ANGLE      0U

/** Highest angle the driver will accept/produce. Values passed to
 *  Servo_SetAngle() above this are clamped down to it (same
 *  "clamp, don't ignore" convention already used by
 *  TIMER1_PWM_SetPulseWidth_us()). */
#define SERVO_MAX_ANGLE      180U

/** Pulse width (in microseconds) that corresponds to SERVO_MIN_ANGLE. */
#define SERVO_MIN_PULSE_US   1000U

/** Pulse width (in microseconds) that corresponds to SERVO_MAX_ANGLE. */
#define SERVO_MAX_PULSE_US   2000U

#define SERVO_INITIAL_ANGLE  SERVO_MIN_ANGLE

#endif /* SERVO_CONFIG */
