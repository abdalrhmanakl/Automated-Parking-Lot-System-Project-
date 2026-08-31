/**
 * @file    EXTI_Interface.h
 * @brief   Public API of the External Interrupt (EXTI) driver for the
 *          ATmega32, part of the MCAL layer.
 * @note    Sensor-agnostic by design: this module only knows about
 *          edge/level events on INT0/INT1/INT2 pins. Whether the
 *          physical source is an IR sensor or a push button (as used
 *          for simulation in SimulIDE, which has no IR sensor part)
 *          makes NO difference here 
 * @author  Automated Parking Lot Team
 * @date    2026
 */

#ifndef EXTI_INTERFACE
#define EXTI_INTERFACE

#include <stdint.h>
#include "../../LIB/STD_TYPES.h"
#include "../../LIB/BIT_MATH.h"
#include "../Atmega32Register.h"
#include "EXTI_Private.h"
#include "EXTI_Config.h"

/** Signature of a HAL/APP callback function registered against a line. */
typedef void (*EXTI_CallbackFunc_t)(void);

/*API's*/

/**
 * @brief   Configure the sense control (edge/level) of an external
 *          interrupt line and enable it in GICR.
 * @param   InterruptNumber  EXTI0, EXTI1, or EXTI2
 * @param   SensControl      EXTI_LowLevel, EXTI_AnyLogic, EXTI_Falling,
 *                           or EXTI_Rising.
 *                           NOTE: EXTI2 only supports EXTI_Falling /
 *                           EXTI_Rising (hardware limitation - single
 *                           ISC2 bit). EXTI_LowLevel/EXTI_AnyLogic are
 *                           rejected (ignored) for EXTI2.
 * @return  void
 */
void EXTI_Init(uint8_t InterruptNumber, uint8_t SensControl);

/**
 * @brief   Disable (mask) an external interrupt line without changing
 *          its sense-control configuration.
 * @param   InterruptNumber  EXTI0, EXTI1, or EXTI2
 * @return  void
 */
void EXTI_Disable(uint8_t InterruptNumber);

/**
 * @brief   Register a HAL/APP function to run inside the ISR when the
 *          given line fires. This is how HAL/APP hooks into an
 *          interrupt WITHOUT ever touching DIO_Program.c/vectors.
 * @param   InterruptNumber  EXTI0, EXTI1, or EXTI2
 * @param   CallbackFunc     Function pointer to call from the ISR.
 *                           Pass NULL to unregister.
 * @return  void
 */
void EXTI_SetCallback(uint8_t InterruptNumber, EXTI_CallbackFunc_t CallbackFunc);

/**
 * @brief   Set the global interrupt enable (I) bit in SREG. No EXTI
 *          line fires until this is called, even if EXTI_Init() and
 *          GICR are already configured.
 * @return  void
 */
void EXTI_EnableGlobalInterrupt(void);

/**
 * @brief   Clear the global interrupt enable (I) bit in SREG.
 * @return  void
 */
void EXTI_DisableGlobalInterrupt(void);

/*ISR*/

/*EXTI0*/
void __vector_1(void) __attribute__((signal, used, externally_visible));
/*EXTI1*/
void __vector_2(void) __attribute__((signal, used, externally_visible));
/*EXTI2*/
void __vector_3(void) __attribute__((signal, used, externally_visible));

#endif /* EXTI_INTERFACE */
