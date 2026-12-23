#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

typedef struct {
    f32 f0;
    f32 f4;
    f32 f8;
    u8 b0C;
    u8 b0D;
    u8 b0E;
} HeroPositionMessage;
typedef struct {
    u8 pad0[4];
    s32 w4;
    u8 pad8[0x128 - 8];
    s32 w128;
    u8 pad12C[0x170 - 0x12C];
    s32 w170;
    u8 pad174[0x7D4 - 0x174];
    u8 b7D4;
} HeroPositionNetState;

/* declared by functions of L39_0065D0A0.c, which this file was cut from */
extern u8 hero_value_decode_table[];

/* localdecomp:start func_L39_00661488 */
#include "vu0.h"

typedef union CameraPivotBuf {
    u8 b[8];
    u32 w[2];
    vu0_v4 v;
} CameraPivotBuf;

typedef struct CameraPivotModeView {
    u8 pad0[0x50];
    struct { u8 pad0[0x86]; s16 h86; } *p50;
} CameraPivotModeView;

typedef struct CameraPivotHeroView {
    u8 pad0[0x40];
    u8 v40[0x10];
    u8 pad50[0xA0 - 0x50];
    u8 vA0[0x10];
    u8 padB0[0x1310 - 0xB0];
    u32 s1310;
    u8 pad1314[0x19E4 - 0x1314];
    u8 b19E4;
    u8 pad19E5;
    u8 b19E6;
    u8 pad19E7[0x2378 - 0x19E7];
    s32 a2378[8];
    s32 s2398;
    s32 s239C;
    u8 v23A0[0x10];
    u8 v23B0[0xC];
    f32 f23BC;
    u8 v23C0[0x10];
    u8 pad23D0[0x24FD - 0x23D0];
    u8 b24FD;
    u8 pad24FE[0x2530 - 0x24FE];
    CameraPivotModeView *p2530;
    struct { u8 pad0[0x568]; s32 s568; } *p2534;
} CameraPivotHeroView;

extern u8 hero_value_decode_table[];
extern void vec_set_length(s32 a, s32 b, f32 x);
extern void unpack_angles_mp(void *, void *);
extern void mat3_from_euler_vu0(void *, void *);

/* Places the camera pivot above the hero and its aim from the aim history, taking the entry as
   many frames old as the pad's input delay. The pivot height depends on the hero's state and
   state type, and in some cases it is pushed back along the aim. Does nothing in camera mode 33. */
void hero_camera_from_history_mp(CameraPivotHeroView *ratchet) {
    CameraPivotBuf work;
    s32 lag_index;
    s32 delay_base;
    s32 history_index;
    f32 height;
    f32 back_offset;
    f32 z;

    if (ratchet->p2530->p50->h86 != 0x21) {
        delay_base = ratchet->p2534->s568 - 7;
        lag_index = ratchet->s2398 - delay_base;
        history_index = lag_index % 8;
        if (history_index > ratchet->s239C - 1) {
            history_index = 0;
        }
        if (ratchet->s1310 < 2) {
            height = 2.0f;
            back_offset = -3.0f;
        } else {
            if (((({
                    u32 r;
                    u8 *q = &ratchet->b19E4;
                    if (*q == 0) {
                        r = 0;
                    } else {
                        u32 x, y;
                        s32 n = *q;
                        s32 k = ((u32)q - n) & 7;
                        s32 m = n + 1;
                        s32 i;
                        u8 *dd = work.b;
                        for (i = 0; i < 40; i += 5) {
                            *dd++ = hero_value_decode_table[m + ((k + i) & 7) * 255];
                        }
                        x = work.w[0] ^ (u32)q;
                        y = work.w[1] ^ x;
                        work.w[0] = x;
                        work.w[1] = y;
                        r = y;
                    }
                    r == 4;
                }) ||
                  ({
                    u32 r;
                    u8 *q = &ratchet->b19E4;
                    if (*q == 0) {
                        r = 0;
                    } else {
                        u32 x, y;
                        s32 n = *q;
                        s32 k = ((u32)q - n) & 7;
                        s32 m = n + 1;
                        s32 i;
                        u8 *dd = work.b;
                        for (i = 0; i < 40; i += 5) {
                            *dd++ = hero_value_decode_table[m + ((k + i) & 7) * 255];
                        }
                        x = work.w[0] ^ (u32)q;
                        y = work.w[1] ^ x;
                        work.w[0] = x;
                        work.w[1] = y;
                        r = y;
                    }
                    r == 0x15;
                })) &&
                 ratchet->s1310 == 2) ||
                ratchet->b24FD != 0) {
                height = 0.6f;
            } else {
                height = 1.15f;
            }
            if (({
                    u32 r;
                    u8 *q = &ratchet->b19E6;
                    if (*q == 0) {
                        r = 0;
                    } else {
                        u32 x, y;
                        s32 n = *q;
                        s32 k = ((u32)q - n) & 7;
                        s32 m = n + 1;
                        s32 i;
                        u8 *dd = work.b;
                        for (i = 0; i < 40; i += 5) {
                            *dd++ = hero_value_decode_table[m + ((k + i) & 7) * 255];
                        }
                        x = work.w[0] ^ (u32)q;
                        y = work.w[1] ^ x;
                        work.w[0] = x;
                        work.w[1] = y;
                        r = y;
                    }
                    r == 3;
                })) {
                height = 1.75f;
            }
            back_offset = 0.0f;
        }
        z = 0.0f;
        vec_set_length((s32)ratchet->v23A0, (s32)ratchet->v40, height);
        vec_add_ab(ratchet->v23A0, ratchet->v23A0, ratchet->vA0);
        if (back_offset != z) {
            vec_set_length((s32)&work, (s32)ratchet->v23C0, back_offset);
            vec_add_ab(ratchet->v23A0, ratchet->v23A0, &work);
        }
        unpack_angles_mp(ratchet->v23B0, &ratchet->a2378[history_index]);
        ratchet->f23BC = z;
        mat3_from_euler_vu0(ratchet->v23C0, ratchet->v23B0);
    }
}
/* localdecomp:end func_L39_00661488 */
