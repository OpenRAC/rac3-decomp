#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_02.h"
#include "names/levels/shared.h"
#include "names/variants/levels/02_florana/gameplay/florana_vent_update.h"
#include "vu0.h"

/* localdecomp:start func_L02_0039EF28 */
typedef int u128_t __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_39EF28;
typedef struct {
    s16 f0, f2, f4, f6;
    union {
        unsigned long q8;
        struct { s16 f8; u8 fA, fB; s32 fC; } s;
    } u;
    V4_39EF28 v[4];
} P_39EF28;
typedef struct { u8 pad[0x18]; u8 f18; u8 f19; u16 f1A; u8 pad1C[4]; } FloranaVentDamage;
typedef struct {
    u8 pad0[0x10];
    V4_39EF28 pos;
    u8 state;
    u8 pad21[0x47];
    P_39EF28 *p;
    u8 pad70[0x3E];
    u16 fAA;
    u8 padAC[0xC];
    s32 fB8;
} FloranaVentMoby;
typedef struct { u8 pad[0x35C]; s32 f35C; s32 f360; } FloranaVentHeroView;
typedef struct { u8 pad[0xD0]; u8 fD0; u8 padD1[0xB]; void *fDC; u8 padE0[0x20]; } E_39EF28;

extern void florana_vent_init(void *);
extern void moby_set_state(void *, s32, s32);
extern s32 timer_tick_short(void *);
extern void particle_spawn_on_moby(void *, s32, s32, s32, s32, s32, f32, f32, s32, s32, f32, s32, s32);
extern f32 rand_range_signed(f32, f32);
extern f32 rand_range(f32, f32);
extern f32 vec_distance_xy(void *, void *);
extern s32 rand_int(s32, s32);
extern s32 rand_below(s32);
extern u8 *particle_spawn_flame(void *, void *, s32, s32, s32, s32, s32, f32, f32, s32, f32);
extern void particle_spawn_spark(void *, void *, s32, f32, f32);
extern s32 challenge_mode_active(void);
extern void damage_info_fill_unpushed(void *, void *, s32, f32);
extern void ball_damage(void *, s32, s32, FloranaVentDamage *, f32);
extern s32 sound_slot_active_for_moby(void *, s32);
extern s32 moby_play_sound(s32, s32, void *);
extern void sound_stop(s32);
extern u8 sound_slots_base[];
extern u8 camera_transform_florana[];
extern FloranaVentHeroView hero;
extern f32 challenge_mode_damage_by_level[];
extern u8 *splash_emitter_flame_textures[];
__asm__(".extern D_L02_0021E134, 16");
extern s32 level_current;
__asm__(".extern D_001D545C_sda, 4");

/* Update of a fire or steam vent with four nozzles, probably: it idles with small puffs, gives a
   warning, erupts with damage and a looping sound, then settles and waits for its timer, its
   trigger or the hero standing on it before going again. */
void florana_vent_update(FloranaVentMoby *self) {
    P_39EF28 *pvars;
    V4_39EF28 velocity;
    V4_39EF28 w;
    FloranaVentDamage damage;
    u8 *particle;
    f32 size;
    int i, j;
    s32 is_far;
    f32 end_size;
    char buf[0x10];
    florana_vent_init(self);
    pvars = self->p;
    /* A duration of -1 with the byte at +0xB clear disables the vent. */
    if ((pvars->u.q8 & 0xFF00FFFF) != 0xFFFF) {
        switch (self->state) {
        case 3:
            if ((pvars->u.q8 & 0xFFFF0000) == 0) {
                moby_set_state(self, 3, -1);
                pvars->f0 = (pvars->u.s.f8 * 5 + 2) / 6;
            } else if (timer_tick_short(pvars) != 0) {
                moby_set_state(self, 4, -1);
                pvars->f0 = (pvars->f2 * 5 + 2) / 6;
            } else if (pvars->f4 != 30 && pvars->f0 + pvars->f2 < 33) {
                *(u128_t *)&w = 0;
                w.z = rand_range(0.3f, 0.7f) * 0.020000001f;
                velocity = w;
                size = rand_range(0.4f, 0.7f) * 210000.0f;
                j = rand_below(4);
                particle = particle_spawn_flame(&pvars->v[j], &velocity, (rand_int(20, 30) * 5 + 2) / 6, 0x10101, 1, 0x30, 0, size, size, 0, -0.0002f);
                if (particle != 0) {
                    particle[2] = splash_emitter_flame_textures[0][0];
                    particle[3] = 0x44;
                }
            }
            break;
        case 4:
            if ((pvars->u.q8 & 0xFFFF0000) == 0) {
                moby_set_state(self, 3, -1);
                pvars->f0 = (pvars->u.s.f8 * 5 + 2) / 6;
            } else if (timer_tick_short(pvars) != 0) {
                moby_set_state(self, 5, -1);
                pvars->f0 = (pvars->f4 * 5 + 2) / 6;
                velocity = self->pos;
                velocity.z += 4.5f;
                particle_spawn_on_moby(&velocity, 0, 0x10204070, -1, 1, (pvars->f4 * 5 + 2) / 6, 1.47e+06f, 1.0f, 0, -1, 1.0f, 0, 0);
                for (i = 0; i < 4; i++) {
                    particle_spawn_on_moby(&pvars->v[i], 0, 0x30103060, -1, 1, (pvars->f4 * 5 + 2) / 6, 3.15e+05f, 1.0f, 0, -1, 1.0f, 0, 0);
                }
            } else if (pvars->f4 != 30 && pvars->f0 < 33) {
                *(u128_t *)&w = 0;
                w.z = rand_range(0.3f, 0.7f) * 0.020000001f;
                velocity = w;
                size = rand_range(0.4f, 0.7f) * 210000.0f;
                j = rand_below(4);
                particle = particle_spawn_flame(&pvars->v[j], &velocity, (rand_int(20, 30) * 5 + 2) / 6, 0x10101, 1, 0x30, 0, size, size, 0, -0.0002f);
                if (particle != 0) {
                    particle[2] = splash_emitter_flame_textures[0][0];
                    particle[3] = 0x44;
                }
            }
            break;
        case 5:
            if ((pvars->u.q8 & 0xFFFF0000) == 0) {
                moby_set_state(self, 3, -1);
                pvars->f0 = (pvars->u.s.f8 * 5 + 2) / 6;
            } else if (timer_tick_short(pvars) != 0) {
                moby_set_state(self, 6, -1);
                pvars->f0 = (pvars->f2 * 5 + 2) / 6;
                if (pvars->u.s.fC != -1) {
                    u8 *e = (u8 *)sound_slots_base + (pvars->u.s.fC << 7);
                    if (*(void **)(e + 0xDC) == self && e[0xD0] != 0) {
                        sound_stop(pvars->u.s.fC);
                    }
                }
                pvars->u.s.fC = -1;
            } else {
                *(u128_t *)&w = 0;
                w.x = rand_range_signed(0.0f, 0.02f);
                w.y = rand_range_signed(0.0f, 0.02f);
                w.z = rand_range(4.0f, 6.0f) * 0.020000001f;
                velocity = w;
                is_far = vec_distance_xy(&self->pos, camera_transform_florana) > 18.0f;
                if (is_far == 0) {
                    size = rand_range(0.4f, 0.8f) * 2.1e+05f;
                    end_size = size * 0.25f;
                    for (i = 0; i < 4; i++) {
                        particle_spawn_flame(&pvars->v[i], &velocity, (rand_int(10, 20) * 5 + 2) / 6, 0x7F7F7F, 1, 0x7F, 0, size, end_size, 0, -0.003f);
                    }
                    if (rand_below(2) == 0) {
                        particle_spawn_spark(&pvars->v[rand_below(4)], &velocity, 0, -1.0f, 0.0f);
                    }
                } else {
                    size = rand_range(0.5f, 0.9f) * 2.1e+05f;
                    end_size = size * 0.25f;
                    for (j = 0; j < 4; j++) {
                        if (rand_below(2) == 0) {
                            particle_spawn_flame(&pvars->v[j], &velocity, (rand_int(10, 20) * 5 + 2) / 6, 0x7F7F7F, 1, 0x7F, 0, size, end_size, 0, -0.003f);
                        }
                    }
                }
                damage_info_fill_unpushed(&damage, self, 0x10001, challenge_mode_active() != 0 ? challenge_mode_damage_by_level[level_current] : 1.0f);
                w = self->pos;
                w.z += 3.0f;
                damage.f18 = 0;
                damage.f19 = 1;
                damage.f1A = self->fAA;
                ball_damage(&w, 0, self->fB8, &damage, 1.5f);
                if (sound_slot_active_for_moby(self, pvars->u.s.fC) == 0) {
                    pvars->u.s.fC = moby_play_sound(0, 4, self);
                }
            }
            break;
        case 6:
            if ((pvars->u.q8 & 0xFFFF0000) == 0) {
                moby_set_state(self, 3, -1);
                pvars->f0 = (pvars->u.s.f8 * 5 + 2) / 6;
            }
            if (timer_tick_short(pvars) != 0) {
                if (pvars->u.s.fB != 0) {
                    moby_set_state(self, 2, -1);
                } else if (pvars->u.s.fA != 0) {
                    moby_set_state(self, 3, -1);
                    pvars->f0 = (pvars->f6 * 5 + 2) / 6;
                } else {
                    moby_set_state(self, 1, -1);
                }
            } else if (!(vec_distance_xy(&self->pos, camera_transform_florana) > 18.0f)) {
                *(u128_t *)&w = 0;
                w.z = rand_range(0.3f, 0.7f) * 0.020000001f;
                velocity = w;
                size = rand_range(0.4f, 0.7f) * 210000.0f;
                j = rand_below(4);
                particle = particle_spawn_flame(&pvars->v[j], &velocity, (rand_int(20, 30) * 5 + 2) / 6, 0x10101, 1, 0x30, 0, size, size, 0, -0.0002f);
                if (particle != 0) {
                    particle[2] = splash_emitter_flame_textures[0][0];
                    particle[3] = 0x44;
                }
            }
            break;
        case 1:
            if (pvars->u.s.fA != 0) {
                moby_set_state(self, 3, -1);
                pvars->u.s.fA = 0;
                pvars->f0 = (pvars->u.s.f8 * 5 + 2) / 6;
            }
            break;
        case 2:
            if (hero.f35C == (s32)self && hero.f360 >= 2) {
                moby_set_state(self, 3, -1);
                pvars->f0 = (pvars->f6 * 5 + 2) / 6;
            }
            break;
        }
    }
}
/* localdecomp:end func_L02_0039EF28 */

/* localdecomp:start func_L02_0039F7D8 */
extern void vec_rotate_axis(void *, void *, void *, f32);

/* First-frame setup of the vent: places the four nozzle points around it at quarter turns
   (tilted with the moby), picks state 2 or 1 by the byte at pvars +0xB, and loads the first
   timer. */
void florana_vent_init(void *moby_arg) {
    u8 *moby = moby_arg;
    u8 *pvars;
    vu0_v4 axis;
    vu0_v4 *nozzle;
    s32 i;

    if (moby[0x20] != 0) return;
    pvars = *(u8 **)(moby + 0x68);
    *(u128_t *)&axis = 0;
    for (i = 0; i < 4; i++) {
        nozzle = (vu0_v4 *)(pvars + 0x10) + i;
        nozzle->y = 0.0f;
        nozzle->w = 0.0f;
        nozzle->x = 1.0f;
        nozzle->z = 3.0f;
        axis.z = 1.0f;
        vec_rotate_axis(nozzle, nozzle, &axis, *(f32 *)(moby + 0xF8) + -0.7853982f + (f32)i * 1.5707964f);
        axis.z = 0.0f;
        if (*(f32 *)(moby + 0xF4) != 0.0f) {
            axis.y = 1.0f;
            vec_rotate_axis(nozzle, nozzle, &axis, *(f32 *)(moby + 0xF4));
            axis.y = 0.0f;
            nozzle->x += 0.3f;
            nozzle->y += 0.3f;
        }
        vec_add_ab(nozzle, nozzle, moby + 0x10);
    }
    moby[0x20] = pvars[0xB] ? 2 : 1;
    moby[0x30] = 0xFF;
    *(s16 *)pvars = (*(s16 *)(pvars + 8) * 5 + 2) / 6;
}
/* localdecomp:end func_L02_0039F7D8 */

/* localdecomp:start func_L02_0039F980 */
extern u8 hero_position[];
extern u8 D_L02_001DDC70;
extern u8 D_L02_001DDC80;
extern u8 D_L02_001DDC90;
__asm__(".extern D_L02_001DDC70, 4");
__asm__(".extern D_L02_001DDC80, 4");
__asm__(".extern D_L02_001DDC90, 4");
extern void front_moby_wobble_init(void *, void *, s32, s32, void *, s32, s32, s32, void *, void *, s32);
extern void moby_sway_update(void *, void *, s32);
extern void moby_record_motion(void *, void *, void *, void *);
extern s32 point_in_cuboid(void *, s32, s32);
extern f32 approach_float(f32 *, f32, f32);

/* Update of a swaying platform. One with a cuboid set starts 7 units low and rises to its place
   when the hero enters it; the movement is recorded each frame so that riders move with it. */
void florana_swaying_platform_update(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    vu0_v4 old_pos, old_rot, delta;

    if (pvars == 0) return;
    old_pos = *(vu0_v4 *)(moby + 0x10);
    old_rot = *(vu0_v4 *)(moby + 0xF0);
    if (moby[0x20] == 0) {
        front_moby_wobble_init(moby, pvars + 0x70, 0, 0, &D_L02_001DDC70, 0, 0, 0, &D_L02_001DDC90, &D_L02_001DDC80, 0);
    } else if (moby[0x20] == 2) {
        moby_sway_update(moby, pvars + 0x70, 0);
    }
    vec_sub_ab(&delta, &old_pos, moby + 0x10);
    moby_record_motion(pvars + 0x30, &delta, &old_rot, moby + 0xF0);
    if (moby[0x20] == 0) {
        if (*(s32 *)(pvars + 0x130) != 0) {
            *(f32 *)(pvars + 0x138) = *(f32 *)(moby + 0x18);
            moby[0x20] = 1;
            *(f32 *)(moby + 0x18) = *(f32 *)(moby + 0x18) - 7.0f;
        } else {
            moby[0x20] = 2;
        }
    }
    if (moby[0x20] == 1) {
        if (point_in_cuboid(hero_position, *(s32 *)(pvars + 0x134), 0) != 0) {
            approach_float((f32 *)(moby + 0x18), *(f32 *)(pvars + 0x138), 0.120000005f);
            if (*(f32 *)(moby + 0x18) == *(f32 *)(pvars + 0x138)) moby[0x20] = 2;
        }
    }
}
/* localdecomp:end func_L02_0039F980 */
