#include "common.h"

/* localdecomp:start func_L01_0045E420 */
typedef struct {
    u8 data[36];
} Ent45B118;

extern u8 D_L01_001FDBD0[];
extern s16 D_L01_001FD9F0[];
extern u8 D_L01_001FD900[];
extern u8 D_L01_001FFDD0[];
extern Ent45B118 D_L01_002F7334[];

/* Returns the 36-byte interface entry of an object class, or 0 if the class has none; the slot
   it shares with another class chooses between two index tables. */
Ent45B118 *func_L01_0045E420(s32 class_id) {
    u8 slot = D_L01_001FDBD0[class_id];
    if (slot == 255) {
        return 0;
    }
    if (D_L01_001FD9F0[slot] != class_id) {
        return &D_L01_002F7334[D_L01_001FFDD0[slot]];
    }
    return &D_L01_002F7334[D_L01_001FD900[slot]];
}
/* localdecomp:end func_L01_0045E420 */

/* localdecomp:start func_L01_0045E4B0 */
typedef struct M_45E4B0 {
    u8 pad0[0x20];
    u8 state;
    u8 pad21[0x28 - 0x21];
    struct M_45E4B0 *next;
    u8 pad2C[0x34 - 0x2C];
    u16 mode_bits;
    u8 pad36[0x64 - 0x36];
    void (*update)(struct M_45E4B0 *);
    u8 pad68[0x100 - 0x68];
} M_45E4B0;
extern M_45E4B0 *D_L01_001E001C;
extern M_45E4B0 *D_L01_001E0028;
extern M_45E4B0 *D_L01_0021E860[];
extern void func_003C6FE0(M_45E4B0 *);
extern void func_003C7C38(M_45E4B0 *);
/* Links the active mobys into a list through their next pointer, then for each advances its
   animation, runs its update routine and recomputes its bounds, unless a mode bit turns that
   step off. */
void func_L01_0045E4B0(void) {
    M_45E4B0 *moby;
    M_45E4B0 *previous;
    M_45E4B0 *entry;

    D_L01_0021E860[0] = 0;
    D_L01_001E0028 = 0;
    previous = 0;
    for (entry = D_L01_001E001C; entry->state != 255; entry++) {
        if ((entry->state & 0x80) || (entry->mode_bits & 2)) {
            continue;
        }
        if (previous != 0) {
            previous->next = entry;
        } else {
            D_L01_001E0028 = entry;
        }
        previous = entry;
    }
    if (previous != 0) {
        previous->next = 0;
    }
    for (moby = D_L01_001E0028; moby != 0; moby = moby->next) {
        if (*(s8 *)&moby->state < 0) {
            continue;
        }
        if (!(moby->mode_bits & 0x40)) {
            func_003C6FE0(moby);
        }
        if (moby->update != 0 && !(moby->mode_bits & 2)) {
            moby->update(moby);
        }
        if (!(moby->mode_bits & 4)) {
            func_003C7C38(moby);
        }
    }
}
/* localdecomp:end func_L01_0045E4B0 */
