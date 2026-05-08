// Function definition for functions that currently lack a home
#ifndef FUNCTIONS_H
#define FUNCTIONS_H

void entEvent(unsigned int id, int event); // Sends a specific event to a specific entity
void hudShowSnacks(void); // SUSPECT - Triggers the snack counter to appear on the HUD
void hudShowSnackSpecial(void); // UNKNOWN
void entPickupHideSnackGateInfo(void* obj) // SUSPECT - Hides the snack gate popup from the screen
void entPickupUnlockSnackGate(void* obj) // SUSPECT - Unlocks a snack gate after interaction
uint FUN_002523e8(void); // SUSPECT - Returns the number of snacks to deduct when activating a snack gate
uint FUN_0025a400(void); // UNKNOWN
void playSound(int a, int b, int c, int d, int e, int f, int g) // SUSPECT - Plays a sound, but params are not understood yet
void laughNotify() // SUSPECT - Triggers a laugh track

// Unknowns
void optstrcmp() // SUSPECT - Seems to be a heavily optimised string(?) compare func?
void unkPtrCall() // Call some unknown function at a pointer somewhere - mainly used as a placeholder while we figure out dynamic functions

#endif