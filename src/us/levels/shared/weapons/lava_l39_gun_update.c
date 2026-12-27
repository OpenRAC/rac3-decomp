#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_audio.h"
#include "structs/moby.h"
#include "structs/mp_hero.h"
#include "structs/shared_hero_records.h"
#include "structs/globals_weapons.h"
#include "structs/weapons_types.h"

extern void vec_set_length_us(void *, void *, f32);

/* localdecomp:start func_L39_00521E88 */
#include "vu0.h"
#include "structs/guber.h"


extern u8 lava_splat_buffers_mp_us[];
extern u8 D_L39_00387340[];
extern u8 lava_stream_point_buffers_mp_us[];
extern u8 mp_sound_state_us[];
extern u8 *mp_player_objects_us[8] __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024CF20, 32");
extern struct MpWeaponTable mp_weapon_table_us[];
extern u8 *coll_query_moby_list_us[];
extern u8 hero_value_decode_table_us[];
extern s32 frame_count_mp_us;
extern f32 D_L39_0024AAD0_00521E88;
extern f32 lava_stream_lod_mid_dist_mp_us;
extern f32 D_L39_0024AAD8_00521E88;
extern f32 lava_stream_view_dist_mp_us;
extern f32 D_L39_0024AAE0_00521E88;
extern f32 lava_stream_wobble_y_mp_us;
extern f32 lava_stream_wobble_z_mp_us;
__asm__(".extern D_L39_0024AAD0_00521E88, 4");
__asm__(".extern D_L39_0024AAD4, 4");
__asm__(".extern D_L39_0024AAD8_00521E88, 4");
__asm__(".extern D_L39_0024AADC, 4");
__asm__(".extern D_L39_0024AAE0_00521E88, 4");
__asm__(".extern D_L39_0024AAE4, 4");
__asm__(".extern D_L39_0024AAE8, 4");

extern s32 timer_tick_us(void *);
extern void projectile_curve_release(s32);
extern void mp_player_find_by_moby(struct Moby *, u8 **);
extern s32 hero_camera_option_active_mp_us(void *);
extern s32 pulse_color_step_us(f32, f32 *, s32 *, s32);
extern void reticle_marker_add(s32, void *, u32, void *, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32);
extern void sound_stop_mp(s32);
extern void moby_point_position_us(void *, s32, void *);
extern void moby_anim_blend_flags(struct Moby *, s32, s32, s32, s32);
extern s32 gadget_event_take_us(void *, s32, s32, s32);
extern s32 gadget_event_firing_active(void *, s32);
extern s32 hero_ammo_mp(struct GetStateRecord *, s32);
extern void game_spring(f32 *, f32 *, f32, f32, f32, f32);
extern void hero_fire_anim_start_mp_us(void *, s32);
extern s32 sound_slot_is_playing_mp(s32, s32);
extern s32 moby_play_sound_mp(s32, s32, void *);
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern void player_moby_lists_coll_on(s32);
extern s32 ball_damage_us(void *, s32, void *, s32, f32);
extern void player_moby_lists_coll_off(void);
extern s32 hero_weapon_upgraded_mp_us(struct GetStateRecord *, s32);
extern void damage_info_fill(void *, void *, s32, f32, void *);
extern void damage_queue(void *, void *);
extern void hero_fire_anim_stop_mp(void *);
extern void vec_rotate_by_matrix_us(void *, void *, void *);
extern void mp_hero_target_apply(struct GetStateRecord *);
extern void aim_at_target(void *, void *, void *, f32);
extern f32 vec_distance_xy_us(void *, void *);
extern void vec3_lerp_us(void *, void *, void *, f32);
extern f32 fast_sin_us(f32);
extern void vec_rotate_axis_us(void *, void *, void *, f32);
extern s32 sphere_in_view_mp(void *, s32, f32);
extern void lava_l39_stream_update_us(void *, s32);
extern void lava_stream_tail_drips_us(char *object);
extern void lava_splats_update_us(void *);
extern void draw_callback_add(void *, void *);
extern void lava_gun_draw(char *obj);
extern void lava_stream_add_point(void *obj, vu0_q *p1, vu0_q *p2, s32 arg);


static __inline__ u32 Dec_00522328(u8 *q, LavaScrambleBuffer *buf) {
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

/* Returns 1 when the scrambled value at scrambled decodes to value. */
static __inline__ s32 DecEq_00522328(u8 *q, LavaScrambleBuffer *buf, u32 v) {
    return Dec_00522328(q, buf) == v;
}

/* Returns the entry for weapon_id in the weapon table `mp_weapon_table`. */
static __inline__ struct MpWeaponTable *Weap_00522328(s32 i) {
    return &mp_weapon_table_us[i];
}

/* Per-frame update of the held moby of multiplayer weapon 7, probably the Lava Gun. It sets up
   the owner's effect buffers on the first frame; while fire is held it builds up the spray
   strength, damages nearby mobys and adds a point to the stream; otherwise the spray dies down.
   It then moves the stream shots and splats and queues the draw callback when in view. */
void lava_l39_gun_update_us(struct Moby *obj)
{
    vu0_v4 v0;
    union {
        vu0_v4 v;
        LavaScrambleBuffer buf;
    } tmp;
    f32 dist;
    struct LavaStreamVars *st;
    struct GetStateRecord *g;
    s32 i = 0;
    s32 state;
    s32 h;
    s32 lvl;

    st = obj->pvar;
    g = st->ratchet;
    timer_tick_us(&st->cooldown);
    if (g != 0 && g->unk_474 == 3) {
        for (; i < 0x23; i++) {
            LavaL39GunUpdateData *e = (u8 *)st->shots + (i << 6);
            if (e->unk_38 >= 0) {
                projectile_curve_release(e->unk_38);
                e->unk_38 = -1;
            }
        }
    }
    if (obj->state == 0) {
        mp_player_find_by_moby(obj, (u8 **)&st->ratchet);
        g = st->ratchet;
        st->unk_60 = lava_splat_buffers_mp_us + g->player_index * 0x33E0;
        st->unk_58 = D_L39_00387340 + g->player_index * 0x1F40;
        st->shots = lava_stream_point_buffers_mp_us + g->player_index * 0x8C0;
        for (i = 0; i < 0x7D; i++) {
            ((LavaStreamEntry *)st->unk_58)[i].unk_30 = 1;
        }
        for (i = 0; i < 10; i++) {
            ((LavaL39GunUpdateUnk60Entry *)st->unk_60)[i].unk_514 = 0;
        }
        for (i = 0; i < 0x23; i++) {
            ((LavaStreamEntry *)st->shots)[i].unk_38 = -1;
        }
        st->unk_24 = 0;
        st->index = 0;
        st->unk_30 = 0;
        st->count = 0;
        st->rate = 0;
        *(s32 *)&st->unk_40 = 0;
        *(s32 *)&st->unk_48 = 0;
        *(s32 *)&st->unk_4C = 0;
        st->unk_54 = 0;
        obj->state = 1;
        st->sound_slot = -1;
    }
    if (hero_camera_option_active_mp_us(g) != 0) {
        s32 c = pulse_color_step_us(150.0f, (f32 *)g->unk_1338, (s32 *)g->unk_133C, g->look_cam_weight >= 1.0f);
        if (g->is_local != 0) {
            reticle_marker_add(g->local_player, obj, c, 0, 0x21, -1, 4, 0.8f, 0.0f, 90.0f, 0.5f, 0.5f, 40.0f, 40.0f);
        }
    }
    if (g != 0 && g->unk_474 == 3) {
        h = st->sound_slot;
        if (h != -1 && ((LavaSoundSlot *)(mp_sound_state_us + (h << 7)))->unk_DC == obj && ((LavaSoundSlot *)(mp_sound_state_us + (h << 7)))->unk_D0 != 0) {
            sound_stop_mp(h);
        }
        st->sound_slot = -1;
        return;
    }
    moby_point_position_us(obj, 0, st);
    if (obj->prev_seq == obj->cur_seq && (obj->anim_flags & 2)) {
        moby_anim_blend_flags(obj, 1, 0, 2, 0);
    }
    state = gadget_event_take_us(g->owned_items, 0, 1, 0);
    if (g != 0 && (u8)gadget_event_firing_active(g->owned_items, 0) != 0 && hero_ammo_mp(g, -1) != 0 &&
            (*(unsigned long *)&g->wading & 0xFFFF000000UL) == 0) {
            s32 n;
            s32 j;
            game_spring(&st->unk_40, (f32 *)&st->rate, 10.0f, 0.0075f, 0.002f, 10.0f);
            hero_fire_anim_start_mp_us(g, -1);
            if (sound_slot_is_playing_mp((s32)obj, st->sound_slot) == 0) {
                st->sound_slot = moby_play_sound_mp(0, 4, obj);
            }
            if (obj->cur_seq != 2) {
                moby_anim_blend_us(obj, 2, 0, 0);
            }
            {
                s32 id = g->player_index;
                struct MpHero *p = mp_player_objects_us[id];
                id = p != 0 ? p->team : -1;
                player_moby_lists_coll_on(id);
            }
            n = ball_damage_us(st, 0x10, obj, 0, 0.5f);
            player_moby_lists_coll_off();
            for (j = 0; j < n; j++) {
                if (coll_query_moby_list_us[j] == (u8 *)g->body_moby) {
                    continue;
                }
            {
                LavaSprayDamage hit;
                struct MpWeaponTable *ent;

                vec_sub_ab(&tmp.v, coll_query_moby_list_us[j] + 0x10, &obj->position);
                vec_set_length_us(&tmp.v, &tmp.v, 1.0f);
                vec_set_length_us(&hit, &hit, 1.0f);
                if (hero_weapon_upgraded_mp_us(g, 7)) {
                    ent = &mp_weapon_table_us[Weap_00522328(7)->mp_weapon_index2];
                } else {
                    ent = Weap_00522328(7);
                }
                damage_info_fill(&hit, obj, 0x1110001, ent->damage, &tmp.v);
                hit.pos = tmp.v;
                hit.pos.w = 5627.925f;
                hit.unk_20 = 1;
                hit.unk_18 = 9;
                hit.unk_19 = 1;
                hit.oclass = ((struct Moby *)coll_query_moby_list_us[j])->oclass;
                damage_queue(coll_query_moby_list_us[j], &hit);
                if (st->cooldown <= 0) {
                    moby_play_sound_mp(1, 0, obj);
                    st->cooldown = 6;
                }
            }
            }
        } else if (g != 0) {
            h = st->sound_slot;
            if (h != -1 && ((LavaSoundSlot *)(mp_sound_state_us + (h << 7)))->unk_DC == obj && ((LavaSoundSlot *)(mp_sound_state_us + (h << 7)))->unk_D0 != 0) {
                sound_stop_mp(h);
            }
            st->sound_slot = -1;
            if (state == 4) {
                moby_play_sound_mp(2, 0, obj);
            }
            if (g->no_firing != 0) {
                st->unk_40 = 0.0f;
            } else {
                game_spring(&st->unk_40, (f32 *)&st->rate, 0.0f, 0.06f, 0.01f, 0.125f);
            }
            hero_fire_anim_stop_mp(g);
        }
    if (g != 0 && DecEq_00522328(g->unk_19E4, &tmp.buf, 1)) {
        (((struct GuberVtable *) g->vtable)->set_state)(g, 0x1D, 1, 0, 1);
    }
    moby_point_position_us(obj, 0, st);
    qzero(&v0);
    v0.y = -1.0f;
    vec_rotate_by_matrix_us(&v0, &v0, obj->matrix);
    v0.z += 0.02f;
    vec_set_length_us(&v0, &v0, st->unk_40 * 0.05f);
    if (g != 0) {
        g->target_1078 = 0;
        if (g->is_local == 0) {
            mp_hero_target_apply(g);
            if ((u8 *)g->target_1078 != 0) {
                g->look_cam_weight = 0.95f;
            }
        } else if (g->wading == 0 && g->look_cam_mode != 0 && g->look_cam_weight > 0.9f) {
            *(s32 *)&g->target_1078 = g->target_122C;
        }
        if (g != 0 && (u8 *)g->target_1078 != 0) {
            f32 r;
            aim_at_target(g->target_1078, st, &tmp.v, st->unk_40 * 0.05f);
            r = vec_distance_xy_us((u8 *)g->target_1078 + 0x10, st);
            tmp.v.z += D_L39_0024AAE0_00521E88 * 0.016666668f * r * r;
            vec3_lerp_us(&v0, &v0, &tmp.v, (g->look_cam_weight - 0.9f) / 0.100000024f);
        }
    }
    {
        vu0_v4 off;
        f32 a;
        f32 b;

        *(vu0_q *)&off = 0;
        a = (f32)(frame_count_mp_us % 37) / 37.0f * 6.28318f - 3.14159f;
        b = (f32)(frame_count_mp_us % 45) / 45.0f * 6.28318f - 3.14159f;
        off.y = fast_sin_us(a) * lava_stream_wobble_y_mp_us;
        off.z = fast_sin_us(b) * lava_stream_wobble_z_mp_us;
        tmp.v = off;
    }
    vec_rotate_by_matrix_us(&tmp.v, &tmp.v, obj->matrix);
    vec_add_ab(&v0, &v0, &tmp.v);
    st->unk_10 = st->from;
    if (g != 0) {
        if (Dec_00522328(g->unk_19E4, &tmp.buf) != 0) {
            vec_rotate_axis_us(&v0, &v0, (u8 *)g->body_moby + 0xD0, -0.09817477f);
        }
    }
    if (st->unk_40 != 0.0f) {
        lava_stream_add_point(obj, (vu0_q *)st, (vu0_q *)&v0, 0x28);
    }
    st->unk_48 -= 0.1f;
    if (st->unk_48 <= -8.0f) {
        st->unk_48 += 8.0f;
    }
    st->unk_4C -= 0.025f;
    if (st->unk_4C <= -8.0f) {
        st->unk_4C += 8.0f;
    }
    lvl = 4;
    if (st->unk_40 != 0.0f) {
        tmp.v = obj->position;
        tmp.v.w = 1.0f;
        if (sphere_in_view_mp(&tmp.v, (s32)&dist, lava_stream_view_dist_mp_us) != -1) {
            if (dist < D_L39_0024AAD0_00521E88 * D_L39_0024AAD0_00521E88) {
                lvl = 0;
            } else if (dist < lava_stream_lod_mid_dist_mp_us * lava_stream_lod_mid_dist_mp_us) {
                lvl = 1;
            } else if (dist < D_L39_0024AAD8_00521E88 * D_L39_0024AAD8_00521E88) {
                lvl = 2;
            } else {
                lvl = 3;
            }
        }
        lava_l39_stream_update_us(obj, lvl);
        if (lvl < 4) {
            lava_stream_tail_drips_us((char *)obj);
        }
    } else {
        st->count = 0;
        st->unk_24 = 0;
        st->index = 0;
        st->unk_30 = 0;
    }
    lava_splats_update_us(obj);
    tmp.v = obj->position;
    tmp.v.w = 25.0f;
    if (sphere_in_view_mp(&tmp.v, 0, 96.0f) >= 0) {
        draw_callback_add(lava_gun_draw, obj);
    }
}
/* localdecomp:end func_L39_00521E88 */
