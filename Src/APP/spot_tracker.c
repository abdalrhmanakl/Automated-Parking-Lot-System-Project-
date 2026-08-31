/**
 * @file    spot_tracker.c
 * @brief   Implementation of the Spot Tracker.
 *
 * @author  Automated Parking Lot Team
 * @date    2026
 */

#include "spot_tracker.h"

static uint8_t AvailableSpots = 0;
static uint8_t MaxCapacity = 0;

void SpotTracker_Init(void)
{
    MaxCapacity = SPOT_TRACKER_DEFAULT_MAX_CAPACITY;
    AvailableSpots = MaxCapacity; /* lot starts empty of cars = fully available */
}

uint8_t SpotTracker_GetAvailable(void)
{
    return AvailableSpots;
}

uint8_t SpotTracker_GetMaxCapacity(void)
{
    return MaxCapacity;
}

uint8_t SpotTracker_IsFull(void)
{
    return (AvailableSpots == 0);
}

void SpotTracker_VehicleEntered(void)
{
    if (AvailableSpots > 0)
    {
        AvailableSpots--;
    }
    /* else: already 0 - stay at 0 rather than wrapping to 255 */
}

void SpotTracker_VehicleExited(void)
{
    if (AvailableSpots < MaxCapacity)
    {
        AvailableSpots++;
    }
    /* else: already at MaxCapacity - stay there rather than exceeding it */
}

void SpotTracker_Reset(void)
{
    AvailableSpots = MaxCapacity;
}

void SpotTracker_SetMaxCapacity(uint8_t NewMaxCapacity)
{
    uint8_t Occupied;

    if (NewMaxCapacity > SPOT_TRACKER_ABSOLUTE_MAX_CAPACITY)
    {
        NewMaxCapacity = SPOT_TRACKER_ABSOLUTE_MAX_CAPACITY;
    }

    Occupied = MaxCapacity - AvailableSpots;

    MaxCapacity = NewMaxCapacity;

    if (Occupied > MaxCapacity)
    {

        AvailableSpots = 0;
    }
    else
    {
        AvailableSpots = MaxCapacity - Occupied;
    }
}
