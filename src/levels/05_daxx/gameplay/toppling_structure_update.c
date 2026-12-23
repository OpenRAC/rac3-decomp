#include "common.h"
#include "names/levels/data_05.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_05.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l05_001e2700.h"
#include "vu0.h"

typedef struct {
    char pad0[0x10];
    vu0_v4 pos;
} TopplingPieceView;
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_32B290;
typedef struct {
    s32 piece_ids[5];
    s32 cuboid_id;
    u8 standing_mask;
    u8 finished_mask;
    u8 pad1A[6];
    vu0_v4 velocity;
    vu0_v4 spin_axis;
} TopplingStructureVars;
typedef struct {
    u8 pad0[0x10];
    vu0_v4 pos;
    u8 state;
    u8 pad21[0x13];
    u16 h34;
    u8 pad36[0x32];
    TopplingStructureVars *pvars;
} TopplingStructureMoby;

/* localdecomp:start func_L05_0032ADD0 */
/* PAL port of the NTSC-U match src/us/levels/func_L05_0032A4B0.c */
#include "vu0.h"


extern u8 *moby_array;
__asm__(".extern D_L05_001DFB9C, 4");
extern u8 *cuboids;
__asm__(".extern D_L05_001DFC80, 4");
extern vu0_v4 camera_position;
extern void toppling_structure_init(void *);
extern s32 moby_is_triggered(void *);
extern void toppling_structure_smoke_puffs(TopplingPieceView *p);
extern void moby_set_triggered(void *, s32);
extern void moby_play_sound(s32, s32, void *);
extern void moby_set_state(s32, s32, s32);
extern s32 moby_state_entered(void *);
extern void vec_set_length(void *, void *, f32);
extern f32 vec3_dot(void *, void *);
extern void vec3_cross(void *, void *, void *);
extern void toppling_piece_move(u8 *a0, u8 *obj, V4_32B290 *v, f32 angle);
extern void toppling_piece_burst(u8 *a0, s32 a1, s32 a2);
extern void moby_remove(void *);

/* Update of a structure made of this moby and up to five linked pieces that topples when
   triggered. It picks a fall direction towards the cuboid at pvars+0x14 (turned aside if that
   points at the camera), then moves and rotates the pieces under gravity, throws up debris as
   they get low, removes them, and finally removes itself. */
void toppling_structure_update(TopplingStructureMoby *moby) {
    TopplingStructureVars *pvars;
    vu0_v4 w0;
    vu0_v4 w10;
    vu0_v4 w20;
    vu0_v4 w30;
    u8 *cuboid;
    u8 *piece;
    f32 spin;
    s32 i;
    s32 j;

    pvars = moby->pvars;
    toppling_structure_init(moby);
    switch (moby->state) {
    case 0:
        break;
    case 1:
        if (moby_is_triggered(moby) != 0) {
            for (i = 0; i < 5; i++) {
                if (pvars->piece_ids[i] != -1) {
                    piece = moby_array;
                    piece += pvars->piece_ids[i] << 8;
                    *(u16 *)(piece + 0x34) |= 0x100;
                    toppling_structure_smoke_puffs(piece);
                    moby_set_triggered(piece, 1);
                }
            }
            moby_play_sound(1, 0, moby);
            moby_set_state(moby, 2, -1);
        }
        break;
    case 2:
        if (moby_state_entered(moby) != 0 && pvars->cuboid_id != -1) {
            cuboid = (u8 *)((pvars->cuboid_id << 7) + (s32)cuboids);
            vec_sub_ba(&pvars->velocity, cuboid + 0x30, (u8 *)moby + 0x10);
            pvars->velocity.z = 0.0f;
            vec_set_length(&pvars->velocity, &pvars->velocity, 1.0f);
            vec_sub_ba(&w0, &camera_position, (u8 *)moby + 0x10);
            w0.z = 0.0f;
            vec_set_length(&w0, &w0, 1.0f);
            /* Within 45 degrees of the direction to the camera the fall is deflected, so it does
               not come straight at the view. */
            if (0.707f < vec3_dot(&pvars->velocity, &w0)) {
                vec3_cross(&w10, &w0, &pvars->velocity);
                w20 = (vu0_v4){0.0f, 0.0f, 0.0f, 0.0f};
                w20.z = 1.0f;
                if (0.0f < w10.z) {
                    vec3_cross(&w30, &w20, &w0);
                } else {
                    vec3_cross(&w30, &w0, &w20);
                }
                vec_add_ab(&pvars->velocity, &w30, &w0);
            }
            vec_set_length(&pvars->velocity, &pvars->velocity, 0.13000001f);
            vec3_cross(&pvars->spin_axis, &pvars->velocity, (u8 *)moby + 0xE0);
        }
        if (pvars->standing_mask != 0) {
        w10 = (vu0_v4){0.0f, 0.0f, 0.0f, 0.0f};
        spin = 0.03316126f;
        w10.x = pvars->velocity.x;
        w10.y = pvars->velocity.y;
        w0 = w10;
        w10 = pvars->velocity;
        if (15.5f < moby->pos.z) {
            toppling_piece_move(moby, moby, &w10, spin);
            if (moby->pos.z <= 19.5f && !(pvars->finished_mask & 0x20)) {
                toppling_piece_burst(moby, moby, 5);
            }
        }
        /* Each further piece moves one more step and turns a little less than the one before. */
        for (j = 0; j < 5; j++) {
            vec_add_ab(&w10, &w10, &w0);
            spin = spin * 0.85f;
            if (pvars->piece_ids[j] != -1) {
                piece = moby_array + (pvars->piece_ids[j] << 8);
                if (*(f32 *)(piece + 0x18) <= 19.5f && (((pvars->finished_mask >> j) ^ 1) & 1)) {
                    toppling_piece_burst(moby, piece, j);
                }
                if (*(f32 *)(piece + 0x18) <= 15.5f) {
                    if ((pvars->finished_mask >> j) & 1) {
                        pvars->standing_mask = pvars->standing_mask & ~(1 << j);
                        moby_remove(piece);
                    }
                } else {
                    toppling_piece_move(moby, piece, &w10, spin);
                }
            }
        }
        pvars->velocity.z = pvars->velocity.z - 0.00392f;
        pvars->velocity.x = pvars->velocity.x * 0.976f;
        pvars->velocity.y = pvars->velocity.y * 0.976f;
        if (pvars->velocity.z < -0.19f) {
            pvars->velocity.z = -0.19f;
        }
        } else {
            moby_set_state(moby, 3, -1);
        }
        break;
    case 3:
        moby_remove(moby);
        break;
    }
}
/* localdecomp:end func_L05_0032ADD0 */

/* localdecomp:start func_L05_0032B230 */
void moby_set_state(s32, s32, s32);
/* On the first frame (state 0) of the toppling structure: sets mode bit 0x100, clears the six
   burst counts, marks all five pieces as standing and moves to state 1. */
void toppling_structure_init(void *moby) {
    s32 i;
    s8 *count_ptr;
    void *pvars;

    pvars = *(void **)((u8 *)moby + 0x68);
    if ((*(u8 *)((u8 *)moby + 0x20)) == 0) {
        i = 5;
        count_ptr = pvars + 0x1F;
        *(u16 *)((u8 *)moby + 0x34) = (u16) ((*(u16 *)((u8 *)moby + 0x34)) | 0x100);
        do {
            *count_ptr = 0;
            i -= 1;
            count_ptr -= 1;
        } while (i >= 0);
        *(s8 *)((u8 *)pvars + 0x18) = 0x1F;
        moby_set_state((s32) moby, 1, -1);
    }
}
/* localdecomp:end func_L05_0032B230 */

/* localdecomp:start func_L05_0032B290 */
typedef int Q_32B290 __attribute__((mode(TI)));
extern void vec_rotate_axis(void *, void *, void *, f32);

/* Turns a falling piece's three basis rows by the angle about the structure's spin axis
   (pvars+0x30) and moves it by the step vector. */
void toppling_piece_move(u8 *moby, u8 *piece, V4_32B290 *step, f32 angle) {
    u8 *axis = *(u8 **)(moby + 0x68) + 0x30;
    Q_32B290 pos, delta, sum;
    vec_rotate_axis(piece + 0xC0, piece + 0xC0, axis, angle);
    vec_rotate_axis(piece + 0xD0, piece + 0xD0, axis, angle);
    vec_rotate_axis(piece + 0xE0, piece + 0xE0, axis, angle);
    __asm__("lqc2 %0, %1" : "=j"(delta) : "m"(*step));
    __asm__("lqc2 %0, %1" : "=j"(pos) : "m"(*(V4_32B290 *)(piece + 0x10)));
    __asm__("vadd.xyz %0, %1, %2" : "=j"(sum) : "j"(pos), "j"(delta));
    __asm__("sqc2 %1, %0" : "=m"(*(V4_32B290 *)(piece + 0x10)) : "j"(sum));
}
/* localdecomp:end func_L05_0032B290 */

/* localdecomp:start func_L05_0032B320 */
extern s32 class_sound_play(s32, s32, s32, s32);
void toppling_structure_debris_spray(u8 *);

/* Throws up one burst of debris from a falling piece, with a sound before the first. After three
   bursts for that index it instead marks the piece as finished in pvars+0x19. */
void toppling_piece_burst(u8 *moby, s32 piece, s32 index) {
    u8 *pvars;
    u8 *burst_counts;
    u8 count;

    pvars = *(u8 **)(moby + 0x68);
    count = *(pvars + index + 0x1A);
    if (count >= 3) {
        pvars[0x19] |= 1 << index;
    } else {
        if (count == 0) {
            class_sound_play(0, 0, piece, *(s16 *)(moby + 0xAA));
        }
        toppling_structure_debris_spray((u8 *)piece);
    }
    burst_counts = pvars + 0x1A;
    burst_counts[index] += 1;
}
/* localdecomp:end func_L05_0032B320 */

/* localdecomp:start func_L05_0032B3B8 */
#include "vu0.h"
extern s32 rand_int(s32, s32);
extern f32 rand_range(f32, f32);
extern s32 rand_below(s32);
extern f32 rand_angle(void);
extern void dir_from_angles(void *, f32, f32, f32);
extern void vec_jitter(void *, f32);
extern void vec_set_length(void *, void *, f32);
extern void particle_spawn_rippling_drift_daxx(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32, s32);

/* Spawns 80 to 110 particles just ahead of a piece along its third basis row, flung out and
   upward at random; some are a larger, dimmer gray kind. */
void toppling_structure_debris_spray(u8 *piece) {
    vu0_v4 origin;
    vu0_v4 vel;
    vu0_v4 pos;
    vu0_v4 *pos_ptr;
    vu0_v4 *vel_ptr;
    s32 n;
    s32 left;
    s32 spin_sign;
    s32 variant;
    s32 flight_frames;
    s32 color;
    s32 alpha;
    f32 speed;
    f32 yaw;
    f32 size;

    *(vu0_q *)&origin = *(vu0_q *)(piece + 0xE0);
    vec_set_length(&origin, &origin, 1.2f);
    vec_add_ba(&origin, piece + 0x10, &origin);
    n = rand_int(0x50, 0x6E);
    if (n > 0) {
        left = n;
        vel_ptr = &vel;
        pos_ptr = &pos;
        do {
            spin_sign = 1;
            variant = 0;
            speed = rand_range(4.0f, 15.0f) * 0.020000001f;
            yaw = rand_angle();
            dir_from_angles(vel_ptr, speed, yaw, rand_range(0.5235988f, 1.5707964f));
            *(vu0_q *)&pos = *(vu0_q *)(piece + 0xE0);
            vec_set_length(pos_ptr, pos_ptr, rand_range(0.0f, 4.0f));
            vec_jitter(pos_ptr, 0.5f);
            vec_add_ba(&pos, piece + 0x10, &pos);
            pos.z -= 0.5f;
            flight_frames = (vel.z + vel.z) / 0.005f;
            if (rand_below(2) != 0) {
                spin_sign = -1;
            }
            if (rand_below(3) == 0) {
                variant = rand_int(1, 3);
            }
            alpha = 0x7F;
            color = 0x806060;
            size = rand_range(0.1f, 0.7f) * 210000.0f;
            if (variant != 0) {
                size *= 0.5f;
                alpha = 0x60;
                color = 0x606060;
            }
            particle_spawn_rippling_drift_daxx(pos_ptr, vel_ptr, flight_frames, color, spin_sign, alpha, alpha, size, 21000.0f, 0.005f, variant, 0);
            left--;
        } while (left != 0);
    }
}
/* localdecomp:end func_L05_0032B3B8 */

/* localdecomp:start func_L05_0032B630 */
#include "vu0.h"
typedef struct {
    char pad0[0x5C];
    u8 *f5C;
} ToppleSmokeTextureList;
extern ToppleSmokeTextureList particle_texture_lists_daxx;
extern s32 rand_int(s32, s32);
extern f32 rand_range(f32, f32);
extern s32 rand_below(s32);
extern void vec_jitter(void *, f32);
extern void vec_set_length(void *, void *, f32);
extern u8 *particle_spawn_flame(void *, void *, s32, s32, s32, s32, s32, s32, f32, f32, f32);

/* Spawns 12 to 15 gray flame-type particles around the piece, drifting slowly outward, at a
   fixed height of 20.85. */
void toppling_structure_smoke_puffs(TopplingPieceView *piece) {
    vu0_v4 pos;
    vu0_v4 vel;
    s32 n;
    s32 left;
    f32 size;
    s32 lifetime;
    u8 *particle;
    n = rand_int(12, 15);
    if (n > 0) {
        left = n;
        do {
            pos = piece->pos;
            vec_jitter(&pos, 1.85f);
            vec_sub_ba(&vel, &pos, &piece->pos);
            vec_set_length(&vel, &vel, 0.0400000028f);
            vec_jitter(&vel, 0.0060000005f);
            pos.z = 20.85f;
            size = rand_range(1.0f, 2.0f) * 210000.0f;
            lifetime = (rand_int(35, 60) * 5 + 2) / 6;
            particle = particle_spawn_flame(&pos, &vel, lifetime, 0x40B4B4B4, rand_below(2) != 0 ? 1 : -1, 12, 0, 0, size, size * 0.5f, 0.003f);
            if (particle != 0) {
                particle[2] = *particle_texture_lists_daxx.f5C;
                particle[3] = 0x44;
            }
            left--;
        } while (left != 0);
    }
}
/* localdecomp:end func_L05_0032B630 */
