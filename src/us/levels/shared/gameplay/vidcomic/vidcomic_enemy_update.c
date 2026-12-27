#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"

typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) V4_003480E0;
typedef struct {
    u8 pad0[0x44];
    u8 damage;
    u8 pad45[0x4B];
    V4_003480E0 move;
    u8 padA0[0x10];
    f32 unk_B0;
    f32 gravity;
    s32 unk_B8;
    s32 zone;
    s32 cuboid_index;
    f32 radius;
    u8 light_handle[4];
} VidcomicEnemyVars;
typedef struct {
    u8 pad0[0x10];
    V4_003480E0 pos;
    u8 state;
    u8 pad21[0x22];
    u8 cur_seq;
    u8 pad44[4];
    f32 anim_speed;
    u8 pad4C[0x14];
    u8 flags;
    u8 pad61[7];
    VidcomicEnemyVars *vars;
    u8 pad6C[0x28];
    u8 prev_state;
    u8 pad95;
    u16 state_time;
    s32 collision;
    u8 pad9C[0x24];
    u8 matrix[0x30];
    u8 rotation[8];
    f32 angle;
} VidcomicEnemyMoby;

/* localdecomp:start func_L31_003475D0 */
#include "vu0.h"
/* Vidcomic 1 actor state machine (levels 31 and 36). States 6 and 8 read the hero's x as a float (D_001A4C60_x, another
 * spelling of `hero_position_us`) while `vidcomic_target_on_level` gets the position vector: two symbols, so gcse does not share one
 * %hi register across those states (retail rebuilds it there; s0 holds it in states 4, 7 and 9). */


extern f32 hero_position_us[];
extern f32 D_001A4C60_x[];
extern s32 D_L31_001DD03C_003475D0;
__asm__(".extern D_L31_001DD03C_003475D0, 4");
extern f32 D_L31_001DD040_003475D0;
__asm__(".extern D_L31_001DD040_003475D0, 4");
extern f32 D_L31_001DD044_003475D0;
__asm__(".extern D_L31_001DD044_003475D0, 4");
extern f32 D_L31_001DD04C_003475D0;
__asm__(".extern D_L31_001DD04C_003475D0, 4");
extern f32 D_L31_001DD054_003475D0;
__asm__(".extern D_L31_001DD054_003475D0, 4");
extern f32 D_L31_001DD058_003475D0;
__asm__(".extern D_L31_001DD058_003475D0, 4");
extern f32 D_L31_001DD064_003475D0;
__asm__(".extern D_L31_001DD064_003475D0, 4");
extern f32 D_L31_001DD070_003475D0;
__asm__(".extern D_L31_001DD070_003475D0, 4");
extern f32 D_L31_001DD07C_003475D0;
__asm__(".extern D_L31_001DD07C_003475D0, 4");
extern f32 D_L31_001DD080_003475D0;
__asm__(".extern D_L31_001DD080_003475D0, 4");
extern f32 D_L31_001DD084_003475D0;
__asm__(".extern D_L31_001DD084_003475D0, 4");
extern f32 D_L31_001DD0A8_003475D0;
__asm__(".extern D_L31_001DD0A8_003475D0, 4");
extern f32 D_L31_001DD0B8_003475D0;
__asm__(".extern D_L31_001DD0B8_003475D0, 4");
extern f32 D_L31_001DD0BC_003475D0;
__asm__(".extern D_L31_001DD0BC_003475D0, 4");
extern f32 D_L31_001DD0C0_003475D0;
__asm__(".extern D_L31_001DD0C0_003475D0, 4");
extern f32 D_L31_001DD0C4_003475D0;
__asm__(".extern D_L31_001DD0C4_003475D0, 4");
extern f32 D_L31_001DD0C8_003475D0;
__asm__(".extern D_L31_001DD0C8_003475D0, 4");
extern f32 D_L31_001DD0CC_003475D0;
__asm__(".extern D_L31_001DD0CC_003475D0, 4");

extern void vidcomic_enemy_init();
extern void vidcomic_l31_enemy_set_state_us(void *, s32);
extern void vidcomic_enemy_upkeep();
extern s32 moby_state_entered(void *);
extern void moby_play_sound_us(s32, s32, void *);
extern void vidcomic_move_with_gravity(void *, void *, void *, f32, f32, f32, f32, f32, f32, f32, s32);
extern s32 anim_frame_reached_us(void *, f32);
extern void vec_set_length_us(void *, void *, f32);
extern void vidcomic_ball_damage(void *, void *, s32, s32, s32, s32, f32, f32);
extern void moby_spawn_death_copy(void *, s32);
extern void light_release(void *);
extern void moby_remove_us(void *);
extern s32 vidcomic_snap_to_ground(void *, void *, s32, f32);
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern f32 angle_add_us(f32, f32);
extern void mat3_from_euler_vu0_us(void *, void *);
extern s32 vidcomic_is_facing_hero(void *, f32, f32, f32);
extern s32 vidcomic_target_on_level(void *, void *);
extern s32 point_in_cuboid_us(void *, s32, s32);
extern f32 vidcomic_enemy_patrol_x(void *);
extern f32 vidcomic_enemy_goal_x(void *);
extern void vidcomic_steer_towards_x(void *, f32, f32, f32, f32, f32, void *);
extern s32 hero_in_front_within(void *, f32, f32);
extern s32 moby_is_triggered(void *);
extern s32 point_in_shape_group(void *, s32);

/* State machine of a vid-comic enemy: it sleeps until triggered, falls and lands, waits, turns,
   patrols within its cuboid, chases the hero along x, attacks, reacts to hits and dies. */
void vidcomic_enemy_update_us(VidcomicEnemyMoby *m) {
    VidcomicEnemyVars *v = m->vars;

    if (m->state == 0) {
        vidcomic_enemy_init(m);
        vidcomic_l31_enemy_set_state_us(m, v->unk_B8 ? 0xA : 3);
    }
    vidcomic_enemy_upkeep(m);
    switch (m->state) {
    case 1:
        if (moby_state_entered(m)) {
            moby_play_sound_us(0, 0, m);
        }
        if (m->flags & 2) {
            vidcomic_l31_enemy_set_state_us(m, 8);
        }
        vidcomic_move_with_gravity(m, &m->pos, &v->move, D_L31_001DD084_003475D0, v->gravity, 0.0f, 0.0f, D_L31_001DD0C8_003475D0, 1.0f, 0.0f, 1);
        if (anim_frame_reached_us(m, D_L31_001DD04C_003475D0)) {
            V4_003480E0 d;
            vec_sub_ba(&d, hero_position_us, &m->pos);
            vec_set_length_us(&d, &d, 1.0f);
            vidcomic_ball_damage(m, &d, 1, 2, 0, 0, (f32)v->damage, v->radius);
        }
        break;
    case 0x42:
        if (moby_state_entered(m)) {
            moby_spawn_death_copy(m, -1);
            light_release(v->light_handle);
            moby_remove_us(m);
        }
        break;
    case 2:
        if (moby_state_entered(m)) {
            m->collision = 0;
            vidcomic_move_with_gravity(m, &m->pos, &v->move, D_L31_001DD084_003475D0, v->gravity, 0.0f, 0.0f, D_L31_001DD0C8_003475D0, 0.0f, D_L31_001DD070_003475D0, 1);
        }
        vidcomic_move_with_gravity(m, &m->pos, &v->move, D_L31_001DD084_003475D0, v->gravity, 0.0f, 0.0f, D_L31_001DD0C8_003475D0, 0.0f, D_L31_001DD070_003475D0, 1);
        if (m->flags & 2) {
            vidcomic_l31_enemy_set_state_us(m, 0x42);
        }
        break;
    case 3:
        moby_state_entered(m);
        vidcomic_move_with_gravity(m, &m->pos, &v->move, D_L31_001DD084_003475D0, v->gravity, D_L31_001DD0C0_003475D0, D_L31_001DD0C4_003475D0, D_L31_001DD0C8_003475D0, 0.0f, D_L31_001DD0A8_003475D0, 1);
        if (vidcomic_snap_to_ground(m, &m->pos, 1, v->gravity)) {
            vidcomic_l31_enemy_set_state_us(m, 7);
        }
        break;
    case 4:
        moby_state_entered(m);
        vidcomic_move_with_gravity(m, &m->pos, &v->move, D_L31_001DD084_003475D0, v->gravity, 0.0f, 0.0f, D_L31_001DD0C8_003475D0, 1.0f, 0.0f, 1);
        if ((m->flags & 2) && m->cur_seq == 7) {
            moby_anim_blend_us(m, 1, 0, 1);
            m->state_time = 0;
        }
        if (m->cur_seq == 1 && m->state_time == 1) {
            m->angle = angle_add_us(m->angle, 3.1415927f);
            mat3_from_euler_vu0_us(m->matrix, m->rotation);
        }
        if (anim_frame_reached_us(m, D_L31_001DD080_003475D0) && m->cur_seq == 1) {
            if (vidcomic_is_facing_hero(m, 3.1415927f, 0.0f, D_L31_001DD07C_003475D0) && vidcomic_target_on_level(m, hero_position_us)) {
                vidcomic_l31_enemy_set_state_us(m, 8);
            } else if (vidcomic_target_on_level(m, hero_position_us)) {
                vidcomic_l31_enemy_set_state_us(m, 4);
            } else if (point_in_cuboid_us(&m->pos, v->cuboid_index, 0)) {
                vidcomic_l31_enemy_set_state_us(m, 6);
            } else {
                vidcomic_l31_enemy_set_state_us(m, 5);
            }
        }
        break;
    case 5:
        moby_state_entered(m);
        vidcomic_move_with_gravity(m, &m->pos, &v->move, D_L31_001DD084_003475D0, v->gravity, 0.0f, 0.0f, D_L31_001DD0C8_003475D0, 1.0f, 0.0f, 1);
        if (vidcomic_is_facing_hero(m, 3.1415927f, 0.0f, D_L31_001DD07C_003475D0) && vidcomic_target_on_level(m, hero_position_us)) {
            vidcomic_l31_enemy_set_state_us(m, 8);
        }
        if (m->flags & 2) {
            vidcomic_l31_enemy_set_state_us(m, 4);
        }
        break;
    case 6: {
        f32 a;
        if (moby_state_entered(m)) {
            f32 b;
            if (m->prev_state == 8) {
                b = D_001A4C60_x[0];
            } else {
                b = vidcomic_enemy_patrol_x(m);
            }
            v->unk_B0 = b;
        }
        m->anim_speed = D_L31_001DD040_003475D0 * fabs_asm(v->move.x) / D_L31_001DD0C0_003475D0;
        if (!point_in_cuboid_us(&m->pos, v->cuboid_index, 0)) {
            vidcomic_l31_enemy_set_state_us(m, 5);
        }
        if (!vidcomic_snap_to_ground(m, &m->pos, 1, v->gravity)) {
            vidcomic_l31_enemy_set_state_us(m, 3);
        }
        a = vidcomic_enemy_goal_x(m);
        vidcomic_steer_towards_x(m, a, D_L31_001DD044_003475D0, D_L31_001DD0C0_003475D0, D_L31_001DD0B8_003475D0, D_L31_001DD0BC_003475D0, &v->move);
        vidcomic_move_with_gravity(m, &m->pos, &v->move, D_L31_001DD084_003475D0, v->gravity, D_L31_001DD0C0_003475D0, D_L31_001DD0C4_003475D0, D_L31_001DD0C8_003475D0, 0.0f, D_L31_001DD0A8_003475D0, 1);
        if (fabs_asm(v->move.x) < D_L31_001DD0CC_003475D0 && m->cur_seq == 6 && a != v->unk_B0) {
            moby_anim_blend_us(m, 1, 0, D_L31_001DD03C_003475D0);
        }
        if (D_L31_001DD0CC_003475D0 <= fabs_asm(v->move.x) && m->cur_seq != 6) {
            moby_anim_blend_us(m, 6, 0, D_L31_001DD03C_003475D0);
        }
        if (m->cur_seq != 6) {
            m->anim_speed = 1.0f;
        }
        if (vidcomic_target_on_level(m, hero_position_us)) {
            if (vidcomic_is_facing_hero(m, 3.1415927f, 0.0f, D_L31_001DD07C_003475D0)) {
                vidcomic_l31_enemy_set_state_us(m, 8);
            } else {
                vidcomic_l31_enemy_set_state_us(m, 4);
            }
        }
        if (fabs_asm(v->unk_B0 - m->pos.x) < D_L31_001DD044_003475D0) {
            vidcomic_l31_enemy_set_state_us(m, 4);
        }
        break;
    }
    case 7:
        moby_state_entered(m);
        if (!vidcomic_snap_to_ground(m, &m->pos, 1, v->gravity)) {
            vidcomic_l31_enemy_set_state_us(m, 3);
        }
        if (m->flags & 2) {
            if (vidcomic_is_facing_hero(m, 3.1415927f, 0.0f, D_L31_001DD07C_003475D0) && vidcomic_target_on_level(m, hero_position_us)) {
                vidcomic_l31_enemy_set_state_us(m, 8);
            } else if (!vidcomic_target_on_level(m, hero_position_us)) {
                vidcomic_l31_enemy_set_state_us(m, 6);
            } else {
                vidcomic_l31_enemy_set_state_us(m, 4);
            }
        }
        break;
    case 8: {
        f32 a;
        moby_state_entered(m);
        a = vidcomic_enemy_goal_x(m);
        vidcomic_steer_towards_x(m, a, D_L31_001DD044_003475D0, D_L31_001DD0C0_003475D0, D_L31_001DD0B8_003475D0, D_L31_001DD0BC_003475D0, &v->move);
        vidcomic_move_with_gravity(m, &m->pos, &v->move, D_L31_001DD084_003475D0, v->gravity, D_L31_001DD0C0_003475D0, D_L31_001DD0C4_003475D0, D_L31_001DD0C8_003475D0, 0.0f, D_L31_001DD0A8_003475D0, 1);
        m->anim_speed = D_L31_001DD040_003475D0 * fabs_asm(v->move.x) / D_L31_001DD0C0_003475D0;
        if (fabs_asm(v->move.x) < D_L31_001DD0CC_003475D0 && m->cur_seq == 6 && a != D_001A4C60_x[0]) {
            moby_anim_blend_us(m, 1, 0, D_L31_001DD03C_003475D0);
        }
        if (D_L31_001DD0CC_003475D0 <= fabs_asm(v->move.x) && m->cur_seq != 6) {
            moby_anim_blend_us(m, 6, 0, D_L31_001DD03C_003475D0);
        }
        if (m->cur_seq != 6) {
            m->anim_speed = 1.0f;
        }
        if (!vidcomic_is_facing_hero(m, 3.1415927f, 0.0f, D_L31_001DD07C_003475D0)) {
            vidcomic_l31_enemy_set_state_us(m, 4);
        }
        if (!vidcomic_target_on_level(m, hero_position_us)) {
            vidcomic_l31_enemy_set_state_us(m, 6);
        }
        if (hero_in_front_within(m, D_L31_001DD054_003475D0, D_L31_001DD058_003475D0)) {
            vidcomic_l31_enemy_set_state_us(m, 1);
        }
        if (!vidcomic_snap_to_ground(m, &m->pos, 1, v->gravity)) {
            vidcomic_l31_enemy_set_state_us(m, 3);
        }
        break;
    }
    case 9:
        if (moby_state_entered(m)) {
            vidcomic_move_with_gravity(m, &m->pos, &v->move, D_L31_001DD084_003475D0, v->gravity, 0.0f, 0.0f, D_L31_001DD0C8_003475D0, 0.0f, D_L31_001DD064_003475D0, 1);
        }
        vidcomic_move_with_gravity(m, &m->pos, &v->move, D_L31_001DD084_003475D0, v->gravity, 0.0f, 0.0f, D_L31_001DD0C8_003475D0, 0.0f, D_L31_001DD064_003475D0, 1);
        if (m->flags & 2) {
            if (vidcomic_is_facing_hero(m, 3.1415927f, 0.0f, D_L31_001DD07C_003475D0) && vidcomic_target_on_level(m, hero_position_us)) {
                vidcomic_l31_enemy_set_state_us(m, 8);
            } else if (!vidcomic_target_on_level(m, hero_position_us)) {
                vidcomic_l31_enemy_set_state_us(m, 6);
            } else {
                vidcomic_l31_enemy_set_state_us(m, 4);
            }
        }
        break;
    case 10:
        moby_state_entered(m);
        if (moby_is_triggered(m) || point_in_shape_group(hero_position_us, v->zone)) {
            vidcomic_l31_enemy_set_state_us(m, 8);
        }
        vidcomic_move_with_gravity(m, &m->pos, &v->move, D_L31_001DD084_003475D0, v->gravity, 0.0f, 0.0f, D_L31_001DD0C8_003475D0, 1.0f, 0.0f, 1);
        break;
    }
}
/* localdecomp:end func_L31_003475D0 */
