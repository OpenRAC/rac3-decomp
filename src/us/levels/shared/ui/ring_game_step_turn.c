#include "common.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L03_003AD098 (src/levels/shared/L03_003AAD60.c) */
/* localdecomp:start func_L03_003AB770 */
typedef struct RingGameRingMoby {
    u8 pad0[0xC0];
    u8 xC0[0x30];
    f32 fF0;
} RingGameRingMoby;

typedef struct A_003AB770 {
    RingGameRingMoby *x0;
    u8 pad4[0x14];
    s32 x18;
    s32 x1C;
    u8 pad20[0x48 - 0x20];
    f32 f48;
    u8 pad4C[0x150 - 0x4C];
    f32 f150;
    u8 pad154[0x1D0 - 0x154];
    f32 f1D0;
} A_003AB770;

typedef struct RingTurnState {
    f32 f0;
    f32 f4;
    s32 x8;
} RingTurnState;

typedef struct RingGameSoundSlot {
    u8 pad0[0xD0];
    u8 bD0;
    u8 padD1[0xDC - 0xD1];
    void *xDC;
} RingGameSoundSlot;

typedef struct O_003AB770 {
    u8 pad0[0x68];
    A_003AB770 *x68;
} O_003AB770;

extern u8 sound_slots_base_us[];
extern f32 D_001DE608_sda;
__asm__(".extern D_001DE608_sda, 4");
extern f32 angle_add_degrees(f32, f32);
extern f32 func_00389380(f32, f32);
extern void joint_layer_drive(s32, void *, s32, f32, f32);
extern void func_00388BD0(void *, void *);
extern s32 func_0039FE80(s32, s32, void *);

/* Steps a two-joint opening or closing motion by direction (cases 0 to 3): plays a sound if none is
 * playing, advances the joint angle and rotation through `angle_add_degrees`, and returns 1 and plays
 * a final sound when the target angle is reached. */
s32 ring_game_step_turn_us(O_003AB770 *o) {
    A_003AB770 *a = o->x68;
    RingTurnState *c = *(RingTurnState **)((u8 *)a->x0 + 0x68);

    switch (c->x8) {
    case 0:
        if (a->x18 == -1 || ((RingGameSoundSlot *)(sound_slots_base_us + (a->x18 << 7)))->xDC != o || ((RingGameSoundSlot *)(sound_slots_base_us + (a->x18 << 7)))->bD0 == 0) {
            a->x18 = func_0039FE80(1, 4, o);
        }
        a->f48 = angle_add_degrees(a->f48, 10.0f) ;
        a->f150 = func_00389380(0.0f, a->f48 * 0.017453292f);
        joint_layer_drive(a->x1C, (u8 *)a + 0xF0, 0, 2.0f, 2.0f);
        a->f1D0 = func_00389380(0.0f, a->f48 * 0.017453292f);
        joint_layer_drive(a->x1C, (u8 *)a + 0x170, 1, 2.0f, 2.0f);
        c->f4 = angle_add_degrees(c->f4, -D_001DE608_sda);
        break;
    case 1:
        if (a->x18 == -1 || ((RingGameSoundSlot *)(sound_slots_base_us + (a->x18 << 7)))->xDC != o || ((RingGameSoundSlot *)(sound_slots_base_us + (a->x18 << 7)))->bD0 == 0) {
            a->x18 = func_0039FE80(0, 4, o);
        }
        a->f48 = angle_add_degrees(a->f48, -10.0f) ;
        a->f150 = func_00389380(0.0f, a->f48 * 0.017453292f);
        joint_layer_drive(a->x1C, (u8 *)a + 0xF0, 0, 2.0f, 2.0f);
        a->f1D0 = func_00389380(0.0f, a->f48 * 0.017453292f);
        joint_layer_drive(a->x1C, (u8 *)a + 0x170, 1, 2.0f, 2.0f);
        c->f4 = angle_add_degrees(c->f4, D_001DE608_sda);
        break;
    case 2:
        if (a->x18 == -1 || ((RingGameSoundSlot *)(sound_slots_base_us + (a->x18 << 7)))->xDC != o || ((RingGameSoundSlot *)(sound_slots_base_us + (a->x18 << 7)))->bD0 == 0) {
            a->x18 = func_0039FE80(1, 4, o);
        }
        a->f48 = angle_add_degrees(a->f48, 20.0f) ;
        a->f150 = func_00389380(0.0f, a->f48 * 0.017453292f);
        joint_layer_drive(a->x1C, (u8 *)a + 0xF0, 0, 2.0f, 2.0f);
        a->f1D0 = func_00389380(0.0f, a->f48 * 0.017453292f);
        joint_layer_drive(a->x1C, (u8 *)a + 0x170, 1, 2.0f, 2.0f);
        c->f4 = angle_add_degrees(c->f4, -D_001DE608_sda * 2.0f);
        break;
    case 3:
        if (a->x18 == -1 || ((RingGameSoundSlot *)(sound_slots_base_us + (a->x18 << 7)))->xDC != o || ((RingGameSoundSlot *)(sound_slots_base_us + (a->x18 << 7)))->bD0 == 0) {
            a->x18 = func_0039FE80(0, 4, o);
        }
        a->f48 = angle_add_degrees(a->f48, -20.0f) ;
        a->f150 = func_00389380(0.0f, a->f48 * 0.017453292f);
        joint_layer_drive(a->x1C, (u8 *)a + 0xF0, 0, 2.0f, 2.0f);
        a->f1D0 = func_00389380(0.0f, a->f48 * 0.017453292f);
        joint_layer_drive(a->x1C, (u8 *)a + 0x170, 1, 2.0f, 2.0f);
        c->f4 = angle_add_degrees(c->f4, D_001DE608_sda * 2.0f);
        break;
    default:
        break;
    }
    a->x0->fF0 = func_00389380(0.0f, c->f4 * 0.017453292f);
    func_00388BD0((u8 *)a->x0 + 0xC0, (u8 *)a->x0 + 0xF0);
    if (c->f4 == c->f0) {
        c->x8 = 4;
        func_0039FE80(2, 0, o);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L03_003AB770 */
