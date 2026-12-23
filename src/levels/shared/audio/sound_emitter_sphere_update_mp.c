#include "common.h"

typedef struct Ent_00573C58 {
    u8 pad0[0x18];
    u8 flags;
    u8 pad19[7];
} Ent_00573C58;

/* localdecomp:start func_L39_00573C58 */
extern u8 D_L39_0024DE00[];
extern Ent_00573C58 *D_L39_0024BB6C;
extern u8 D_001FE020[];
extern f32 func_0038CF00(void *, void *);
extern s32 func_0038CAD0(void *);
extern s32 func_L39_005F35D8(s32, s32, void *, s32);
extern s32 func_L39_005B4398(s32);
extern void func_L39_005F3088(s32);

/* Update of a spherical sound emitter: while the listener is within its radius, plays its sound
   again each time a random delay runs out; past the radius plus 1 it stops the sound. */
void func_L39_00573C58(u8 *emitter) {
    s32 *pvars = *(s32 **)(emitter + 8);
    f32 distance;
    s32 flags;
    u8 *sound_slot;
    s32 four = 4;
    if (pvars[5] == 0) return;
    if (pvars[0] < 0) return;
    distance = func_0038CF00(D_L39_0024DE00, emitter + 0x40);
    if (distance < *(f32 *)(emitter + 0xC)) {
        flags = 0;
        if (D_L39_0024BB6C[pvars[0]].flags) flags |= 4;
        sound_slot = D_001FE020 + (pvars[4] << 7);
        if (*(u8 **)(sound_slot + 0x100) == emitter && sound_slot[0xD0]) return;
        if (func_0038CAD0(pvars + 3)) {
            pvars[4] = func_L39_005F35D8(pvars[0], flags, emitter, 0x400);
            if (pvars[2] > 0) {
                /* Delay in frames: a random number of seconds between sub[1] and sub[2], at 50
                   frames a second. */
                pvars[3] = (s32)((pvars[1] + func_L39_005B4398(pvars[2] - pvars[1])) * 50.0f);
            }
        }
    } else if (*(f32 *)(emitter + 0xC) + 1.0f < distance) {
        s32 slot_index = pvars[4];
        if (slot_index != -1) {
            u8 *stop_slot = D_001FE020 + (slot_index << 7);
            if (*(u8 **)(stop_slot + 0x100) == emitter && stop_slot[0xD0]) func_L39_005F3088(slot_index);
        }
        pvars[4] = -1;
    }
}
/* localdecomp:end func_L39_00573C58 */
