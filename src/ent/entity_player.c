#include "../include/types.h"
#include "../include/functions.h"

// PS2 0x00176150
// Scooby's update function which runs on every frame
// WIP - params unknown, INCOMPLETE, needs heavy research
void entPlayerUpdate(float a, int b, int c) {

    // Run snack decrementation
    entPlayerSnackDecrement();

    // SUSPECT - Seems to set whether or not the player is in a text popup right now
    if  (entPlayerIsControllable == 0 || canPause != 0) {
        entPlayerIsPopupActive = 1;
    }
    // UNKNOWN
    UNK_3632F0 = 0;
    // UNKNOWN (all seems to be laugh related stuff?)
    if (((entPlayerIsControllable != 0 && unknownScoobyPointerValue2c != 0) || (entPlayerIsControllable == 0 && UNK_3633B8 == 3)) && UNK_357F8C == 0) {
        // UNKNOWN
        if (unknownSomethingPointerValue40 == 0) {
            // UNKNOWN
            if (unknownSomethingPointerValue10 != 0) {
                UNK_3632F0 = 2;
                if (unknownSomethingPointerValue20) {
                    UNK_3632F0 = 1;
                }
                laughNotify();
            }
        }
        else {
            UNK_3632F0 = 3;
            laughNotify();
        }
    }
    if (UNK_363340 != 0) {
        UNK_363340 = UNK_363340 + -1;
    }



    
}

// PS2 0x00178650
// This function runs every frame and pays snacks to a snack gate if Scooby is currently interacting with one
// WIP - A few functions still not understood, more research into deltatime
void entPlayerSnackDecrement(void) {
    // Check if we need to pay any snacks
    if (snackGateNumberOfSnacksToTake != 0) {
        // SUSPECT - Send an unknown event to some object
        entEvent(0x3631f8, 8);
        // Show the snack counter on the HUD if it isn't already shown
        hudShowSnacks();

        // Decrement the timer before snacks start ticking down
        snackGatePreTimer -= deltaTime;

        // Check if the timer has fully ticked down
        if (snackGatePreTimer <= 0.0f) {
            // Reset the timer to 0
            snackGatePreTimer = 0.0f;
            // SUSPECT - Hide the snack gate popup
            entPickupHideSnackGateInfo(snackGateObject);
            // SUSPECT - Play a sound (presumably the decrementing sound?)
            playSound(1, 1, 0, uRam0036e4d4, 0x80, 2, 0);

            // Add to the amount of snacks paid to the gate
            snackGatePaid += deltaTime * 2.5f;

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

// PS2 0x00174940
// This function gives Scooby health.
// COMPLETE
void entPlayerGiveHealth(int health) {
    // Update health accordingly
    playerHealth += health;
    if (playerHealth > 5) {
        // Clamp to maximum
        playerHealth = 5;
    }
}

// PS2 0x00174a40
// This function gives Scooby snacks.
// COMPLETE
void entPlayerGiveScoobySnack(int num) {
    // Update snack count
    snackCount += num;
    // Update the snack tally for the current level
    sceneGameStatsTallySnack();
    // Check if this is the last snack in the current area
    int isLastSnack = entPickupIsLastSnackInArea();
    if (isLastSnack != 0) {
        // Show the 'All Snacks Collected' popup
        hudShowAllSnacksCollected();
    }
}

// PS2 0x00174c10
// This function attempts to deal damage to Scooby.
// WIP - Still lots to do here
void entPlayerDamage(int source, int amount) {
    long unkVar4;
    long unkVar1;
    int rand;
    // SUSPECT - Most likely a value to check whether or not Scooby can currently take damage
    int canBeDamaged;
    // UNKNOWN - Currently a placeholder, this variable is very hackily constructed, will investigate later
    int obj = 0;
    // UNKNOWN
    if (UNK_3633DC == 0 || (FUN_0025a400(obj, UNK_34A599) != 0 && FUN_0025a400(obj, UNK_34A5A3) != 0 && FUN_0025a400(obj, UNK_34A5AE) != 0 && FUN_0025a400(obj, UNK_34A5B6) != 0)) {
        // SUSPECT - Check if Iframes or a text popup are active and set no-damage status if true
        if (playerIFrames > 0 || entPlayerIsPopupActive > 0) {
            canBeDamaged = 0;    
        }
        // Can be damaged
        else {
            // SUSPECT - Potentially clamping health so it doesn't underflow?
            if (UNK_3632E8 < amount) {
                amount = UNK_3632E8;
            }
            if (UNK_363824 != 0) {
                UNK_3632E8 -= amount;
            }
            // SUSPECT - set attacker?
            UNK_36333C = source;
            // Notify enemies that the player was hurt (presumably for boss taunt animations)
            entVillainPlayerHurt();
            // UNKNOWN
            UNK_363338 = 0x3eb33333;
            if (UNK_3632E8 != 0) {
                UNK_36337C = 0x40400000;
                rand = iRand();
                UNK_363380 = rand % 6;
            }
            unkVar1 = UNK_363238;
            UNK_174DAC = 2;
            if (UNK_3632E8 == 0) {
                playerIFrames = 10;
                if (UNK_3632D8 != 0) {
                    UNK_3632D8 = 0;
                    // Some misc pointers, will add later once construction better understood
                    unkVar1 = UNK_363238;
                    // More misc pointers
                }
                entEventAll(0,0,0x33,0);
                if (UNK_363824 != 0) {
                    UNK_DEAD4A6B = 1;
                    // unkVar1 == some pointer
                    // More pointers get set
                }
            }
            else {
                playerIFrames = 2;
            }
            if (UNK_3634CC != 0) {
                // Some pointer assignment
                UNK_3634CC = 0;
                UNK_3636FC = 0;
                UNK_363700 = 1.0;
                UNK_363704 = 0;
                UNK_363584 = 0;
            }
            sceneGameStatsTallyScare();
            canBeDamaged = 1;
        }
    }
    else {
        canBeDamaged = 0;
    }
}
