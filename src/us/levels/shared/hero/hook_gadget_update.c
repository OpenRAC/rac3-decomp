#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_hero.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/shared_hero_records.h"
#include "common.h"
#include "vu0.h"
#include "structs/pad.h"
#include "structs/hero_types.h"

/* localdecomp:start func_L01_002FE9C8 */

typedef struct {
    u8 pad0[0x14];
    u8 *proxy;
    f32 phase;
    f32 blend;
    f32 speed;
    s32 flags;
} HookGadgetVars;


extern struct Hero hero_us;
extern HookVector hero_position_us;
extern u8 D_L01_001E1730_002FE9C8[8];
extern u8 D_L01_001E1740_002FE9C8[8];
extern f32 D_L01_001E1748;
__asm__(".extern D_L01_001E1748, 16");
extern HookVector D_L01_001E2A40_002FE9C8;
extern s32 nanotech_color;
extern struct Pad *hero_pad_us;
__asm__(".extern D_001D52FC, 4");
__asm__(".extern D_L01_001DC470, 4");

extern s32 func_L01_004FC518_002FE9C8(s32, s32);
extern u8 *hook_gadget_hook_spawn_us(struct Moby *, f32);
extern void reticle_marker_add(s32, s32, u32, vu0_q *, f32, s32, f32, s32, f32, s32, f32, f32, f32, f32);
extern void moby_point_position_us(struct Moby *, s32, u8 *);
extern f32 vec_distance_us(void *, void *);
extern f32 vec_length_us(void *);
extern void set_vector_length_xy_us(void *, void *, f32);
extern void damage_queue(void *, void *);
extern void electric_arc_start_us(s32, u8 *, s32);
extern u8 item_weapon_rows_us[];
extern struct { u8 pad[0x6C]; f32 damage; u8 rest[0x80]; } weapon_table_l01_us[];
extern HookVector hero_carried_us;
extern void vec_set_length_us(void *, void *, f32);
extern s32 coll_line_us(void *, void *, s32, void *, s32);
extern s32 moby_play_sound_us(s32, s32, void *);
extern void draw_callback2_add(s32, s32);
extern void draw_callback_add(void (*)(u8 *), s32);
extern void hook_gadget_glow_draw_us(u8 *);
extern void electric_arc_update(s32);
extern void tether_beam_draw_us(u8 *);
extern s32 timer_tick_us(s32 *);
extern s32 func_L01_004DC0D0_002FE9C8(s32);
extern void hero_anim_set(s32, s32, f32);


/* Update of the hero's hook gadget, probably the Hypershot: shows target markers, throws the hook
   moby at a swing or pull target and reels it back, and, for a marked target, damages it and
   starts electric arcs to it. */
void hook_gadget_update_us(struct Moby *moby) {
    struct {
        HookVector delta, origin, work, probe;
        struct {
            HookVector impulse;
            u8 *source;
            s32 flags;
            u8 type, mode;
            u16 classId;
            f32 damage;
            s32 active;
        } hit;
    } frame;
    struct HookGadgetVars *state;
    f32 *proxyVars;
    u8 *target;

    if (hero_us.state == 1)
        func_L01_004FC518_002FE9C8(0x1D, 1);
    state = moby->pvar;
    if (!state)
        return;
    frame.delta.rgba = 0;
    proxyVars = 0;
    if (!state->hook)
        state->hook = hook_gadget_hook_spawn_us(moby, 0.800000072f);
    if (state->hook)
        proxyVars = ((struct Moby *)state->hook)->pvar;

    if ((hero_us.state == 1 || hero_us.state == 0x1D) && hero_us.state_timer >= 2) {
        const f32 half = 0.5f;
        const f32 dimension = 40.0f;
        const f32 angle = 0.0f;
        const f32 step = 90.0f;
        reticle_marker_add(0, (s32)moby, 0xFF00FF00, 0, 1.0f, 0x24, angle, -1, step, 4, half, half, dimension, dimension);
        if (hero_us.grapple_target_in_sight && hero_us.grapple_target) {
            target = hero_us.grapple_target;
            reticle_marker_add(0, (s32)moby, 0xFF0000FF, (vu0_q *)(target + 0x10), 1.4f, 0x24, angle, -1, step, 4, half, half, dimension, dimension);
        } else if ((u8 *)hero_us.swing_target) {
            target = hero_us.swing_target;
            reticle_marker_add(0, (s32)moby, 0xFF0000FF, (vu0_q *)(target + 0x10), 1.4f, 0x24, 0.0f, -1, 90.0f, 4, 0.5f, 0.5f, 40.0f, 40.0f);
        }
    }

    moby_point_position_us(moby, 0, D_L01_001E1730_002FE9C8);
    moby_point_position_us(moby, 1, D_L01_001E1740_002FE9C8);
    frame.origin.rgba = *(vu0_q *)D_L01_001E1730_002FE9C8;
    D_L01_001E1748 -= 0.02f;

    if ((u32)(moby->state - 2) >= 0x13 && (u8 *)state->hook) {
        struct HookGadgetRecord *proxy;
        moby_point_position_us(moby, 0, (u8 *)state->hook + 0x10);
        proxy = state->hook;
        proxy->unk_C0 = moby->matrix[0];
        proxy->unk_D0 = moby->matrix[1];
        proxy->unk_E0 = moby->matrix[2];
    }

    switch (moby->state) {
    case 0:
    case 1:
        if (moby->anim_flags & 2)
            moby->state = 1;
        if (hero_us.state == 0x23 || (hero_us.state_type == 0xF && hero_us.unk_624)) {
            if (proxyVars) {
                state->wave_amplitude = 0.28f;
                state->wave_length = 1.0f;
                state->uv_scroll = 0;
                state->wave_phase = 0;
                proxyVars[1] = 0.800000072f;
                moby_play_sound_us(0, 0, moby);
                moby->state = 2;
            }
        } else if (hero_us.state == 0x8F) {
            if (proxyVars) {
                state->wave_amplitude = 0.28f;
                state->wave_length = 1.0f;
                state->wave_phase = 0;
                proxyVars[1] = 0.800000072f;
                moby_play_sound_us(0, 0, moby);
                moby->state = 15;
            }
        } else if (hero_us.state == 0x2B && proxyVars) {
            s32 ticks;
            f32 d = vec_distance_us(&hero_us.swing_target_moby->position, (u8 *)state->hook + 0x10);
            if (hero_us.item_slots[0].ticks <= 29)
                ticks = 5;
            else
                ticks = 7;
            proxyVars[1] = d / (f32)ticks;
            state->wave_amplitude = 0.28f;
            state->wave_length = 1.0f;
            state->wave_phase = 0;
            moby_play_sound_us(0, 0, moby);
            moby->state = 9;
        }
        if (!hero_us.no_firing) {
            if (hero_us.arc_target) {
#ifdef VERSION_KR
                f32 part = vec_distance_us(&D_L01_001E2A40_002FE9C8, &hero_us.arc_target->position) / 50.0f;
                f32 scale = fabs_asm(0.9f - part * 0.65f);
#else
                f32 scale = fabs_asm(0.9f - vec_distance_us(&D_L01_001E2A40_002FE9C8,
                                    &hero_us.arc_target->position) / 50.0f * 0.65f);
#endif
                frame.work.rgba = *(vu0_q *)&hero_us.arc_target->position;
                reticle_marker_add(0, (s32)moby, 0xFF0FFF0F, &frame.work.rgba, scale, 0x26, 0.0f, -1, 90.0f, 4, 0.5f, 0.5f, 40.0f, 40.0f);
                vec_sub_ba(&frame.delta, &hero_us.arc_target->position, &frame.origin);
            }
            if (hero_us.unk_ACC && hero_us.arc_target) {
                hero_us.unk_ACC = 0;
                if (hero_us.ground_frames)
                    nanotech_color = 4;
                else
                    nanotech_color = 4;
                hero_us.unk_AD0 = hero_us.arc_target;
                moby->state = 21;
            }
        }
        break;
    case 2: {
        f32 distance;
        u8 *pp;
        struct Hero *hero;
        draw_callback2_add((s32)tether_beam_draw_us, (s32)moby);
        vec_sub_ba(&frame.work, &hero_us.grapple_target->position, (u8 *)state->hook + 0x10);
        distance = proxyVars[1];
        distance += vec_length_us(&hero_us.carried);
        if (hero_us.state_type == 0xF)
            distance += hero_us.grind_rail_speed;
        else if ((hero_us.prev_state_type == 4 || hero_us.prev_state_type == 2) && hero_us.ground_clearance > 2.0f)
            distance = 0.800000072f;
        pp = (u8 *)&hero_position_us;
        frame.probe = *(HookVector *)pp;
        hero = (struct Hero *)(pp - 0x80);
        frame.probe.f[2] += 0.5f;
        if (coll_line_us(&frame.probe, *(u8 **)&hero->grapple_target + 0x10, 2, 0, 0)) {
            if (hero->ground_clearance > 0.5f)
                func_L01_004FC518_002FE9C8(6, 1);
            else {
                func_L01_004FC518_002FE9C8(0, 0);
                hero_anim_set(func_L01_004DC0D0_002FE9C8(0), 0, 14.0f);
            }
            moby->state = 6;
        } else if (distance < vec_distance_us((u8 *)state->hook + 0x10, *(u8 **)&hero->grapple_target + 0x10)) {
            vec_set_length_us(&frame.work, &frame.work, distance);
            vec_add_ba((u8 *)state->hook + 0x10, (u8 *)state->hook + 0x10, &frame.work);
        } else {
            *(vu0_q *)&((struct Moby *)state->hook)->position = ((HookGadgetHeroFocus *)*(u8 **)&hero->grapple_target)->unk_10;
            moby->state = 3;
        }
        break;
    }
    case 3:
        moby_play_sound_us(1, 0, moby);
        draw_callback2_add((s32)tether_beam_draw_us, (s32)moby);
        ((struct Moby *)state->hook)->position = hero_us.grapple_target->position;
        moby->state = 4;
        break;
    case 4: {
        u8 *pp;
        struct Hero *hero;
        moby_point_position_us(moby, 0, (u8 *)&frame.work);
        pp = (u8 *)&hero_position_us;
        frame.work = *(HookVector *)pp;
        hero = (struct Hero *)(pp - 0x80);
        frame.work.f[2] += 0.5f;
        if (coll_line_us(&frame.work, *(u8 **)&hero->grapple_target + 0x10, 2, 0, 0)) {
            if (hero->air_frames)
                func_L01_004FC518_002FE9C8(6, 1);
            else
                func_L01_004FC518_002FE9C8(0, 1);
            moby->state = 6;
            break;
        }
        draw_callback2_add((s32)tether_beam_draw_us, (s32)moby);
        state->wave_amplitude *= 0.899999976f;
        state->wave_phase += DEG_TO_RAD(40.0f);
        if (state->wave_amplitude < 0.1680000126f) {
            hero->unk_624 = 0;
            if ((u8 *)state->hook && vec_distance_us((u8 *)state->hook + 0x10, &hero_position_us) > 3.5f) {
                if (!(hero_pad_us->held & *(u32 *)&hero->item_slots[0].fire_button)) {
                    hero->swingshot_released = 1;
                    func_L01_004FC518_002FE9C8(0, 0);
                    hero_anim_set(func_L01_004DC0D0_002FE9C8(0), 0, 14.0f);
                    moby->state = 6;
                } else {
                    moby_play_sound_us(2, 0, moby);
                    if (hero->grapple_hangs)
                        func_L01_004FC518_002FE9C8(0x25, 1);
                    else
                        func_L01_004FC518_002FE9C8(0x24, 1);
                    moby->state = 5;
                }
            } else {
                func_L01_004FC518_002FE9C8(0, 1);
                moby->state = 6;
            }
        }
        break;
    }
    case 5:
        ((struct Moby *)state->hook)->position = hero_us.grapple_target->position;
        state->wave_amplitude *= 0.899999976f;
        state->wave_phase += DEG_TO_RAD(40.0f);
        draw_callback2_add((s32)tether_beam_draw_us, (s32)moby);
        if ((u32)(hero_us.state - 0x24) >= 2)
            moby->state = 6;
        break;
    case 6:
        draw_callback2_add((s32)tether_beam_draw_us, (s32)moby);
        proxyVars[1] = 1.33333337f;
        moby->state = 7;
        break;
    case 7: {
        f32 distance;
        moby_point_position_us(moby, 0, (u8 *)&frame.probe);
        vec_sub_ab(&frame.work, &frame.probe, (u8 *)state->hook + 0x10);
        distance = proxyVars[1];
        distance += vec_length_us(&hero_carried_us);
        if (distance < vec_distance_us((u8 *)state->hook + 0x10, &frame.probe)) {
            vec_set_length_us(&frame.work, &frame.work, distance);
            vec_add_ba((u8 *)state->hook + 0x10, (u8 *)state->hook + 0x10, &frame.work);
            draw_callback2_add((s32)tether_beam_draw_us, (s32)moby);
        } else {
            *(vu0_q *)&((struct Moby *)state->hook)->position = frame.probe.rgba;
            moby->state = 1;
        }
        break;
    }
    case 9:
        draw_callback2_add((s32)tether_beam_draw_us, (s32)moby);
        vec_sub_ba(&frame.work, &hero_us.swing_target_moby->position, (u8 *)state->hook + 0x10);
        if (vec_length_us(&frame.work) > proxyVars[1]) {
            vec_set_length_us(&frame.work, &frame.work, proxyVars[1]);
            vec_add_ba((u8 *)state->hook + 0x10, (u8 *)state->hook + 0x10, &frame.work);
        } else {
            ((struct Moby *)state->hook)->position = hero_us.swing_target_moby->position;
            moby->state = 11;
            moby_play_sound_us(1, 0, moby);
        }
        break;
    case 10:
        draw_callback2_add((s32)tether_beam_draw_us, (s32)moby);
        moby->state = 11;
        break;
    case 11:
        draw_callback2_add((s32)tether_beam_draw_us, (s32)moby);
        state->wave_amplitude *= 0.400000006f;
        state->wave_phase += DEG_TO_RAD(40.0f);
        if (state->wave_amplitude < 0.1680000126f) {
            hero_us.swing_hooked = 1;
            moby->state = 12;
        }
        break;
    case 12:
        if (hero_us.swing_target_moby)
            ((struct Moby *)state->hook)->position = hero_us.swing_target_moby->position;
        state->wave_amplitude *= 0.400000006f;
        state->wave_phase += DEG_TO_RAD(40.0f);
        draw_callback2_add((s32)tether_beam_draw_us, (s32)moby);
        if (hero_us.state != 0x2B)
            moby->state = 13;
        break;
    case 13:
        draw_callback2_add((s32)tether_beam_draw_us, (s32)moby);
        proxyVars[1] = 1.33333337f;
        moby->state = 14;
        break;
    case 14:
        moby_point_position_us(moby, 0, (u8 *)&frame.probe);
        vec_sub_ab(&frame.work, &frame.probe, (u8 *)state->hook + 0x10);
        if (vec_distance_us((u8 *)state->hook + 0x10, &frame.probe) > proxyVars[1]) {
            vec_set_length_us(&frame.work, &frame.work, proxyVars[1]);
            vec_add_ba((u8 *)state->hook + 0x10, (u8 *)state->hook + 0x10, &frame.work);
            draw_callback2_add((s32)tether_beam_draw_us, (s32)moby);
        } else {
            *(vu0_q *)&((struct Moby *)state->hook)->position = frame.probe.rgba;
            moby->state = 1;
        }
        if (hero_us.state == 0x2B && proxyVars) {
            proxyVars[1] = vec_distance_us(&hero_us.swing_target_moby->position, (u8 *)state->hook + 0x10) / 10.0f;
            state->wave_length = 1.0f;
            state->wave_amplitude = 0;
            state->wave_phase = 0;
            moby->state = 9;
        }
        break;
    case 15: {
        u8 *pp;
        struct Hero *hero;
        draw_callback2_add((s32)tether_beam_draw_us, (s32)moby);
        pp = (u8 *)&hero_position_us;
        frame.work = *(HookVector *)pp;
        hero = (struct Hero *)(pp - 0x80);
        frame.work.f[2] += 0.5f;
        if (coll_line_us(&frame.work, *(u8 **)&hero->second_target + 0x10, 2, 0, 0)) {
            if (hero->ground_clearance > 0.5f)
                func_L01_004FC518_002FE9C8(6, 1);
            else {
                func_L01_004FC518_002FE9C8(0, 0);
                hero_anim_set(func_L01_004DC0D0_002FE9C8(0), 0, 14.0f);
            }
            moby->state = 19;
        } else {
            vec_sub_ba(&frame.probe, *(u8 **)&hero->second_target + 0x10, (u8 *)state->hook + 0x10);
            if (vec_length_us(&frame.probe) > proxyVars[1]) {
                vec_set_length_us(&frame.probe, &frame.probe, proxyVars[1]);
                vec_add_ba((u8 *)state->hook + 0x10, (u8 *)state->hook + 0x10, &frame.probe);
            } else {
                *(vu0_q *)&((struct Moby *)state->hook)->position = *(vu0_q *)&((struct Moby *)*(u8 **)&hero->second_target)->position;
                moby->state = 17;
                moby_play_sound_us(1, 0, moby);
            }
        }
        break;
    }
    case 16:
        draw_callback2_add((s32)tether_beam_draw_us, (s32)moby);
        moby->state = 17;
        break;
    case 17:
        draw_callback2_add((s32)tether_beam_draw_us, (s32)moby);
        state->wave_amplitude *= 0.400000006f;
        state->wave_phase += DEG_TO_RAD(40.0f);
        if (state->wave_amplitude < 0.1680000126f) {
            hero_us.unk_A9C = 1;
            moby->state = 18;
        }
        break;
    case 18:
        if (hero_us.second_target)
            ((struct Moby *)state->hook)->position = hero_us.second_target->position;
        state->wave_amplitude *= 0.400000006f;
        state->wave_phase += DEG_TO_RAD(40.0f);
        draw_callback2_add((s32)tether_beam_draw_us, (s32)moby);
        if (hero_us.state_type != 0x21)
            moby->state = 19;
        break;
    case 19:
        draw_callback2_add((s32)tether_beam_draw_us, (s32)moby);
        proxyVars[1] = 1.33333337f;
        moby->state = 20;
        break;
    case 20:
        moby_point_position_us(moby, 0, (u8 *)&frame.probe);
        vec_sub_ab(&frame.work, &frame.probe, (u8 *)state->hook + 0x10);
        if (vec_distance_us((u8 *)state->hook + 0x10, &frame.probe) > proxyVars[1]) {
            vec_set_length_us(&frame.work, &frame.work, proxyVars[1]);
            vec_add_ba((u8 *)state->hook + 0x10, (u8 *)state->hook + 0x10, &frame.work);
            draw_callback2_add((s32)tether_beam_draw_us, (s32)moby);
        } else {
            *(vu0_q *)&((struct Moby *)state->hook)->position = frame.probe.rgba;
            moby->state = 1;
        }
        if (hero_us.state_type == 0x21 && proxyVars) {
            proxyVars[1] = vec_distance_us(&hero_us.second_target->position, (u8 *)state->hook + 0x10) / 10.0f;
            state->wave_length = 1.0f;
            state->wave_amplitude = 0;
            state->wave_phase = 0;
            moby->state = 15;
        }
        break;
    case 21:
        if (timer_tick_us(&nanotech_color)) {
            f32 damage = (weapon_table_l01_us + item_weapon_rows_us[0x12])->damage;
            frame.hit.flags = 0x10000;
            frame.hit.active = 1;
            frame.hit.impulse.rgba = frame.delta.rgba;
            frame.hit.damage = damage;
            frame.hit.source = moby;
            hero_us.anim_rate = 0;
            set_vector_length_xy_us(&frame.hit, &frame.hit, 1.0f);
            frame.hit.type = 3;
            frame.hit.mode = 2;
            frame.hit.impulse.f[2] = 1.0f;
            frame.hit.impulse.f[3] = 5627.9248046875f;
            frame.hit.classId = (u16)moby->oclass;
            damage_queue(hero_us.unk_AD0, &frame.hit);
            moby->state = 22;
            if (hero_us.ground_frames) {
                nanotech_color = 4;
                electric_arc_start_us((s32)moby, hero_us.unk_AD0, 4);
                electric_arc_start_us((s32)moby, hero_us.unk_AD0, 4);
                electric_arc_start_us((s32)moby, hero_us.unk_AD0, 4);
            } else {
                nanotech_color = 3;
                electric_arc_start_us((s32)moby, hero_us.unk_AD0, 3);
                electric_arc_start_us((s32)moby, hero_us.unk_AD0, 3);
                electric_arc_start_us((s32)moby, hero_us.unk_AD0, 3);
            }
            hero_us.unk_AD0 = 0;
        }
        break;
    case 8:
    case 24:
        break;
    case 22:
        if (timer_tick_us(&nanotech_color)) {
            hero_us.anim_rate = 1.0f;
            nanotech_color = 9;
            moby->state = 23;
        }
        break;
    case 23:
        if (timer_tick_us(&nanotech_color)) {
            hero_us.unk_ACC = 0;
            moby->state = 1;
        }
        break;
    }

    electric_arc_update((s32)moby);
    if (((u8)moby->mode_flags ^ 1) & 1)
        draw_callback_add(hook_gadget_glow_draw_us, (s32)moby);
}
/* localdecomp:end func_L01_002FE9C8 */
