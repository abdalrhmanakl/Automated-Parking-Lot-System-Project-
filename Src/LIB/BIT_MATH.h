/**
 * @file    BIT_MATH.h
 * @brief   Generic bit-manipulation macros used by all MCAL drivers.
 *
 * @author  Automated Parking Lot Team
 * @date    2026
 */

#ifndef BIT_MATH_H
#define BIT_MATH_H

#define SET_BIT(REG, BIT)      ((REG) |= (uint8_t)(1U << (BIT)))

#define CLR_BIT(REG, BIT)      ((REG) &= (uint8_t)(~(1U << (BIT))))

#define TOG_BIT(REG, BIT)      ((REG) ^= (uint8_t)(1U << (BIT)))

#define GET_BIT(REG, BIT)      (((REG) >> (BIT)) & (uint8_t)0x01U)

#endif /* BIT_MATH_H */
