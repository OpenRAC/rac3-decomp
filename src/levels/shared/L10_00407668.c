#include "common.h"

typedef struct { u8 pad[0x34]; s32 frame; } S_Game;
typedef struct { u8 pad[0xB0]; } S_Rec;

/* localdecomp:start func_L10_00407668 */
extern s32 D_L10_001D6C50;
extern u8 D_L10_001EE410[];
extern void func_L01_0040C7A0(u8 *, s32);
/* When the target at D_L10_001D6C50 is set and moby is not null, initializes three wobbling
   curves of 176 bytes each with fixed colors. */
void func_L10_00407668(s32 moby) {
    s32 i;
    u8 *arc;
    if (D_L10_001D6C50 != 0 && moby != 0) {
        for (i = 0; i < 3; i++) {
            arc = D_L10_001EE410 + i * 176;
            *(u32 *)(arc + 32) = 0x7F7F7F7F;
            *(u32 *)(arc + 36) = 0x7F7F7F7F;
            *(u32 *)(arc + 40) = 0x7F7F2000;
            *(u32 *)(arc + 44) = 0x7F7F2000;
            func_L01_0040C7A0(arc, D_L10_001D6C50);
        }
    }
}
/* localdecomp:end func_L10_00407668 */

/* localdecomp:start func_L10_004076F8 */
extern s32 D_L10_001D6C50;
extern u8 D_L10_001EE410[];
typedef struct {
    u8 data[176];
} Slot4043A0;

extern void func_L01_0040C948(Slot4043A0 *, void *);

/* Draws the three wobbling curves when the target at D_L10_001D6C50 is set. */
void func_L10_004076F8(void) {
    s32 i;
    for (i = 0; i < 3; i++) {
        if ((*(void * *)&D_L10_001D6C50) != 0) {
            func_L01_0040C948(&((Slot4043A0 *)&D_L10_001EE410)[i], (*(void * *)&D_L10_001D6C50));
        }
    }
}
/* localdecomp:end func_L10_004076F8 */
