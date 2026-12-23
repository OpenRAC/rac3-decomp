#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/hero/hook_gadget_update.h"
#include "vu0.h"

typedef int u128_t __attribute__((mode(TI)));
typedef union {
    u128_t q;
    f32 f[4];
} Vec4;
typedef int s128 __attribute__((mode(TI)));

/* localdecomp:start func_L01_002FEA20 */
typedef union {
    vu0_q q;
    f32 f[4];
} HookVector;

typedef struct {
    u8 pad0[0x14];
    u8 *hook;
    f32 wave_phase;
    f32 wave_length;
    f32 wave_amplitude;
    s32 uv_scroll;
} HookGadgetVars;

typedef struct {
    u8 pad0[0x150];
    HookVector velocity;
    u8 pad160[0x58];
    s32 timer;
    u8 pad1BC[0x180];
    f32 speed;
    u8 pad340[0x20];
    s32 powerAttack;
    u8 pad364[0x280];
    f32 verticalSpeed;
    u8 pad5E8[0x3C];
    s32 hasTarget;
    u8 pad628[0x3FC];
    u8 *focus;
    s32 focusActive;
    u8 padA2C[0xC];
    s32 alternateMode;
    u8 padA3C[0xC];
    s32 interrupted;
    u8 padA4C[4];
    u8 *alternate;
    u8 *facingTarget;
    u8 padA58[4];
    s16 release;
    u8 padA5E[0x32];
    u8 *secondTarget;
    u8 padA94[8];
    s32 secondRelease;
    u8 padAA0[0x20];
    u8 *marker;
    u8 padAC4[8];
    s32 markerPending;
    u8 *lastMarker;
    u8 padAD4[0x12C];
    f32 restoreBlend;
    u8 padC04[0x60C];
    u32 inputMask;
    u8 pad1214[0xC];
    s32 handTicks;
    u8 pad1224[0x13A0];
    s32 state;
    u8 pad25C8[4];
    s32 stateType;
    u8 pad25D0[4];
    s32 movementMode;
    u8 pad25D8[0x15];
    u8 markersDisabled;
} HookGadgetHero;

extern HookGadgetHero hero;
extern HookVector hero_position;
extern HookVector D_L01_001E16B0_002FEA20;
extern vu0_q D_L01_001E16B0_002FEA20_q;
extern HookVector hook_gadget_tip_position_002FEA20;
extern u8 D_L01_001E16B0_u[8];
extern u8 hook_gadget_tip_position_u[8];
extern f32 D_L01_001E16C8_002FEA20;
__asm__(".extern D_L01_001E16C8_002FEA20, 16");
extern HookVector camera_position;
extern s32 D_L01_001DC430_002FEA20;
extern u8 *hero_pad;
__asm__(".extern D_001D52FC_002FEA20, 4");
__asm__(".extern D_L01_001DC430_002FEA20, 4");

extern s32 hero_change_state(s32, s32);
extern u8 *hook_gadget_hook_spawn(u8 *, f32);
extern void reticle_marker_add(s32, s32, u32, vu0_q *, f32, s32, f32, s32, f32, s32, f32, f32, f32, f32);
extern void moby_point_position(u8 *, s32, u8 *);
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
void hook_gadget_update(u8 *moby) {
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
    HookGadgetVars *vars;
    f32 *hook_vars;
    u8 *target;

    if (hero.state == 1)
        hero_change_state(0x1D, 1);
    vars = *(HookGadgetVars **)(moby + 0x68);
    if (!vars)
        return;
    frame.delta.q = 0;
    hook_vars = 0;
    if (!vars->hook)
        vars->hook = hook_gadget_hook_spawn(moby, 0.960000038f);
    if (vars->hook)
        hook_vars = *(f32 **)(vars->hook + 0x68);

    if ((hero.state == 1 || hero.state == 0x1D) && hero.timer >= 2) {
        const f32 half = 0.5f;
        const f32 dimension = 40.0f;
        const f32 angle = 0.0f;
        const f32 step = 90.0f;
        reticle_marker_add(0, (s32)moby, 0xFF00FF00, 0, 1.0f, 0x24, angle, -1, step, 4, half, half, dimension, dimension);
        if (hero.focusActive && hero.focus) {
            target = hero.focus;
            reticle_marker_add(0, (s32)moby, 0xFF0000FF, (vu0_q *)(target + 0x10), 1.4f, 0x24, angle, -1, step, 4, half, half, dimension, dimension);
        } else if (hero.alternate) {
            target = hero.alternate;
            reticle_marker_add(0, (s32)moby, 0xFF0000FF, (vu0_q *)(target + 0x10), 1.4f, 0x24, 0.0f, -1, 90.0f, 4, 0.5f, 0.5f, 40.0f, 40.0f);
        }
    }

    moby_point_position(moby, 0, D_L01_001E16B0_u);
    moby_point_position(moby, 1, hook_gadget_tip_position_u);
    frame.origin.q = *(vu0_q *)D_L01_001E16B0_u;
    D_L01_001E16C8_002FEA20 -= 0.02f;

    if ((u32)(moby[0x20] - 2) >= 0x13 && vars->hook) {
        u8 *hook;
        moby_point_position(moby, 0, vars->hook + 0x10);
        hook = vars->hook;
        *(vu0_q *)(hook + 0xC0) = *(vu0_q *)(moby + 0xC0);
        *(vu0_q *)(hook + 0xD0) = *(vu0_q *)(moby + 0xD0);
        *(vu0_q *)(hook + 0xE0) = *(vu0_q *)(moby + 0xE0);
    }

    switch (moby[0x20]) {
    case 0:
    case 1:
        if (moby[0x60] & 2)
            moby[0x20] = 1;
        if (hero.state == 0x23 || (hero.stateType == 0xF && hero.hasTarget)) {
            if (hook_vars) {
                vars->wave_amplitude = 0.28f;
                vars->wave_length = 1.0f;
                vars->uv_scroll = 0;
                vars->wave_phase = 0;
                hook_vars[1] = 0.960000038f;
                moby_play_sound(0, 0, moby);
                moby[0x20] = 2;
            }
        } else if (hero.state == 0x8F) {
            if (hook_vars) {
                vars->wave_amplitude = 0.28f;
                vars->wave_length = 1.0f;
                vars->wave_phase = 0;
                hook_vars[1] = 0.960000038f;
                moby_play_sound(0, 0, moby);
                moby[0x20] = 15;
            }
        } else if (hero.state == 0x2B && hook_vars) {
            s32 ticks;
            f32 target_distance = vec_distance(hero.facingTarget + 0x10, vars->hook + 0x10);
            if (hero.handTicks <= 24)
                ticks = 4;
            else
                ticks = 6;
            hook_vars[1] = target_distance / (f32)ticks;
            vars->wave_amplitude = 0.28f;
            vars->wave_length = 1.0f;
            vars->wave_phase = 0;
            moby_play_sound(0, 0, moby);
            moby[0x20] = 9;
        }
        if (!hero.markersDisabled) {
            if (hero.marker) {
                f32 scale = fabs_asm(0.9f - vec_distance(&camera_position,
                                    hero.marker + 0x10) / 50.0f * 0.65f);
                frame.work.q = *(vu0_q *)(hero.marker + 0x10);
                reticle_marker_add(0, (s32)moby, 0xFF0FFF0F, &frame.work.q, scale, 0x26, 0.0f, -1, 90.0f, 4, 0.5f, 0.5f, 40.0f, 40.0f);
                vec_sub_ba(&frame.delta, hero.marker + 0x10, &frame.origin);
            }
            if (hero.markerPending && hero.marker) {
                hero.markerPending = 0;
                if (hero.powerAttack)
                    D_L01_001DC430_002FEA20 = 3;
                else
                    D_L01_001DC430_002FEA20 = 3;
                hero.lastMarker = hero.marker;
                moby[0x20] = 21;
            }
        }
        break;
    case 2: {
        f32 distance;
        u8 *position_ptr;
        HookGadgetHero *ratchet;
        draw_callback2_add((s32)tether_beam_draw, (s32)moby);
        vec_sub_ba(&frame.work, hero.focus + 0x10, vars->hook + 0x10);
        distance = hook_vars[1];
        distance += vec_length(&hero.velocity);
        if (hero.stateType == 0xF)
            distance += hero.verticalSpeed;
        else if ((hero.movementMode == 4 || hero.movementMode == 2) && hero.speed > 2.0f)
            distance = 0.960000038f;
        position_ptr = (u8 *)&hero_position;
        frame.probe = *(HookVector *)position_ptr;
        ratchet = (HookGadgetHero *)(position_ptr - 0x80);
        frame.probe.f[2] += 0.5f;
        if (coll_line(&frame.probe, ratchet->focus + 0x10, 2, 0, 0)) {
            if (ratchet->speed > 0.5f)
                hero_change_state(6, 1);
            else {
                hero_change_state(0, 0);
                hero_anim_set(hero_idle_sequence(0), 0, 12.0f);
            }
            moby[0x20] = 6;
        } else if (distance < vec_distance(vars->hook + 0x10, ratchet->focus + 0x10)) {
            vec_set_length(&frame.work, &frame.work, distance);
            vec_add_ba(vars->hook + 0x10, vars->hook + 0x10, &frame.work);
        } else {
            *(vu0_q *)(vars->hook + 0x10) = *(vu0_q *)(ratchet->focus + 0x10);
            moby[0x20] = 3;
        }
        break;
    }
    case 3:
        moby_play_sound(1, 0, moby);
        draw_callback2_add((s32)tether_beam_draw, (s32)moby);
        *(vu0_q *)(vars->hook + 0x10) = *(vu0_q *)(hero.focus + 0x10);
        moby[0x20] = 4;
        break;
    case 4: {
        u8 *position_ptr;
        HookGadgetHero *ratchet;
        moby_point_position(moby, 0, (u8 *)&frame.work);
        position_ptr = (u8 *)&hero_position;
        frame.work = *(HookVector *)position_ptr;
        ratchet = (HookGadgetHero *)(position_ptr - 0x80);
        frame.work.f[2] += 0.5f;
        if (coll_line(&frame.work, ratchet->focus + 0x10, 2, 0, 0)) {
            if (*(s16 *)((u8 *)ratchet + 0x36E))
                hero_change_state(6, 1);
            else
                hero_change_state(0, 1);
            moby[0x20] = 6;
            break;
        }
        draw_callback2_add((s32)tether_beam_draw, (s32)moby);
        vars->wave_amplitude *= 0.88f;
        vars->wave_phase += 0.69813168f;
        if (vars->wave_amplitude < 0.1680000126f) {
            ratchet->hasTarget = 0;
            if (vars->hook && vec_distance(vars->hook + 0x10, &hero_position) > 3.5f) {
                if (!(*(u32 *)(hero_pad + 0x1A0) & ratchet->inputMask)) {
                    ratchet->interrupted = 1;
                    hero_change_state(0, 0);
                    hero_anim_set(hero_idle_sequence(0), 0, 12.0f);
                    moby[0x20] = 6;
                } else {
                    moby_play_sound(2, 0, moby);
                    if (ratchet->alternateMode)
                        hero_change_state(0x25, 1);
                    else
                        hero_change_state(0x24, 1);
                    moby[0x20] = 5;
                }
            } else {
                hero_change_state(0, 1);
                moby[0x20] = 6;
            }
        }
        break;
    }
    case 5:
        *(vu0_q *)(vars->hook + 0x10) = *(vu0_q *)(hero.focus + 0x10);
        vars->wave_amplitude *= 0.88f;
        vars->wave_phase += 0.69813168f;
        draw_callback2_add((s32)tether_beam_draw, (s32)moby);
        if ((u32)(hero.state - 0x24) >= 2)
            moby[0x20] = 6;
        break;
    case 6:
        draw_callback2_add((s32)tether_beam_draw, (s32)moby);
        hook_vars[1] = 1.600000143f;
        moby[0x20] = 7;
        break;
    case 7: {
        f32 distance;
        moby_point_position(moby, 0, (u8 *)&frame.probe);
        vec_sub_ab(&frame.work, &frame.probe, vars->hook + 0x10);
        distance = hook_vars[1];
        distance += vec_length(&hero_carried);
        if (distance < vec_distance(vars->hook + 0x10, &frame.probe)) {
            vec_set_length(&frame.work, &frame.work, distance);
            vec_add_ba(vars->hook + 0x10, vars->hook + 0x10, &frame.work);
            draw_callback2_add((s32)tether_beam_draw, (s32)moby);
        } else {
            *(vu0_q *)(vars->hook + 0x10) = frame.probe.q;
            moby[0x20] = 1;
        }
        break;
    }
    case 9:
        draw_callback2_add((s32)tether_beam_draw, (s32)moby);
        vec_sub_ba(&frame.work, hero.facingTarget + 0x10, vars->hook + 0x10);
        if (vec_length(&frame.work) > hook_vars[1]) {
            vec_set_length(&frame.work, &frame.work, hook_vars[1]);
            vec_add_ba(vars->hook + 0x10, vars->hook + 0x10, &frame.work);
        } else {
            *(vu0_q *)(vars->hook + 0x10) = *(vu0_q *)(hero.facingTarget + 0x10);
            moby[0x20] = 11;
            moby_play_sound(1, 0, moby);
        }
        break;
    case 10:
        draw_callback2_add((s32)tether_beam_draw, (s32)moby);
        moby[0x20] = 11;
        break;
    case 11:
        draw_callback2_add((s32)tether_beam_draw, (s32)moby);
        vars->wave_amplitude *= 0.2799999714f;
        vars->wave_phase += 0.69813168f;
        if (vars->wave_amplitude < 0.1680000126f) {
            hero.release = 1;
            moby[0x20] = 12;
        }
        break;
    case 12:
        if (hero.facingTarget)
            *(vu0_q *)(vars->hook + 0x10) = *(vu0_q *)(hero.facingTarget + 0x10);
        vars->wave_amplitude *= 0.2799999714f;
        vars->wave_phase += 0.69813168f;
        draw_callback2_add((s32)tether_beam_draw, (s32)moby);
        if (hero.state != 0x2B)
            moby[0x20] = 13;
        break;
    case 13:
        draw_callback2_add((s32)tether_beam_draw, (s32)moby);
        hook_vars[1] = 1.600000143f;
        moby[0x20] = 14;
        break;
    case 14:
        moby_point_position(moby, 0, (u8 *)&frame.probe);
        vec_sub_ab(&frame.work, &frame.probe, vars->hook + 0x10);
        if (vec_distance(vars->hook + 0x10, &frame.probe) > hook_vars[1]) {
            vec_set_length(&frame.work, &frame.work, hook_vars[1]);
            vec_add_ba(vars->hook + 0x10, vars->hook + 0x10, &frame.work);
            draw_callback2_add((s32)tether_beam_draw, (s32)moby);
        } else {
            *(vu0_q *)(vars->hook + 0x10) = frame.probe.q;
            moby[0x20] = 1;
        }
        if (hero.state == 0x2B && hook_vars) {
            hook_vars[1] = vec_distance(hero.facingTarget + 0x10, vars->hook + 0x10) / 10.0f;
            vars->wave_length = 1.0f;
            vars->wave_amplitude = 0;
            vars->wave_phase = 0;
            moby[0x20] = 9;
        }
        break;
    case 15: {
        u8 *position_ptr;
        HookGadgetHero *ratchet;
        draw_callback2_add((s32)tether_beam_draw, (s32)moby);
        position_ptr = (u8 *)&hero_position;
        frame.work = *(HookVector *)position_ptr;
        ratchet = (HookGadgetHero *)(position_ptr - 0x80);
        frame.work.f[2] += 0.5f;
        if (coll_line(&frame.work, ratchet->secondTarget + 0x10, 2, 0, 0)) {
            if (ratchet->speed > 0.5f)
                hero_change_state(6, 1);
            else {
                hero_change_state(0, 0);
                hero_anim_set(hero_idle_sequence(0), 0, 12.0f);
            }
            moby[0x20] = 19;
        } else {
            vec_sub_ba(&frame.probe, ratchet->secondTarget + 0x10, vars->hook + 0x10);
            if (vec_length(&frame.probe) > hook_vars[1]) {
                vec_set_length(&frame.probe, &frame.probe, hook_vars[1]);
                vec_add_ba(vars->hook + 0x10, vars->hook + 0x10, &frame.probe);
            } else {
                *(vu0_q *)(vars->hook + 0x10) = *(vu0_q *)(ratchet->secondTarget + 0x10);
                moby[0x20] = 17;
                moby_play_sound(1, 0, moby);
            }
        }
        break;
    }
    case 16:
        draw_callback2_add((s32)tether_beam_draw, (s32)moby);
        moby[0x20] = 17;
        break;
    case 17:
        draw_callback2_add((s32)tether_beam_draw, (s32)moby);
        vars->wave_amplitude *= 0.2799999714f;
        vars->wave_phase += 0.69813168f;
        if (vars->wave_amplitude < 0.1680000126f) {
            hero.secondRelease = 1;
            moby[0x20] = 18;
        }
        break;
    case 18:
        if (hero.secondTarget)
            *(vu0_q *)(vars->hook + 0x10) = *(vu0_q *)(hero.secondTarget + 0x10);
        vars->wave_amplitude *= 0.2799999714f;
        vars->wave_phase += 0.69813168f;
        draw_callback2_add((s32)tether_beam_draw, (s32)moby);
        if (hero.stateType != 0x21)
            moby[0x20] = 19;
        break;
    case 19:
        draw_callback2_add((s32)tether_beam_draw, (s32)moby);
        hook_vars[1] = 1.600000143f;
        moby[0x20] = 20;
        break;
    case 20:
        moby_point_position(moby, 0, (u8 *)&frame.probe);
        vec_sub_ab(&frame.work, &frame.probe, vars->hook + 0x10);
        if (vec_distance(vars->hook + 0x10, &frame.probe) > hook_vars[1]) {
            vec_set_length(&frame.work, &frame.work, hook_vars[1]);
            vec_add_ba(vars->hook + 0x10, vars->hook + 0x10, &frame.work);
            draw_callback2_add((s32)tether_beam_draw, (s32)moby);
        } else {
            *(vu0_q *)(vars->hook + 0x10) = frame.probe.q;
            moby[0x20] = 1;
        }
        if (hero.stateType == 0x21 && hook_vars) {
            hook_vars[1] = vec_distance(hero.secondTarget + 0x10, vars->hook + 0x10) / 10.0f;
            vars->wave_length = 1.0f;
            vars->wave_amplitude = 0;
            vars->wave_phase = 0;
            moby[0x20] = 15;
        }
        break;
    case 21:
        if (timer_tick(&D_L01_001DC430_002FEA20)) {
            f32 damage = (D_L01_002C5600_002FEA20 + item_weapon_rows[0x12])->damage;
            frame.hit.flags = 0x10000;
            frame.hit.active = 1;
            frame.hit.impulse.q = frame.delta.q;
            frame.hit.damage = damage;
            frame.hit.source = moby;
            hero.restoreBlend = 0;
            set_vector_length_xy(&frame.hit, &frame.hit, 1.0f);
            frame.hit.type = 3;
            frame.hit.mode = 2;
            frame.hit.impulse.f[2] = 1.0f;
            frame.hit.impulse.f[3] = 5627.9248046875f;
            frame.hit.classId = *(u16 *)(moby + 0xAA);
            damage_queue(hero.lastMarker, &frame.hit);
            moby[0x20] = 22;
            if (hero.powerAttack) {
                D_L01_001DC430_002FEA20 = 3;
                electric_arc_start((s32)moby, hero.lastMarker, 3);
                electric_arc_start((s32)moby, hero.lastMarker, 3);
                electric_arc_start((s32)moby, hero.lastMarker, 3);
            } else {
                D_L01_001DC430_002FEA20 = 2;
                electric_arc_start((s32)moby, hero.lastMarker, 2);
                electric_arc_start((s32)moby, hero.lastMarker, 2);
                electric_arc_start((s32)moby, hero.lastMarker, 2);
            }
            hero.lastMarker = 0;
        }
        break;
    case 8:
    case 24:
        break;
    case 22:
        if (timer_tick(&D_L01_001DC430_002FEA20)) {
            hero.restoreBlend = 1.0f;
            D_L01_001DC430_002FEA20 = 7;
            moby[0x20] = 23;
        }
        break;
    case 23:
        if (timer_tick(&D_L01_001DC430_002FEA20)) {
            hero.markerPending = 0;
            moby[0x20] = 1;
        }
        break;
    }

    electric_arc_update((s32)moby);
    if ((moby[0x34] ^ 1) & 1)
        draw_callback_add(hook_gadget_glow_draw, (s32)moby);
}
/* localdecomp:end func_L01_002FEA20 */
