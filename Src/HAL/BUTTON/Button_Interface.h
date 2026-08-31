/**
 * @file    Button_Interface.h
 * @author  Team2
 * @brief   Public API of the Button driver, part of the HAL layer.
 * @date    2026
 */
#ifndef _HAL_BUTTON_BUTTON_INTERFACE_H
#define _HAL_BUTTON_BUTTON_INTERFACE_H

#include <stdint.h>
#include "../../LIB/BIT_MATH.h"
#include "../../MCAL/DIO/DIO_Interface.h"
#include "Button_Private.h"
#include "Button_Config.h"

/**
 * @brief   Configure the button's pin as input, and enable/disable
 *          the internal pull-up as appropriate for the wiring.
 * @param   ButtonGroup  DIO group the button is on (DIO_Groups_t)
 * @param   ButtonPin    DIO pin the button is on (DIO_Pins_t)
 * @param   Connection   Button_InternalPullUp, Button_ExternalPullUp,
 *                       or Button_ExternalPullDown
 * @return  void
 */
void Btn_Init(uint8_t ButtonGroup, uint8_t ButtonPin, uint8_t Connection);

/**
 * @brief   Read the button's current state.
 * @param   ButtonGroup  DIO group the button is on
 * @param   ButtonPin    DIO pin the button is on
 * @param   Connection   Must match what was passed to Btn_Init() -
 *                       used to translate the raw pin level into a
 *                       wiring-independent result.
 * @return  Button_Pressed, Button_NotPressed, or 0xFF on invalid
 *          arguments.
 */
uint8_t Btn_ReadState(uint8_t ButtonGroup, uint8_t ButtonPin, uint8_t Connection);

#endif /*_HAL_BUTTON_BUTTON_INTERFACE_H*/
