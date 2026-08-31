/**
 * @file    KeyPad_Interface.h
 * @brief   Public API of the 4x3 Keypad driver, part of the HAL layer.
 * @author  Automated Parking Lot Team
 * @date    2026
 */
#ifndef KEYPAD_INTERFACE
#define KEYPAD_INTERFACE

#include <stdint.h>
#include "../../LIB/PLATFORM_CONFIG.h" /* must define F_CPU before
                                           util/delay.h  */
#include <util/delay.h>
#include "../../LIB/BIT_MATH.h"
#include "../../MCAL/DIO/DIO_Interface.h"

#include "KeyPad_Private.h"
#include "KeyPad_Config.h"

/**
 * @brief   Configure all row pins as outputs (idle HIGH) and all
 *          column pins as inputs with internal pull-up enabled.
 * @return  void
 */
void KPD_Init(void);

/**
 * @brief   Scan the keypad once and report the pressed key, if any.
 *          Includes a short blocking debounce (KPD_DEBOUNCE_MS) to
 *          confirm a detected press before returning it.
 * @return  The character from KPD_ButtonValue at the pressed key's
 *          position, or KPD_NotPressed (0xFF) if nothing is pressed.
 */
uint8_t KPD_GetPressedKey(void);

#endif /* KEYPAD_INTERFACE */
