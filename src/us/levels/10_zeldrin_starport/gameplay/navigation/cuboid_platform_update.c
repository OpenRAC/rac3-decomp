#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_10.h"
#include "names/us/levels/shared.h"
#include "pvars/zeldrin_starport.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "common.h"

extern u8 *cuboids_starport_us[] __attribute__((section(".sdata")));
#include "vu0.h"
#include "structs/zeldrin_starport_records.h"
#include "structs/sound.h"
#include "structs/cuboid.h"

/* localdecomp:start func_L10_00356EA0 */
extern struct Hero hero_us;
extern u8 sound_slots_base_us[];
extern u8 camera_shake_record_starport_us[];
extern s32 path_platform_hero_side(struct Moby *);
extern s32 moby_is_triggered(void *);
extern s32 moby_state_entered(void *);
extern s32 moby_group_count(s32, s32, s32);
extern s32 moby_play_sound_us(s32, s32, void *);
extern void sound_stop_us(s32);
extern f32 fast_cos_us(f32);
extern void moby_lerp_to_cuboid(void *, void *, void *, s32, f32);
extern s32 point_in_cuboid_us(void *, s32, s32);
extern void moby_record_motion_us(void *, void *, void *, void *);
extern void moby_set_state(void *, s32, s32);

/* Update for a platform that travels between its starting pose and the cuboid at pvars+0x90. It
   leaves when its triggered bit is set, when the hero is nearer the other end, or after he has
   stood on it for 10 frames, and it records its motion each frame so that riders are carried. The
   return trip from the far end also waits for the moby group at pvars+0xA4 to be empty the first
   time, and pauses while the hero is in the cuboid at pvars+0x98 below it. */
void cuboid_platform_update_us(struct Moby *m) {
    struct CuboidPlatformVars *v;
    vu0_v4 op;
    vu0_v4 orot;
    vu0_v4 d;
    s32 t;
    struct SoundSlot *e;
    s32 k;
    s32 r;
    u8 ok;

    op = *(vu0_v4 *)&m->position;
    orot = *(vu0_v4 *)&m->rotation;
    v = m->pvar;
    if (hero_us.ground_moby == m && hero_us.ground_frames >= 2 && hero_us.air_frames <= 0) {
        v->timer++;
    } else if (hero_us.ground_moby != m && v->timer != 0) {
        v->timer--;
    }
    if (v->timer > 10) {
        v->timer = 10;
    }
    switch (m->state) {
    case 0:
        if (v == 0) {
            moby_set_state(m, 6, -1);
            return;
        }
        if (v->cuboid == -1) {
            m->mode_flags |= 2;
            moby_set_state(m, 6, -1);
            return;
        }
        v->unk_A8 = 0;
        v->unk_6C |= 1;
        *(vu0_v4 *)&v->from_position = *(vu0_v4 *)&m->position;
        *(vu0_v4 *)&v->from_angles = *(vu0_v4 *)&m->rotation;
        v->unk_9E = 0;
        if (v->unk_9C != 0) {
            *(vu0_v4 *)&m->position = ((Cuboid *)cuboids_starport_us[0])[v->cuboid].position;
            *(vu0_v4 *)&m->rotation = ((Cuboid *)cuboids_starport_us[0])[v->cuboid].angles;
            v->from_angles.w = 1.0f;
            moby_set_state(m, 3, -1);
        } else {
            v->from_angles.w = 0.0f;
            moby_set_state(m, 1, -1);
        }
        break;
    case 1:
        ok = path_platform_hero_side(m) == 0;
        if (v->unk_9E == 0 && (moby_is_triggered(m) != 0 || ok != 0 || v->timer >= 10)) {
            v->unk_9E = 1;
            moby_set_state(m, 2, -1);
            break;
        }
        if (moby_is_triggered(m) == 0 && v->timer == 0) {
            v->unk_9E = 0;
        }
        break;
    case 2:
        if (moby_state_entered(m) != 0) {
            if (v->unk_AA != 0) {
                v->sound_slot = moby_play_sound_us(v->unk_A9, 4, m);
            } else {
                moby_play_sound_us(v->unk_A9, 0, m);
            }
        }
        v->from_angles.w += 1.0f / v->unk_94;
        if (1.0f < v->from_angles.w) {
            v->from_angles.w = 1.0f;
        }
        moby_lerp_to_cuboid(m, &v->from_position, &v->from_angles, v->cuboid, (1.0f - fast_cos_us(v->from_angles.w * 3.1415927f)) * 0.5f);
        if (1.0f <= v->from_angles.w) {
            if (v->unk_AA != 0) {
                k = v->sound_slot;
                if (k != -1) {
                    e = sound_slots_base_us + (k << 7);
                    if (e->owner == m && e->state != 0) {
                        sound_stop_us(k);
                    }
                }
                v->sound_slot = -1;
            }
            v->from_angles.w = 1.0f;
            if (v->unk_9D != 0) {
                moby_set_state(m, 5, -1);
            } else {
                moby_set_state(m, 3, -1);
            }
        }
        break;
    case 3:
        r = path_platform_hero_side(m);
        if (r == 1) {
            t = 1;
        } else {
            t = 0;
        }
        if ((v->unk_A8 == 1 || moby_group_count(v->group, -1, 0) == 0) && v->unk_9E == 0 &&
            (moby_is_triggered(m) != 0 || t != 0 || v->timer >= 10)) {
            v->unk_9E = 1;
            v->unk_A8 = 1;
            moby_set_state(m, 4, -1);
            break;
        }
        if (moby_is_triggered(m) == 0 && v->timer == 0) {
            v->unk_9E = 0;
        }
        break;
    case 4:
        if (moby_state_entered(m) != 0) {
            if (v->unk_AA != 0) {
                v->sound_slot = moby_play_sound_us(v->unk_A9, 4, m);
            } else {
                moby_play_sound_us(v->unk_A9, 0, m);
            }
        }
        t = 0;
        if (v->cuboid_index != -1 && hero_us.pos.z < m->position.z) {
            if (point_in_cuboid_us(&hero_us.pos, v->cuboid_index, 0) != 0 || point_in_cuboid_us(camera_shake_record_starport_us, v->cuboid_index, 0) != 0) {
                t = 1;
            }
        }
        if (t == 0) {
            v->from_angles.w -= 1.0f / v->unk_94;
            if (v->from_angles.w < 0.0f) {
                v->from_angles.w = 0.0f;
            }
            moby_lerp_to_cuboid(m, &v->from_position, &v->from_angles, v->cuboid, (1.0f - fast_cos_us(v->from_angles.w * 3.1415927f)) * 0.5f);
        }
        if (v->from_angles.w <= 0.0f) {
            if (v->unk_AA != 0) {
                k = v->sound_slot;
                if (k != -1) {
                    e = sound_slots_base_us + (k << 7);
                    if (e->owner == m && e->state != 0) {
                        sound_stop_us(k);
                    }
                }
                v->sound_slot = -1;
            }
            v->from_angles.w = 0.0f;
            if (v->unk_9D != 0) {
                moby_set_state(m, 5, -1);
            } else {
                moby_set_state(m, 1, -1);
            }
        }
        break;
    case 5:
        m->mode_flags |= 2;
        break;
    }
    if (m->state < 5) {
        vec_sub_ba(&d, &m->position, &op);
        moby_record_motion_us(v->unk_30, &d, &orot, &m->rotation);
    }
}
/* localdecomp:end func_L10_00356EA0 */
