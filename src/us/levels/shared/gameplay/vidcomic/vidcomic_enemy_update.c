#include "common.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L31_003480E0 (src/levels/shared/L31_003480E0.c) */
typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) V4_003480E0;
typedef struct {
    u8 pad0[0x44];
    u8 b44;
    u8 pad45[0x4B];
    V4_003480E0 move;
    u8 padA0[0x10];
    f32 fB0;
    f32 fB4;
    s32 fB8;
    s32 fBC;
    s32 fC0;
    f32 fC4;
    u8 fC8[4];
} VidcomicEnemyVars;
typedef struct {
    u8 pad0[0x10];
    V4_003480E0 pos;
    u8 state;
    u8 pad21[0x22];
    u8 b43;
    u8 pad44[4];
    f32 f48;
    u8 pad4C[0x14];
    u8 flags;
    u8 pad61[7];
    VidcomicEnemyVars *vars;
    u8 pad6C[0x28];
    u8 b94;
    u8 pad95;
    u16 h96;
    s32 f98;
    u8 pad9C[0x24];
    u8 fC0[0x30];
    u8 fF0[8];
    f32 fF8;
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
extern void func_0039FE80(s32, s32, void *);
extern void vidcomic_move_with_gravity(void *, void *, void *, f32, f32, f32, f32, f32, f32, f32, s32);
extern s32 anim_frame_reached_us(void *, f32);
extern void func_00388830(void *, void *, f32);
extern void vidcomic_ball_damage(void *, void *, s32, s32, s32, s32, f32, f32);
extern void moby_spawn_death_copy(void *, s32);
extern void light_release(void *);
extern void func_003BD360(void *);
extern s32 vidcomic_snap_to_ground(void *, void *, s32, f32);
extern void func_003BE4F0(void *, s32, s32, s32);
extern f32 func_00389380(f32, f32);
extern void func_00388BD0(void *, void *);
extern s32 vidcomic_is_facing_hero(void *, f32, f32, f32);
extern s32 vidcomic_target_on_level(void *, void *);
extern s32 func_0037E0F0(void *, s32, s32);
extern f32 vidcomic_enemy_patrol_x(void *);
extern f32 vidcomic_enemy_goal_x(void *);
extern void vidcomic_steer_towards_x(void *, f32, f32, f32, f32, f32, void *);
extern s32 hero_in_front_within(void *, f32, f32);
extern s32 moby_is_triggered(void *);
extern s32 point_in_shape_group(void *, s32);

void vidcomic_enemy_update_us(VidcomicEnemyMoby *m) {
    VidcomicEnemyVars *v = m->vars;

    if (m->state == 0) {
        vidcomic_enemy_init(m);
        vidcomic_l31_enemy_set_state_us(m, v->fB8 ? 0xA : 3);
    }
    vidcomic_enemy_upkeep(m);
    switch (m->state) {
    case 1:
        if (moby_state_entered(m)) {
            func_0039FE80(0, 0, m);
        }
        if (m->flags & 2) {
            vidcomic_l31_enemy_set_state_us(m, 8);
        }
        vidcomic_move_with_gravity(m, &m->pos, &v->move, D_L31_001DD084_003475D0, v->fB4, 0.0f, 0.0f, D_L31_001DD0C8_003475D0, 1.0f, 0.0f, 1);
        if (anim_frame_reached_us(m, D_L31_001DD04C_003475D0)) {
            V4_003480E0 d;
            vec_sub_ba(&d, hero_position_us, &m->pos);
            func_00388830(&d, &d, 1.0f);
            vidcomic_ball_damage(m, &d, 1, 2, 0, 0, (f32)v->b44, v->fC4);
        }
        break;
    case 0x42:
        if (moby_state_entered(m)) {
            moby_spawn_death_copy(m, -1);
            light_release(v->fC8);
            func_003BD360(m);
        }
        break;
    case 2:
        if (moby_state_entered(m)) {
            m->f98 = 0;
            vidcomic_move_with_gravity(m, &m->pos, &v->move, D_L31_001DD084_003475D0, v->fB4, 0.0f, 0.0f, D_L31_001DD0C8_003475D0, 0.0f, D_L31_001DD070_003475D0, 1);
        }
        vidcomic_move_with_gravity(m, &m->pos, &v->move, D_L31_001DD084_003475D0, v->fB4, 0.0f, 0.0f, D_L31_001DD0C8_003475D0, 0.0f, D_L31_001DD070_003475D0, 1);
        if (m->flags & 2) {
            vidcomic_l31_enemy_set_state_us(m, 0x42);
        }
        break;
    case 3:
        moby_state_entered(m);
        vidcomic_move_with_gravity(m, &m->pos, &v->move, D_L31_001DD084_003475D0, v->fB4, D_L31_001DD0C0_003475D0, D_L31_001DD0C4_003475D0, D_L31_001DD0C8_003475D0, 0.0f, D_L31_001DD0A8_003475D0, 1);
        if (vidcomic_snap_to_ground(m, &m->pos, 1, v->fB4)) {
            vidcomic_l31_enemy_set_state_us(m, 7);
        }
        break;
    case 4:
        moby_state_entered(m);
        vidcomic_move_with_gravity(m, &m->pos, &v->move, D_L31_001DD084_003475D0, v->fB4, 0.0f, 0.0f, D_L31_001DD0C8_003475D0, 1.0f, 0.0f, 1);
        if ((m->flags & 2) && m->b43 == 7) {
            func_003BE4F0(m, 1, 0, 1);
            m->h96 = 0;
        }
        if (m->b43 == 1 && m->h96 == 1) {
            m->fF8 = func_00389380(m->fF8, 3.1415927f);
            func_00388BD0(m->fC0, m->fF0);
        }
        if (anim_frame_reached_us(m, D_L31_001DD080_003475D0) && m->b43 == 1) {
            if (vidcomic_is_facing_hero(m, 3.1415927f, 0.0f, D_L31_001DD07C_003475D0) && vidcomic_target_on_level(m, hero_position_us)) {
                vidcomic_l31_enemy_set_state_us(m, 8);
            } else if (vidcomic_target_on_level(m, hero_position_us)) {
                vidcomic_l31_enemy_set_state_us(m, 4);
            } else if (func_0037E0F0(&m->pos, v->fC0, 0)) {
                vidcomic_l31_enemy_set_state_us(m, 6);
            } else {
                vidcomic_l31_enemy_set_state_us(m, 5);
            }
        }
        break;
    case 5:
        moby_state_entered(m);
        vidcomic_move_with_gravity(m, &m->pos, &v->move, D_L31_001DD084_003475D0, v->fB4, 0.0f, 0.0f, D_L31_001DD0C8_003475D0, 1.0f, 0.0f, 1);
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
            if (m->b94 == 8) {
                b = D_001A4C60_x[0];
            } else {
                b = vidcomic_enemy_patrol_x(m);
            }
            v->fB0 = b;
        }
        m->f48 = D_L31_001DD040_003475D0 * fabs_asm(v->move.x) / D_L31_001DD0C0_003475D0;
        if (!func_0037E0F0(&m->pos, v->fC0, 0)) {
            vidcomic_l31_enemy_set_state_us(m, 5);
        }
        if (!vidcomic_snap_to_ground(m, &m->pos, 1, v->fB4)) {
            vidcomic_l31_enemy_set_state_us(m, 3);
        }
        a = vidcomic_enemy_goal_x(m);
        vidcomic_steer_towards_x(m, a, D_L31_001DD044_003475D0, D_L31_001DD0C0_003475D0, D_L31_001DD0B8_003475D0, D_L31_001DD0BC_003475D0, &v->move);
        vidcomic_move_with_gravity(m, &m->pos, &v->move, D_L31_001DD084_003475D0, v->fB4, D_L31_001DD0C0_003475D0, D_L31_001DD0C4_003475D0, D_L31_001DD0C8_003475D0, 0.0f, D_L31_001DD0A8_003475D0, 1);
        if (fabs_asm(v->move.x) < D_L31_001DD0CC_003475D0 && m->b43 == 6 && a != v->fB0) {
            func_003BE4F0(m, 1, 0, D_L31_001DD03C_003475D0);
        }
        if (D_L31_001DD0CC_003475D0 <= fabs_asm(v->move.x) && m->b43 != 6) {
            func_003BE4F0(m, 6, 0, D_L31_001DD03C_003475D0);
        }
        if (m->b43 != 6) {
            m->f48 = 1.0f;
        }
        if (vidcomic_target_on_level(m, hero_position_us)) {
            if (vidcomic_is_facing_hero(m, 3.1415927f, 0.0f, D_L31_001DD07C_003475D0)) {
                vidcomic_l31_enemy_set_state_us(m, 8);
            } else {
                vidcomic_l31_enemy_set_state_us(m, 4);
            }
        }
        if (fabs_asm(v->fB0 - m->pos.x) < D_L31_001DD044_003475D0) {
            vidcomic_l31_enemy_set_state_us(m, 4);
        }
        break;
    }
    case 7:
        moby_state_entered(m);
        if (!vidcomic_snap_to_ground(m, &m->pos, 1, v->fB4)) {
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
        vidcomic_move_with_gravity(m, &m->pos, &v->move, D_L31_001DD084_003475D0, v->fB4, D_L31_001DD0C0_003475D0, D_L31_001DD0C4_003475D0, D_L31_001DD0C8_003475D0, 0.0f, D_L31_001DD0A8_003475D0, 1);
        m->f48 = D_L31_001DD040_003475D0 * fabs_asm(v->move.x) / D_L31_001DD0C0_003475D0;
        if (fabs_asm(v->move.x) < D_L31_001DD0CC_003475D0 && m->b43 == 6 && a != D_001A4C60_x[0]) {
            func_003BE4F0(m, 1, 0, D_L31_001DD03C_003475D0);
        }
        if (D_L31_001DD0CC_003475D0 <= fabs_asm(v->move.x) && m->b43 != 6) {
            func_003BE4F0(m, 6, 0, D_L31_001DD03C_003475D0);
        }
        if (m->b43 != 6) {
            m->f48 = 1.0f;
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
        if (!vidcomic_snap_to_ground(m, &m->pos, 1, v->fB4)) {
            vidcomic_l31_enemy_set_state_us(m, 3);
        }
        break;
    }
    case 9:
        if (moby_state_entered(m)) {
            vidcomic_move_with_gravity(m, &m->pos, &v->move, D_L31_001DD084_003475D0, v->fB4, 0.0f, 0.0f, D_L31_001DD0C8_003475D0, 0.0f, D_L31_001DD064_003475D0, 1);
        }
        vidcomic_move_with_gravity(m, &m->pos, &v->move, D_L31_001DD084_003475D0, v->fB4, 0.0f, 0.0f, D_L31_001DD0C8_003475D0, 0.0f, D_L31_001DD064_003475D0, 1);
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
        if (moby_is_triggered(m) || point_in_shape_group(hero_position_us, v->fBC)) {
            vidcomic_l31_enemy_set_state_us(m, 8);
        }
        vidcomic_move_with_gravity(m, &m->pos, &v->move, D_L31_001DD084_003475D0, v->fB4, 0.0f, 0.0f, D_L31_001DD0C8_003475D0, 1.0f, 0.0f, 1);
        break;
    }
}
/* localdecomp:end func_L31_003475D0 */
