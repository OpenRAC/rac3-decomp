#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_19.h"
#include "names/us/levels/shared.h"
#include "pvars/thran_asteroid_belt.h"
#include "structs/moby.h"

#include "vu0.h"
#include "vu0.h"
#include "structs/hero_types.h"
extern f32 fast_cos_us(f32);
extern f32 fast_sin_us(f32);

/* localdecomp:start func_L19_003C5110 */
typedef struct {
    u8 pad0[0x20];
    f32 unk_20;
    u8 pad24[4];
    s32 timer;
    s32 unk_2C;
} FloatingPlatformCameraShake;
extern s32 level_chunk_is_current_at(void *);
extern s32 moby_state_entered(void *);
extern void moby_set_state(void *, s32, s32);
extern f32 rand_angle_us(void);
extern f32 rand_range_us(f32, f32);
extern s32 timer_tick_us(void *);
extern void moby_play_sound_us(s32, s32, void *);
extern s32 coll_line_us(void *, void *, s32, void *, s32);
extern s32 point_in_cuboid_us(void *, s32, s32);
extern void moby_class_bangles(void *, u16 *, s32 *);
extern u8 *debris_moby_spawn_us(void *, s32, s32, s32, void *, void *, void *, s32, f32, f32, s32, s32, s32);
extern void dir_from_angles_us(void *, f32, f32, f32);
extern void particle_spawn_snowflake_us(void *, s32, void *, f32);
extern void vec_scale_us(void *, void *, f32);
extern u8 *particle_spawn_fading_puff(void *, void *, f32);
extern f32 approach_eased_us(void *, void *, f32, f32, f32, f32);
extern void moby_record_motion_us(void *, void *, void *, void *);
extern void platform_debris_update(u8 *);
extern u8 hero_position_us[];
extern s32 hero_ground_moby_us[];
extern u8 D_L19_001D66F0_003C5110[8];
extern s32 D_L19_001DF240_003C5110;
extern f32 D_L19_001E8E68_003C5110[];
extern FloatingPlatformCameraShake D_L19_001E2100_003C5110;
__asm__(".extern D_L19_001DEA88, 4");
__asm__(".extern D_L19_001DEA8C, 4");
__asm__(".extern D_L19_001DEA90, 4");
__asm__(".extern D_L19_001DEA94, 4");
__asm__(".extern D_L19_001DEA98, 4");
__asm__(".extern D_L19_001DEA9C, 4");
__asm__(".extern D_L19_001DEAA0, 4");
__asm__(".extern D_L19_001DEAA4, 4");
__asm__(".extern D_L19_001DEAA8, 4");
__asm__(".extern D_L19_001DEAAC, 4");
extern f32 floating_platform_rest_depth_us;
extern f32 floating_platform_stood_on_depth_us;
extern f32 floating_platform_bob_range_us;
extern f32 floating_platform_hit_offset_us;
extern f32 floating_platform_waterline_offset_us;
extern f32 floating_platform_overshoot_limit_us;
extern s32 floating_platform_splash_count_us;
extern f32 floating_platform_splash_radius_us;
extern f32 floating_platform_shake_strength_us;
extern s32 floating_platform_debris_count_us;

typedef struct {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ s32 unk_04;
} FloatingPlatformUpdateData;


/* Update of what is probably a floating platform that hangs from supports. Once the hero enters
   its trigger cuboid the supports break off one by one, then it drops to its rest height,
   splashing where it crosses the height in pvars+0x74, and from then on bobs there, sitting lower
   while the hero stands on it. Its movement is passed to `moby_record_motion` (probably to carry
   riders). */
void floating_platform_update_us(struct Moby *m) {
    vu0_v4 pos;
    vu0_v4 d;
    vu0_v4 a;
    vu0_v4 b;
    u16 cnt;
    s32 n;
    struct FloatingPlatformVars *s;
    FloatingPlatformCameraShake *g;
    u8 *r;
    s32 below;
    s32 i;
    s32 j;
    s32 k;
    s32 hit;
    s32 prev;
    s32 r2;
    f32 ang;
    f32 rad;
    f32 sc;
    f32 rnd;

    if (level_chunk_is_current_at(&m->position) == 0) {
        return;
    }
    pos = m->position;
    s = m->pvar;
    switch (m->state) {
    case 0:
        s->timer = -1;
        s->vel_x = 0.0f;
        s->unk_88 = 0;
        m->rotation.z = rand_angle_us();
        m->bangles = 0;
        if (s->cuboid_index >= 0) {
            moby_set_state(m, 1, -1);
        } else {
            moby_set_state(m, 2, -1);
        }
        break;
    case 1:
        if (moby_state_entered(m) != 0) {
            a = m->position;
            m->bangles = 0xFF;
            d = m->position;
            a.z = a.z + 100.0f;
            if (coll_line_us(&d, &a, 2, m, 0) != 0) {
                m->position.z = D_L19_001E8E68_003C5110[0] + floating_platform_hit_offset_us;
            }
        }
        if (s->unk_88 == 0) {
            if (s->timer < 0) {
                if ((D_L19_001DF240_003C5110 & 7) == (((s32)m >> 8) & 7)) {
                    if (point_in_cuboid_us(hero_position_us, s->cuboid_index, 0) != 0) {
                        s->timer = s->timer2;
                        g = &D_L19_001E2100_003C5110;
                        if (g->timer < s->timer) {
                            g->unk_20 = floating_platform_shake_strength_us;
                            g->timer = s->timer;
                            g->unk_2C = 0;
                        }
                    }
                }
            }
            if (s->timer > 0) {
                moby_class_bangles(m, &cnt, &n);
                for (i = 0; i < n; i++) {
                    if (s->timer - 1 == s->timer2 * i / n) {
                        r = debris_moby_spawn_us(m, 1, m->oclass, i, &m->position, &m->rotation, D_L19_001D66F0_003C5110, 0xFF, 0.0f, 10.0f, 0xB4, 0, 0x80);
                        ((struct Moby *) r)->update = platform_debris_update;
                        m->bangles = m->bangles & ~(1 << i);
                    }
                }
                j = 0;
                while (j < floating_platform_debris_count_us) {
                    j++;
                    rnd = rand_angle_us();
                    dir_from_angles_us(&d, 1.0f, rnd, rand_angle_us());
                    vec_add_ab(&d, &d, &m->position);
                    qzero(&a);
                    a.z = -NTSC_FRAME_TIME;
                    a.w = 1.0f;
                    particle_spawn_snowflake_us(&d, 0, &a, 10.0f);
                }
                timer_tick_us(&s->timer);
            }
            if (s->timer == 0) {
                moby_play_sound_us(0, 0, m);
                s->unk_88 = 1;
                s->target = s->unk_74 - floating_platform_rest_depth_us;
            }
        } else {
            hit = m->position.z + floating_platform_waterline_offset_us < s->unk_74;
            approach_eased_us(&m->position.z, &s->vel_x, s->target, 0.0027777778f, 0.0055555556f, 1.6666667f);
            below = m->position.z + floating_platform_waterline_offset_us < s->unk_74;
            if (below != 0) {
                if (hit == 0) {
                    moby_play_sound_us(1, 0, m);
                }
                for (k = 0; k < floating_platform_splash_count_us; k++) {
                    ang = rand_angle_us();
                    rad = rand_range_us(floating_platform_splash_radius_us * 0.5f, floating_platform_splash_radius_us);
                    d.x = fast_cos_us(ang) * rad;
                    d.y = fast_sin_us(ang) * rad;
                    d.z = 0.0f;
                    vec_add_ab(&d, &d, &m->position);
                    d.z = s->unk_74;
                    ang = ang + rand_range_us(-DEG_TO_RAD(10.0f), DEG_TO_RAD(10.0f));
                    sc = -s->vel_x * rand_range_us(0.2f, 0.5f);
                    a.x = fast_cos_us(ang) * sc;
                    a.y = fast_sin_us(ang) * sc;
                    a.z = 0.0f;
                    a.z = -s->vel_x * rand_range_us(0.2f, 0.5f);
                    a.w = 0.5f;
                    vec_scale_us(&b, &a, 0.5f);
                    b.z = 0.0f;
                    b.w = 0.75f;
                    r = particle_spawn_fading_puff(&d, &a, rand_range_us(0.25f, 0.75f));
                    if (r != 0) {
                        ((FloatingPlatformUpdateData *)r)->unk_04 = 0x50908080;
                    }
                }
            }
            if (fabs_asm(m->position.z - s->target) < 0.0001f) {
                moby_set_state(m, 2, -1);
            }
        }
        break;
    case 2:
        prev = s->was_stood_on;
        s->was_stood_on = hero_ground_moby_us[0] == (s32)m;
        prev = prev != 0;
        r2 = moby_state_entered(m);
        if (r2 != 0 || s->was_stood_on != prev || fabs_asm(m->position.z - s->target) < 0.0001f) {
            s->target = s->unk_74 - (s->was_stood_on != 0 ? floating_platform_stood_on_depth_us : floating_platform_rest_depth_us);
            s->target = s->target + rand_range_us(-floating_platform_bob_range_us, floating_platform_bob_range_us);
        }
        approach_eased_us(&m->position.z, &s->vel_x, s->target, 0.00008333334f, 0.00008333334f, 0.16666667f);
        if (m->position.z < s->target - floating_platform_overshoot_limit_us) {
            if (s->vel_x < 0.0f) {
                s->vel_x = 0.0f;
            }
        }
        break;
    }
    vec_sub_ab(&d, &m->position, &pos);
    moby_record_motion_us(s->unk_30, &d, &m->rotation, &m->rotation);
}
/* localdecomp:end func_L19_003C5110 */
