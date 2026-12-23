#include "common.h"

/* localdecomp:start func_L32_003C4E00 */
void func_L01_00404A10(void *, void *);
void func_L01_004450F0(void *, s32, s32);
void func_L32_003C4F08(void *);
void func_L32_003C4FC0(void *);
void func_L32_003C50B0(void *);
void func_L32_003C5280(void *);
extern u8 D_L32_003C4EC8[];

/* Update of a glowing orb that homes in on the hero: state 0 initializes it, 3 is its launch, 2
   the chase and 1 its explosion. */
void func_L32_003C4E00(void *moby) {
    u8 state;

    state = *(u8 *)((u8 *)moby + 0x20);
    switch (state) {                              /* irregular */
    case 1:
        func_L32_003C4FC0(moby);
        return;
    case 2:
        func_L32_003C50B0(moby);
        func_L01_00404A10(D_L32_003C4EC8, moby);
        return;
    case 0:
        func_L32_003C4F08(moby);
        func_L01_004450F0(moby, 3, -1);
        return;
    case 3:
        func_L32_003C5280(moby);
        func_L01_00404A10(D_L32_003C4EC8, moby);
        return;
    }
}
/* localdecomp:end func_L32_003C4E00 */

/* localdecomp:start func_L32_003C4EC8 */
void func_003D9508(void *, s32, s32, s32, f32, f32, f32);
extern s32 D_L32_001DF424;
extern s32 D_L32_001DF42C;
extern f32 D_L32_001DF430;
extern f32 D_L32_001DF434;

/* Draw callback of the homing orb: a sprite sized and rotated from its pvars. */
void func_L32_003C4EC8(void *moby) {
    void *pvars;

    pvars = *(void **)((u8 *)moby + 0x68);
    func_003D9508(moby + 0x10, D_L32_001DF42C, D_L32_001DF424, 0, D_L32_001DF430 * (*(f32 *)((u8 *)pvars + 0x10)), D_L32_001DF434, (*(f32 *)((u8 *)pvars + 0x1C)));
}
/* localdecomp:end func_L32_003C4EC8 */

/* localdecomp:start func_L32_003C4F08 */
#include "vu0.h"

typedef struct S_003C4F08 {
    u8 pad0[0x10];
    f32 f10;
    s32 f14;
    u8 pad18[8];
    s32 f20;
} S_003C4F08;

extern s32 D_L32_001E25F8;
__asm__(".extern D_L32_001E25F8, 16");
extern f32 D_L32_001DF3A4;
extern s32 D_L32_001DF394;
extern f32 D_L32_001DF39C;
extern s32 D_L32_001DF3EC;
extern s32 D_L32_001DF3F0;
extern s32 D_L32_001DF408;
extern void func_L03_0034B218(u8 *, s32, s32, f32, s32, void *);
extern void func_L32_003C53A0(void *);

/* Initializes the homing orb: clears pvars, sets its size, marks no light or sound and sets up
   the shared particle emitter the first time. */
void func_L32_003C4F08(void *moby) {
    S_003C4F08 *pvars = *(S_003C4F08 **)((u8 *)moby + 0x68);

    qzero(pvars);
    pvars->f14 = -1;
    pvars->f10 = D_L32_001DF3A4;
    pvars->f20 = -1;
    if (D_L32_001DF394 == 0) {
        D_L32_001DF394 = 1;
        func_L03_0034B218((u8 *)&D_L32_001E25F8, D_L32_001DF3EC, D_L32_001DF3F0, D_L32_001DF39C,
                          D_L32_001DF408, (void *)func_L32_003C53A0);
    }
}
/* localdecomp:end func_L32_003C4F08 */

/* localdecomp:start func_L32_003C4F70 */
typedef int u128_t __attribute__((mode(TI)));

u8 *func_003C24B0(s32, s32);

/* Spawns a homing orb (class 0x1E9B) at pos and returns it, or 0 if there is no free moby. */
u8 *func_L32_003C4F70(u128_t *pos) {
    u8 spawn_pos[16] __attribute__((aligned(16)));
    u8 *moby;

    *(u128_t *)spawn_pos = *pos;
    moby = func_003C24B0(0x1E9B, 0x30);
    if (moby == 0) {
        return 0;
    }
    moby[0x20] = 0;
    moby[0x30] = 0xFF;
    *(u128_t *)(moby + 0x10) = *(u128_t *)spawn_pos;
    return moby;
}
/* localdecomp:end func_L32_003C4F70 */

/* localdecomp:start func_L32_003C4FC0 */
extern s32 func_L01_004561B8(u8 *);
extern void func_L30_0034CC28(void *, void *, void *, s32, s32, f32);
extern void func_003D4D00(void *, s32, void *, void *, f32);
extern void func_003A4F28(s32);
extern void func_L30_0034DAC0(void *);
extern s32 func_0038CAD0(void *);
extern void func_003C2880(void *);
extern s32 D_L32_001DF3B4;
extern f32 D_L32_001DF3A0;
extern u8 D_L32_001D66B0[] __attribute__((section(".sdata")));
extern u8 D_001A30B0[];

/* State 1 of the orb, its explosion: damages around it, stops its sound and light, and removes
   it after a short timer. */
void func_L32_003C4FC0(void *moby_ptr) {
    u8 *moby = moby_ptr;
    u8 *pvars = *(u8 **)(moby + 0x68);
    u8 buf[0x30];
    s32 slot;
    u8 *sound_slot;

    if (func_L01_004561B8(moby) != 0) {
        *(s32 *)(pvars + 0x18) = D_L32_001DF3B4;
        func_L30_0034CC28(buf, moby, D_L32_001D66B0, 1, 0, 20.0f);
        *(s32 *)(buf + 0x14) |= 0x30001;
        func_003D4D00(moby + 0x10, 1, moby, buf, D_L32_001DF3A0);
        slot = *(s32 *)(pvars + 0x20);
        if (slot != -1) {
            sound_slot = D_001A30B0 + (slot << 7);
            if (*(s32 *)(sound_slot + 0xDC) == (s32)moby && *(u8 *)(sound_slot + 0xD0) != 0) {
                func_003A4F28(slot);
            }
        }
        *(s32 *)(pvars + 0x20) = -1;
        func_L30_0034DAC0(pvars + 0x14);
    }
    if (func_0038CAD0(pvars + 0x18) != 0) {
        func_003C2880(moby);
    }
}
/* localdecomp:end func_L32_003C4FC0 */
