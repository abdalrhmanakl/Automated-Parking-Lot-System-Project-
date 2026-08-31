/**
 * @file    KeyPad_Private.h
 * @brief   Private constants for the Keypad driver.
 * @author  Automated Parking Lot Team
 * @date    2026
 */
#ifndef KEYPAD_PRIVATE
#define KEYPAD_PRIVATE

/** Returned by KPD_GetPressedKey() when no key is currently pressed. */
#define KPD_NotPressed 0xFF

/** Simple blocking debounce window (ms) used to confirm a press is
 *  real and not mechanical contact bounce. Same reasoning as the
 *  Entry/Exit push-button discussion: a matrix keypad is even more
 *  bounce-prone than a single button. */
#define KPD_DEBOUNCE_MS 20

#endif /* KEYPAD_PRIVATE */
