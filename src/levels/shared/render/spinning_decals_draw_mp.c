#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l39_00241128.h"
#include "pvars/shared_render.h"
#include "structs/render_types.h"
#include "structs/moby.h"

LINKER_REMNANT("asm/levels", func_L39_005FE2E0);

/* localdecomp:start func_L39_005FE358 */
#include "vu0.h"
#include "structs/guber.h"

extern s32 mp_current_mode;
__asm__(".extern D_L39_00241128, 16");
extern s32 frame_count_mp;
__asm__(".extern D_L39_0024112C, 16");
extern s32 D_001D9928_sda[2];
__asm__(".extern D_001D9928_sda, 8");
extern f32 fast_atan2(f32, f32);
extern f32 angle_add(f32, f32);
extern f32 angle_wrap_front(f32);
extern void matrix_from_angles(void *, void *);
extern void mat4_multiply(void *, void *, void *);
extern void vec_scale(void *, void *, f32);
extern void fx_quad_draw(void *, void *, s32);
extern long texture_tex0_get(s32);

/* Draws two textured quads at pos, laid on the surface with the given normal and spinning in
   opposite directions with a period of 150 frames. scale is the half size, colors (two words)
   overrides the default colors and alt_texture picks the second texture pair. */
void spinning_decals_draw_mp(struct SpinningDecalsVars *pos, u8 *normal, void *colors, s32 alt_texture, f32 scale) {
    SpinningDecalPacket quad;
    vu0_q orientation[4];
    vu0_q spin[4];
    f32 angles[4];
    f32 spin_angles[4];
    s32 i;
    s32 j;
    u8 b;
    f32 horizontal;
    f32 spin_angle;

    if (mp_current_mode == 2) {
        return;
    }
    for (i = 0; i < 2; i++) {
        horizontal = sqrt_asm(((vu0_v4 *) normal)->x * ((vu0_v4 *) normal)->x + ((vu0_v4 *) normal)->z * ((vu0_v4 *) normal)->z);
        angles[0] = angle_add(-fast_atan2(horizontal, ((vu0_v4 *) normal)->y), 1.5707964f);
        angles[1] = fast_atan2(((vu0_v4 *) normal)->z, ((vu0_v4 *) normal)->x);
        angles[2] = 0.0f;
        angles[3] = 0.0f;
        spin_angle = (f32)(frame_count_mp % 150) * 6.2831855f / 150.33333f;
        spin_angles[0] = 0.0f;
        spin_angle = angle_wrap_front(spin_angle);
        b = i & 1;
        if (b) {
            spin_angle = -spin_angle;
        }
        spin_angles[1] = spin_angle;
        spin_angles[2] = 0.0f;
        spin_angles[3] = 0.0f;
        matrix_from_angles(spin, spin_angles);
        matrix_from_angles(orientation, angles);
        mat4_multiply(orientation, orientation, spin);
        orientation[3] = *(vu0_q *)&pos->unk_00;
        if (colors == 0) {
            for (j = 0; j < 4; j++) {
                quad.col[j] = D_001D9928_sda[i];
            }
        } else {
            for (j = 0; j < 4; j++) {
                quad.col[j] = ((s32 *)colors)[i];
            }
        }
        if (alt_texture) {
            quad.tex0 = texture_tex0_get((i & 1) ? 0x57 : 0x58);
        } else {
            quad.tex0 = texture_tex0_get((i & 1) ? 0x12 : 0x11);
        }
        quad.unk_80 = 0xFF9000000260L;
        quad.unk_88 = 0x8000000044L;
        quad.unk_70 = 0;
        quad.v[0][0] = -1.0f; quad.v[0][1] = 0.0f; quad.v[0][2] = 1.0f; quad.v[0][3] = 1.0f;
        quad.v[1][0] = 1.0f; quad.v[1][1] = 0.0f; quad.v[1][2] = 1.0f; quad.v[1][3] = 1.0f;
        quad.v[2][0] = -1.0f; quad.v[2][1] = 0.0f; quad.v[2][2] = -1.0f; quad.v[2][3] = 1.0f;
        quad.v[3][0] = 1.0f; quad.v[3][1] = 0.0f; quad.v[3][2] = -1.0f; quad.v[3][3] = 1.0f;
        vec_scale(quad.v[0], quad.v[0], scale);
        vec_scale(quad.v[1], quad.v[1], scale);
        vec_scale(quad.v[2], quad.v[2], scale);
        vec_scale(quad.v[3], quad.v[3], scale);
        quad.q[0] = 0.0f; quad.q[1] = 1.0f; quad.q[2] = 1.0f; quad.q[3] = 1.0f;
        quad.q[4] = 0.0f; quad.q[5] = 0.0f; quad.q[6] = 1.0f; quad.q[7] = 0.0f;
        fx_quad_draw(&quad, orientation, 1);
    }
}
/* localdecomp:end func_L39_005FE358 */

/* localdecomp:start func_L39_005FE6A0 */
#include "vu0.h"
#include "structs/guber.h"

typedef struct {
    /* 0x00 */ vu0_v4 pos;
    /* 0x10 */ vu0_v4 r[3];
} ThrowSolveBasis;


typedef struct {
    u8 pad0[0x1A0];
    s32 unk_1A0;
} ThrowSolvePadView;

typedef struct {
    u8 pad0[0x14];
    u8 *vt;
    u8 pad18[0x20 - 0x18];
    vu0_v4 unk_20[4];
    u8 pad60[0x2D8 - 0x60];
    s16 magnet_mode;
    u8 pad2DA[0x380 - 0x2DA];
    vu0_v4 r[3];
    u8 pad3B0[0x19E4 - 0x3B0];
    u8 state;
    u8 pad19E5[0x1A0C - 0x19E5];
    u8 tilt_disabled;
    u8 pad1A0D[0x23A0 - 0x1A0D];
    vu0_v4 camera_pos;
    u8 pad23B0[0x23C0 - 0x23B0];
    vu0_v4 forward;
    u8 pad23D0[0x2524 - 0x23D0];
    struct Moby *moby;
    u8 pad2528[0x2534 - 0x2528];
    ThrowSolvePadView *unk_2534;
} ThrowSolveHeroView;

typedef struct {
    u8 pad0[0x10];
    vu0_v4 pos;
    u8 pad20[0xC0 - 0x20];
    vu0_v4 r[3];
} ThrowSolveBasisSource;

extern u8 hero_value_decode_table[];
extern f32 vec3_dot(void *, void *);
extern void vec_set_length(void *, void *, f32);
extern void vec3_cross(void *, void *, void *);
extern f32 fast_sin(f32);
extern f32 fast_cos(f32);
extern void front_mat3_from_quat(void *quat, void *matrix);
extern void matrix_multiply(void *, void *, void *);
extern f32 vec_length(void *);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern f32 quad_ease_out(f32 f12);
extern void gravity_up_at_mp(void *, void *, s32);
extern s32 hero_pad_button_for_mp(s32, s32);

/* Computes the launch velocity of a thrown object. The aim point is the target moby, or a point
   between lo and hi away along the hero's aim; out gets a horizontal velocity of the given speed
   plus the vertical part that makes a ballistic arc under gravity reach that point. */
void throw_velocity_solve_mp(ThrowSolveHeroView *ratchet, vu0_v4 *velocity, vu0_v4 *origin, struct Moby *target_moby,
                       ThrowSolveBasisSource *basis, f32 min_range, f32 max_range, f32 speed, f32 gravity) {
    vu0_v4 flat;
    vu0_v4 v10;
    vu0_v4 up_dir;
    vu0_v4 aim_point;
    vu0_v4 to_aim;
    vu0_v4 v50;
    vu0_v4 v60;
    vu0_v4 v70;
    vu0_v4 v80;
    vu0_v4 vertical;
    ThrowSolveBasis mat;
    vu0_v4 quat;
    f32 range;
    f32 inv_time;
    f32 flight_time;
    f32 aim_height;

    if (basis != 0) {
        mat.pos = basis->pos;
        mat.r[0] = basis->r[0];
        mat.r[1] = basis->r[1];
        mat.r[2] = basis->r[2];
    } else {
        mat.pos = ratchet->moby->position;
        mat.r[0] = ratchet->r[0];
        mat.r[1] = ratchet->r[1];
        mat.r[2] = ratchet->r[2];
    }
    velocity->x = 1.0f;
    velocity->y = 0.0f;
    velocity->z = 0.0f;
    velocity->w = 0.0f;
    if (ratchet != 0 && ratchet->magnet_mode != 0) {
        vec_scale(&up_dir, &ratchet->moby->matrix[2], -1.0f);
    } else {
        gravity_up_at_mp(&mat, &up_dir, 0);
    }
    range = max_range;
    if (target_moby == 0) {
        {
        u8 *q;
        u32 x;
        long t;

        /* The byte at +0x19E4 is stored scrambled through a table; when it decodes to 1 the
           hero's virtual at +0x34 is called with 0x1D. */
        q = &ratchet->state;
        t = *q;
        if (t == 0) {
            x = 0;
        } else {
            u8 *b;
            s32 n, kk, mm, i;

            n = *q;
            kk = ((u32)q - n) & 7;
            mm = n + 1;
            b = (u8 *)&quat;
            for (i = 0; i < 40; i += 5) {
                *b++ = hero_value_decode_table[mm + ((kk + i) & 7) * 255];
            }
            ((u32 *)&quat)[0] ^= (u32)q;
            ((u32 *)&quat)[1] ^= ((u32 *)&quat)[0];
            x = ((u32 *)&quat)[1];
        }
        if ((x ^ 1) == 0) {
            (((struct GuberVtable *) ratchet->vt)->set_state)(ratchet, 0x1D, 0, 0, 1);
        }
        }
        if ((ratchet->unk_2534->unk_1A0 & hero_pad_button_for_mp(4, 0)) && ratchet->tilt_disabled == 0) {
            vu0_v4 axis;
            vu0_v4 up;
            vu0_v4 xf[3];
            vu0_v4 rot[3];
            vu0_v4 p;
            f32 h;
            f32 c;
            f32 nd;
            f32 t;

            vec_set_length(&up, &ratchet->forward, 1.0f);
            c = vec3_dot(&up, &up_dir);
            if (c < -0.933f) {
                goto clamp;
            }
            vec_scale(&v10, &up_dir, c);
            vec_sub_ab(&flat, &up, &v10);
            vec_set_length(&flat, &flat, 1.0f);
            vec3_cross(&axis, &up, &flat);
            h = vec3_dot(&up, &flat) * 0.5f;
            vec_scale(&quat, &axis, fast_sin(h));
            quat.w = fast_cos(h);
            front_mat3_from_quat(&quat, rot);
            matrix_multiply(xf, rot, &ratchet->forward);
            nd = -vec3_dot(&mat.pos, &up_dir);
            vec_set_length(&p, &ratchet->forward, 1.0f);
            t = vec3_dot(&up_dir, &p);
            if (0.0f < t) {
                vec_scale(&p, &p, (vec3_dot(&up_dir, &ratchet->camera_pos) + nd) / t);
                vec_sub_ba(&p, &ratchet->camera_pos, &p);
                vec_sub_ba(&p, &p, &ratchet->camera_pos);
                vec_scale(&v10, &up_dir, vec3_dot(&p, &up_dir));
                vec_sub_ab(&flat, &p, &v10);
                range = vec_length(&flat);
                if (max_range < range) {
                    range = max_range;
                } else if (range < min_range) {
                    range = min_range;
                }
            } else {
                range = max_range;
            }
            range = max_range * quad_ease_out(range / max_range);
            vec_rotate_by_matrix(velocity, velocity, xf);
        } else {
            if (vec3_dot(&mat.r[0], &up_dir) < -0.933f) {
            clamp:
                velocity->z = 0.90203f;
                velocity->x = sqrt_asm(1.0f - 0.90203f * 0.90203f);
                vec_rotate_by_matrix(velocity, velocity, ratchet->unk_20);
            } else {
                vec_rotate_by_matrix(velocity, velocity, &mat.r[0]);
            }
        }
        vec_set_length(velocity, velocity, range);
        vec_add_ba(&aim_point, velocity, &mat.pos);
    } else {
        aim_point = target_moby->position;
    }
    vec_sub_ab(&to_aim, &aim_point, origin);
    vec_scale(&v10, &up_dir, vec3_dot(&to_aim, &up_dir));
    vec_sub_ba(&flat, &to_aim, &v10);
    vec_set_length(velocity, &flat, speed);
    flight_time = vec_length(&flat) / speed;
    inv_time = 1.0f / flight_time;
    vec_scale(&v60, &up_dir, vec3_dot(origin, &up_dir));
    aim_height = vec3_dot(&aim_point, &up_dir);
    vec_scale(&v70, &up_dir, aim_height);
    vec_scale(&v80, &up_dir, gravity * (flight_time * flight_time) * 0.5f);
    vec_sub_ba(&vertical, &v60, &v70);
    vec_add_ba(&vertical, &vertical, &v80);
    vec_scale(&vertical, &vertical, -1.0f);
    vec_scale(&v50, &vertical, inv_time);
    vec_add_ab(velocity, velocity, &v50);
}
/* localdecomp:end func_L39_005FE6A0 */
