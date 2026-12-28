#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_10.h"
#include "names/us/levels/shared.h"
#include "pvars/zeldrin_starport.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/zeldrin_starport_records.h"
#include "structs/sound.h"

/*
 * NTSC-U version of `armed_walker_common_update` in
 * src/levels/10_zeldrin_starport/movie/cutscene_burst_emitters_update.c. Constants changed from
 * PAL to NTSC-U: 0.02 -> 0.0166667; 8 -> 10; 0.01 -> 0.00833333; 12 -> 14.
 */
/* localdecomp:start func_L10_003B64E8 */
__asm__(".extern D_L10_001DE7A4, 4");
__asm__(".extern D_L10_001DE7A8, 4");
extern f32 armed_walker_stun_bob_amplitude_us;
extern f32 armed_walker_stun_bob_step_degrees_us;
extern u8 sound_slots_base_us[];
extern u8 D_L10_001D66B0_003B64E8[8];
extern s32 armed_walker_init_us(struct Moby *);
extern s32 moby_play_sound_us(s32, s32, void *);
extern void sound_stop_us(s32);
extern void moby_bob(void *, void *, void *, f32, f32, f32);
extern void moby_anim_blend_us(struct Moby *, s32, s32, s32);
extern void moby_point_position_us(void *, s32, void *);
extern f32 rand_angle_us(void);
extern void particle_spawn_ember_us(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
extern void mat3_from_euler_vu0_us(void *, void *);
extern void armed_walker_remove_weapon(void *, s32);
extern int moby_process_hit_us(struct Moby *, void *, s32);
extern void enemy_group_alert_same_class(void *);
extern s32 enemy_infection_update_us(void *, void *, s32);
extern void enemy_roster_add(void *, s32);
extern void enemy_find_target(void *, s32, s32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32);

/* Per-frame update for an enemy moby that tracks a target: starts or stops a looping sound, plays
 * an animation and emits two ember particles at joints 1 and 2 while active. Returns 1 when its
 * init helper reports done. */
s32 armed_walker_common_update_us(struct Moby *m) {
    struct ArmedWalkerVars *p = m->pvar;
    vu0_v4 a;
    vu0_v4 b;
    struct SoundSlot *e;
    s32 h;
    s32 t;

    if (m->state == 0 && armed_walker_init_us(m) != 0) {
        return 1;
    }
    if (p->unk_338 != 0 && m->behavior != 4) {
        {
            s32 k = p->sound_slot;
            if (k == -1 || (e = (struct SoundSlot *)(sound_slots_base_us + (k << 7)))->owner != &p->held_moby->bsphere || e->state == 0) {
                p->sound_slot = moby_play_sound_us(7, 4, &p->held_moby->bsphere);
            }
        }
        moby_bob(m, p->phase, p->offset, armed_walker_stun_bob_amplitude_us, armed_walker_stun_bob_step_degrees_us * DEG_TO_RAD(1.0f) * NTSC_FRAME_TIME, -1.0f);
        t = m->cur_seq;
        if (t != 0xE) {
            if (t != 0xD) {
                moby_anim_blend_us(m, 0xD, 0, 10);
            }
        }
        p->unk_171 = 0xFF;
        p->unk_172 = 0xFF;
        p->unk_1BC = 2.0f;
        p->unk_1B8 = 2.0f;
        moby_point_position_us(&p->held_moby->bsphere, 1, &a);
        moby_point_position_us(&p->held_moby->bsphere, 2, &b);
        particle_spawn_ember_us(&a, D_L10_001D66B0_003B64E8, 0xE, 0x40, 0x406080, (s32)rand_angle_us(), 73500.0f, 200.0f, 0.95f, 0.00833333377f, 0.0f);
        particle_spawn_ember_us(&b, D_L10_001D66B0_003B64E8, 0xE, 0x40, 0x406080, (s32)rand_angle_us(), 73500.0f, 200.0f, 0.95f, 0.00833333377f, 0.0f);
    } else {
        h = p->sound_slot;
        if (h != -1) {
            e = (struct SoundSlot *)(sound_slots_base_us + (h << 7));
            if (e->owner == m && e->state != 0) {
                sound_stop_us(h);
            }
        }
        p->unk_171 = 0x11;
        p->sound_slot = -1;
        p->unk_172 = 0x11;
        p->unk_1BC = 0.75f;
        p->unk_1B8 = 0.2f;
    }
    moby_point_position_us(m, 0, &p->held_moby->position);
    p->held_moby->rotation.x = m->rotation.x;
    p->held_moby->rotation.y = m->rotation.y;
    mat3_from_euler_vu0_us(p->held_moby->matrix, &p->held_moby->rotation);
    if (p->damage.life_state == 2) {
        armed_walker_remove_weapon(m, 0);
        return 1;
    }
    if (moby_process_hit_us(m, p->knock, 0) != 0) {
        enemy_group_alert_same_class(m);
    }
    enemy_infection_update_us(m, &p->damage, 0);
    if (p->damage.infected != 0) {
        if ((*(unsigned long *)&m->update_dist & ((unsigned long)0x8208 << 29)) != ((unsigned long)0x8200 << 23) || m->collision != 0) {
            if (0.0f < p->damage.health) {
                enemy_roster_add(m, 5);
            }
        }
        if (m->behavior == 0) {
            enemy_find_target(m, p->zone_2C0, 0, 0, 0, 0, 3, 0, 0, 0, p->scale_2C4, 10.0f, 1.0f);
        } else {
            enemy_find_target(m, p->zone_2C8, 0, 0, 0, 0, 3, 0, 0, 0, p->scale_2CC, 10.0f, 1.0f);
        }
    } else {
        if ((*(unsigned long *)&m->update_dist & ((unsigned long)0x8208 << 29)) != ((unsigned long)0x8200 << 23) || m->collision != 0) {
            if (0.0f < p->damage.health) {
                enemy_roster_add(m, 3);
            }
        }
        if (m->behavior == 0) {
            enemy_find_target(m, p->zone_2C0, 0, 0, 0, 0, 1, 0, 0, 0, p->scale_2C4, 10.0f, 1.0f);
        } else {
            enemy_find_target(m, p->zone_2C8, 0, 0, 0, 0, 1, 0, 0, 0, p->scale_2CC, 10.0f, 1.0f);
        }
    }
    return 0;
}
/* localdecomp:end func_L10_003B64E8 */
