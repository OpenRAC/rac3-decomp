#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/mp_hero.h"
#include "structs/moby.h"
#include "structs/shared_hero_records.h"
#include "structs/hero_types.h"

/*
 * NTSC-U version of `hero_update_timers_mp`. Constants changed from PAL to NTSC-U: 0.1 ->
 * 0.0833333; 0.2 -> 0.166667; 0.08 -> 0.0666667; 9 -> 11; 0.34 -> 0.283333; 0.002 -> 0.00166667;
 * 0.02 -> 0.0166667.
 */
extern u8 hero_value_decode_table_us[];

/* localdecomp:start func_L39_00621E80 */
#include "vu0.h"
#include "structs/guber.h"


extern u8 hero_value_spare_handle_us[];
extern u32 mp_menu_frame_count_us;

extern void hero_orientation_update_mp_us(struct MpHero *);
extern s32 timer_tick_short_us(void *);
extern s32 timer_tick_seconds(void *);
extern s32 timer_tick_us(void *);
extern void hero_nametags_queue_mp(struct MpHero *);
extern u8 *moby_get_guber(void *);
extern void vec_to_moby_space_us(void *, void *, void *, void *);
extern void vec_rotate_by_matrix_us(void *, void *, void *);
extern void vec_set_length_us(void *, void *, f32);
extern void damage_queue_add(void *, void *, s32, void *, void *, f32);
extern s32 mp_profile_flag_test_us(void *, s32);
extern void help_show_mp_us(void *, s32);
extern s32 pad_pressed_within(s32, s32, s32, s32);
extern s32 hero_held_item_mp(void *);
extern f32 hero_up_component_mp(struct MpHero *, f32 *);
extern void vec_scale_us(void *, void *, f32);
extern f32 vec_length_us(void *);
extern void hero_push_off_point_mp_us(struct MpHero *);
extern void hero_point_local_mp(struct MpHero *, f32 *, s32, f32, f32, f32);
extern void hero_die_mp_us(void *, s32);


static inline void Prep_00624658(u8 *q) {
    if (*q == 0) {
        *q = ++hero_value_decode_table_us[0];
    } else {
        s32 t = *q;
        *q = hero_value_spare_handle_us[0];
        hero_value_spare_handle_us[0] = t;
    }
}

static inline void Set16_00624658(u8 *q, s16 v) {
    u8 *hk = q;
    HeroUpdateTimersHeroValueDecodeBuffer buf;
    u32 key = 0;
    s32 k = 0;
    s32 m = 0;
    s32 i;
    u8 *d = 0;

    Prep_00624658(q);
    k = ((u32)q - *q) & 7;
    buf.h[2] = v;
    key = ((u32 *)hero_value_decode_table_us)[((u32)hk * mp_menu_frame_count_us) % 510];
    buf.w[0] = (u32)q ^ key;
    buf.w[1] = ((buf.w[1] & 0xFFFF) | (buf.w[1] << 16)) ^ key;
    m = *q + 1;
    d = buf.b;
    for (i = 0; i < 24; i += 3) {
        hero_value_decode_table_us[m + ((k + i) & 7) * 255] = *d++;
    }
}

static inline u16 Dec16_00624658(u8 *q) {
    HeroUpdateTimersHeroValueDecodeBuffer buf;
    u32 a = 0;
    u32 b = 0;
    s32 n = 0;
    s32 k = 0;
    s32 m = 0;
    s32 i;
    u8 *d = 0;

    if (*q == 0) {
        return 0;
    }
    n = *q;
    k = ((u32)q - n) & 7;
    m = n + 1;
    d = buf.b;
    for (i = 0; i < 24; i += 3) {
        *d++ = hero_value_decode_table_us[m + ((k + i) & 7) * 255];
    }
    a = buf.w[0] ^ (u32)q;
    b = buf.w[1] ^ a;
    buf.w[0] = a;
    buf.w[1] = (b >> 16) / (((b ^ (b >> 16)) << 16) + 1);
    return buf.h[2];
}

static inline u8 DecB_00624658(u8 *q) {
    HeroUpdateTimersHeroValueDecodeBuffer buf;
    u32 a = 0;
    u32 b = 0;
    s32 n = 0;
    s32 k = 0;
    s32 m = 0;
    s32 i;
    u8 *d = 0;

    if (*q == 0) {
        return 0;
    }
    n = *q;
    k = ((u32)q - n) & 7;
    m = n + 1;
    d = buf.b;
    for (i = 0; i < 24; i += 3) {
        *d++ = hero_value_decode_table_us[m + ((k + i) & 7) * 255];
    }
    a = buf.w[0] ^ (u32)q;
    b = buf.w[1] ^ a;
    buf.w[0] = a;
    buf.w[1] = (b >> 16) / (((b ^ (b >> 16)) << 16) + 1);
    return buf.b[4];
}

static inline u32 Dec32_00624658(u8 *q) {
    HeroUpdateTimersHeroValueDecodeBuffer buf;
    u32 a = 0;
    s32 n = 0;
    s32 k = 0;
    s32 m = 0;
    s32 i;
    u8 *d = 0;

    if (*q == 0) {
        return 0;
    }
    n = *q;
    k = ((u32)q - n) & 7;
    m = n + 1;
    d = buf.b;
    for (i = 0; i < 40; i += 5) {
        *d++ = hero_value_decode_table_us[m + ((k + i) & 7) * 255];
    }
    a = buf.w[0] ^ (u32)q;
    buf.w[0] = a;
    buf.w[1] ^= a;
    return buf.w[1];
}

static inline s32 Get16_00624658(u8 *q) {
    return (s16)Dec16_00624658(q);
}

static inline void Sub16_00624658(u8 *q, s32 d) {
    s32 v = Get16_00624658(q) - d;
    Set16_00624658(q, v);
}


/* Per-tick upkeep of a multiplayer hero: advances his counters and timers, hurts him when a fast
   class 0x107C moby (probably a vehicle) runs into him, counts how long a falling hero has barely
   moved, and kills him below height 1. */
void hero_update_timers_mp_us(void *ratchet) {
    struct MpHero *g = ratchet;

    if (DecB_00624658(g->unk_1A18) == 0) {
        hero_orientation_update_mp_us(g);
    }
    (g->state_timer)++;
    (g->state_type_frames)++;
    (g->substate_frames)++;
    (g->anim_frames_played)++;
    (g->unk_31E)++;
    timer_tick_short_us(&g->timer_320);
    if (Get16_00624658(g->unk_311) > 0) {
        Sub16_00624658(g->unk_311, 1);
    } else {
        Set16_00624658(g->unk_311, 0);
    }
    timer_tick_short_us(&g->timer_30A);
    if (Get16_00624658(g->unk_31B) > 0) {
        Sub16_00624658(g->unk_31B, 1);
    } else {
        Set16_00624658(g->unk_31B, 0);
    }
    timer_tick_short_us(&g->timer_308);
    timer_tick_short_us(&g->timer_332);
    if (Get16_00624658(g->unk_313) > 0) {
        Sub16_00624658(g->unk_313, 1);
    } else {
        Set16_00624658(g->unk_313, 0);
    }
    timer_tick_seconds(&g->timer_328);
    timer_tick_short_us(&g->timer_32C);
    timer_tick_short_us(&g->timer_334);
    if (Get16_00624658(g->unk_316) > 0) {
        Sub16_00624658(g->unk_316, 1);
    } else {
        Set16_00624658(g->unk_316, 0);
    }
    timer_tick_short_us(&g->timer_336);
    if (Get16_00624658(g->unk_318) > 0) {
        Sub16_00624658(g->unk_318, 1);
    } else {
        Set16_00624658(g->unk_318, 0);
    }
    if (Get16_00624658(g->unk_314) > 0) {
        Sub16_00624658(g->unk_314, 1);
    } else {
        Set16_00624658(g->unk_314, 0);
    }
    timer_tick_short_us(&g->timer_32E);
    timer_tick_short_us(&g->timer_33E);
    timer_tick_short_us(&g->timer_340);
    timer_tick_short_us(&g->timer_342);
    if (Get16_00624658(g->unk_31A) > 0) {
        Sub16_00624658(g->unk_31A, 1);
    } else {
        Set16_00624658(g->unk_31A, 0);
    }
    if (Get16_00624658(g->unk_312) > 0) {
        Sub16_00624658(g->unk_312, 1);
    } else {
        Set16_00624658(g->unk_312, 0);
    }
    timer_tick_short_us(&g->timer_348);
    timer_tick_short_us(g->unk_34A);
    timer_tick_us(&g->timer_35C);
    timer_tick_us(&g->timer_360);
    if ((Dec32_00624658(g->state_type) ^ 0x14) != 0 && (Dec32_00624658(&g->state) ^ 0x7A) != 0) {
        (g->counter)++;
    } else {
        g->counter = 0;
    }
    hero_nametags_queue_mp(g);
    if (g->firing != 0) {
        (g->unk_30C)++;
    } else {
        g->unk_30C = 0;
    }
    {
        struct Moby *p = (u8 *)g->ground_moby;
        if (p != 0 && p->oclass == 0x107C &&
            (g->timer_360 == 0 || (u8 *)g->unk_2578 != p)) {
            struct HeroUpdateTimersGroundGuber *o = moby_get_guber(p);
            f32 a = fabs_asm(o->unk_310);
            if (0.0833333358f < a) {
                f32 v[4] __attribute__((aligned(16)));
                void *t;
                f32 s;
                vec_sub_ba(v, &g->position, &p->position);
                vec_to_moby_space_us(p, v, v, 0);
                *(s32 *)&v[0] = 0;
                s = (v[1] < v[0]) ? -1.0f : 1.0f;
                v[1] = s;
                v[2] = v[0];
                vec_rotate_by_matrix_us(v, v, &p->matrix[0]);
                vec_set_length_us(v, v, 0.166666672f);
                v[2] = 0.0666666701f;
                t = 0;
                if (o->hands_off_stick != 0) {
                    t = ((HeroUpdateTimersGroundGuberUnk2D8 *)o->hands_off_stick)->unk_2524;
                }
                if (g->ground_frames >= 11 &&
                    ((u8 *)g->unk_2CC == 0 || ((struct Moby *)g->unk_2CC)->oclass != 0x107C) &&
                    0.283333361f < o->unk_310) {
                    Set16_00624658(g->unk_313, 1000);
                    damage_queue_add((void *)g->body_moby, t, 8, &g->wall_contact_point, v, 20.0f);
                } else {
                    s = a / 0.283333361f;
                    if (1.0f < s) {
                        s = 1.0f;
                    }
                    damage_queue_add((void *)g->body_moby, t, 1, &g->wall_contact_point, v, s * 4.0f + 2.0f);
                }
            }
        }
    }
    if (g->gravity_mode == 1 && mp_profile_flag_test_us(g, 0xB) == 0) {
        help_show_mp_us(g, 0xB);
    }
    if (g->gravity_mode != 0 && Dec32_00624658(g->state_type) == 0 && g->ground_frames != 0 &&
        g->full_speed < 0.00166666682f && g->unk_1B4 < 0.00166666682f) {
        g->position = g->unk_100;
    }
    if ((g->lockon_strafing != 0 ||
         (g->look_cam_mode == 1 && pad_pressed_within(0x28, 2, 0, (s32)g->pad) != 0 &&
          hero_held_item_mp(g) != 10)) &&
        (Dec32_00624658(&g->state) ^ 0x10) != 0) {
        g->unk_324 = 0;
    } else {
        (g->unk_324)++;
    }
    if (g->air_frames != 0 && hero_up_component_mp(g, &g->velocity.x) < 0.0f) {
        if (g->pos_history_count == 0x20) {
            f32 sum[4] __attribute__((aligned(16)));
            s32 i;
            s32 n = 8;
            qzero(sum);

            for (i = 0; i < n; i++) {
                f32 d[4] __attribute__((aligned(16)));
                s32 j0 = (g->pos_history_next - i + 31) % 32;
                s32 j1 = (g->pos_history_next - i + 30) % 32;
                vec_sub_ab(d, (u8 *)&g->unk_1DB4[12] + j0 * 16, (u8 *)&g->unk_1DB4[12] + j1 * 16);
                vec_add_ab(sum, sum, d);
            }
            vec_scale_us(sum, sum, 1.0f / n);
            if (vec_length_us(sum) < 0.0166666675f) {
                (g->stuck_frames)++;
            } else {
                g->stuck_frames = 0;
            }
        }
    } else {
        g->stuck_frames = 0;
    }
    hero_push_off_point_mp_us(g);
    hero_point_local_mp(g, &g->body_center.x, 1, 0.0f, 0.0f, 0.7f);
    if (g->position.z < 1.0f) {
        (((struct GuberVtable *) g->vtable)->set_state)(g, 0x76, 1, 0, 1);
        hero_die_mp_us(g, 0);
    }
}
/* localdecomp:end func_L39_00621E80 */
