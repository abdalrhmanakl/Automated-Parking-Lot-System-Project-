/**
 * @file    LED_Interface.h
 * @brief   Public API of the LED driver, part of the HAL layer.
 * @author  Automated Parking Lot Team
 * @date    2026
 */

#ifndef LED_INTERFACE
#define LED_INTERFACE

#include <stdint.h>
#include "../../LIB/BIT_MATH.h"
#include "../../MCAL/DIO/DIO_Interface.h"

#include "LED_Private.h"
#include "LED_Config.h"

/**
 * @brief   Configure the pin driving this LED as an output.
 * @param   LedGroup  DIO group the LED is on (DIO_Groups_t)
 * @param   LedPin    DIO pin the LED is on (DIO_Pins_t)
 * @return  void
 */
void Led_Init(uint8_t LedGroup, uint8_t LedPin);

/**
 * @brief   Turn the LED on.
 * @param   LedGroup        DIO group the LED is on
 * @param   LedPin          DIO pin the LED is on
 * @param   ConnectionType  LED_SourceConnection or LED_SinkConnection
 * @return  void
 */
void Led_On(uint8_t LedGroup, uint8_t LedPin, uint8_t ConnectionType);

/**
 * @brief   Turn the LED off.
 * @param   LedGroup        DIO group the LED is on
 * @param   LedPin          DIO pin the LED is on
 * @param   ConnectionType  LED_SourceConnection or LED_SinkConnection
 * @return  void
 */
void Led_Off(uint8_t LedGroup, uint8_t LedPin, uint8_t ConnectionType);

/**
 * @brief   Toggle the LED's current state.
 * @param   LedGroup  DIO group the LED is on
 * @param   LedPin    DIO pin the LED is on
 * @return  void
 */
void Led_Toggle(uint8_t LedGroup, uint8_t LedPin);

#endif /* LED_INTERFACE */
