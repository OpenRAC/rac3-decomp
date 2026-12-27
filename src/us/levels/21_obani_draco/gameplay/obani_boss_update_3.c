#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_21.h"
#include "names/us/levels/shared.h"
#include "pvars/obani_draco.h"
#include "structs/moby.h"

/* localdecomp:start func_L21_003A80D0 */

typedef struct ObaniBossDamage {
    u8 pad00[0x20];
    s32 unk_20;
    u8 pad24[8];
    f32 unk_2C;
} ObaniBossDamage;

extern u8 story_flags_us[];
extern u8 camera_position_obani_draco_us[];
extern u8 obani_arena_center_us;
extern f32 D_L21_001DCF80;

extern void objectives_refresh_all_us(void);
extern f32 vec_distance_squared(void *, void *);
extern void moby_ground_probe(void *);
extern ObaniBossDamage *damage_queue_get(void *, s32, s32);
extern s32 rand_below_us(s32);
extern s32 rand_int_us(s32, s32);
extern void moby_set_state(void *, s32, s32);
extern s32 enemy_take_hit_us(void *, void *, s32, s32, s32);
extern s32 timer_tick_short_us(void *);
extern void enemy_roster_add(void *, s32);
extern void enemy_find_target(void *, s32, void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32);
extern void joint_layer_target_scale_by_flag_us(void *, void *, s32, s32, f32);

/* Updates an enemy moby each frame: advances a flag bit chain, tracks its health against the hit's
 * damage, picks a hurt state at random, tunes its eye colour bytes by health, applies
 * `enemy_take_hit_us`, and adds it to the enemy roster while alive. */
void obani_boss_upkeep_us(struct Moby *o) {
    struct ObaniBossUpkeepVars *s;
    ObaniBossDamage *t;
    s32 i;
    f32 d;
    f32 k;

    s = o->pvar;
    if ((*(unsigned long *)&o->guber & 0xFFFF00FF00000000UL) == 0) {
        for (i = 0; i < 7; i++) {
            if ((u32)i < 8 && ((story_flags_us[0xD5] >> i) & 1)) {
                u32 j;
                story_flags_us[0xD5] &= ~(1 << i);
                objectives_refresh_all_us();
                j = i + 1;
                if (j < 8) {
                    story_flags_us[0xD5] |= 1 << j;
                }
                objectives_refresh_all_us();
                break;
            }
        }
    }
    if (o->in_view != 0) {
        if (vec_distance_squared(camera_position_obani_draco_us, &o->position) < 1024.0f) {
            moby_ground_probe(o);
            o->shadow_range = 0x1E;
        }
    }
    t = damage_queue_get(o, -1, 0);
    if (t != 0) {
        f32 f3 = s->health;
        f32 diff = f3 - t->unk_2C;
        f32 scaled = (f32)(s->unk_34 * s->unk_304) * 0.01f;
        if (diff < scaled) {
            t->unk_2C = (f3 - scaled) + 1.0f;
        }
    }
    if (o->state == 0xD && t != 0) {
        if (rand_below_us(4) == 0) {
            o->hit = 0xFF;
            moby_set_state(o, rand_int_us(14, 15), -1);
        }
    }
    if (o->state != 0x17) {
        if (s->timer != 0) {
            s->unk_E1 = 0xFF;
            s->unk_E2 = 0xFF;
        } else {
            s->unk_E1 = 0x15;
            s->unk_E2 = 0x17;
        }
    }
    if (s->health <= 0.0f) {
        s->unk_E1 = 0x15;
        s->unk_E2 = 0x17;
    }
    if (o->state != 0x17 || s->health <= 0.0f) {
        enemy_take_hit_us(o, &s->unk_36[154], 0, 0, 0);
    }
    if (t != 0 && t->unk_20 != 0 && s->timer == 0) {
        s->timer = 0x5A;
    } else {
        timer_tick_short_us(&s->timer);
    }
    if ((*(unsigned long *)&o->update_dist & 0x104100000000UL) == 0x4100000000UL && o->collision == 0) {
    } else {
        if (0.0f < s->health) {
            enemy_roster_add(o, 3);
        }
    }
    enemy_find_target(o, -1, &obani_arena_center_us, 0, 0, 0, 2, 0, 0, 0, D_L21_001DCF80, 10.0f, 1.0f);
    if (o->state_time <= 0xFFFE) {
        o->state_time += 1;
    }
    joint_layer_target_scale_by_flag_us(o, &s->unk_E3[413], 5, 1, 2.5f);
}
/* localdecomp:end func_L21_003A80D0 */
