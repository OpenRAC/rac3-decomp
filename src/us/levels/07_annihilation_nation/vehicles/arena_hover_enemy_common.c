#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_07.h"
#include "names/us/levels/shared.h"
#include "pvars/annihilation_nation.h"
#include "structs/annihilation_nation_records.h"
#include "structs/moby.h"
#include "structs/vehicles_types.h"

/* localdecomp:start func_L07_003ACDC0 */
extern u8 D_L07_001D66B0_003ACDC0[] __attribute__((section(".sdata")));
extern u8 D_L07_001E1EC0_003ACDC0[];
extern struct MobyHit *damage_queue_get(void *, s32, s32);
extern s32 enemy_take_hit_us(void *, void *, s32, s32, s32);
extern void arena_record_damage(s32, f32, f32);
extern void crate_debris_spawn_us(void *, s32, void *, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32);
extern s32 func_L01_0032FE90_003ACDC0(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void enemy_group_kill(void *);
extern f32 vec3_dot_us(void *, void *);
extern f32 vec_length_xy_us(void *);
extern f32 fast_atan2_us(f32, f32);
extern void dir_from_angles_us(void *, f32, f32, f32);
extern void class_sound_play(s32, s32, void *, s32);
extern void arena_enemy_targeting_update(void *);
extern f32 vec_distance_squared(void *, void *);
extern void moby_ground_probe(void *);


void arena_hover_enemy_set_state_us(s32, s32);

/* Per-frame upkeep of the hovering enemy: on losing all health it is either flung along the hit's
   push (state 14) or explodes at once. In states 8 to 10 it sinks towards half a unit above the
   controller. */
void arena_hover_enemy_common_us(struct Moby *obj) {
    struct ArenaHoverEnemyL07Vars *p;
    struct MobyHit *t;
    f32 f;
    f32 g;
    f32 yaw;
    f32 lim;

    p = obj->pvar;
    if (obj->state == 1 || obj->state == 0xE) {
        return;
    }
    f = p->damage_record.health;
    t = damage_queue_get(obj, 0x10000, 0);
    if (enemy_take_hit_us(obj, &p->reaction, 0, 0, 0) != 0) {
        arena_record_damage(p->controller, f, p->damage_record.health);
    }
    if (p->ground_material == 1) {
        crate_debris_spawn_us(obj, 0x1F, D_L07_001D66B0_003ACDC0, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
        func_L01_0032FE90_003ACDC0(&obj->position, 0, 5, 10, 10, 3, 20, 0, 0.3f, 0.0f, 0.0f, 2.0f, 0, 0, 0, 0, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
        enemy_group_kill(obj);
    } else {
        if (p->damage_record.health <= 0.0f) {
            if (t != 0 && 0.0f < vec3_dot_us(&t->momentum, &t->momentum)) {
                g = -fast_atan2_us(vec_length_xy_us(&t->momentum), t->momentum.z);
                lim = DEG_TO_RAD(20.0f);
                if (lim < g) {
                    g = lim;
                } else if (g < 0.0f) {
                    g = 0.0f;
                }
                yaw = fast_atan2_us(t->momentum.x, t->momentum.y);
                dir_from_angles_us(&p->velocity, 1.0f, yaw, g);
                arena_hover_enemy_set_state_us((s32)obj, 0xE);
                return;
            }
            func_L01_0032FE90_003ACDC0(&obj->position, 0, 5, 10, 10, 3, 20, 0, 0.3f, 0.0f, 0.0f, 2.0f, 0, 0, 0, 0, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            class_sound_play(2, 0, obj, 0x19D2);
            enemy_group_kill(obj);
            return;
        }
        if (p->damage_record.swallowed != 0 || p->damage_record.sucked_in != 0 || p->damage_record.life_state == 2) {
            enemy_group_kill(obj);
            return;
        }
    }
    arena_enemy_targeting_update(obj);
    if ((u8)(obj->state - 8) < 3) {
        if (((ArenaHoverEnemyL07VarsController *)p->controller)->unk_18 + 0.5f < obj->position.z) {
            p->unk_280 = p->unk_280 + 0.0027222223579883575f;
            obj->position.z = obj->position.z - p->unk_280;
            if (obj->position.z < ((ArenaHoverEnemyL07VarsController *)p->controller)->unk_18 + 0.5f) {
                obj->position.z = ((ArenaHoverEnemyL07VarsController *)p->controller)->unk_18 + 0.5f;
            }
        } else {
            *(s32 *)&p->unk_280 = 0;
        }
    } else {
        *(s32 *)&p->unk_280 = 0;
    }
    if (obj->in_view != 0) {
        if (vec_distance_squared(D_L07_001E1EC0_003ACDC0, &obj->position) < 576.0f) {
            moby_ground_probe(obj);
            obj->shadow_range = 0x16;
        }
    }
}
/* localdecomp:end func_L07_003ACDC0 */
