#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

typedef struct {
    u8 pad0[8128];
    f32 hist[224];
    s32 head;
    s32 count;
} HeroHistoryView;
typedef int u128_t __attribute__((mode(TI)));
typedef union {
    u128_t q;
    f32 f[4];
} Vec4;
typedef struct {
    u8 pad0[0x20];
    f32 m0[4][4];
    f32 m1[4][4];
    u8 pad[0x1A06 - 0xA0];
    u8 mode;
} HeroGravityFrame;
typedef struct {
    u8 pad[32];
    u8 m20[64];
    u8 m60[6662 - 96];
    u8 mode;
} HeroWallGravityView;

/* declared by functions of L39_0062D7C8.c, which this file was cut from */
extern u8 hero_value_decode_table[];

/* localdecomp:start func_L39_0062FE58 */
typedef union Buf_0062FE58 {
    u8 b[8];
    u32 w[2];
    u128_t q;
    f32 f[4];
} Buf_0062FE58;

extern u8 hero_value_decode_table[];
extern f32 angle_spring(s32, f32, s32, f32, f32, f32, s32);
extern void hero_rotate_mp(u8 *m, f32 x, f32 y, f32 z);
extern void hero_align_to_gravity_mp(u8 *s);

/* Updates the multiplayer hero's tilt. With normal gravity it springs roll and pitch back to
   level, except in a few states; in the other gravity modes it aligns him with
   `hero_align_to_gravity_mp`. */
void hero_orientation_update_mp(u8 *ratchet) {
    Buf_0062FE58 buf;
    u32 dec;
    s32 eq;
    s32 gravity_mode;

    gravity_mode = ratchet[0x1A06];
    if (*(s16 *)(ratchet + 0x33E) != 0) {
        gravity_mode = 1;
    }
    switch (gravity_mode) {
    case 0:
        {
            u8 *q = ratchet + 0x19E4;
            if (*q == 0) {
                dec = 0;
            } else {
                u32 a;
                u32 b;
                s32 n;
                s32 k;
                s32 m;
                s32 i;
                u8 *d;

                n = *q;
                k = ((u32)q - n) & 7;
                m = n + 1;
                d = buf.b;
                for (i = 0; i < 40; i += 5) {
                    *d++ = hero_value_decode_table[m + ((k + i) & 7) * 255];
                }
                a = buf.w[0] ^ (u32)q;
                b = buf.w[1] ^ a;
                buf.w[0] = a;
                buf.w[1] = b;
                dec = b;
            }
        }
        eq = dec == 0x24;
        if (eq) {
            return;
        }
        {
            u8 *q = ratchet + 0x19E4;
            if (*q == 0) {
                dec = 0;
            } else {
                u32 a;
                u32 b;
                s32 n;
                s32 k;
                s32 m;
                s32 i;
                u8 *d;

                n = *q;
                k = ((u32)q - n) & 7;
                m = n + 1;
                d = buf.b;
                for (i = 0; i < 40; i += 5) {
                    *d++ = hero_value_decode_table[m + ((k + i) & 7) * 255];
                }
                a = buf.w[0] ^ (u32)q;
                b = buf.w[1] ^ a;
                buf.w[0] = a;
                buf.w[1] = b;
                dec = b;
            }
        }
        eq = dec == 0x25;
        if (eq) {
            return;
        }
        {
            u8 *q = ratchet + 0x19E6;
            if (*q == 0) {
                dec = 0;
            } else {
                u32 a;
                u32 b;
                s32 n;
                s32 k;
                s32 m;
                s32 i;
                u8 *d;

                n = *q;
                k = ((u32)q - n) & 7;
                m = n + 1;
                d = buf.b;
                for (i = 0; i < 40; i += 5) {
                    *d++ = hero_value_decode_table[m + ((k + i) & 7) * 255];
                }
                a = buf.w[0] ^ (u32)q;
                b = buf.w[1] ^ a;
                buf.w[0] = a;
                buf.w[1] = b;
                dec = b;
            }
        }
        eq = dec == 0x11;
        if (eq) {
            return;
        }
        {
            u8 *q = ratchet + 0x19E4;
            if (*q == 0) {
                dec = 0;
            } else {
                u32 a;
                u32 b;
                s32 n;
                s32 k;
                s32 m;
                s32 i;
                u8 *d;

                n = *q;
                k = ((u32)q - n) & 7;
                m = n + 1;
                d = buf.b;
                for (i = 0; i < 40; i += 5) {
                    *d++ = hero_value_decode_table[m + ((k + i) & 7) * 255];
                }
                a = buf.w[0] ^ (u32)q;
                b = buf.w[1] ^ a;
                buf.w[0] = a;
                buf.w[1] = b;
                dec = b;
            }
        }
        eq = dec == 0x76;
        if (eq) {
            return;
        }
        {
            u8 *q = ratchet + 0x19E4;
            if (*q == 0) {
                dec = 0;
            } else {
                u32 a;
                u32 b;
                s32 n;
                s32 k;
                s32 m;
                s32 i;
                u8 *d;

                n = *q;
                k = ((u32)q - n) & 7;
                m = n + 1;
                d = buf.b;
                for (i = 0; i < 40; i += 5) {
                    *d++ = hero_value_decode_table[m + ((k + i) & 7) * 255];
                }
                a = buf.w[0] ^ (u32)q;
                b = buf.w[1] ^ a;
                buf.w[0] = a;
                buf.w[1] = b;
                dec = b;
            }
        }
        eq = dec == 0x30;
        if (eq) {
            return;
        }
        {
            u8 *q = ratchet + 0x19E4;
            if (*q == 0) {
                dec = 0;
            } else {
                u32 a;
                u32 b;
                s32 n;
                s32 k;
                s32 m;
                s32 i;
                u8 *d;

                n = *q;
                k = ((u32)q - n) & 7;
                m = n + 1;
                d = buf.b;
                for (i = 0; i < 40; i += 5) {
                    *d++ = hero_value_decode_table[m + ((k + i) & 7) * 255];
                }
                a = buf.w[0] ^ (u32)q;
                b = buf.w[1] ^ a;
                buf.w[0] = a;
                buf.w[1] = b;
                dec = b;
            }
        }
        eq = dec == 0x2C;
        if (eq) {
            return;
        }
        {
            u8 *q = ratchet + 0x19E4;
            if (*q == 0) {
                dec = 0;
            } else {
                u32 a;
                u32 b;
                s32 n;
                s32 k;
                s32 m;
                s32 i;
                u8 *d;

                n = *q;
                k = ((u32)q - n) & 7;
                m = n + 1;
                d = buf.b;
                for (i = 0; i < 40; i += 5) {
                    *d++ = hero_value_decode_table[m + ((k + i) & 7) * 255];
                }
                a = buf.w[0] ^ (u32)q;
                b = buf.w[1] ^ a;
                buf.w[0] = a;
                buf.w[1] = b;
                dec = b;
            }
        }
        eq = dec == 0x2B;
        if (eq) {
            return;
        }
        buf.q = *(u128_t *)(ratchet + 0xB0);
        angle_spring((s32)&buf.f[0], 0.0f, (s32)(ratchet + 0xC0), 0.0216f, 0.43200004f, 0.10471976f, 0);
        angle_spring((s32)&buf.f[1], 0.0f, (s32)(ratchet + 0xC4), 0.0216f, 0.43200004f, 0.10471976f, 0);
        hero_rotate_mp(ratchet, *(f32 *)(ratchet + 0xC0), *(f32 *)(ratchet + 0xC4), 0.0f);
        break;
    case 1:
    case 2:
        hero_align_to_gravity_mp(ratchet);
        break;
    }
}
/* localdecomp:end func_L39_0062FE58 */

/* localdecomp:start func_L39_006302E0 */
typedef struct {
    u8 pad0[0x20];
    f32 m20[16];
    f32 m60[16];
    Vec4 position;
    u8 padB0[0x230 - 0xB0];
    Vec4 ground_normal;
    u8 pad240[0x10];
    Vec4 down_dir;
    u8 pad260[0x2AC - 0x260];
    f32 ground_distance;
    u8 pad2B0[0x2DE - 0x2B0];
    s16 air_frames;
    u8 pad2E0[0x33E - 0x2E0];
    s16 h33E;
    u8 pad340[0x1290 - 0x340];
    f32 m1290[16];
    u8 pad12D0[0x1310 - 0x12D0];
    s32 s1310;
    u8 pad1314[0x1A06 - 0x1314];
    u8 gravity_mode;
} HeroAlignUpView;

extern void vec4_transform(Vec4 *, Vec4 *, u8 *);
extern void vec_scale(void *, void *, f32);
extern void vec_rotate_by_matrix(f32 *, f32 *, u8 *);
extern void hero_align_up_mp(void *, Vec4 *, f32 *, s32, f32, f32, f32);

/* Turns the multiplayer hero so that his up axis follows the ground normal, or the opposite of
   the down direction in gravity mode 2. In the air in gravity mode 1 he pivots about a point 0.8
   above his origin. */
void hero_align_to_gravity_mp(u8 *hero_bytes) {
    HeroAlignUpView *ratchet = (HeroAlignUpView *)hero_bytes;
    f32 old_matrix[16];
    Vec4 target_up;
    Vec4 old_center;
    Vec4 new_center;
    Vec4 tmp;
    f32 gain;
    f32 damping;

    target_up.q = 0;
    target_up.f[2] = 1.0f;
    old_center.q = 0;
    old_center.f[2] = 0.8f;
    new_center.q = 0;
    new_center.f[2] = 0.8f;
    vec4_transform(&old_center, &old_center, (u8 *)ratchet->m20);
    gain = 0.0504000038f;
    target_up.q = ratchet->ground_normal.q;
    damping = 0.432000041f;
    if (ratchet->gravity_mode == 2) {
        vec_scale(&target_up, &ratchet->down_dir, -1.0f);
    }
    if (ratchet->gravity_mode == 1 && (ratchet->air_frames < 8 || ratchet->ground_distance < 1.0f)) {
        target_up.q = ratchet->ground_normal.q;
    }
    if (ratchet->air_frames != 0 && ratchet->h33E != 0) {
        damping = 0.00144000014f;
        gain = damping;
    }
    if (ratchet->s1310 != 0) {
        vec_rotate_by_matrix(ratchet->m1290, ratchet->m1290, (u8 *)ratchet->m60);
    }
    hero_align_up_mp(ratchet, &target_up, old_matrix, 0, gain, damping, 0.0f);
    if (ratchet->s1310 != 0) {
        vec_rotate_by_matrix(ratchet->m1290, ratchet->m1290, (u8 *)old_matrix);
    }
    if (ratchet->gravity_mode == 1 && ratchet->air_frames != 0) {
        vec4_transform(&new_center, &new_center, (u8 *)old_matrix);
        __asm__ __volatile__(
            "lqc2 $vf1, %2\n"
            "lqc2 $vf2, %0\n"
            "vsub.xyz $vf2, $vf2, $vf1\n"
            "lqc2 $vf1, %3\n"
            "sqc2 $vf1, %1\n"
            "sqc2 $vf2, %0\n"
            "lqc2 $vf1, %0\n"
            "lqc2 $vf2, %1\n"
            "vadd.xyz $vf1, $vf1, $vf2\n"
            "sqc2 $vf1, %0\n"
            : "+m"(ratchet->position), "=m"(tmp) : "m"(new_center), "m"(old_center) : "memory");
    }
}
/* localdecomp:end func_L39_006302E0 */

/* localdecomp:start func_L39_006304A8 */
#include "vu0.h"
extern void vec4_transform(Vec4 *, Vec4 *, u8 *);
extern f32 fast_atan2(f32, f32);
extern void matrix_from_angles(float *, void *);
extern void matrix_transpose_rotation(float *, float *);

/* Takes a world vector into the frame of the hero's body moby and returns its two tilt angles
   from that frame's up axis in out[0] and out[1]. */
void hero_normal_tilt_mp(u8 *ratchet, Vec4 *world_dir, f32 *tilt) {
    float body_matrix[16];
    float inverse[16];
    Vec4 local_dir;

    local_dir.q = world_dir->q;
    matrix_from_angles(body_matrix, (void *)(*(s32 *)(ratchet + 9508) + 240));
    matrix_transpose_rotation(inverse, body_matrix);
    ((void (*)(Vec4 *, Vec4 *, void *))vec4_transform)(&local_dir, &local_dir, inverse);
    tilt[0] = fast_atan2(sqrt_asm(local_dir.f[0] * local_dir.f[0] + local_dir.f[2] * local_dir.f[2]), local_dir.f[1]);
    tilt[1] = -fast_atan2(local_dir.f[2], local_dir.f[0]);
}
/* localdecomp:end func_L39_006304A8 */
