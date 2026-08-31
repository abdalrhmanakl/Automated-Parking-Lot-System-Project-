/**
 * @file    STD_TYPES.h
 * @brief   Standard data type & generic macro definitions used across
 *          all layers of the project (MCAL / HAL / APP).
 *
 * @author  Automated Parking Lot Team
 * @date    2026
 */

#ifndef STD_TYPES_H
#define STD_TYPES_H

#include <stdint.h>

typedef float   float32_t;
typedef double  float64_t;

#ifndef NULL
#define NULL                ((void *)0)
#endif

#define TRUE                (1U)
#define FALSE               (0U)

#define HIGH                (1U)
#define LOW                 (0U)

#define INPUT               (0U)
#define OUTPUT              (1U)

#define GPIO_PORTA          (0U)
#define GPIO_PORTB          (1U)
#define GPIO_PORTC          (2U)
#define GPIO_PORTD          (3U)

#define GPIO_PIN0           (0U)
#define GPIO_PIN1           (1U)
#define GPIO_PIN2           (2U)
#define GPIO_PIN3           (3U)
#define GPIO_PIN4           (4U)
#define GPIO_PIN5           (5U)
#define GPIO_PIN6           (6U)
#define GPIO_PIN7           (7U)

#endif /* STD_TYPES_H */
