#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_07.h"
#include "names/us/levels/shared.h"
#include "pvars/annihilation_nation.h"
#include "structs/annihilation_nation_records.h"
#include "structs/moby.h"

/* localdecomp:start func_L07_003BA2B8 */
#include "vu0.h"


extern u8 *D_L07_001DF41C_003BA2B8;
__asm__(".extern D_L07_001DF41C_003BA2B8, 16");
extern u8 *D_L07_001ECC80_003BA2B8[];
extern u8 *D_L07_0021D2C0_003BA2B8[];
extern u8 D_L07_001D66B0_003BA2B8[8];

extern void arena_l07_hover_enemy_init_us(void *);
extern void arena_hover_enemy_common_update_us(void *);
extern s32 arena_hover_enemy_may_engage(void *);
extern void arena_hover_enemy_start_patrol(void *);
extern void arena_hover_enemy_bob_us(void *);
extern void arena_hover_enemy_remove_bob(void *);
extern void arena_hover_enemy_apply_bob_us(void *);
extern void arena_hover_enemy_engage(void *);
extern void arena_l07_hover_enemy_set_state_us(void *, s32);
extern void arena_hover_enemy_joint_damage(void *);
extern void arena_hover_enemy_disengage(void *);
extern void arena_l07_hover_enemy_reset(void *);
extern s32 moby_state_entered(void *);
extern s32 timer_tick_short_us(void *);
extern void moby_set_state(void *, s32, s32);
extern void vec_set_length_us(void *, void *, f32);
extern s32 ball_damage_us(void *, s32, f32, void *, void *);
extern f32 fast_atan2_us(f32, f32);
extern void teleport_fade_start(void *, void *, void *, s32, s32, s32, s32, s32, s32, s32);
extern void walker_set_spline_index(void *, s32, s32, s32);
extern void walker_follow_spline_index(void *, s32);
extern s32 path_nearest_point(void *, void *, u8);
extern s32 walker_follow_path_by_index(void *, s32);
extern f32 rand_range_us(f32, f32);
extern s32 walker_step_facing_point(void *, void *);
extern f32 dist2_xy(void *, void *);
extern f32 angle_add_us(f32, f32);
extern s32 coll_sphere_push(void *, s32, u8 *, f32);
extern void func_L01_0032FE90_003BA2B8(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void crate_debris_spawn_us(void *, s32, void *, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32);
extern void moby_killed_us(void *, s32, s32);
extern s32 moby_play_sound_us(s32, s32, void *);

/* Per-frame update of the hovering arena enemy (class 0x19D2 and its variants): setup, damage,
   then states for spawning, following paths, approaching, winding up an attack and exploding on
   death. */
void arena_l07_hover_enemy_update_us(struct Moby *m) {
    struct ArenaHoverEnemyVars *v;
    vu0_v4 tmp;
    vu0_v4 b;

    if (m->state == 0) {
        arena_l07_hover_enemy_init_us(m);
    }
    arena_hover_enemy_common_update_us(m);
    v = m->pvar;
    switch (m->state) {
    case 1:
        break;
    case 2:
        if (moby_state_entered(m)) {
            v->timer = v->timer2;
        }
        if (arena_hover_enemy_may_engage(m)) {
            if (timer_tick_short_us(&v->timer)) {
                moby_set_state(m, 3, -1);
            }
        }
        break;
    case 3: {
        u8 *e;
        s32 n;
        s32 i;
        s32 ok;
        e = D_L07_001DF41C_003BA2B8 + (v->moby_index2 << 8);
        vec_set_length_us(&tmp, e + 0xE0, 0.8f);
        vec_add_ab(&tmp, e + 0x10, &tmp);
        n = ball_damage_us(&tmp, 1, 0.8f, m, 0);
        ok = 1;
        for (i = 0; i < n; i++) {
            s16 c = ((struct Moby *)D_L07_001ECC80_003BA2B8[i])->oclass;
            if (c == 0x1A85 || c == 0x19D2 || c == 0x1D88) {
                ok = 0;
                break;
            }
        }
        if (ok) {
            qzero(&b);
            b.z = fast_atan2_us(v->target_info.position.x - m->position.x, v->target_info.position.y - m->position.y);
            teleport_fade_start(m, &tmp, &b, 0, 2, 3, 0x2D, 0x2D, 0xFF8040, 0x8F1010);
            m->collision = m->pclass->collision;
            arena_hover_enemy_start_patrol(m);
        }
        break;
    }
    case 4:
        arena_hover_enemy_bob_us(m);
        if (arena_hover_enemy_may_engage(m)) {
            arena_hover_enemy_engage(m);
        }
        break;
    case 5:
        if (moby_state_entered(m)) {
            struct ArenaHoverEnemyRecord *q = &v->walker.radius;
            q->unk_20 = v->unk_2A0 * 0.00027777778f;
            q->unk_24 = v->unk_2A0 * 0.00027777778f;
            q->unk_28 = v->unk_2A0 * NTSC_FRAME_TIME;
            walker_set_spline_index(m, v->spline_index, 1, -1);
        }
        arena_hover_enemy_remove_bob(m);
        walker_follow_spline_index(m, v->spline_index);
        arena_hover_enemy_apply_bob_us(m);
        if (arena_hover_enemy_may_engage(m)) {
            arena_hover_enemy_engage(m);
        }
        break;
    case 6:
        if (moby_state_entered(m)) {
            struct ArenaHoverEnemyRecord *q = &v->walker.radius;
            u8 *t;
            q->unk_20 = v->unk_2A4 * 0.00027777778f;
            q->unk_24 = v->unk_2A4 * 0.00027777778f;
            q->unk_28 = v->unk_2A4 * NTSC_FRAME_TIME;
            t = D_L07_0021D2C0_003BA2B8[v->path_index];
            q->unk_C4 = t;
            tmp = m->position;
            q->unk_C8 = path_nearest_point(&tmp, t, 1);
            q->unk_CA = 0;
        }
        if (arena_hover_enemy_may_engage(m)) {
            arena_hover_enemy_engage(m);
            break;
        }
        arena_hover_enemy_remove_bob(m);
        {
        s32 r = (u8)walker_follow_path_by_index(m, v->path_index);
        arena_hover_enemy_apply_bob_us(m);
        if (r) {
            arena_hover_enemy_start_patrol(m);
        }
        }
        break;
    case 8:
        if (moby_state_entered(m)) {
            v->timer = (rand_range_us(0.0f, 0.5f) + 1.0f) * 120.0f;
        }
        arena_hover_enemy_bob_us(m);
        if (arena_hover_enemy_may_engage(m)) {
            arena_l07_hover_enemy_set_state_us(m, 8);
        } else if (timer_tick_short_us(&v->timer)) {
            arena_hover_enemy_disengage(m);
        }
        break;
    case 9:
        if (moby_state_entered(m)) {
            struct ArenaHoverEnemyRecord *q = &v->walker.radius;
            u8 *t;
            q->unk_20 = v->unk_2A4 * 0.00027777778f;
            q->unk_24 = v->unk_2A4 * 0.00027777778f;
            q->unk_28 = v->unk_2A4 * NTSC_FRAME_TIME;
            t = D_L07_0021D2C0_003BA2B8[v->path_index];
            q->unk_C4 = t;
            tmp = m->position;
            q->unk_C8 = path_nearest_point(&tmp, t, 1);
            q->unk_CA = *(u16 *)t - 1;
        }
        if (!arena_hover_enemy_may_engage(m)) {
            arena_l07_hover_enemy_set_state_us(m, 8);
            break;
        }
        arena_hover_enemy_remove_bob(m);
        {
        s32 r = (u8)walker_follow_path_by_index(m, v->path_index);
        arena_hover_enemy_apply_bob_us(m);
        if (r) {
            arena_l07_hover_enemy_set_state_us(m, 0xA);
        }
        }
        break;
    case 10:
        if (moby_state_entered(m)) {
            struct ArenaHoverEnemyRecord *q = &v->walker.radius;
            q->unk_20 = NTSC_FRAME_TIME;
            q->unk_28 = 0.5f;
            q->unk_24 = NTSC_FRAME_TIME;
        }
        vec_sub_ba(&tmp, &m->position, &v->target_info.position);
        tmp.z = 0.0f;
        vec_set_length_us(&tmp, &tmp, 3.0f);
        vec_add_ba(&tmp, &v->target_info.position, &tmp);
        arena_hover_enemy_remove_bob(m);
        {
        s32 r = walker_step_facing_point(m, &tmp);
        arena_hover_enemy_apply_bob_us(m);
        if (r & 0x80) {
            arena_l07_hover_enemy_set_state_us(m, 0xB);
        }
        }
        break;
    case 11:
        m->rotation.x *= 0.97f;
        m->rotation.y *= 0.97f;
        if (m->anim_flags & 2) {
            arena_l07_hover_enemy_set_state_us(m, 0xC);
        }
        break;
    case 12:
        if (moby_state_entered(m)) {
            m->anim_speed = 0.0f;
        }
        m->anim_speed += 0.02f;
        m->rotation.x *= 0.97f;
        m->rotation.y *= 0.97f;
        if (m->anim_speed >= 1.0f) {
            m->anim_speed = 1.0f;
            arena_l07_hover_enemy_set_state_us(m, 0xD);
        }
        break;
    case 13:
        if (moby_state_entered(m)) {
            struct ArenaHoverEnemyRecord *q = &v->walker.radius;
            q->unk_20 = 0.0011111111f;
            q->unk_28 = 0.050000004f;
            q->unk_24 = 0.0011111111f;
        }
        m->rotation.x *= 0.97f;
        m->rotation.y *= 0.97f;
        walker_step_facing_point(m, &v->target_info.position);
        arena_hover_enemy_joint_damage(m);
        if (!arena_hover_enemy_may_engage(m)) {
            arena_hover_enemy_disengage(m);
        } else if (dist2_xy(&m->position, &v->target_info.position) > 144.0f) {
            arena_l07_hover_enemy_set_state_us(m, 0xA);
        }
        break;
    case 14: {
        u8 *pos;
        vu0_v4 *p;
        if (moby_state_entered(m)) {
            v->timer = 0x1E;
        }
        pos = &m->position;
        m->rotation.z = angle_add_us(m->rotation.z, DEG_TO_RAD(1440.0f) * NTSC_FRAME_TIME);
        p = &tmp;
        vec_add_ba(&m->position, &m->position, &v->walker.velocity);
        *(vu0_q *)p = *(vu0_q *)&m->position;
        tmp.z += 0.8f;
        if (timer_tick_short_us(&v->timer) || coll_sphere_push(p, 0, m, 0.9f)) {
            func_L01_0032FE90_003BA2B8(pos, 0, 5, 10, 10, 3, 0x14, 0, 0.3f, 0.0f, v->damage.damage2, 1.0f,
                              0, 0, 0, 0, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF,
                              0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            crate_debris_spawn_us(m, 0x1F, D_L07_001D66B0_003BA2B8, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, 0xB4, 0, 0, 0x23, 0, 3,
                              -1.0f, -1.0f, 1.0f, 1.0f);
            moby_killed_us(m, 0, 3);
            arena_l07_hover_enemy_reset(m);
            moby_play_sound_us(2, 0, m);
        }
        break;
    }
    }
}
/* localdecomp:end func_L07_003BA2B8 */
