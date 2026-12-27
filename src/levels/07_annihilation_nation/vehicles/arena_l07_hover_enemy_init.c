#include "common.h"
#include "names/levels/data_07.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_07.h"
#include "names/levels/shared.h"
#include "pvars/annihilation_nation.h"
#include "structs/annihilation_nation_records.h"
#include "structs/moby.h"
#include "vu0.h"


/* declared by functions of L07_003BB360.c, which this file was cut from */

/* localdecomp:start func_L07_003BC4D8 */
extern void moby_set_class(void *, s32);
extern s32 arena_get_mode(void);
extern f32 annihilation_mode_scale(s32);
extern void moby_class_change(void *, s32, s32);
extern void arena_l07_hover_enemy_reset(void *);
/* localdecomp:start func_L07_003BC4D8 */
/* Sets up the hovering enemy: class 0x19D2, stats scaled by the challenge mode, saved spawn
   transform and walker tuning, then resets it. */
void arena_l07_hover_enemy_init(struct Moby *moby) {
    struct ArenaHoverEnemyVars *vars = moby->pvar;
    struct ArenaHoverEnemyStats *stats;
    struct ArenaHoverEnemyWalker *walker;
    struct ArenaHoverEnemyHitConfig *hit_config;
    s32 arena_mode;
    f32 scale;
    moby_set_class(moby, 0x19D2);
    stats = &vars->damage;
    arena_mode = arena_get_mode();
    scale = annihilation_mode_scale(arena_mode);
    stats->health = (s16)(vars->damage.max_health * scale);
    vars->damage.health = stats->health;
    stats->unk_14 = (u8)(vars->damage.damage * scale);
    stats->unk_15 = (u8)(vars->damage.damage2 * scale);
    stats->unk_16 = (u8)(vars->damage.damage3 * scale);
    if (arena_mode == 1 || arena_mode == 3) moby_class_change(moby, 0x1D88, 0x19D2);
    stats->unk_28 = 20;
    stats->unk_2A = 14;
    stats->unk_10 = 0.25f;
    stats->unk_09 = 0;
    vars->position = moby->position;
    vars->rotation = moby->rotation;
    hit_config = &vars->reaction;
    hit_config->unk_10 = 7;
    hit_config->unk_48 = 255;
    hit_config->unk_11 = 255;
    hit_config->unk_12 = 255;
    walker = &vars->walker.radius;
    vars->walker.radius = 0.8f;
    walker->unk_38 |= 0x404;
    walker->unk_04 = -0.3f;
    walker->unk_34 = 0.3f;
    walker->unk_2C = 0.003920000046491623f;
    walker->unk_B4 = 0.1256637126f;
    walker->unk_14 = 0.005026548635214567f;
    walker->unk_18 = 0.005026548635214567f;
    walker->unk_EC = 0;
    moby->lod_dist = 0;
    arena_l07_hover_enemy_reset(moby);
}
/* localdecomp:end func_L07_003BC4D8 */
/* localdecomp:end func_L07_003BC4D8 */

/* localdecomp:start func_L07_003BC6C0 */
extern u8 annihilation_camera[];
extern u8 zero_vector[] __attribute__((section(".sdata")));
extern s32 annihilation_frame_counter;
__asm__(".extern D_L07_001DEF40, 16");
extern f32 vec_distance_squared(void *, void *);
extern void moby_ground_probe(void *);
extern struct MobyHit *damage_queue_get(void *, s32, s32);
extern s32 enemy_take_hit(void *, void *, s32, s32, s32);
extern f32 vec3_dot(void *, void *);
extern f32 vec_length_xy(void *);
extern f32 fast_atan2(f32, f32);
extern void dir_from_angles(void *, f32, f32, f32);
extern void arena_l07_hover_enemy_set_state(void *, s32);
extern s32 explosion_spawn(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void crate_debris_spawn(void *, s32, void *, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32);
extern void moby_killed(void *, s32, s32);
extern s32 enemy_infection_update(void *, void *, s32);
extern void enemy_roster_add(void *, s32);
extern void enemy_find_target(void *, s32, s32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32);

/* Handles the hovering enemy's hits, death, infection and target search each frame. A killing
   hit with a knockback direction sends it flying (state 14); otherwise it explodes at once. */
void arena_hover_enemy_common_update(struct Moby *moby) {
    struct ArenaHoverEnemyVars *vars = moby->pvar;
    struct MobyHit *hit;
    u8 *push;
    f32 pitch;
    f32 yaw;
    s32 ia;
    f32 fa;

    if (moby->in_view != 0) {
        if (vec_distance_squared(annihilation_camera, &moby->position) < 576.0f) {
            moby_ground_probe(moby);
            moby->shadow_range = 0x16;
        }
    }
    hit = damage_queue_get(moby, 0x10000, 0);
    if (enemy_take_hit(moby, &vars->reaction, 0, 0, 0) != 0) {
        if (hit != 0) {
            push = &hit->momentum.x;
            if (0.0f < vec3_dot(push, push)) {
                pitch = -fast_atan2(vec_length_xy(push), hit->momentum.z);
                if (pitch > 0.34906584f) {
                    pitch = 0.34906584f;
                } else if (pitch < 0.0f) {
                    pitch = 0.0f;
                }
                yaw = fast_atan2(hit->momentum.x, hit->momentum.y);
                dir_from_angles(&vars->walker.velocity, 1.2f, yaw, pitch);
                arena_l07_hover_enemy_set_state(moby, 0xE);
                return;
            }
        }
        explosion_spawn(&moby->position, 0, 5, 10, 10, 3, 20, 0, 0.3f, 0.0f, 0.0f, 2.0f,
                          0, 0, 0, 0, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF,
                          0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
        crate_debris_spawn(moby, 0x1F, zero_vector, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
        moby_killed(moby, 0, 3);
        arena_l07_hover_enemy_reset(moby);
        return;
    }
    if (vars->damage.swallowed != 0 || vars->damage.sucked_in != 0 || vars->damage.life_state == 2) {
        moby_killed(moby, 0, 3);
        arena_l07_hover_enemy_reset(moby);
        return;
    }
    enemy_infection_update(moby, &vars->damage, 0);
    if (vars->damage.infected != 0) {
        enemy_roster_add(moby, 5);
        if ((annihilation_frame_counter & 0xF) == (((s32)moby >> 8) & 0xF)) {
            ia = moby->state >= 7 ? vars->unk_288 : vars->unk_280;
            fa = moby->state >= 7 ? vars->unk_28C : vars->unk_284;
            enemy_find_target(moby, ia, 0, 0, 0, 0, 3, 0, 0, 0, fa, 10.0f, 1.0f);
        }
    } else {
        enemy_roster_add(moby, 3);
        if ((annihilation_frame_counter & 0xF) == (((s32)moby >> 8) & 0xF)) {
            ia = moby->state >= 7 ? vars->unk_288 : vars->unk_280;
            fa = moby->state >= 7 ? vars->unk_28C : vars->unk_284;
            enemy_find_target(moby, ia, 0, 0, 0, 0, 1, 0, 0, 0, fa, 10.0f, 1.0f);
        }
    }
    if (moby->in_view != 0) {
        if (vec_distance_squared(annihilation_camera, &moby->position) < 576.0f) {
            moby_ground_probe(moby);
            moby->shadow_range = 0x16;
        }
    }
}
/* localdecomp:end func_L07_003BC6C0 */

/* localdecomp:start func_L07_003BCB10 */
extern void moby_anim_blend(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);

/* Sets the hovering enemy's state and starts the matching animation. */
void arena_l07_hover_enemy_set_state(void *moby, s32 state) {
    switch (state) {
    case 1: case 2: case 3: case 4: case 5:
    case 6: case 7: case 8: case 9: case 10:
        if (((struct Moby *) moby)->cur_seq != 0) moby_anim_blend(moby, 0, 0, 7);
        break;
    case 11:
        if (((struct Moby *) moby)->cur_seq != 1) moby_anim_blend(moby, 1, 0, 7);
        break;
    case 12:
        if (((struct Moby *) moby)->cur_seq != 3) moby_anim_blend(moby, 3, 0, 7);
        break;
    case 13: case 14:
        if (((struct Moby *) moby)->cur_seq != 3) moby_anim_blend(moby, 3, 0, 7);
        break;
    }
    moby_set_state(moby, state, -1);
}
/* localdecomp:end func_L07_003BCB10 */
