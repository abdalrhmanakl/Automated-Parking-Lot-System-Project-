/**
 * @file    gate_controller.h
 * @brief   Maps "open"/"closed" onto specific servo angles for THIS
 *          gate's physical mounting, and tracks the gate's logical
 *          (commanded) open/closed state.
 * @author  Automated Parking Lot Team
 * @date    2026
 */

#ifndef GATE_CONTROLLER_H
#define GATE_CONTROLLER_H

#include <stdint.h>


#define GATE_CLOSED_ANGLE   0U
#define GATE_OPEN_ANGLE     90U

/**
 * @brief   Initializes the underlying servo and closes the gate.
 * @return  void
 */
void GateController_Init(void);

/** @brief  Commands the servo to GATE_OPEN_ANGLE. @return void */
void GateController_Open(void);

/** @brief  Commands the servo to GATE_CLOSED_ANGLE. @return void */
void GateController_Close(void);

/**
 * @brief   Reports the gate's LOGICAL state - i.e. which angle we
 *          last COMMANDED, not a physically-sensed position (there is
 *          no position-feedback sensor on the servo in this project).
 * @return  1 if GateController_Open() was the last call, 0 if
 *          GateController_Close() was (or neither has run yet).
 */
uint8_t GateController_IsOpen(void);

#endif /* GATE_CONTROLLER_H */
