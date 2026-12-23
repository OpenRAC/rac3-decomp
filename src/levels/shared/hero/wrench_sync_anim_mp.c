#include "common.h"

typedef struct Obj_00559980 {
    u8 pad0[0x10];
    u8 *ptr[5];
    u8 pad1[0xE0 - 0x24];
    u8 item[5][0x10];
} Obj_00559980;

/* localdecomp:start func_L39_0055AD78 */
extern u8 D_L39_004997E0[];
extern u8 *func_L39_0061D1D8(s32);
extern void func_003C29B0(u8 *);
extern void func_003C3A10(u8 *, s32, s32, s32);

/* Keeps the wrench's animation in step with the hero's. In hero state 0x37 it plays sequence
   0x13, 0x12 or 0xB according to the hero's sequence, copying the hero moby's frame and time for
   the first two; in any other state it blends back to sequence 1 from those. */
void func_L39_0055AD78(u8 *wrench)
{
    u8 *hero;
    u8 *state_handle;
    u8 *hero_moby;
    s32 wrench_anim;
    s32 hero_anim;
    s32 hero_state;
    long t;
    s32 i;

    hero = func_L39_0061D1D8(*(s32 *)(wrench + 0x90));
    if (hero != 0) {
        u32 buf[2];
        u8 *b;
        state_handle = hero + 0x19E4;
        hero_state = 0;
        t = *state_handle;
        if (t != 0) {
            s32 m;
            s32 k;
            s32 n = *state_handle;
            m = n + 1;
            k = ((s32)state_handle - n) & 7;
            b = (u8 *)buf;
            for (i = 0; i < 40; i += 5) {
                *b++ = D_L39_004997E0[m + ((k + i) & 7) * 255];
            }
            buf[0] ^= (u32)state_handle;
            buf[1] ^= buf[0];
            hero_state = buf[1];
        }
        if ((hero_state ^ 0x37) == 0) {
            hero_moby = *(u8 **)(hero + 0x2524);
            hero_anim = hero_moby[0x43];
            wrench_anim = 0xB;
            if (hero_anim == 0x30) wrench_anim = 0x13;
            if (hero_anim == 0x31) wrench_anim = 0x12;
            if ((u32)(wrench_anim - 0x12) < 2) {
                u8 flag;
                wrench[0x42] = wrench_anim;
                wrench[0x43] = wrench_anim;
                *(f32 *)(wrench + 0x44) = *(f32 *)(*(u8 **)(hero + 0x2524) + 0x44);
                wrench[0x40] = (*(u8 **)(hero + 0x2524))[0x40];
                flag = (*(u8 **)(hero + 0x2524))[0x41];
                wrench[0x41] = flag;
                if ((*(u8 **)(hero + 0x2524))[0x42] != (*(u8 **)(hero + 0x2524))[0x43])
                    wrench[0x40] = flag;
                func_003C29B0(wrench);
            } else {
                func_003C3A10(wrench, wrench_anim, 0, 6);
            }
        } else {
            s32 old = wrench[0x43];
            if (old == 0xB || old == 0x13 || old == 0x12)
                func_003C3A10(wrench, 1, 0, 0xE);
        }
    }
}
/* localdecomp:end func_L39_0055AD78 */
