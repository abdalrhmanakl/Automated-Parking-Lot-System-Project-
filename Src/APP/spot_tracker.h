/**
 * @file    spot_tracker.h
 * @brief   Tracks available parking spots against the lot's max
 *          capacity. Pure business logic - no hardware access at all
 *          (doesn't touch DIO/LCD/anything), which is what keeps it
 *          trivially unit-testable and reusable.
 *
 * @author  Automated Parking Lot Team
 * @date    2026
 */

#ifndef SPOT_TRACKER_H
#define SPOT_TRACKER_H

#include <stdint.h>

/** Lot capacity used at power-up, before an admin ever changes it. */
#define SPOT_TRACKER_DEFAULT_MAX_CAPACITY  10U

#define SPOT_TRACKER_ABSOLUTE_MAX_CAPACITY 99U

/**
 * @brief   Set AvailableSpots = MaxCapacity = SPOT_TRACKER_DEFAULT_MAX_CAPACITY.
 *          Call once at startup.
 * @return  void
 */
void SpotTracker_Init(void);

/** @return Current number of free spots. */
uint8_t SpotTracker_GetAvailable(void);

/** @return Current configured lot capacity. */
uint8_t SpotTracker_GetMaxCapacity(void);

/** @return 1 if AvailableSpots == 0 (lot full), 0 otherwise. */
uint8_t SpotTracker_IsFull(void);

/**
 * @brief   Record one vehicle entering: AvailableSpots--.
 * @return  void
 */
void SpotTracker_VehicleEntered(void);

/**
 * @brief   Record one vehicle leaving: AvailableSpots++.
 * @return  void
 */
void SpotTracker_VehicleExited(void);

/**
 * @brief   Reset AvailableSpots back to MaxCapacity (admin action -
 *          "the lot is actually empty, resync the counter").
 * @return  void
 */
void SpotTracker_Reset(void);

/**
 * @brief   Change the lot's capacity (admin action).
 * @param   NewMaxCapacity  Clamped to SPOT_TRACKER_ABSOLUTE_MAX_CAPACITY.
 * @return  void
 */
void SpotTracker_SetMaxCapacity(uint8_t NewMaxCapacity);

#endif /* SPOT_TRACKER_H */
