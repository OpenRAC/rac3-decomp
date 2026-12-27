#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"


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
    struct { u8 pad0[0x86]; s16 h86; } *unk_50;
} CameraPivotModeView;

typedef struct CameraPivotHeroView {
    u8 pad0[0x40];
    u8 matrix_z[0x10];
    u8 pad50[0xA0 - 0x50];
    u8 position[0x10];
    u8 padB0[0x1310 - 0xB0];
    u32 look_cam_mode;
    u8 pad1314[0x19E4 - 0x1314];
    u8 state;
    u8 pad19E5;
    u8 unk_19E6;
    u8 pad19E7[0x2378 - 0x19E7];
    s32 unk_2378[8];
    s32 unk_2398;
    s32 unk_239C;
    u8 camera_pos[0x10];
    u8 look_angles[0xC];
    f32 unk_23BC;
    u8 forward_23C0[0x10];
    u8 pad23D0[0x24FD - 0x23D0];
    u8 unk_24FD;
    u8 pad24FE[0x2530 - 0x24FE];
    CameraPivotModeView *own_camera;
    struct { u8 pad0[0x568]; s32 s568; } *unk_2534;
} CameraPivotHeroView;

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

    if (ratchet->own_camera->unk_50->h86 != 0x21) {
        delay_base = ratchet->unk_2534->s568 - 7;
        lag_index = ratchet->unk_2398 - delay_base;
        history_index = lag_index % 8;
        if (history_index > ratchet->unk_239C - 1) {
            history_index = 0;
        }
        if (ratchet->look_cam_mode < 2) {
            height = 2.0f;
            back_offset = -3.0f;
        } else {
            if (((({
                    u32 r;
                    u8 *q = &ratchet->state;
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
                    u8 *q = &ratchet->state;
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
                 ratchet->look_cam_mode == 2) ||
                ratchet->unk_24FD != 0) {
                height = 0.6f;
            } else {
                height = 1.15f;
            }
            if (({
                    u32 r;
                    u8 *q = &ratchet->unk_19E6;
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
        vec_set_length((s32)ratchet->camera_pos, (s32)ratchet->matrix_z, height);
        vec_add_ab(ratchet->camera_pos, ratchet->camera_pos, ratchet->position);
        if (back_offset != z) {
            vec_set_length((s32)&work, (s32)ratchet->forward_23C0, back_offset);
            vec_add_ab(ratchet->camera_pos, ratchet->camera_pos, &work);
        }
        unpack_angles_mp(ratchet->look_angles, &ratchet->unk_2378[history_index]);
        ratchet->unk_23BC = z;
        mat3_from_euler_vu0(ratchet->forward_23C0, ratchet->look_angles);
    }
}
/* localdecomp:end func_L39_00661488 */
