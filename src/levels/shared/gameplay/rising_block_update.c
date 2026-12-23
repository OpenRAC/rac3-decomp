#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_13.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_13.h"
#include "names/levels/shared.h"

typedef int Quad_3B4618 __attribute__((mode(TI)));

/* localdecomp:start func_L13_003B3938 */
#include "vu0.h"

typedef struct {
    s32 w00;
    f32 f04;
    s32 w08;
    s32 w0C;
    s32 w10;
    s32 w14;
    s32 w18;
    u8 pad1C[4];
    vu0_v4 v20;
    s32 w30;
    s32 w34;
} RisingBlockPvars;
extern u8 progress_flags[];
extern u8 sound_slots_base[];
extern u8 hero_position[];
extern s32 level_current_holostar;
__asm__(".extern D_L13_001D545C, 4");
extern u8 *moby_array;
__asm__(".extern D_L13_001DF59C, 4");
extern f32 rising_block_rise_height_holostar;
__asm__(".extern D_L13_001DE8B8, 4");
extern f32 rising_block_accel_holostar;
__asm__(".extern D_L13_001DE8BC, 4");
extern f32 rising_block_max_speed_holostar;
__asm__(".extern D_L13_001DE8C0, 4");
extern s32 moby_is_triggered(void *);
extern f32 raycast_down_height_front(void *, s32, s32, f32);
extern void moby_set_state(void *, s32, s32);
extern s32 moby_state_entered(void *);
extern void sound_stop(s32);
extern void moby_set_triggered(u8 *, s32);
extern s32 moby_group_count(s32, s32, s32);
extern f32 dist2_xy(void *, void *);
extern s32 moby_play_sound(s32, s32, void *);
extern void approach_eased(f32 *, void *, f32, f32, f32, f32);

/* Update of something that rises out of the ground, set off by the hero coming close, a moby
   group being cleared or a signal, and that may sink again once the hero is far. */
void rising_block_update(u8 *moby) {
    RisingBlockPvars *pvars;
    u8 *slot;
    s32 slot_index;
    s32 slot_index_2;
    s32 slot_index_3;
    s32 slot_index_4;
    f32 height;

    pvars = *(RisingBlockPvars **)(moby + 0x68);
    if (moby[0x20] != 0 && pvars->w14 != 0) {
        if (moby_is_triggered(moby) == 0) {
            return;
        }
    }
    if (pvars->w18 != 0) {
        if (level_current_holostar == 0x16) {
            if ((progress_flags[moby[0xB0] + 0x160] & 0x80) != 0) {
                pvars->w30 = -1;
                pvars->w34 = -1;
            }
        }
    }
    if (pvars->w30 != -1) {
        if (moby_is_triggered(moby_array + (pvars->w30 << 8)) == 0) {
            return;
        }
    }
    if (pvars->w34 != -1) {
        if (moby_is_triggered(moby_array + (pvars->w34 << 8)) == 0) {
            return;
        }
    }
    switch (moby[0x20]) {
    /* State 0: set up. 1: down. 4: rising. 3: up. 2: sinking. */
    case 0:
        pvars->f04 = pvars->f04 * pvars->f04;
        pvars->w0C = 0;
        pvars->w10 = -1;
        *(f32 *)(moby + 0x18) = raycast_down_height_front(moby + 0x10, 0, 0, 0.5f);
        *(vu0_q *)&pvars->v20 = *(vu0_q *)(moby + 0x10);
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        if (moby_state_entered(moby) != 0) {
            slot_index = pvars->w10;
            if (slot_index != -1) {
                slot = sound_slots_base + (slot_index << 7);
                if (*(u8 **)(slot + 0xDC) == moby && slot[0xD0] != 0) {
                    sound_stop(slot_index);
                }
            }
            pvars->w10 = -1;
            if (pvars->w14 == 0) {
                moby_set_triggered(moby, 0);
            }
        }
        if (pvars->w00 >= 0) {
            if (moby_group_count(pvars->w00, -1, 0) == 0) {
                pvars->w00 = -1;
                moby_set_state(moby, 4, -1);
            }
        } else if (pvars->w14 != 0) {
            if (moby_is_triggered(moby) != 0) {
                moby_set_state(moby, 4, -1);
            }
        } else if (dist2_xy(moby + 0x10, hero_position) < pvars->f04) {
            moby_set_state(moby, 4, -1);
        }
        break;
    case 3:
        if (moby_state_entered(moby) != 0) {
            slot_index_3 = pvars->w10;
            if (slot_index_3 != -1) {
                slot = sound_slots_base + (slot_index_3 << 7);
                if (*(u8 **)(slot + 0xDC) == moby && slot[0xD0] != 0) {
                    sound_stop(slot_index_3);
                }
            }
            pvars->w10 = -1;
            if (pvars->w14 == 0) {
                moby_set_triggered(moby, 1);
            }
        }
        if (pvars->w08 == 0) {
            *(u16 *)(moby + 0x34) |= 2;
        } else if (*(u16 *)(moby + 0x96) >= 0x65) {
            if (pvars->f04 < dist2_xy(moby + 0x10, hero_position)) {
                moby_set_state(moby, 2, -1);
            }
        }
        break;
    case 2:
        if (moby_state_entered(moby) != 0) {
            slot_index_2 = pvars->w10;
            if (slot_index_2 == -1 || *(u8 **)((slot = sound_slots_base + (slot_index_2 << 7)) + 0xDC) != moby || slot[0xD0] == 0) {
                pvars->w10 = moby_play_sound(0, 4, moby);
            }
        }
        {
            f32 accel = rising_block_accel_holostar;
            approach_eased((f32 *)(moby + 0x18), &pvars->w0C, pvars->v20.z, accel, rising_block_accel_holostar, rising_block_max_speed_holostar);
        }
        if (fabs_asm(*(f32 *)(moby + 0x18) - pvars->v20.z) < 0.001f) {
            moby_set_state(moby, 1, -1);
        }
        break;
    case 4:
        if (moby_state_entered(moby) != 0) {
            slot_index_4 = pvars->w10;
            if (slot_index_4 == -1 || *(u8 **)((slot = sound_slots_base + (slot_index_4 << 7)) + 0xDC) != moby || slot[0xD0] == 0) {
                pvars->w10 = moby_play_sound(0, 4, moby);
            }
        }
        approach_eased((f32 *)(moby + 0x18), &pvars->w0C, pvars->v20.z + rising_block_rise_height_holostar, rising_block_accel_holostar, rising_block_accel_holostar, rising_block_max_speed_holostar);
        height = *(f32 *)(moby + 0x18) - pvars->v20.z;
        if (rising_block_rise_height_holostar - 0.001f < fabs_asm(height)) {
            moby_set_state(moby, 3, -1);
        }
        break;
    }
    if (*(u16 *)(moby + 0x96) < 0xFFFF) {
        *(u16 *)(moby + 0x96) += 1;
    }
}
/* localdecomp:end func_L13_003B3938 */

/* localdecomp:start func_L13_003B3DA8 */
#include "vu0.h"

extern f32 beam_scroll_speed_holostar;
__asm__(".extern D_L13_001DE8C4, 4");
extern f32 D_L13_001DE8C8;
__asm__(".extern D_L13_001DE8C8, 4");
extern f32 D_L13_001DE8CC;
__asm__(".extern D_L13_001DE8CC, 4");
extern f32 D_L13_001DE8D0;
__asm__(".extern D_L13_001DE8D0, 4");
extern s32 beam_texture_holostar;
__asm__(".extern D_L13_001DE8D4, 4");
extern u32 beam_color_holostar;
__asm__(".extern D_L13_001DE8D8, 4");
extern void moby_gravity_up(void *, void *, s32);
extern void vec_set_length(void *, void *, f32);
extern void vec3_cross(void *, void *, void *);
extern void vec_scale(void *, void *, f32);
extern void fx_beam(void *, void *, s32, s32, u32, u32, u32, u32, f32, f32, f32);

/* Draw callback for the beam: scrolls its texture and draws a camera-facing quad from the beam's
   start to its end, 1.5 times wider at the end. */
void beam_draw(void *moby) {
    vu0_v4 m0, m1, m2, m3, m4, m5, m6;
    f32 scroll;
    u8 *pvars;

    pvars = *(u8 **)((u8 *)moby + 0x68);
    moby_gravity_up(moby, &m0, 1);
    *(Quad_3B4618 *)&m2 = *(Quad_3B4618 *)pvars;
    vec_set_length(&m0, &m0, 1.0f);
    vec_set_length(&m2, &m2, -1.0f);
    vec3_cross(&m1, &m0, &m2);
    vec_set_length(&m1, &m1, 1.0f);
    *(Quad_3B4618 *)&m3 = *(Quad_3B4618 *)(pvars + 0x10);
    vec_scale(&m0, &m0, D_L13_001DE8C8 * *(f32 *)(pvars + 0x2C));
    vec_scale(&m1, &m1, D_L13_001DE8D0 * *(f32 *)(pvars + 0x2C));
    vec_scale(&m2, &m2, D_L13_001DE8CC);
    vec_scale(&m4, &m2, -1.0f);
    vec_add_ab(&m3, &m3, &m4);
    scroll = *(f32 *)(pvars + 0x28) + beam_scroll_speed_holostar * 1.2f;
    *(f32 *)(pvars + 0x28) = scroll;
    if (1.0f < scroll) {
        *(f32 *)(pvars + 0x28) = scroll - 1.0f;
    }
    vec_set_length(&m5, pvars, *(f32 *)(pvars + 0x30));
    vec_add_ab(&m5, pvars + 0x10, &m5);
    *(Quad_3B4618 *)&m6 = *(Quad_3B4618 *)(pvars + 0x10);
    fx_beam(&m6, &m5, beam_texture_holostar, 0, beam_color_holostar, beam_color_holostar, beam_color_holostar, beam_color_holostar,
                      *(f32 *)(pvars + 0x2C), *(f32 *)(pvars + 0x2C) * 1.5f, *(f32 *)(pvars + 0x28));
}
/* localdecomp:end func_L13_003B3DA8 */

/* localdecomp:start func_L13_003B3F58 */
#include "vu0.h"

extern void vec_random_direction_length(f32 *, f32, f32);
extern f32 rand_range(f32, f32);
extern void vec_set_length(void *, void *, f32);
extern s32 rand_int(s32, s32);
extern void particle_spawn_sparkle(f32 *, s32, s32, s32, s32, f32 *, f32, f32, f32, s32);

/* Spawns six pairs of sparkle particles with random velocities at the end of the beam. */
void beam_l13_hit_sparks(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    f32 velocity[4];
    f32 position[4];
    s32 i;
    f32 size;
    f32 half_size;

    for (i = 5; i >= 0; i--) {
        vec_random_direction_length(velocity, 0.120000005f, 0.20000002f);
        size = rand_range(1.0f, 2.0f);
        vec_set_length(position, pvars, *(f32 *)(pvars + 0x30));
        vec_add_ba(position, pvars + 0x10, position);
        ((void (*)(f32 *, s32, f32, f32, s32, s32, s32, f32 *, f32, s32))particle_spawn_sparkle)(position, 8, size, size, 0x7F076007, 0, rand_int(-3, 3), velocity, 0.0f, 0);
        half_size = size * 0.5f;
        ((void (*)(f32 *, s32, f32, f32, s32, s32, s32, f32 *, f32, s32))particle_spawn_sparkle)(position, 8, half_size, half_size, 0x7F075F07, 0, rand_int(-3, 3), velocity, 0.0f, 0);
    }
}
/* localdecomp:end func_L13_003B3F58 */

/* localdecomp:start func_L13_003B40A0 */
#include "vu0.h"

typedef struct {
    u8 pad0[0x18];
    u8 x18;
    u8 x19;
    u16 x1A;
    u8 pad1C[0x14];
} __attribute__((aligned(16))) S_003B40A0;

typedef struct {
    u8 pad0[0x18];
    u8 *x18;
    u8 pad1C[4];
    vu0_v4 x20;
} BeamCollResult;

typedef struct {
    u8 pad0[0x184];
    u8 *x184;
    u8 pad188[0x1A0 - 0x188];
    u8 *x1A0;
} BeamParticleTextureLists;

extern u8 *coll_hit_moby[];
extern BeamCollResult coll_result;
extern vu0_v4 coll_hit_point_holostar_ratchet;
extern BeamParticleTextureLists particle_texture_lists_holostar_ratchet;
extern f32 zero_vector[2];
__asm__(".extern D_L13_001D66B0, 16");

extern void vec_set_length(void *, void *, f32);
extern f32 vec_distance_xy(void *, void *);
extern s32 fast_subtract_rotations_cf(void *);
extern void moby_remove(void *);
extern void damage_info_fill(void *, void *, s32, f32, void *);
extern void moby_list_coll_on(void);
extern void moby_list_coll_off(void);
extern s32 coll_line(void *, void *, s32, void *, void *);
extern f32 vec_length(void *);
extern void beam_l13_hit_sparks(u8 *);
extern s32 rand_int(s32, s32);
extern u8 *particle_spawn_sprite(void *, void *, s32, u32, s32, s32, s32, f32, f32, f32, s32);
extern f32 rand_range(f32, f32);
extern void draw_callback2_add(void *, void *);
extern void beam_draw(void *);
extern void particle_spawn_sparkle(f32 *, s32, s32, s32, s32, f32 *, f32, f32, f32, s32);

/* Update of a beam shot: lengthens it each frame, damages what the line hits, cuts it at the
   first obstacle with sparks, sheds particles and queues its drawing. It deletes itself when its
   life timer runs out. */
void beam_update(u8 *moby) {
    vu0_v4 end_pos;
    vu0_v4 step;
    S_003B40A0 damage_info;
    vu0_v4 push;
    vu0_v4 span;
    u8 *pvars;
    u8 *hit_moby;
    void *skip_moby;
    s32 hit;
    s32 min_life;
    s32 max_life;
    s32 i;
    f32 width;

    pvars = *(u8 **)(moby + 0x68);
    vec_set_length(&end_pos, pvars, *(f32 *)(pvars + 0x30));
    vec_add_ab(&end_pos, pvars + 0x10, &end_pos);
    vec_set_length(&step, pvars, 0.90000004f);
    if (pvars[0x25] < 0x3A) {
        if (vec_distance_xy(pvars + 0x10, &end_pos) > 3.0000002f) {
            vec_add_ab(pvars + 0x10, pvars + 0x10, &step);
        }
    }
    if (fast_subtract_rotations_cf(pvars + 0x25) != 0) {
        moby_remove(moby);
        return;
    }
    *(f32 *)(pvars + 0x30) = *(f32 *)(pvars + 0x30) + 0.90000004f;
    if (pvars[0x25] < 0xD) {
        width = *(f32 *)(pvars + 0x2C) - 0.15f;
        *(f32 *)(pvars + 0x2C) = width;
        if (width < 0.0f) {
            *(f32 *)(pvars + 0x2C) = 0.0f;
        }
    }
    vec_set_length(&push, pvars, 1.0f);
    damage_info_fill(&damage_info, moby, *(s32 *)(pvars + 0x20), (f32)pvars[0x24], &push);
    damage_info.x18 = 1;
    damage_info.x19 = 1;
    damage_info.x1A = *(u16 *)(moby + 0xAA);
    skip_moby = *(void **)(moby + 0xB8);
    moby_list_coll_on();
    hit = coll_line(pvars + 0x10, &end_pos, 0x10, skip_moby, &damage_info);
    if (hit != 0) {
        hit_moby = coll_hit_moby[0];
        if (hit_moby != 0 && *(s16 *)(hit_moby + 0xAA) == 0x186D && hit_moby[0x20] != 2 && hit_moby[0x20] != 5) {
            hit_moby[0x20] = 4;
        }
    }
    moby_list_coll_off();
    if (hit != 0) {
        u8 *q = coll_result.x18;

        if (q == 0 || *(s16 *)(q + 0xAA) == 0x1868) {
            *(s32 *)(pvars + 0x34) = 1;
            *(vu0_q *)&end_pos = *(vu0_q *)&coll_result.x20;
            vec_sub_ab(&span, &end_pos, pvars + 0x10);
            *(f32 *)(pvars + 0x30) = vec_length(&span);
            beam_l13_hit_sparks(moby);
        }
    }
    skip_moby = *(void **)(moby + 0xB8);
    moby_list_coll_on();
    hit = coll_line(pvars + 0x10, &end_pos, 0x12, skip_moby, 0);
    if (hit != 0) {
        hit_moby = coll_hit_moby[0];
        if (hit_moby != 0 && *(s16 *)(hit_moby + 0xAA) == 0x186D && hit_moby[0x20] != 2 && hit_moby[0x20] != 5) {
            hit_moby[0x20] = 4;
        }
    }
    moby_list_coll_off();
    if (hit != 0) {
        *(s32 *)(pvars + 0x34) = 1;
        *(vu0_q *)&end_pos = *(vu0_q *)&coll_hit_point_holostar_ratchet;
        vec_sub_ab(&span, &end_pos, pvars + 0x10);
        *(f32 *)(pvars + 0x30) = vec_length(&span);
        beam_l13_hit_sparks(moby);
    }
    max_life = 0x1E;
    min_life = 0x14;
    if (*(s32 *)(pvars + 0x34) != 0) {
        max_life = 5;
        min_life = 3;
    }
    if (pvars[0x25] >= 0xA) {
        u8 *p;
        s32 n;

        p = ((u8 * (*)(f32 *, s32, s32, s32, s32, f32 *, f32, f32, f32, s32))particle_spawn_sparkle)(
            (f32 *)(pvars + 0x10), 8, 0xAF076007, 0, 2, zero_vector, 2.0f, 0.0f, 0.0f, 0);
        if (p != 0) {
            p[3] = 0x44;
        }
    }
    for (i = 0; i < 2; i++) {
        u8 *p;
        s32 n;

        n = (rand_int(min_life, max_life) * 5 + 2) / 6;
        p = particle_spawn_sprite(&end_pos, zero_vector, n, 0x96309, rand_int(-5, 5), 0x4F, 0, 262500.0f, 0.0f, -0.00040000002f,
                              0);
        if (p != 0) {
            p[2] = particle_texture_lists_holostar_ratchet.x1A0[rand_int(0, 3)];
        }
    }
    span = end_pos;
    for (i = 0; i < 2; i++) {
        u8 *p;
        s32 n;

        span.x += rand_range(-0.2f, 0.2f);
        span.y += rand_range(-0.2f, 0.2f);
        span.z += rand_range(-0.2f, 0.2f);
        n = (rand_int(min_life, max_life) * 5 + 2) / 6;
        p = particle_spawn_sprite(&span, zero_vector, n, 0x509650, rand_int(-5, 5), 0x4F, 0, 262500.0f, 0.0f, -0.00040000002f,
                              0);
        if (p != 0) {
            p[2] = particle_texture_lists_holostar_ratchet.x184[5];
        }
    }
    draw_callback2_add(beam_draw, moby);
}
/* localdecomp:end func_L13_003B40A0 */
