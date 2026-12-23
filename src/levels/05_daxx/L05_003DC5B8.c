#include "common.h"

/* localdecomp:start func_L05_003DC5B8 */
typedef struct { float x, y, z, w; } __attribute__((aligned(16))) V4_3DC5B8;

typedef struct {
    char pad0[0x24];
    float f24;
} P_3DC5B8;

typedef struct {
    char pad0[0x10];
    V4_3DC5B8 f10;
    u8 f20;
    char pad1[3];
    P_3DC5B8 *f24;
    char pad2[4];
    float f2C;
    char pad3[0x96 - 0x30];
    u16 f96;
} S_3DC5B8;

extern u8 D_L05_001D66B0[8];
__asm__(".extern D_L05_001D66B0, 16");
extern void func_003A52A0(s32, s32, void *);
extern void func_L01_00451FE0(void *m, s32 a, void *b, f32 x1, f32 x2, f32 x3, f32 x4, s32 e,
                              f32 x5, f32 x6, s32 f, s32 g, s32 c, s32 d, f32 x0, f32 one,
                              s32 h, s32 k);
extern void func_L01_00451E78(void *, s32, f32);
extern void func_L05_003DC520(void *, s32);
extern s32 func_L01_003303B8(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);

/* Blows up a moby: sound, debris pieces chosen by the mask, a copy of class wreck_class if not
   0, an explosion above its origin scaled with the moby, and bolts. The last argument is not
   used. */
void func_L05_003DC5B8(void *target, s32 piece_mask, s32 wreck_class, f32 unused_height) {
    S_3DC5B8 *moby = target;
    V4_3DC5B8 center;
    f32 scale;

    func_003A52A0(0, 0, moby);
    func_L01_00451FE0(moby, piece_mask, D_L05_001D66B0, 4.0f, 6.0f, 7.0f, 9.0f, 255, -1.0f, -1.0f, 180, 0, 0, 35, 1.0f, 1.0f, 0, 3);
    if (wreck_class != 0) {
        func_L05_003DC520(moby, wreck_class);
    }
    scale = moby->f2C / moby->f24->f24;
    center = moby->f10;
    center.z = center.z + scale * 7.5f;
    func_L01_003303B8(&center, 1, 0xF, 0, 0, 2, 5, 2, scale * 4.0f, 0.0f, 0.0f, 0.0f, 0, 1, 0, 0, 1, 0, 0x1000000, 0, 0x608020, 0x808020, 0x204080, 0x203080, 0, 0, 0x80408020, 0x28001080, 0x808020, 0);
    func_L01_00451E78(moby, 1, 0.0f);
}
/* localdecomp:end func_L05_003DC5B8 */

/* localdecomp:start func_L05_003DC798 */
#include "vu0.h"
typedef struct {
    char pad0[0x10];
    vu0_v4 pos;
    u8 f20;
    char pad21[3];
    void *f24;
    char pad28[4];
    f32 f2C;
    char pad30[0x66];
    u16 f96;
} S_3DC900;
typedef struct {
    char pad0[0x24];
    f32 f24;
} S2_3DC798;

extern s32 func_00382468(s32);
extern void func_00382580(void *, f32, f32);
extern void func_L01_004637C8(void *, void *, s32, s32, s32, s32, s32, s32);

/* Puts up a cloud of smoke puffs around a point above the moby; their number (100 times the
   scale) and spread grow with its scale. The second argument is not used. */
void func_L05_003DC798(S_3DC900 *moby, f32 unused_height) {
    f32 scale = moby->f2C / ((S2_3DC798 *)moby->f24)->f24;
    s32 extra_life = func_00382468(100);
    s32 i;
    vu0_v4 point;
    vu0_v4 center = moby->pos;
    vu0_v4 velocity;
    vu0_v4 offset;
    qzero(&velocity);
    center.z += scale * 7.5f;
    for (i = 0; i < scale * 100.0f; i++) {
        velocity.z = 0.0200000014f;
        func_00382580(&offset, scale * 4.5f, scale * 5.5f);
        vec_add_ab(&point, &center, &offset);
        func_L01_004637C8(&point, &velocity, 0x80B0B0B0, 0x606060, func_00382468(0x85) + 0x53, extra_life + 0x12C, extra_life + 0x190, 0);
    }
}
/* localdecomp:end func_L05_003DC798 */

/* localdecomp:start func_L05_003DC900 */
void func_L05_003DC5B8(void *q, s32 a, s32 b, f32 c);
void func_L05_003DC798(S_3DC900 *p, f32 c);
s32 func_L01_00447490(S_3DC900 *p, s32 a, s32 b);
void func_L01_004450F0(S_3DC900 *p, s32 a, s32 b);
void func_003C2880(S_3DC900 *p);

/* State machine of a destructible moby: waits for a hit and blows up, adds the smoke cloud on
   the next step and is removed on the one after. State 1 moves on after 30 frames. */
void func_L05_003DC900(S_3DC900 *moby) {
    switch (moby->f20) {
    case 0:
        if (func_L01_00447490(moby, -1, 0) != 0) {
            func_L05_003DC5B8(moby, 0x1FF, 0x1EA7, 7.5f);
            func_L01_004450F0(moby, 2, -1);
        }
        break;
    case 1: {
        s32 frames = moby->f96 + 1;
        moby->f96 = frames;
        if ((u16)frames >= 0x1E) {
            func_L01_004450F0(moby, 2, -1);
        }
        break;
    }
    case 2:
        func_L05_003DC798(moby, 7.5f);
        func_L01_004450F0(moby, 3, -1);
        break;
    case 3:
        func_003C2880(moby);
        break;
    }
}
/* localdecomp:end func_L05_003DC900 */

/* localdecomp:start func_L05_003DC9E8 */
extern s32 D_L05_001DF1C8;
__asm__(".extern D_L05_001DF1C0, 4");
extern s32 D_L05_001DF1C0;
__asm__(".extern D_L05_001DF190, 4");
extern f32 D_L05_001DF190;
extern void func_L01_004450F0(S_3DC900 *p, s32 a, s32 b);
extern void func_0038CF68(void *, void *, f32);
extern void func_003C4C18(void *, f32);

/* In state 0, smokes from three points on the moby, each for its own time, then moves to state
   1. Times are in sixtieths of a second, converted to 50 Hz frames. */
void func_L05_003DC9E8(S_3DC900 *moby) {
    f32 scale;
    s32 i;
    s32 extra_life;
    f32 *offset;
    vu0_v4 velocity;
    vu0_v4 point;
    vu0_v4 offset_vector;

    if (moby->f20 != 0) {
        return;
    }
    (*(u16 *)((u8 *)moby + 0x96))++;
    if ((D_L05_001DF1C8 * 5 + 2) / 6 < moby->f96) {
        func_L01_004450F0(moby, 1, -1);
        return;
    }
    scale = moby->f2C / ((S2_3DC798 *)moby->f24)->f24;
    for (i = 0; i < 3; i++) {
        if (moby->f96 < ((&D_L05_001DF1C0)[i] * 5 + 2) / 6) {
            extra_life = func_00382468(30);
            offset = &(&D_L05_001DF190)[i * 4];
            point = moby->pos;
            func_0038CF68(&offset_vector, (u8 *)moby + 0xC0, scale * offset[0]);
            vec_add_ba(&point, &point, &offset_vector);
            func_0038CF68(&offset_vector, (u8 *)moby + 0xD0, scale * offset[1]);
            vec_add_ab(&point, &point, &offset_vector);
            point.z += scale * offset[2];
            qzero(&velocity);
            func_0038CF68(&velocity, (u8 *)moby + 0xC0, -0.0200000014f);
            func_003C4C18(&velocity, 0.0200000014f);
            velocity.z += 0.0600000024f;
            func_L01_004637C8(&point, &velocity, 0x80808080, 0x202020, 0x2A, extra_life + 0x1E, extra_life + 0x64, 1);
        }
    }
}
/* localdecomp:end func_L05_003DC9E8 */
