#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_weapons.h"
#include "structs/moby.h"

extern void vec_set_length_us(void *, void *, f32);
#include "vu0.h"
#include "structs/vector.h"
#include "structs/weapons_types.h"

/* localdecomp:start func_L39_0053BFC0 */
#include "vu0.h"


extern u8 hero_value_decode_table_us[];
extern u8 coll_hit_point_mp_us[];
extern Vec4f D_L39_0024AEE0_0053BFC0 __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024AEE0_0053BFC0, 4");
extern Vec4f held_10a5_launch_offset_us __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024AEF0, 4");

extern void mp_player_find_by_moby(struct Moby *, u8 **);
extern void vec4_transform_us(void *, void *, void *);
extern void throw_velocity_solve_mp(Held10A5HeroView *, Vec4f *, void *, s32, s32, f32, f32, f32, f32);
extern s32 timer_tick_us(void *);
extern s32 gadget_event_take_us(void *p, s32 a1, s32 a2, s32 a3);
extern s32 player_moby_list_full(s32 arg0);
extern s32 pad_buttons_latest_mp(s32);
extern s32 moby_play_sound_mp(s32, s32, void *);
extern void hero_fire_anim_start_mp_us(void *, s32);
extern void vec_rotate_by_matrix_us(void *, void *, void *);
extern s32 coll_line_us(void *, void *, s32, void *, s32);
extern void vec_reflect(f32 *, f32 *, f32 *);
extern void hero_ammo_use_mp(void *, s32, s32);
extern u8 *deployable_10a9_spawn_mp_us(s32 a0, u8 *a1, u8 *a2, u8 *a3, s32 a4, f32 a5);
extern void hero_point_local_mp(u8 *, f32 *, s32, f32, f32, f32);
extern void vec_scale_us(void *, void *, f32);
extern s32 projectile_path_trace_us(u8 *, f32, u8 *, u8 *, u8 *, u8 *, s32, s32, s32, s32, s32);
extern void draw_callback_add(void *, void *);
extern void held_10a5_draw(u8 *a0);

static __inline__ u32 decode_0053C758(u8 *p) {
    Held10A5ScrambleBuffer buf;
    s32 n;
    s32 k;
    s32 m;
    s32 i;
    u8 *d;

    if (*p == 0) {
        return 0;
    }
    n = *p;
    k = ((u32)p - n) & 7;
    m = n + 1;
    d = buf.b;
    for (i = 0; i < 40; i += 5) {
        *d++ = hero_value_decode_table_us[m + ((k + i) & 7) * 255];
    }
    buf.w[0] ^= (u32)p;
    buf.w[1] ^= buf.w[0];
    return buf.w[1];
}

/* Per-tick update of the held weapon of class 0x10A5: computes the throw velocity, plays its
   sounds from the player's state, launches a shot with `deployable_10a9_spawn_mp` on the fire
   event or button, and predicts the landing point for the aim marker. */
void held_10a5_update_mp_us(struct Moby *a0) {
    struct ProjectilePathTraceVars *m;
    Held10A5HeroView *o;
    s32 res;
    s32 flag;
    s32 r;
    Vec4f pos;
    u8 net;
    s32 kind;

    kind = 0;
    m = a0->pvar;
    if (a0->state == 0) {
        mp_player_find_by_moby(a0, (u8 **)&m->player);
    }
    o = m->player;
    vec4_transform_us(&pos, &D_L39_0024AEE0_0053BFC0, &o->unk_20);
    vec_add_ab(&pos, &pos, &o->unk_A0);
    throw_velocity_solve_mp(o, m->velocity2, &pos, 0, 0, 1.5f,
                      (decode_0053C758(&o->unk_19E4) ^ 0x1D) == 0 ? 8.0f : 5.0f, 0.0166666675f * 6.0f, 0.003333333414f);
    if ((decode_0053C758(&o->unk_19E4) ^ 0x1D) == 0) {
        timer_tick_us(&o->unk_2470);
    } else {
        o->unk_2470 = 0x28;
    }
    switch (a0->state) {
    case 0:
        a0->state = 1;
        m->unk_48 = 1;
        m->found = 0;
        o->unk_1A0D = 0;
    case 1: {
        Held10A5AnimEventData s;

        res = gadget_event_take_us(o->unk_1A40, 0, 1, (s32)&s);
        if (res == 8) {
            Vec4f *v = &m->velocity;
            v->x = s.x;
            v->y = s.y;
            v->z = s.z;
            v->w = 0.0f;
        }
        if (player_moby_list_full(o->player) != 0 || m->unk_48 == 0) {
            o->unk_1A0D = 1;
        } else if (o->unk_1A07 == 0) {
            o->unk_1A0D = 0;
        }
        if (o->unk_1A14 != 0 && o->unk_1A0D != 0 && (pad_buttons_latest_mp(o->unk_2534) & o->unk_460) != 0 &&
            m->unk_58 == 0 && o->unk_1A07 == 0) {
            if ((decode_0053C758(&o->unk_19E4) ^ 0x22) != 0) {
                moby_play_sound_mp(3, 0, a0);
                m->unk_58 = 1;
            }
        }
        if ((pad_buttons_latest_mp(o->unk_2534) & o->unk_460) == 0) {
            m->unk_58 = 0;
        }
        if ((decode_0053C758(&o->unk_19E4) ^ 0x1D) == 0 && res == 8) {
            hero_fire_anim_start_mp_us(o, -1);
        }
        if (o->unk_1A14 != 0 && o->unk_1A07 != 0 && o->unk_30C == 1) {
            moby_play_sound_mp(2, 0, a0);
        }
        net = o->unk_1A14;
        if (net != 0 && kind == 4) {
            moby_play_sound_mp(1, 0, a0);
        }
        if (player_moby_list_full(o->player) == 0 &&
            (o->unk_24FF != 0 || (o->unk_1A07 != 0 && o->unk_30C == 0x11) ||
             ((decode_0053C758(&o->unk_19E4) ^ 0x22) == 0 && o->unk_2F0 == 0x10))) {
            Vec4f tmp;

            flag = o->unk_24FF != 0;
            if (o->unk_24FF != 0) {
                if (o->unk_18F0.f != 0.0f) {
                    *(vu0_q *)&pos = o->unk_18F0.q;
                }
                o->unk_24FF = 0;
            } else {
                Vec4f *pp = &pos;

                *(vu0_q *)pp = o->unk_730;
                vec_rotate_by_matrix_us(&tmp, &held_10a5_launch_offset_us, a0->matrix);
                vec_add_ab(pp, pp, &tmp);
                if (o->unk_18F0.f != 0.0f && coll_line_us(&o->unk_18F0, pp, 0x22, 0, 0) != 0) {
                    *(vu0_q *)&pos = o->unk_18F0.q;
                    flag = 1;
                }
            }
            if (flag) {
                vec_set_length_us(&tmp, &o->unk_20, -1.0f);
                vec_reflect(&m->velocity.x, &m->velocity.x, (f32 *)&tmp);
                vec_add_ab(&pos, &pos, &m->velocity);
            }
            hero_ammo_use_mp(o, 0xC, 1);
            deployable_10a9_spawn_mp_us((s32)a0, (u8 *)o, (u8 *)&pos, &m->velocity, flag, 1.0f);
            a0->state = 3;
            m->timer = 0x2D;
        }
        break;
    }
    case 3:
        o->unk_1A0D = 1;
        if (timer_tick_us(&m->timer) != 0) {
            a0->state = 1;
        }
        break;
    }
    r = 0;
    if (o->unk_1A14 != 0) {
        Vec4f tmp;

        hero_point_local_mp((u8 *)o, (f32 *)&tmp, 1, 0.0f, 0.0f, 0.37f);
        if (coll_line_us(&tmp, &pos, 0x32, a0, 0) != 0) {
            vec_scale_us(&m->ignore_moby, coll_hit_point_mp_us + 0x20, 0.0009765625f);
            *(vu0_q *)&m->normal = *(vu0_q *)coll_hit_point_mp_us;
            r = 1;
        } else {
            r = projectile_path_trace_us((u8 *)o, 0.003055555746f, (u8 *)&pos, m->velocity2, (u8 *)m, &m->ignore_moby, 0, 1, 0, 0, 0);
        }
    }
    m->found = r;
    if (r != 0) {
        draw_callback_add(held_10a5_draw, a0);
    }
}
/* localdecomp:end func_L39_0053BFC0 */
