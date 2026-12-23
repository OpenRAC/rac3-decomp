#include "common.h"

/* localdecomp:start func_L39_00574948 */
typedef int u128_00574948 __attribute__((mode(TI)));

typedef struct Sub_00574948 {
    s32 sound_index;
    s32 slot;
} Sub_00574948;

typedef struct Slot_00574948 {
    u8 pad0[0xD0];
    u8 bD0;
    u8 padD1[0x2F];
    void *p100;
} Slot_00574948;

extern u8 D_L39_0024DE00[];
extern s32 D_L39_0024E2D0[];
extern u8 D_001FE100[];
extern u8 D_001FE020[];
extern s32 func_L39_005F35D8(s32, s32, void *, s32);
extern void func_L39_005F3088(s32);

/* Keeps a looping sound at the listener while the first camera's flag at +0x450 is set, and
   stops it when the flag clears. */
void func_L39_00574948(u8 *emitter) {
    Sub_00574948 *pvars = *(Sub_00574948 **)(emitter + 8);
    Slot_00574948 *sound_slot;
    s32 playing;

    if (pvars->slot != -1) {
        *(u128_00574948 *)(D_001FE100 + (pvars->slot << 7)) = *(u128_00574948 *)D_L39_0024DE00;
    }
    sound_slot = (Slot_00574948 *)(D_001FE020 + (pvars->slot << 7));
    playing = 0;
    if (sound_slot->p100 == emitter) {
        playing = sound_slot->bD0 != 0;
    }
    if (D_L39_0024E2D0[0] != 0) {
        if (playing == 0) {
            pvars->slot = func_L39_005F35D8(pvars->sound_index, 0x15, emitter, 0x400);
        }
    } else if (playing != 0) {
        func_L39_005F3088(pvars->slot);
        pvars->slot = -1;
    }
}
/* localdecomp:end func_L39_00574948 */
