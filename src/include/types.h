// Type definitions
#ifndef TYPES_H
#define TYPES_H

// Basic game state
extern int snackCount; // Scooby's current snack count.

// Snack gate state
extern int snackGateNumberOfSnacksToTake; // The number of snacks left for the current snack gate to take from the snack count.
extern float snackGatePreTimer; // SUSPECT - A timer that ticks down before taking snacks to pay a current gate.
extern float snackGatePaid; // The number of snacks already paid to the current snack gate.
extern void* snackGateObject; // A pointer to the current snack gate object.
extern void* uRam0036e4d4; // UNKNOWN

#endif