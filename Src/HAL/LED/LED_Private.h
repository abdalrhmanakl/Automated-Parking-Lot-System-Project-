/**
 * @file    LED_Private.h
 * @brief   Private types for the LED driver.
 * @author  Automated Parking Lot Team
 * @date    2026
 */

#ifndef LED_PRIVATE
#define LED_PRIVATE

/**
 * How the LED is wired to the pin:
 *   SOURCE - MCU pin -> LED -> resistor -> GND (pin HIGH = LED on)
 *   SINK   - VCC -> resistor -> LED -> MCU pin (pin LOW  = LED on)
 */
typedef enum
{
    LED_SinkConnection = 0,
    LED_SourceConnection = 1
} Led_ConnectionType_t;

#endif /* LED_PRIVATE */
