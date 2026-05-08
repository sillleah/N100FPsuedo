#include "../include/types.h"
#include "../include/functions.h"

// PS2 0x001b5800
// Initialises the Shaggy entity
// WIP
void entShaggyInit(Entity ent) {
    // Initialise a large portion of data - not known what this is just yet
    int addr = 0x3a5d80;
    for (int i = 0; i < 2; i++) {
        *(int*)(addr + 0x030) = 0;
        *(int*)(addr + 0x034) = 0;
        *(int*)(addr + 0x0e8) = 0;
        *(int*)(addr + 0x0ec) = 0;
        *(int*)(addr + 0x1a0) = 0;
        *(int*)(addr + 0x1a4) = 0;
        *(int*)(addr + 0x258) = 0;
        *(int*)(addr + 0x25c) = 0;
        *(int*)(addr + 0x310) = 0;
        *(int*)(addr + 0x314) = 0;
        *(int*)(addr + 0x3c8) = 0;
        *(int*)(addr + 0x3cc) = 0;
        *(int*)(addr + 0x480) = 0;
        *(int*)(addr + 0x484) = 0;
        *(int*)(addr + 0x538) = 0;
        *(int*)(addr + 0x53c) = 0;
        addr += 0x5c0;
    }

    // Not documented here yet - set some weird dynamic iGpffff values, presumably entity pointers

    // SUSPECT - Determine which type of shaggy this is
    char typeID = ent.typeID;
    if (typeID == 0x24) {
        // Shaggy8
        ent.updateFunc = shaggy8Update();
        ent.eventCB = shaggy8EventCB();
    }
    else if (typeID == 0x21) {
        // Shaggy5
        ent.updateFunc = shaggy5Update();
        ent.moveFunc = shaggy5Move();
        ent.eventCB = shaggy5EventCB();
    }
    else if (typeID == 0x1d || typeID == 0x1c) {
        // Shaggy0/Shaggy1 (these share the same update and move functions)
        ent.updateFunc = shaggy1Update();
        ent.moveFunc = shaggy1Move();

        if (typeID == 0x1c) {
            ent.eventCB = shaggy0EventCB();
        }
        else {
            ent.eventCB = shaggy1EventCB();
        }
    }

    // UNKNOWN - Misc byte writing, not documented here yet
}



// PS2 0x001bbb80
// UNKNOWN
int shaggy0EventCB(int unk1, int unk2, int unk3) {
    if (unk2 != 0xe9 && unk2 != 0xe8) {
        if (unk2 == 0xd1) {
            if (unk3 != 0 && unknownShaggyPointerValue4 == '\x02') {
                shaggySwap(unk1, unk3);
            }
        }
        else if (((unk2 == 0x56 || unk2 == 4) || unk2 == 0x55) || unk2 == 3) {
            shaggyHandleVisible(unk1,unk2);
        }
        else {
            return unkPtrCall();
        }
    }
    return 0;
}

// PS2 0x001c1940
// SUSPECT - Checks whether Shaggy has caught Scooby?
// WIP
int shaggy0PlayerCaught(int unk) {
    if (unk == UNK_3633DC) {
        // Not 100% accurate right now, involves a lot of complex structs, maybe checking an anim?
        return (xStricmp(UNK_363224, 0x350f0a) == 0);
    }
    return 0;
}

// PS2 0x001c2e40
// A callback called whenever Shaggy throws Scooby.
// WIP - Some aspects not understood
void shaggy0ThrowCB(int unk) {
    shaggyThrowTarget = 0;
    // SUSPECT - Potentially an animations check?
    if (unknownShaggyPointerValue15 == '\x1d') {
        UNK_36343C = 0;
    }
    // Exit throw state
    storedShaggyThrow = 0;
    entEvent(unk,0xe9);
}