#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_07.h"
#include "names/us/levels/shared.h"
#include "pvars/annihilation_nation.h"
#include "structs/annihilation_nation_records.h"
#include "structs/moby.h"

extern void arena_l07_hover_enemy_reset(void *);

/* localdecomp:start func_L07_003BADB0 */
extern u8 D_L07_001E1EC0_003BADB0[];
extern u8 D_L07_001D66B0_003BADB0[] __attribute__((section(".sdata")));
extern s32 D_L07_001DEF40_003BADB0;
__asm__(".extern D_L07_001DEF40_003BADB0, 16");
extern f32 vec_distance_squared(void *, void *);
extern void moby_ground_probe(void *);
extern struct MobyHit *damage_queue_get(void *, s32, s32);
extern s32 enemy_take_hit_us(void *, void *, s32, s32, s32);
extern f32 vec3_dot_us(void *, void *);
extern f32 vec_length_xy_us(void *);
extern f32 fast_atan2_us(f32, f32);
extern void dir_from_angles_us(void *, f32, f32, f32);
extern void arena_l07_hover_enemy_set_state_us(void *, s32);
extern s32 func_L01_0032FE90_003BADB0(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void crate_debris_spawn_us(void *, s32, void *, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32);
extern void moby_killed_us(void *, s32, s32);
extern s32 enemy_infection_update_us(void *, void *, s32);
extern void enemy_roster_add(void *, s32);
extern void enemy_find_target(void *, s32, s32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32);

/* Handles the hovering enemy's hits, death, infection and target search each frame. A killing hit
   with a knockback direction sends it flying (state 14); otherwise it explodes at once. */
void arena_hover_enemy_common_update_us(struct Moby *o) {
    struct ArenaHoverEnemyVars *s = o->pvar;
    struct MobyHit *u;
    u8 *v;
    f32 pitch;
    f32 yaw;
    s32 ia;
    f32 fa;

    if (o->in_view != 0) {
        if (vec_distance_squared(D_L07_001E1EC0_003BADB0, &o->position) < 576.0f) {
            moby_ground_probe(o);
            o->shadow_range = 0x16;
        }
    }
    u = damage_queue_get(o, 0x10000, 0);
    if (enemy_take_hit_us(o, &s->reaction, 0, 0, 0) != 0) {
        if (u != 0) {
            v = &u->momentum.x;
            if (0.0f < vec3_dot_us(v, v)) {
                pitch = -fast_atan2_us(vec_length_xy_us(v), u->momentum.z);
                if (pitch > DEG_TO_RAD(20.0f)) {
                    pitch = DEG_TO_RAD(20.0f);
                } else if (pitch < 0.0f) {
                    pitch = 0.0f;
                }
                yaw = fast_atan2_us(u->momentum.x, u->momentum.y);
                dir_from_angles_us(&s->walker.velocity, 1.0f, yaw, pitch);
                arena_l07_hover_enemy_set_state_us(o, 0xE);
                return;
            }
        }
        func_L01_0032FE90_003BADB0(&o->position, 0, 5, 10, 10, 3, 20, 0, 0.3f, 0.0f, 0.0f, 2.0f,
                          0, 0, 0, 0, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF,
                          0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
        crate_debris_spawn_us(o, 0x1F, D_L07_001D66B0_003BADB0, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
        moby_killed_us(o, 0, 3);
        arena_l07_hover_enemy_reset(o);
        return;
    }
    if (s->damage.swallowed != 0 || s->damage.sucked_in != 0 || s->damage.life_state == 2) {
        moby_killed_us(o, 0, 3);
        arena_l07_hover_enemy_reset(o);
        return;
    }
    enemy_infection_update_us(o, &s->damage, 0);
    if (s->damage.infected != 0) {
        enemy_roster_add(o, 5);
        if ((D_L07_001DEF40_003BADB0 & 0xF) == (((s32)o >> 8) & 0xF)) {
            ia = o->state >= 7 ? s->unk_288 : s->unk_280;
            fa = o->state >= 7 ? s->unk_28C : s->unk_284;
            enemy_find_target(o, ia, 0, 0, 0, 0, 3, 0, 0, 0, fa, 10.0f, 1.0f);
        }
    } else {
        enemy_roster_add(o, 3);
        if ((D_L07_001DEF40_003BADB0 & 0xF) == (((s32)o >> 8) & 0xF)) {
            ia = o->state >= 7 ? s->unk_288 : s->unk_280;
            fa = o->state >= 7 ? s->unk_28C : s->unk_284;
            enemy_find_target(o, ia, 0, 0, 0, 0, 1, 0, 0, 0, fa, 10.0f, 1.0f);
        }
    }
    if (o->in_view != 0) {
        if (vec_distance_squared(D_L07_001E1EC0_003BADB0, &o->position) < 576.0f) {
            moby_ground_probe(o);
            o->shadow_range = 0x16;
        }
    }
}
/* localdecomp:end func_L07_003BADB0 */
