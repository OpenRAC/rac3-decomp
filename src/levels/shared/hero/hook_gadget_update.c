#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/hero/hook_gadget_update.h"
#include "pvars/shared_hero.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/shared_hero_records.h"
#include "vu0.h"
#include "structs/pad.h"
#include "structs/hero_types.h"


/* localdecomp:start func_L01_002FEA20 */

typedef struct {
    u8 pad0[0x14];
    u8 *hook;
    f32 wave_phase;
    f32 wave_length;
    f32 wave_amplitude;
    s32 uv_scroll;
} HookGadgetVars;


extern struct Hero hero;
extern HookVector hero_position;
extern u8 D_L01_001E16B0_u[8];
extern u8 hook_gadget_tip_position[8];
extern f32 D_L01_001E16C8_002FEA20;
__asm__(".extern D_L01_001E16C8_002FEA20, 16");
extern HookVector camera_position;
extern s32 D_L01_001DC430_002FEA20;
extern struct Pad *hero_pad;
__asm__(".extern D_001D52FC_002FEA20, 4");
__asm__(".extern D_L01_001DC430_002FEA20, 4");

extern s32 hero_change_state(s32, s32);
extern u8 *hook_gadget_hook_spawn(struct Moby *, f32);
extern void reticle_marker_add(s32, s32, u32, vu0_q *, f32, s32, f32, s32, f32, s32, f32, f32, f32, f32);
extern void moby_point_position(struct Moby *, s32, u8 *);
extern f32 vec_distance(void *, void *);
extern f32 vec_length(void *);
extern void set_vector_length_xy(void *, void *, f32);
extern void damage_queue(void *, void *);
extern void electric_arc_start(s32, u8 *, s32);
extern u8 item_weapon_rows[];
extern struct { u8 pad[0x6C]; f32 damage; u8 rest[0x80]; } D_L01_002C5600_002FEA20[];
extern HookVector hero_carried;
extern void vec_set_length(void *, void *, f32);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern s32 moby_play_sound(s32, s32, void *);
extern void draw_callback2_add(s32, s32);
extern void draw_callback_add(void (*)(u8 *), s32);
extern void hook_gadget_glow_draw(u8 *);
extern void electric_arc_update(s32);
extern void tether_beam_draw(u8 *);
extern s32 timer_tick(s32 *);
extern s32 hero_idle_sequence(s32);
extern void hero_anim_set(s32, s32, f32);


/* Update of the hero's hook gadget, probably the Hypershot: shows target markers, throws the
   hook moby at a swing or pull target and reels it back, and, for a marked target, damages it
   and starts electric arcs to it. The moby's state byte selects the phase. */
void hook_gadget_update(struct Moby *moby) {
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
    struct HookGadgetVars *vars;
    f32 *hook_vars;
    u8 *target;

    if (hero.state == 1)
        hero_change_state(0x1D, 1);
    vars = moby->pvar;
    if (!vars)
        return;
    frame.delta.rgba = 0;
    hook_vars = 0;
    if (!vars->hook)
        vars->hook = hook_gadget_hook_spawn(moby, 0.960000038f);
    if (vars->hook)
        hook_vars = ((struct Moby *)vars->hook)->pvar;

    if ((hero.state == 1 || hero.state == 0x1D) && hero.state_timer >= 2) {
        const f32 half = 0.5f;
        const f32 dimension = 40.0f;
        const f32 angle = 0.0f;
        const f32 step = 90.0f;
        reticle_marker_add(0, (s32)moby, 0xFF00FF00, 0, 1.0f, 0x24, angle, -1, step, 4, half, half, dimension, dimension);
        if (hero.grapple_target_in_sight && hero.grapple_target) {
            target = hero.grapple_target;
            reticle_marker_add(0, (s32)moby, 0xFF0000FF, (vu0_q *)(target + 0x10), 1.4f, 0x24, angle, -1, step, 4, half, half, dimension, dimension);
        } else if ((u8 *)hero.swing_target) {
            target = hero.swing_target;
            reticle_marker_add(0, (s32)moby, 0xFF0000FF, (vu0_q *)(target + 0x10), 1.4f, 0x24, 0.0f, -1, 90.0f, 4, 0.5f, 0.5f, 40.0f, 40.0f);
        }
    }

    moby_point_position(moby, 0, D_L01_001E16B0_u);
    moby_point_position(moby, 1, hook_gadget_tip_position);
    frame.origin.rgba = *(vu0_q *)D_L01_001E16B0_u;
    D_L01_001E16C8_002FEA20 -= 0.02f;

    if ((u32)(moby->state - 2) >= 0x13 && (u8 *)vars->hook) {
        struct HookGadgetRecord *hook;
        moby_point_position(moby, 0, (u8 *)vars->hook + 0x10);
        hook = vars->hook;
        hook->unk_C0 = moby->matrix[0];
        hook->unk_D0 = moby->matrix[1];
        hook->unk_E0 = moby->matrix[2];
    }

    switch (moby->state) {
    case 0:
    case 1:
        if (moby->anim_flags & 2)
            moby->state = 1;
        if (hero.state == 0x23 || (hero.state_type == 0xF && hero.unk_624)) {
            if (hook_vars) {
                vars->wave_amplitude = 0.28f;
                vars->wave_length = 1.0f;
                vars->uv_scroll = 0;
                vars->wave_phase = 0;
                hook_vars[1] = 0.960000038f;
                moby_play_sound(0, 0, moby);
                moby->state = 2;
            }
        } else if (hero.state == 0x8F) {
            if (hook_vars) {
                vars->wave_amplitude = 0.28f;
                vars->wave_length = 1.0f;
                vars->wave_phase = 0;
                hook_vars[1] = 0.960000038f;
                moby_play_sound(0, 0, moby);
                moby->state = 15;
            }
        } else if (hero.state == 0x2B && hook_vars) {
            s32 ticks;
            f32 target_distance = vec_distance(&hero.swing_target_moby->position, (u8 *)vars->hook + 0x10);
            if (hero.item_slots[0].ticks <= 24)
                ticks = 4;
            else
                ticks = 6;
            hook_vars[1] = target_distance / (f32)ticks;
            vars->wave_amplitude = 0.28f;
            vars->wave_length = 1.0f;
            vars->wave_phase = 0;
            moby_play_sound(0, 0, moby);
            moby->state = 9;
        }
        if (!hero.no_firing) {
            if (hero.arc_target) {
                f32 scale = fabs_asm(0.9f - vec_distance(&camera_position,
                                    &hero.arc_target->position) / 50.0f * 0.65f);
                frame.work.rgba = *(vu0_q *)&hero.arc_target->position;
                reticle_marker_add(0, (s32)moby, 0xFF0FFF0F, &frame.work.rgba, scale, 0x26, 0.0f, -1, 90.0f, 4, 0.5f, 0.5f, 40.0f, 40.0f);
                vec_sub_ba(&frame.delta, &hero.arc_target->position, &frame.origin);
            }
            if (hero.unk_ACC && hero.arc_target) {
                hero.unk_ACC = 0;
                if (hero.ground_frames)
                    D_L01_001DC430_002FEA20 = 3;
                else
                    D_L01_001DC430_002FEA20 = 3;
                hero.unk_AD0 = hero.arc_target;
                moby->state = 21;
            }
        }
        break;
    case 2: {
        f32 distance;
        u8 *position_ptr;
        struct Hero *ratchet;
        draw_callback2_add((s32)tether_beam_draw, (s32)moby);
        vec_sub_ba(&frame.work, &hero.grapple_target->position, (u8 *)vars->hook + 0x10);
        distance = hook_vars[1];
        distance += vec_length(&hero.carried);
        if (hero.state_type == 0xF)
            distance += hero.grind_rail_speed;
        else if ((hero.prev_state_type == 4 || hero.prev_state_type == 2) && hero.ground_clearance > 2.0f)
            distance = 0.960000038f;
        position_ptr = (u8 *)&hero_position;
        frame.probe = *(HookVector *)position_ptr;
        ratchet = (struct Hero *)(position_ptr - 0x80);
        frame.probe.f[2] += 0.5f;
        if (coll_line(&frame.probe, *(u8 **)&ratchet->grapple_target + 0x10, 2, 0, 0)) {
            if (ratchet->ground_clearance > 0.5f)
                hero_change_state(6, 1);
            else {
                hero_change_state(0, 0);
                hero_anim_set(hero_idle_sequence(0), 0, 12.0f);
            }
            moby->state = 6;
        } else if (distance < vec_distance((u8 *)vars->hook + 0x10, *(u8 **)&ratchet->grapple_target + 0x10)) {
            vec_set_length(&frame.work, &frame.work, distance);
            vec_add_ba((u8 *)vars->hook + 0x10, (u8 *)vars->hook + 0x10, &frame.work);
        } else {
            *(vu0_q *)&((struct Moby *)vars->hook)->position = ((HookGadgetHeroFocus *)*(u8 **)&ratchet->grapple_target)->unk_10;
            moby->state = 3;
        }
        break;
    }
    case 3:
        moby_play_sound(1, 0, moby);
        draw_callback2_add((s32)tether_beam_draw, (s32)moby);
        ((struct Moby *)vars->hook)->position = hero.grapple_target->position;
        moby->state = 4;
        break;
    case 4: {
        u8 *position_ptr;
        struct Hero *ratchet;
        moby_point_position(moby, 0, (u8 *)&frame.work);
        position_ptr = (u8 *)&hero_position;
        frame.work = *(HookVector *)position_ptr;
        ratchet = (struct Hero *)(position_ptr - 0x80);
        frame.work.f[2] += 0.5f;
        if (coll_line(&frame.work, *(u8 **)&ratchet->grapple_target + 0x10, 2, 0, 0)) {
            if (ratchet->air_frames)
                hero_change_state(6, 1);
            else
                hero_change_state(0, 1);
            moby->state = 6;
            break;
        }
        draw_callback2_add((s32)tether_beam_draw, (s32)moby);
        vars->wave_amplitude *= 0.88f;
        vars->wave_phase += 0.69813168f;
        if (vars->wave_amplitude < 0.1680000126f) {
            ratchet->unk_624 = 0;
            if ((u8 *)vars->hook && vec_distance((u8 *)vars->hook + 0x10, &hero_position) > 3.5f) {
                if (!(hero_pad->held & *(u32 *)&ratchet->item_slots[0].fire_button)) {
                    ratchet->swingshot_released = 1;
                    hero_change_state(0, 0);
                    hero_anim_set(hero_idle_sequence(0), 0, 12.0f);
                    moby->state = 6;
                } else {
                    moby_play_sound(2, 0, moby);
                    if (ratchet->grapple_hangs)
                        hero_change_state(0x25, 1);
                    else
                        hero_change_state(0x24, 1);
                    moby->state = 5;
                }
            } else {
                hero_change_state(0, 1);
                moby->state = 6;
            }
        }
        break;
    }
    case 5:
        ((struct Moby *)vars->hook)->position = hero.grapple_target->position;
        vars->wave_amplitude *= 0.88f;
        vars->wave_phase += 0.69813168f;
        draw_callback2_add((s32)tether_beam_draw, (s32)moby);
        if ((u32)(hero.state - 0x24) >= 2)
            moby->state = 6;
        break;
    case 6:
        draw_callback2_add((s32)tether_beam_draw, (s32)moby);
        hook_vars[1] = 1.600000143f;
        moby->state = 7;
        break;
    case 7: {
        f32 distance;
        moby_point_position(moby, 0, (u8 *)&frame.probe);
        vec_sub_ab(&frame.work, &frame.probe, (u8 *)vars->hook + 0x10);
        distance = hook_vars[1];
        distance += vec_length(&hero_carried);
        if (distance < vec_distance((u8 *)vars->hook + 0x10, &frame.probe)) {
            vec_set_length(&frame.work, &frame.work, distance);
            vec_add_ba((u8 *)vars->hook + 0x10, (u8 *)vars->hook + 0x10, &frame.work);
            draw_callback2_add((s32)tether_beam_draw, (s32)moby);
        } else {
            *(vu0_q *)&((struct Moby *)vars->hook)->position = frame.probe.rgba;
            moby->state = 1;
        }
        break;
    }
    case 9:
        draw_callback2_add((s32)tether_beam_draw, (s32)moby);
        vec_sub_ba(&frame.work, &hero.swing_target_moby->position, (u8 *)vars->hook + 0x10);
        if (vec_length(&frame.work) > hook_vars[1]) {
            vec_set_length(&frame.work, &frame.work, hook_vars[1]);
            vec_add_ba((u8 *)vars->hook + 0x10, (u8 *)vars->hook + 0x10, &frame.work);
        } else {
            ((struct Moby *)vars->hook)->position = hero.swing_target_moby->position;
            moby->state = 11;
            moby_play_sound(1, 0, moby);
        }
        break;
    case 10:
        draw_callback2_add((s32)tether_beam_draw, (s32)moby);
        moby->state = 11;
        break;
    case 11:
        draw_callback2_add((s32)tether_beam_draw, (s32)moby);
        vars->wave_amplitude *= 0.2799999714f;
        vars->wave_phase += 0.69813168f;
        if (vars->wave_amplitude < 0.1680000126f) {
            hero.swing_hooked = 1;
            moby->state = 12;
        }
        break;
    case 12:
        if (hero.swing_target_moby)
            ((struct Moby *)vars->hook)->position = hero.swing_target_moby->position;
        vars->wave_amplitude *= 0.2799999714f;
        vars->wave_phase += 0.69813168f;
        draw_callback2_add((s32)tether_beam_draw, (s32)moby);
        if (hero.state != 0x2B)
            moby->state = 13;
        break;
    case 13:
        draw_callback2_add((s32)tether_beam_draw, (s32)moby);
        hook_vars[1] = 1.600000143f;
        moby->state = 14;
        break;
    case 14:
        moby_point_position(moby, 0, (u8 *)&frame.probe);
        vec_sub_ab(&frame.work, &frame.probe, (u8 *)vars->hook + 0x10);
        if (vec_distance((u8 *)vars->hook + 0x10, &frame.probe) > hook_vars[1]) {
            vec_set_length(&frame.work, &frame.work, hook_vars[1]);
            vec_add_ba((u8 *)vars->hook + 0x10, (u8 *)vars->hook + 0x10, &frame.work);
            draw_callback2_add((s32)tether_beam_draw, (s32)moby);
        } else {
            *(vu0_q *)&((struct Moby *)vars->hook)->position = frame.probe.rgba;
            moby->state = 1;
        }
        if (hero.state == 0x2B && hook_vars) {
            hook_vars[1] = vec_distance(&hero.swing_target_moby->position, (u8 *)vars->hook + 0x10) / 10.0f;
            vars->wave_length = 1.0f;
            vars->wave_amplitude = 0;
            vars->wave_phase = 0;
            moby->state = 9;
        }
        break;
    case 15: {
        u8 *position_ptr;
        struct Hero *ratchet;
        draw_callback2_add((s32)tether_beam_draw, (s32)moby);
        position_ptr = (u8 *)&hero_position;
        frame.work = *(HookVector *)position_ptr;
        ratchet = (struct Hero *)(position_ptr - 0x80);
        frame.work.f[2] += 0.5f;
        if (coll_line(&frame.work, *(u8 **)&ratchet->second_target + 0x10, 2, 0, 0)) {
            if (ratchet->ground_clearance > 0.5f)
                hero_change_state(6, 1);
            else {
                hero_change_state(0, 0);
                hero_anim_set(hero_idle_sequence(0), 0, 12.0f);
            }
            moby->state = 19;
        } else {
            vec_sub_ba(&frame.probe, *(u8 **)&ratchet->second_target + 0x10, (u8 *)vars->hook + 0x10);
            if (vec_length(&frame.probe) > hook_vars[1]) {
                vec_set_length(&frame.probe, &frame.probe, hook_vars[1]);
                vec_add_ba((u8 *)vars->hook + 0x10, (u8 *)vars->hook + 0x10, &frame.probe);
            } else {
                *(vu0_q *)&((struct Moby *)vars->hook)->position = *(vu0_q *)&((struct Moby *)*(u8 **)&ratchet->second_target)->position;
                moby->state = 17;
                moby_play_sound(1, 0, moby);
            }
        }
        break;
    }
    case 16:
        draw_callback2_add((s32)tether_beam_draw, (s32)moby);
        moby->state = 17;
        break;
    case 17:
        draw_callback2_add((s32)tether_beam_draw, (s32)moby);
        vars->wave_amplitude *= 0.2799999714f;
        vars->wave_phase += 0.69813168f;
        if (vars->wave_amplitude < 0.1680000126f) {
            hero.unk_A9C = 1;
            moby->state = 18;
        }
        break;
    case 18:
        if (hero.second_target)
            ((struct Moby *)vars->hook)->position = hero.second_target->position;
        vars->wave_amplitude *= 0.2799999714f;
        vars->wave_phase += 0.69813168f;
        draw_callback2_add((s32)tether_beam_draw, (s32)moby);
        if (hero.state_type != 0x21)
            moby->state = 19;
        break;
    case 19:
        draw_callback2_add((s32)tether_beam_draw, (s32)moby);
        hook_vars[1] = 1.600000143f;
        moby->state = 20;
        break;
    case 20:
        moby_point_position(moby, 0, (u8 *)&frame.probe);
        vec_sub_ab(&frame.work, &frame.probe, (u8 *)vars->hook + 0x10);
        if (vec_distance((u8 *)vars->hook + 0x10, &frame.probe) > hook_vars[1]) {
            vec_set_length(&frame.work, &frame.work, hook_vars[1]);
            vec_add_ba((u8 *)vars->hook + 0x10, (u8 *)vars->hook + 0x10, &frame.work);
            draw_callback2_add((s32)tether_beam_draw, (s32)moby);
        } else {
            *(vu0_q *)&((struct Moby *)vars->hook)->position = frame.probe.rgba;
            moby->state = 1;
        }
        if (hero.state_type == 0x21 && hook_vars) {
            hook_vars[1] = vec_distance(&hero.second_target->position, (u8 *)vars->hook + 0x10) / 10.0f;
            vars->wave_length = 1.0f;
            vars->wave_amplitude = 0;
            vars->wave_phase = 0;
            moby->state = 15;
        }
        break;
    case 21:
        if (timer_tick(&D_L01_001DC430_002FEA20)) {
            f32 damage = (D_L01_002C5600_002FEA20 + item_weapon_rows[0x12])->damage;
            frame.hit.flags = 0x10000;
            frame.hit.active = 1;
            frame.hit.impulse.rgba = frame.delta.rgba;
            frame.hit.damage = damage;
            frame.hit.source = moby;
            hero.anim_rate = 0;
            set_vector_length_xy(&frame.hit, &frame.hit, 1.0f);
            frame.hit.type = 3;
            frame.hit.mode = 2;
            frame.hit.impulse.f[2] = 1.0f;
            frame.hit.impulse.f[3] = 5627.9248046875f;
            frame.hit.classId = (u16)moby->oclass;
            damage_queue(hero.unk_AD0, &frame.hit);
            moby->state = 22;
            if (hero.ground_frames) {
                D_L01_001DC430_002FEA20 = 3;
                electric_arc_start((s32)moby, hero.unk_AD0, 3);
                electric_arc_start((s32)moby, hero.unk_AD0, 3);
                electric_arc_start((s32)moby, hero.unk_AD0, 3);
            } else {
                D_L01_001DC430_002FEA20 = 2;
                electric_arc_start((s32)moby, hero.unk_AD0, 2);
                electric_arc_start((s32)moby, hero.unk_AD0, 2);
                electric_arc_start((s32)moby, hero.unk_AD0, 2);
            }
            hero.unk_AD0 = 0;
        }
        break;
    case 8:
    case 24:
        break;
    case 22:
        if (timer_tick(&D_L01_001DC430_002FEA20)) {
            hero.anim_rate = 1.0f;
            D_L01_001DC430_002FEA20 = 7;
            moby->state = 23;
        }
        break;
    case 23:
        if (timer_tick(&D_L01_001DC430_002FEA20)) {
            hero.unk_ACC = 0;
            moby->state = 1;
        }
        break;
    }

    electric_arc_update((s32)moby);
    if (((u8)moby->mode_flags ^ 1) & 1)
        draw_callback_add(hook_gadget_glow_draw, (s32)moby);
}
/* localdecomp:end func_L01_002FEA20 */
