#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/render_types.h"

/* localdecomp:start func_L39_0052A498 */
#include "vu0.h"


extern u8 hero_value_decode_table_us[];
extern vu0_v4 swingshot_joint_0_position_us __attribute__((section(".sdata")));
extern f32 swingshot_joint_1_position_us[] __attribute__((section(".sdata")));
extern s32 D_L39_0024AB94;
__asm__(".extern D_L39_0024AB94, 4");

extern void mp_player_find_by_moby(SwingshotMoby *, void *);
extern SwingshotClawInstance *swingshot_claw_spawn_us(SwingshotMoby *, f32);
extern void reticle_marker_add(s32, SwingshotMoby *, u32, void *, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32);
extern void moby_point_position_us(SwingshotMoby *, s32, void *);
extern f32 vec_distance_us(void *, void *);
extern f32 vec_length_us(void *);
extern void vec_set_length_us(void *, void *, f32);
extern void draw_callback2_add(void (*)(SwingshotMoby *), SwingshotMoby *);
extern void draw_callback_add(void (*)(SwingshotMoby *), SwingshotMoby *);
extern void electric_arc_update(SwingshotMoby *);
extern void hook_gadget_glow_draw_us(SwingshotMoby *);
extern s32 moby_play_sound_mp(s32, s32, SwingshotMoby *);
extern s32 gadget_event_take_us(void *, s32, s32, s32);
extern s32 timer_tick_us(void *);
extern void swingshot_cable_draw_us(SwingshotMoby *);


static __inline__ u32 Dec_0052AA00(u8 *q) {
    SwingshotUpdateView buf;
    u32 a;
    u32 b;
    s32 n;
    s32 k;
    s32 m;
    s32 i;
    u8 *d;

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
    b = buf.w[1] ^ a;
    buf.w[0] = a;
    buf.w[1] = b;
    return b;
}

static __inline__ u32 DecQ_0052AA00(u8 *q, SwingshotUpdateView *buf) {
    u32 a;
    u32 b;
    s32 n;
    s32 k;
    s32 m;
    s32 i;
    u8 *d;

    if (*q == 0) {
        return 0;
    }
    n = *q;
    k = ((u32)q - n) & 7;
    m = n + 1;
    d = buf->b;
    for (i = 0; i < 40; i += 5) {
        *d++ = hero_value_decode_table_us[m + ((k + i) & 7) * 255];
    }
    a = buf->w[0] ^ (u32)q;
    b = buf->w[1] ^ a;
    buf->w[0] = a;
    buf->w[1] = b;
    return b;
}

/* Update of the held swingshot (probably the Hypershot): creates its claw, shows markers over
   swing targets, and runs the states that fire the claw at the target, hold it there while the
   player swings and reel it back. */
void swingshot_update_us(SwingshotMoby *self) {
    SwingshotVars *obj;
    SwingshotHero *g;
    SwingshotClawFlight *q;
    f32 d;
    s32 n;

    obj = self->pvar;
    if (self->state == 0) {
        mp_player_find_by_moby(self, &obj->player);
    }
    g = obj->player;
    if ((Dec_0052AA00(&g->scrambled) ^ 1) == 0) {
        g->vt->fn34(g, 0x1D, 1, 0, 1);
    }
    if (obj != 0) {
        q = 0;
        if (obj->unk_14 == 0) {
            obj->unk_14 = swingshot_claw_spawn_us(self, 0.8000000715255737f);
        }
        if (obj->unk_14 != 0) {
            q = obj->unk_14->claw_pvars;
        }
        if ((Dec_0052AA00(&g->scrambled) ^ 1) == 0 || (Dec_0052AA00(&g->scrambled) ^ 0x1D) == 0) {
            if (g->state_timer >= 2) {
                if (g->is_local != 0) {
                    reticle_marker_add(g->player, self, 0xFF0000FF, 0, 0x24, -1, 4, 1.0f, 0.0f, 90.0f, 0.5f, 0.5f, 40.0f, 40.0f);
                }
                if (g->best_target != 0) {
                    u8 *pos = g->best_target + 0x10;
                    if (g->is_local != 0) {
                        reticle_marker_add(g->player, self, 0xFFFF0000, pos, 0x24, -1, 4, 1.4f, 0.0f, 90.0f, 0.5f, 0.5f, 40.0f, 40.0f);
                    }
                }
            }
        }
        moby_point_position_us(self, 0, &swingshot_joint_0_position_us);
        moby_point_position_us(self, 1, &swingshot_joint_1_position_us);
        {
        vu0_v4 sv = swingshot_joint_0_position_us;
        SwingshotCableDrawView b;
        vu0_v4 a;
        swingshot_joint_1_position_us[2] -= 0.02f;
        if ((u32)(self->state - 2) >= 0x13) {
            if (obj->unk_14 != 0) {
                moby_point_position_us(self, 0, &obj->unk_14->unk_10);
                obj->unk_14->m = self->m;
                obj->unk_14->unk_34 |= 0x41;
            }
        }
        switch (self->state) {
        case 0:
        case 1:
            if (self->anim_flags & 2) {
                self->state = 1;
            }
            gadget_event_take_us(&g->unk_1A40, 0, 1, 0);
            if ((DecQ_0052AA00(&g->scrambled, &b.buf) ^ 0x2B) == 0 && q != 0 && g->swing_target_moby != 0) {
                d = vec_distance_us(g->swing_target_moby + 0x10, &obj->unk_14->unk_10);
                n = g->unk_470 <= 0x1D ? 5 : 7;
                q->unk_04 = d / (f32)n;
                obj->unk_20 = 0.28f;
                obj->unk_1C = 1.0f;
                obj->unk_18 = 0;
                moby_play_sound_mp(0, 0, self);
                self->state = 9;
            }
            break;
        case 6:
            draw_callback2_add(swingshot_cable_draw_us, self);
            q->unk_04 = 1.3333333730697632f;
            self->state = 7;
            break;
        case 7: {
            moby_point_position_us(self, 0, &a);
            vec_sub_ab(&b.v, &a, &obj->unk_14->unk_10);
            d = q->unk_04;
            d += vec_length_us(g->unk_180);
            if (d < vec_distance_us(&obj->unk_14->unk_10, &a)) {
                vec_set_length_us(&b.v, &b.v, d);
                vec_add_ba(&obj->unk_14->unk_10, &obj->unk_14->unk_10, &b.v);
                draw_callback2_add(swingshot_cable_draw_us, self);
            } else {
                obj->unk_14->unk_10 = a;
                self->state = 1;
            }
            break;
        }
        case 9: {
            draw_callback2_add(swingshot_cable_draw_us, self);
            vec_sub_ab(&b.v, g->swing_target_moby + 0x10, &obj->unk_14->unk_10);
            if (q->unk_04 < vec_length_us(&b.v)) {
                vec_set_length_us(&b.v, &b.v, q->unk_04);
                vec_add_ba(&obj->unk_14->unk_10, &obj->unk_14->unk_10, &b.v);
            } else {
                obj->unk_14->unk_10 = ((SwingshotHeroUnk15E4 *)g->swing_target_moby)->unk_10;
                self->state = 0xB;
                moby_play_sound_mp(1, 0, self);
            }
            break;
        }
        case 10:
            draw_callback2_add(swingshot_cable_draw_us, self);
            self->state = 0xB;
            break;
        case 11:
            draw_callback2_add(swingshot_cable_draw_us, self);
            obj->unk_20 *= 0.4000000059604645f;
            obj->unk_18 += DEG_TO_RAD(40.0f);
            if (obj->unk_20 < 0.16800001f) {
                g->swing_hooked = 1;
                self->state = 0xC;
            }
            break;
        case 12:
            if (g->swing_target_moby != 0) {
                obj->unk_14->unk_10 = ((SwingshotHeroUnk15E4 *)g->swing_target_moby)->unk_10;
            }
            obj->unk_20 *= 0.4000000059604645f;
            obj->unk_18 += DEG_TO_RAD(40.0f);
            draw_callback2_add(swingshot_cable_draw_us, self);
            if ((DecQ_0052AA00(&g->scrambled, &b.buf) ^ 0x2B) != 0) {
                self->state = 0xD;
            }
            break;
        case 13:
            draw_callback2_add(swingshot_cable_draw_us, self);
            q->unk_04 = 1.3333333730697632f;
            self->state = 0xE;
            break;
        case 14: {
            moby_point_position_us(self, 0, &a);
            vec_sub_ab(&b.v, &a, &obj->unk_14->unk_10);
            if (q->unk_04 < vec_distance_us(&obj->unk_14->unk_10, &a)) {
                vec_set_length_us(&b.v, &b.v, q->unk_04);
                vec_add_ba(&obj->unk_14->unk_10, &obj->unk_14->unk_10, &b.v);
                draw_callback2_add(swingshot_cable_draw_us, self);
            } else {
                obj->unk_14->unk_10 = a;
                self->state = 1;
            }
            if ((Dec_0052AA00(&g->scrambled) ^ 0x2B) == 0 && q != 0 && g->swing_target_moby != 0) {
                q->unk_04 = vec_distance_us(g->swing_target_moby + 0x10, &obj->unk_14->unk_10) / 10.0f;
                obj->unk_18 = 0;
                obj->unk_20 = 0;
                obj->unk_1C = 1.0f;
                self->state = 9;
            }
            break;
        }
        case 25:
            break;
        case 22:
            if (timer_tick_us(&D_L39_0024AB94) != 0) {
                g->anim_speed = 1.0f;
                D_L39_0024AB94 = 7;
                self->state = 0x17;
            }
            break;
        }
        }
        electric_arc_update(self);
        if ((self->unk_34 ^ 1) & 1) {
            if (g != 0) {
                if (g->unk_2488 == 0) {
                    draw_callback_add(hook_gadget_glow_draw_us, self);
                }
            }
        }
    }
}
/* localdecomp:end func_L39_0052A498 */
