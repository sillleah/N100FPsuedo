#include "../include/types.h"
#include "../include/functions.h"

// PS2 0x00176150
// Scooby's update function which runs on every frame
// WIP - params unknown
void entPlayerUpdate(float a, int b, int c) {
    
}

// PS2 0x00178650
// This function runs every frame if Scooby currently 'owes' snacks to a snack gate he has just interacted with
// Param not fully understood yet
void entPlayerSnackDecrement(float dt) {
    // Check if there are any snacks left to take
    if (snackGateNumberOfSnacksToTake != 0) {
        // SUSPECT - Send an unknown event to some object
        entEvent(0x3631f8, 8);
        // Show the snack counter on the HUD if it isn't already shown
        hudShowSnacks();

        // Decrement the timer before snacks start ticking down
        snackGatePreTimer -= dt;

        // Check if the timer has fully ticked down
        if (snackGatePreTimer <= 0.0f) {
            // Reset the timer to 0
            snackGatePreTimer = 0.0f;
            // SUSPECT - Hide the snack gate popup
            entPickupHideSnackGateInfo(snackGateObject);
            // SUSPECT - Play a sound (presumably the decrementing sound?)
            playSound(1, 1, 0, uRam0036e4d4, 0x80, 2, 0);

            // Add to the amount of snacks paid to the gate
            snackGatePaid += dt * 2.5f;

            // Check how many snacks to deduct this frame
            int snacksToDeduct = FUN_002523e8();
            // If the number of snacks to deduct this frame is greater than the number left to deduct total, clamp
            if (snacksToDeduct > snackGateNumberOfSnacksToTake) {
                snacksToDeduct = snackGateNumberOfSnacksToTake;
            }

            // Deduct snacks from the counter
            snackCount -= snacksToDeduct;

            // If the snack count is now below 0, set it to 0 and don't take any more snacks
            // This is presumably a failsafe and explains the behavior of hacked negative snacks
            if (snackCount < 0) {
                snackCount = 0;
                snackGateNumberOfSnacksToTake = 0;
            // If not, update the number of snacks left to take appropriately
            } else {
                snackGateNumberOfSnacksToTake -= snacksToDeduct;
            }

            // Check if the gate is fully paid
            if (snackGateNumberOfSnacksToTake == 0) {
                // SUSPECT - Send another event to the same object from earlier
                entEvent(0x3631f8, 9);
                // Unlock the snack gate
                entPickupUnlockSnackGate(snackGateObject);
                // UNKNOWN
                hudShowSnackSpecial();
                // Reset the pointer to the snack gate - we don't need this gate anymore
                snackGateObject = 0;
            }
        }
    }
}