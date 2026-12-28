#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_09.h"
#include "names/us/levels/shared.h"
#include "pvars/tyhrranosis.h"
#include "structs/moby.h"
#include "structs/tyhrranosis_records.h"

#include "vu0.h"
#include "vu0.h"
extern u8 *moby_array_base_tyhrranosis_us;
extern u8 camera_transform_tyhrranosis_us[];
extern u16 *moby_groups_tyhrranosis_us[];
extern s32 rand_below_us(s32);
extern s32 timer_tick_short_us(void *);
extern s32 moby_play_sound_us(s32, s32, void *);
extern void item_machine_request_item(u8 *a0, s32 a1);
extern s32 boss_common_update_us(struct Moby *);

/* localdecomp:start func_L09_003BA698 */
__asm__(".extern D_L09_001E011C, 16");
__asm__(".extern D_L09_001E2C00, 16");
extern s32 moby_group_last_index_tyhrranosis_us;
extern s32 boss_init_us(struct Moby *);
extern void camera_set_distance(s32, s32, f32, f32);
extern void camera_set_tilt(s32, f32);
extern void hud_l01_health_gauge_show(s32, s32, f32);
extern struct MobyHit *damage_queue_get(void *, s32, s32);
extern s32 enemy_take_hit_us(void *, void *, s32, s32, s32);
extern void boss_attach_weapon(struct Moby *);
extern f32 vec_distance_squared(void *, void *);
extern void moby_ground_probe(void *);
extern void joint_layer_drive(void *, void *, s32, f32, f32);

/* Work done every frame before the boss's own states: set-up, camera distance, health gauge,
   incoming hits, item machines and joint layer. A hit cannot take health below the current phase
   threshold in one go. Returns 1 on the set-up frame, else 0. */
s32 boss_common_update_us(struct Moby *a0) {
    struct BossVars *p;
    struct BossCommonBoss *e;
    u16 *q;
    u8 *t;
    u8 saved;
    if (boss_init_us(a0) != 0) {
        return 1;
    }
    p = a0->pvar;
    e = moby_array_base_tyhrranosis_us + (p->moby_index << 8);
    {
        struct CameraTransformTyhrranosi *g = camera_transform_tyhrranosis_us;
        if (g->boss != 0) {
            camera_set_distance(0, 0, 7.7f, 0.003f);
            camera_set_tilt(0, DEG_TO_RAD(4.33f));
        }
    }
    if (((u8)a0->mode_flags ^ 1) & 1) {
        hud_l01_health_gauge_show(9, 0, p->damage.health / (f32)p->damage.max_health);
        if (((u8)a0->mode_flags ^ 1) & 1) {
            struct MobyHit *m;
            saved = a0->prev_state;
            m = damage_queue_get(a0, -1, 0);
            if (m != 0) {
                f32 v = p->damage.health;
                f32 d = v - m->damage;
                f32 lim = (f32)p->damage.max_health * p->unk_D4C;
                if (d < lim) {
                    m->damage = v - lim + 1.0f;
                }
                if (rand_below_us(5) == 0) {
                    moby_play_sound_us(7, 0, a0);
                }
            }
            enemy_take_hit_us(a0, p->unk_D0, 0, 0, 0);
            if ((u8)(a0->prev_state - 0x16) < 2) {
                a0->prev_state = saved;
            }
        }
    }
    if (e != 0) {
        if (p->unk_D2C != 0) {
            boss_attach_weapon(a0);
        }
        e->light = a0->light;
    }
    if (p->damage.health > 0.0f) {
        if (timer_tick_short_us(&p->timer) != 0 || p->damage.health / 250.0f < (f32)p->unk_D43) {
            for (q = moby_groups_tyhrranosis_us[p->moby_group];
                 (p->moby_group & 0xFF) != 0xFF && p->moby_group <= moby_group_last_index_tyhrranosis_us && q != 0 &&
                 ((s16)q[-1] >= 0 || q == moby_groups_tyhrranosis_us[p->moby_group]);
                 q++) {
                t = moby_array_base_tyhrranosis_us + ((*q & 0x7FFF) << 8);
                if (t == 0) {
                    break;
                }
                item_machine_request_item(t, 0);
            }
            p->timer = 7200;
            if (p->damage.health / 250.0f < (f32)p->unk_D43) {
                p->unk_D43--;
            }
        }
    }
    if (a0->in_view != 0) {
        if (vec_distance_squared(camera_transform_tyhrranosis_us, &a0->position) < 4096.0f) {
            moby_ground_probe(a0);
            a0->shadow_range = 0x3C;
        }
    }
    joint_layer_drive(a0, &p->layer_B80, 1, 0.03f, 0.3f);
    return 0;
}
/* localdecomp:end func_L09_003BA698 */
