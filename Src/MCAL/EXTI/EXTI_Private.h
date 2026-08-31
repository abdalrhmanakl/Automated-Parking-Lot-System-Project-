/**
 * @file    EXTI_Private.h
 * @brief   Private bit positions / option codes for the EXTI driver.
 *          Not to be included directly by HAL/APP code - go through
 *          EXTI_Interface.h.
 *
 * @author  Automated Parking Lot Team
 * @date    2026
 */

#ifndef EXTI_PRIVATE
#define EXTI_PRIVATE

/* MCUCR bit positions (sense control for INT0 / INT1) */
#define Bit_ISC00    0
#define Bit_ISC01    1
#define Bit_ISC10    2
#define Bit_ISC11    3

/* MCUCSR bit position (sense control for INT2 - edge only) */
#define Bit_ISC2     6

/* GICR bit positions (enable) */
#define Bit_INT1   7
#define Bit_INT0   6
#define Bit_INT2   5

/* GIFR bit positions (pending flag) */
#define Bit_INTF1   7
#define Bit_INTF0   6
#define Bit_INTF2   5

/* SREG bit position (global interrupt enable, the "I" flag) */
#define Bit_I        7

/**
 * SensControl options.
 * @note INT2 is edge-triggered ONLY (single ISC2 bit) - it does NOT
 *       support EXTI_LowLevel or EXTI_AnyLogic. EXTI_Init() rejects
 *       those two for EXTI2.
 */
#define EXTI_LowLevel   0
#define EXTI_AnyLogic   1
#define EXTI_Falling    2
#define EXTI_Rising     3

/* Interrupt line identifiers */
#define EXTI0     0
#define EXTI1     1
#define EXTI2     2

#endif /* EXTI_PRIVATE */
