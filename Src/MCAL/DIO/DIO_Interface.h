/**
 * @file    DIO_interface.h
 * @brief   Public API of the Digital Input/Output (DIO) driver for the
 *          ATmega32, part of the MCAL layer.
 *
 * @author  Automated Parking Lot Team
 * @date    2026
 */

#ifndef DIO_INTERFACE_H
#define DIO_INTERFACE_H

#include "../../LIB/STD_TYPES.h"
#include "../../LIB/BIT_MATH.h"
#include "../Atmega32Register.h"
#include "DIO_Private.h"
#include "DIO_Config.h"

/**
 * @brief   Set the direction (input/output) of a single pin.
 * @param   GroupName       Port group, one of DIO_Groups_t (DIO_GroupA..D)
 * @param   PinNo           Pin number, one of DIO_Pins_t (DIO_Pin0..7)
 * @param   DirectionState  DIO_PIN_INPUT or DIO_PIN_OUTPUT
 * @return  void
 */
void DIO_DirectionSelectforPin(uint8_t GroupName, uint8_t PinNo, uint8_t DirectionState);

/**
 * @brief   Set the direction (input/output) of an entire port/group at once.
 * @param   GroupName       Port group, one of DIO_Groups_t (DIO_GroupA..D)
 * @param   DirectionState  DIO_GROUP_INPUT (0x00) or DIO_GROUP_OUTPUT (0xFF),
 * @return  void
 */
void DIO_DirectionSelectforGroup(uint8_t GroupName, uint8_t DirectionState);

/**
 * @brief   Drive a single output pin high or low.
 * @param   GroupName    Port group, one of DIO_Groups_t (DIO_GroupA..D)
 * @param   PinNo        Pin number, one of DIO_Pins_t (DIO_Pin0..7)
 * @param   OutputValue  DIO_PIN_LOW or DIO_PIN_HIGH
 * @return  void
 */
void DIO_WritePin(uint8_t GroupName, uint8_t PinNo, uint8_t OutputValue);

/**
 * @brief   Drive an entire output port/group at once.
 * @param   GroupName    Port group, one of DIO_Groups_t (DIO_GroupA..D)
 * @param   OutputValue  DIO_GROUP_LOW (0x00), DIO_GROUP_HIGH (0xFF),
 * @return  void
 */
void DIO_WriteGroup(uint8_t GroupName, uint8_t OutputValue);

/**
 * @brief   Read the logic level of a single input pin.
 * @param   GroupName    Port group, one of DIO_Groups_t (DIO_GroupA..D)
 * @param   PinNo        Pin number, one of DIO_Pins_t (DIO_Pin0..7)
 * @param   InputState   Out-parameter, receives 0/1 on success, 0xFF on
 *                       invalid arguments. Must not be NULL.
 * @return  void
 */
void DIO_ReadPin(uint8_t GroupName, uint8_t PinNo, uint8_t *InputState);

/**
 * @brief   Read the logic levels of an entire input port/group at once.
 * @param   GroupName    Port group, one of DIO_Groups_t (DIO_GroupA..D)
 * @param   InputState   Out-parameter, receives the 8-bit port reading on
 *                       success, 0xFF on invalid GroupName. Must not be NULL.
 * @return  void
 */
void DIO_ReadGroup(uint8_t GroupName, uint8_t *InputState);

/**
 * @brief   Toggle the current output value of a single pin.
 * @param   GroupName  Port group, one of DIO_Groups_t (DIO_GroupA..D)
 * @param   PinNo      Pin number, one of DIO_Pins_t (DIO_Pin0..7)
 * @return  void
 */
void DIO_TogglePin(uint8_t GroupName, uint8_t PinNo);

/**
 * @brief   Toggle the current output values of an entire port/group.
 * @param   GroupName  Port group, one of DIO_Groups_t (DIO_GroupA..D)
 * @return  void
 */
void DIO_ToggleGroup(uint8_t GroupName);

#endif /* DIO_INTERFACE_H */
