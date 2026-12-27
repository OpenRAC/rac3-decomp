#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "structs/shared_gameplay_records.h"
#include "vu0.h"
#include "structs/hero.h"
#include "structs/globals_camera.h"

/* localdecomp:start func_L01_003DAEA8 */
typedef struct {
    f32 pos[3];
    u8 *owner;
    vu0_q trail[4];
    vu0_q velocity;
    u8 *source;
    f32 zoff;
    f32 unk_68, unk_6C, unk_70;
    u16 unk_74;
    u8 unk_76, unk_77;
    f32 angle;
    u8 unk_7C[4];
    vu0_q basis;
    vu0_q dir;
    s32 mark;
    s32 handle;
    s32 life1, life2;
    u8 unk_B0[0x0C];
    s32 extra;
} RynoMissileV2SpawnVars;


#include "structs/weapon.h"

extern struct Hero D_001A4BE0_003DAEA8;
extern struct CameraTransform D_L01_001E2A40_003DAEA8;
extern vu0_v4 coll_hit_point_us_l01;
extern s16 D_L01_001E01C0_003DAEA8[] __attribute__((section(".sdata")));
extern struct WeaponRow D_L01_002C5640_003DAEA8[];
extern u8 item_weapon_rows_us[];
extern f32 rand_range_us(f32, f32);
extern void vec_scale_us(void *, void *, f32);
extern void vec_set_length_us(void *, void *, f32);
extern s32 coll_line_us(void *, void *, s32, void *, s32);
extern void vec3_cross_us(void *, void *, void *);

typedef struct {
    /* 0x00 */ u8 pad_00[0x8];
    /* 0x08 */ f32 unk_08;
} RynoMissileV2SpawnOrigin;


/*
 * Spawns the RY3NO's V2 missile (class 0x1DCE) at the given origin and returns it, or 0. The 60 Hz
 * game stores the two random lifetimes directly.
 */
struct Moby *ryno_missile_v2_spawn_us(struct RynoMissileV2Owner *owner, RynoMissileV2SpawnOrigin *origin, u8 *source, u8 *dir, u8 *vel, s32 extra, f32 zoff) {
    extern struct Moby *moby_spawn_us(s32, s32);
    extern s32 rand_int_us(s32, s32);
    extern f32 rand_angle_us(void);
    extern f32 rand_range_signed_us(f32, f32);
    extern void target_mark_draw(void *, void *, s32);
    extern void moby_update_bounds_us(struct Moby *);
    extern void append_unique_moby_index(struct Moby *, void *, s32);
    extern s32 projectile_curve_acquire(struct Moby *, s32, f32, f32, f32);
    extern void moby_sounds_stop(struct Moby *, s32);
    vu0_v4 target_pos;
    vu0_v4 start;
    vu0_v4 up_offset;
    vu0_v4 right_offset;
    vu0_v4 trace_end;
    vu0_v4 direction_to_end;
    struct Moby *m;
    RynoMissileV2SpawnVars *v;
    s32 i;
    f32 *src;
    u8 *right;
    u8 *up;
    u8 *forward;

    m = moby_spawn_us(0x1DCE, 0xC0);
    if (m != 0) {
        v = m->pvar;
        *(vu0_q *)&m->position = *(vu0_q *)origin;
        m->update_dist = 0xFF;
        m->draw_dist = 0xFF;
        m->in_view = 1;
        m->mode_flags |= 0x100;
        m->state = 0;
        v->mark = -1;
        v->life1 = rand_int_us(0, 30);
        v->life2 = rand_int_us(10, 60);
        v->extra = extra;
        if (source != 0) {
            target_mark_draw(&target_pos, source, 0);
            v->source = source;
        } else {
            qzero(&target_pos);
        }
        v->velocity = *(vu0_q *)vel;
        if (D_001A4BE0_003DAEA8.state == 0x1D) {
            right = m->matrix;
            up = &m->matrix[1];
            forward = &m->matrix[2];
            *(vu0_q *)right = *(vu0_q *)&D_L01_001E2A40_003DAEA8.shake;
            *(vu0_q *)up = *(vu0_q *)&D_L01_001E2A40_003DAEA8.unk_30;
            *(vu0_q *)forward = *(vu0_q *)&D_L01_001E2A40_003DAEA8.unk_40;
            m->position = *(vu0_v4 *)&D_L01_001E2A40_003DAEA8.pos;
            vec_scale_us(&start, &*(vu0_v4 *)&D_L01_001E2A40_003DAEA8.unk_40, -0.2f);
            vec_add_ba(&m->position, &m->position, &start);
            vec_scale_us(&up_offset, &*(vu0_v4 *)&D_L01_001E2A40_003DAEA8.unk_30, -0.25f);
            vec_add_ba(&m->position, &m->position, &up_offset);
            vec_scale_us(&right_offset, &*(vu0_v4 *)&D_L01_001E2A40_003DAEA8.shake, 0.0f);
            vec_add_ab(&m->position, &m->position, &right_offset);
            if (source) {
                vec_sub_ab(right, &target_pos, &m->position);
                vec_set_length_us(right, right, 1.0f);
                vec3_cross_us(up, right, &D_001A4BE0_003DAEA8.body_moby->matrix[2]);
                vec_set_length_us(up, up, 1.0f);
                vec3_cross_us(forward, up, right);
            } else {
                vec_scale_us(&trace_end, &*(vu0_v4 *)&D_L01_001E2A40_003DAEA8.shake, 30.0f);
                vec_add_ab(&trace_end, &*(vu0_v4 *)&D_L01_001E2A40_003DAEA8.pos, &trace_end);
                if (coll_line_us(&*(vu0_v4 *)&D_L01_001E2A40_003DAEA8.pos, &trace_end, 0, D_001A4BE0_003DAEA8.body_moby, 0)) {
                    trace_end = coll_hit_point_us_l01;
                }
                vec_sub_ab(&direction_to_end, &trace_end, &m->position);
                vec_set_length_us(right, &direction_to_end, 1.0f);
                vec3_cross_us(up, right, &D_001A4BE0_003DAEA8.body_moby->matrix[2]);
                vec_set_length_us(up, up, 1.0f);
                vec3_cross_us(forward, up, right);
            }
        } else if (D_001A4BE0_003DAEA8.gun_points_up == 1) {
            vec_set_length_us(m->matrix, &owner->unk_D0, -1.0f);
            vec_scale_us(&m->matrix[1], &owner->unk_C0, -1.0f);
            m->matrix[2] = owner->unk_E0;
        } else if (D_001A4BE0_003DAEA8.look_cam_mode == 1 && source == 0) {
            *(vu0_q *)&m->matrix[0] = *(vu0_q *)&D_L01_001E2A40_003DAEA8.shake;
            *(vu0_q *)&m->matrix[1] = *(vu0_q *)&D_L01_001E2A40_003DAEA8.unk_30;
            m->matrix[2] = *(vu0_v4 *)&D_L01_001E2A40_003DAEA8.unk_40;
        } else if (source != 0) {
            u8 *x = m->matrix;
            u8 *y = &m->matrix[1];
            vec_sub_ab(x, &target_pos, &m->position);
            vec_set_length_us(x, x, 1.0f);
            vec3_cross_us(y, x, &D_001A4BE0_003DAEA8.body_moby->matrix[2]);
            vec_set_length_us(y, y, 1.0f);
            vec3_cross_us(&m->matrix[2], y, x);
        } else {
            m->matrix[0] = D_001A4BE0_003DAEA8.aim_matrix[3];
            vec3_cross_us(&m->matrix[1], m->matrix, &D_001A4BE0_003DAEA8.aim_matrix[2]);
            vec_set_length_us(&m->matrix[1], &m->matrix[1], 1.0f);
            vec3_cross_us(&m->matrix[2], &m->matrix[1], m->matrix);
        }
        m->matrix[0].w = m->matrix[1].w = m->matrix[2].w = 0.0f;

        v->owner = owner;
        v->unk_6C = rand_range_us(4.0f, 10.0f);
        v->unk_74 = 300;
        if (D_L01_002C5640_003DAEA8[item_weapon_rows_us[0x97]].level >= 4) {
            v->unk_74 = 120;
            v->unk_6C = rand_range_us(50.0f, 70.0f);
        }
        v->unk_70 = rand_range_signed_us(6.0f, 10.0f);
        v->unk_68 = D_L01_002C5640_003DAEA8[item_weapon_rows_us[0x97]].shot_speed * 0.016666668f * 0.8f;
        v->angle = rand_angle_us();
        v->unk_77 = 1;
        v->unk_76 = 1;
        v->basis = *(vu0_q *)&m->matrix[0];
        v->dir = *(vu0_q *)dir;
        for (i = 0; i < 4; i++) {
            v->trail[i] = *(vu0_q *)&m->position;
        }
        if (source != 0) {
            src = (f32 *)(source + 0x10);
            v->pos[0] = src[0];
            v->pos[1] = src[1];
            v->pos[2] = src[2] + zoff;
            v->zoff = zoff;
        }
        start = owner->unk_10;
        start.z = origin->unk_08;
        if (coll_line_us(&start, origin, 0, D_001A4BE0_003DAEA8.body_moby, 0) != 0) {
            m->class_byte = 1;
            m->position = coll_hit_point_us_l01;
        }
        moby_update_bounds_us(m);
        append_unique_moby_index(m, D_L01_001E01C0_003DAEA8, 0x1F);
        v->handle = projectile_curve_acquire(m, 0, 1.0f, 1.0f, 1.0f);
        m->scale = m->scale * 2.5f;
        m->collision = 0;
        m->mode_flags = (m->mode_flags | 0x41) & 0xEFFF;
        moby_sounds_stop(m, 1);
    }
    return m;
}
/* localdecomp:end func_L01_003DAEA8 */
