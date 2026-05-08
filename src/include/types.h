// Type definitions
#ifndef TYPES_H
#define TYPES_H

// Basic game state
extern int deltaTime; // SUSPECT - Delta time, a.k.a the time between the current and last frame. Convention used not yet understood
extern int snackCount; // Scooby's current snack count.
extern int playerHealth; // Scooby's current health.
extern int playerIFrames; // Scooby's current amount of IFrames.
extern int canPause; // SUSPECT - Affects whether or not pausing is possible

// Player state
extern int entPlayerIsControllable; // SUSPECT - Believed to be a switch for whether or not player control is enabled
extern int entPlayerIsPopupActive; // SUSPECT - Believed to store whether or not a text popup (e.g dialogue) is active

// Snack gate state
extern int snackGateNumberOfSnacksToTake; // The number of snacks left for the current snack gate to take from the snack count.
extern float snackGatePreTimer; // SUSPECT - A timer that ticks down before taking snacks to pay a current gate.
extern float snackGatePaid; // The number of snacks already paid to the current snack gate.
extern void* snackGateObject; // A pointer to the current snack gate object.
extern void* uRam0036e4d4; // UNKNOWN

// Shaggy state
extern int storedShaggyThrow; // Whether Scooby is currently in a state where jumping will cause Shaggy to throw him instead
extern int shaggyThrowTarget; // SUSPECT - Seems to handle target locations for Shaggy throwing Scooby

// Unknowns
extern int UNK_174DAC; // UNKNOWN
extern int UNK_34A599; // UNKNOWN
extern int UNK_34A5A3; // UNKNOWN
extern int UNK_34A5AE; // UNKNOWN
extern int UNK_34A5B6; // UNKNOWN
extern int UNK_357F8C; // UNKNOWN
extern int UNK_363224; // UNKNOWN
extern int UNK_363238; // UNKNOWN
extern int UNK_3632D8; // UNKNOWN
extern int UNK_3632E8; // UNKNOWN
extern int UNK_3632F0; // UNKNOWN
extern int UNK_363338; // UNKNOWN
extern int UNK_36333C; // UNKNOWN
extern int UNK_363340; // UNKNOWN
extern int UNK_36337C; // UNKNOWN
extern int UNK_363380; // UNKNOWN
extern int UNK_3633B8; // UNKNOWN
extern int UNK_3633DC; // UNKNOWN
extern int UNK_36343C; // UNKNOWN
extern int UNK_3634CC; // UNKNOWN
extern int UNK_363584; // UNKNOWN
extern int UNK_3636FC; // UNKNOWN
extern int UNK_363700; // UNKNOWN
extern int UNK_363704; // UNKNOWN
extern int UNK_363824; // UNKNOWN

extern int UNK_DEAD4A6B; // UNKNOWN (probably a level object as dead ram?)

// Unknown pointers
extern int unknownScoobyPointerValue2c; // UNKNOWN
extern int unknownSomethingPointerValue10; // UNKNOWN
extern int unknownSomethingPointerValue20; // UNKNOWN
extern int unknownSomethingPointerValue40; // UNKNOWN
extern int unknownShaggyPointerValue4; // UNKNOWN
extern int unknownShaggyPointerValue15; // UNKNOWN

#endif