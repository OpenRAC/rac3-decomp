#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_02.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "vu0.h"
#include "structs/florana_records.h"
#include "structs/sound.h"
#include "structs/gameplay_types.h"
#include "structs/moby.h"
#include "structs/particle.h"

/* localdecomp:start func_L02_0039D280 */

extern void florana_vent_init_us(void *);
extern void moby_set_state(void *, s32, s32);
extern s32 timer_tick_short_us(void *);
extern void particle_spawn_on_moby(void *, s32, s32, s32, s32, s32, f32, f32, s32, s32, f32, s32, s32);
extern f32 rand_range_signed_us(f32, f32);
extern f32 rand_range_us(f32, f32);
extern f32 vec_distance_xy_us(void *, void *);
extern s32 rand_int_us(s32, s32);
extern s32 rand_below_us(s32);
extern struct Particle *particle_spawn_flame(void *, void *, s32, s32, s32, s32, s32, f32, f32, s32, f32);
extern void particle_spawn_spark_us(void *, void *, s32, f32, f32);
extern s32 challenge_mode_active(void);
extern void damage_info_fill_unpushed(void *, void *, s32, f32);
extern void ball_damage_us(void *, s32, s32, FloranaVentDamage *, f32);
extern s32 sound_slot_active_for_moby(void *, s32);
extern s32 moby_play_sound_us(s32, s32, void *);
extern void sound_stop_us(s32);
extern u8 sound_slots_base_us[];
extern u8 camera_transform_florana_us[];
extern struct Hero hero_us;
extern f32 challenge_mode_damage_by_level_us[];
extern u8 *splash_emitter_flame_textures_us[];
__asm__(".extern D_L02_0021E1B4, 16");
extern s32 D_001D545C_sda_0039D280;
__asm__(".extern D_001D545C_sda_0039D280, 4");

/* Updates a Florana moby (probably a flame or smoke emitter) through states 1-6: counts down
 * timers, spawns flame, spark and smoke particles at four points, deals ball_damage in state 5, and
 * plays or stops a looping sound. */
void florana_vent_update_us(struct Moby *self) {
    FloranaVentUpdateView *p;
    vu0_v4 v;
    vu0_v4 w;
    FloranaVentDamage s;
    struct Particle *rr;
    f32 f;
    int i, j, k;
    s32 far;
    f32 g;
    char buf[0x10];
    florana_vent_init_us(self);
    p = *(FloranaVentUpdateView **)&self->pvar;
    if ((p->u.q8 & 0xFF00FFFF) != 0xFFFF) {
        switch (self->state) {
        case 3:
            if ((p->u.q8 & 0xFFFF0000) == 0) {
                moby_set_state(self, 3, -1);
                p->size2 = p->u.s.f8;
            } else if (timer_tick_short_us(p) != 0) {
                moby_set_state(self, 4, -1);
                p->size2 = p->size3;
            } else if (p->size != 30 && p->size2 + p->size3 < 40) {
                *(vu0_q *)&w = 0;
                w.z = rand_range_us(0.3f, 0.7f) * 0.016666668f;
                v = w;
                f = rand_range_us(0.4f, 0.7f) * 210000.0f;
                j = rand_below_us(4);
                rr = particle_spawn_flame(&p->v[j], &v, rand_int_us(20, 30), 0x10101, 1, 0x30, 0, f, f, 0, -0.0002f);
                if (rr != 0) {
                    rr->texture = splash_emitter_flame_textures_us[0][0];
                    rr->blend = 0x44;
                }
            }
            break;
        case 4:
            if ((p->u.q8 & 0xFFFF0000) == 0) {
                moby_set_state(self, 3, -1);
                p->size2 = p->u.s.f8;
            } else if (timer_tick_short_us(p) != 0) {
                moby_set_state(self, 5, -1);
                p->size2 = p->size;
                v = self->position;
                v.z += 4.5f;
                particle_spawn_on_moby(&v, 0, 0x10204070, -1, 1, p->size, 1.47e+06f, 1.0f, 0, -1, 1.0f, 0, 0);
                for (k = 0; k < 4; k++) {
                    particle_spawn_on_moby(&p->v[k], 0, 0x30103060, -1, 1, p->size, 3.15e+05f, 1.0f, 0, -1, 1.0f, 0, 0);
                }
            } else if (p->size != 30 && p->size2 < 40) {
                *(vu0_q *)&w = 0;
                w.z = rand_range_us(0.3f, 0.7f) * 0.016666668f;
                v = w;
                f = rand_range_us(0.4f, 0.7f) * 210000.0f;
                j = rand_below_us(4);
                rr = particle_spawn_flame(&p->v[j], &v, rand_int_us(20, 30), 0x10101, 1, 0x30, 0, f, f, 0, -0.0002f);
                if (rr != 0) {
                    rr->texture = splash_emitter_flame_textures_us[0][0];
                    rr->blend = 0x44;
                }
            }
            break;
        case 5:
            if ((p->u.q8 & 0xFFFF0000) == 0) {
                moby_set_state(self, 3, -1);
                p->size2 = p->u.s.f8;
            } else if (timer_tick_short_us(p) != 0) {
                moby_set_state(self, 6, -1);
                p->size2 = p->size3;
                if (p->u.s.fC != -1) {
                    struct SoundSlot *e = (u8 *)sound_slots_base_us + (p->u.s.fC << 7);
                    if (e->owner == self && e->state != 0) {
                        sound_stop_us(p->u.s.fC);
                    }
                }
                p->u.s.fC = -1;
            } else {
                *(vu0_q *)&w = 0;
                w.x = rand_range_signed_us(0.0f, 0.02f);
                w.y = rand_range_signed_us(0.0f, 0.02f);
                w.z = rand_range_us(4.0f, 6.0f) * 0.016666668f;
                v = w;
                far = vec_distance_xy_us(&self->position, camera_transform_florana_us) > 18.0f;
                if (far == 0) {
                    f = rand_range_us(0.4f, 0.8f) * 2.1e+05f;
                    g = f * 0.25f;
                    for (i = 0; i < 4; i++) {
                        particle_spawn_flame(&p->v[i], &v, rand_int_us(10, 20), 0x7F7F7F, 1, 0x7F, 0, f, g, 0, -0.003f);
                    }
                    if (rand_below_us(2) == 0) {
                        particle_spawn_spark_us(&p->v[rand_below_us(4)], &v, 0, -1.0f, 0.0f);
                    }
                } else {
                    f = rand_range_us(0.5f, 0.9f) * 2.1e+05f;
                    g = f * 0.25f;
                    for (j = 0; j < 4; j++) {
                        if (rand_below_us(2) == 0) {
                            particle_spawn_flame(&p->v[j], &v, rand_int_us(10, 20), 0x7F7F7F, 1, 0x7F, 0, f, g, 0, -0.003f);
                        }
                    }
                }
                damage_info_fill_unpushed(&s, self, 0x10001, challenge_mode_active() != 0 ? challenge_mode_damage_by_level_us[D_001D545C_sda_0039D280] : 1.0f);
                w = self->position;
                w.z += 3.0f;
                s.unk_18 = 0;
                s.unk_19 = 1;
                s.unk_1A = *(u16 *)&self->oclass;
                ball_damage_us(&w, 0, *(s32 *)&self->parent, &s, 1.5f);
                if (sound_slot_active_for_moby(self, p->u.s.fC) == 0) {
                    p->u.s.fC = moby_play_sound_us(0, 4, self);
                }
            }
            break;
        case 6:
            if ((p->u.q8 & 0xFFFF0000) == 0) {
                moby_set_state(self, 3, -1);
                p->size2 = p->u.s.f8;
            }
            if (timer_tick_short_us(p) != 0) {
                if (p->u.s.fB != 0) {
                    moby_set_state(self, 2, -1);
                } else if (p->u.s.fA != 0) {
                    moby_set_state(self, 3, -1);
                    p->size2 = p->size22;
                } else {
                    moby_set_state(self, 1, -1);
                }
            } else if (!(vec_distance_xy_us(&self->position, camera_transform_florana_us) > 18.0f)) {
                *(vu0_q *)&w = 0;
                w.z = rand_range_us(0.3f, 0.7f) * 0.016666668f;
                v = w;
                f = rand_range_us(0.4f, 0.7f) * 210000.0f;
                j = rand_below_us(4);
                rr = particle_spawn_flame(&p->v[j], &v, rand_int_us(20, 30), 0x10101, 1, 0x30, 0, f, f, 0, -0.0002f);
                if (rr != 0) {
                    rr->texture = splash_emitter_flame_textures_us[0][0];
                    rr->blend = 0x44;
                }
            }
            break;
        case 1:
            if (p->u.s.fA != 0) {
                moby_set_state(self, 3, -1);
                p->u.s.fA = 0;
                p->size2 = p->u.s.f8;
            }
            break;
        case 2:
            if ((s32)hero_us.ground_moby == (s32)self && hero_us.ground_frames >= 2) {
                moby_set_state(self, 3, -1);
                p->size2 = p->size22;
            }
            break;
        }
    }
}
/* localdecomp:end func_L02_0039D280 */
