/**
 * @file    gate_controller.c
 * @brief   Implementation of the Gate Controller.
 *
 * @author  Automated Parking Lot Team
 * @date    2026
 */

#include "gate_controller.h"
#include "../HAL/SERVO/SERVO_Interface.h"

static uint8_t GateOpenFlag = 0;

void GateController_Init(void)
{
    Servo_Init(); /* drives the servo to SERVO_INITIAL_ANGLE (0deg, see
                     SERVO_Config.h) - which happens to already equal
                     GATE_CLOSED_ANGLE, so the gate starts closed. */
    GateOpenFlag = 0;
}

void GateController_Open(void)
{
    Servo_SetAngle(GATE_OPEN_ANGLE);
    GateOpenFlag = 1;
}

void GateController_Close(void)
{
    Servo_SetAngle(GATE_CLOSED_ANGLE);
    GateOpenFlag = 0;
}

uint8_t GateController_IsOpen(void)
{
    return GateOpenFlag;
}
