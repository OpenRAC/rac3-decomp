#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_14.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l14_001df71c.h"
#include "pvars/koros.h"
#include "pvars/shared_gameplay.h"
#include "structs/koros_records.h"
#include "structs/moby.h"
#include "structs/sound.h"
#include "vu0.h"

/* localdecomp:start func_L14_00361598 */
__asm__(".extern D_L14_001DF71C, 16");
extern u8 *moby_array;
extern char hero_position[];
extern s32 point_in_shape_group(void *, s32);
extern f32 cosine_ease(f32, f32, f32);
extern void moby_update_bounds(void *);
extern s32 timer_tick_short(void *);
/* Once the hero enters a trigger shape group, eases another moby's rotation by three angles
   (degrees) over a set time. */
void triggered_rotator_update(struct Moby *moby) {
    struct TriggeredRotatorVars *pvars = moby->pvar;
    struct Moby *target;
    f32 progress;
    if (moby->state == 0) {
        moby->state = 1;
    }
    switch (moby->state) {
    case 1:
        if (point_in_shape_group(hero_position, pvars->zone) != 0) {
            moby->state = 2;
            pvars->timer = (pvars->timer2 * 5 + 2) / 6;
            pvars->rotation_x = moby->rotation.x;
            pvars->rotation_y = moby->rotation.y;
            pvars->rotation_z = moby->rotation.z;
        }
        break;
    case 2:
        target = moby_array + (pvars->moby_index << 8);
        progress = 1.0f - (f32)pvars->timer / (f32)((pvars->timer2 * 5 + 2) / 6);
        if (pvars->unk_04 != 0.0f) {
            target->rotation.x = pvars->rotation_x + cosine_ease(0.0f, pvars->unk_04 * 0.017453292f, progress);
        }
        if (pvars->unk_08 != 0.0f) {
            target->rotation.y = pvars->rotation_y + cosine_ease(0.0f, pvars->unk_08 * 0.017453292f, progress);
        }
        if (pvars->unk_0C != 0.0f) {
            target->rotation.z = pvars->rotation_z + cosine_ease(0.0f, pvars->unk_0C * 0.017453292f, progress);
        }
        moby_update_bounds(target);
        if (timer_tick_short(&pvars->timer) != 0) {
            moby->state = 3;
        }
        break;
    case 3:
        break;
    }
}
/* localdecomp:end func_L14_00361598 */

/* localdecomp:start func_L14_00361788 */
s32 beam_cannon_run_states(s32, s32);
void draw_callback_add(void *, void *);
void moby_attachments_place(void *, s32);
void beam_cannon_move_glows(void *, s32);
void beam_cannon_set_glows(void *, s32);
extern u8 D_L14_00362D30[];

/* Per-frame update of a beam cannon: runs its state machine and, unless that says to stop,
   places the attached parts, updates the muzzle glows and queues the beam draw. */
void beam_cannon_update(struct Moby *moby) {
    s32 pvars;

    pvars = (s32)moby->pvar;
    if (beam_cannon_run_states((s32) moby, pvars) != 0) {
        moby_attachments_place(moby, pvars + 0x60);
        beam_cannon_move_glows(moby, pvars);
        beam_cannon_set_glows(moby, pvars);
        draw_callback_add(D_L14_00362D30, moby);
    }
}
/* localdecomp:end func_L14_00361788 */

/* localdecomp:start func_L14_003617F8 */
extern u16 **D_L14_001D6764;
extern u8 *D_L14_001E05D4;
extern u8 D_L14_0023B0C0[];
__asm__(".extern D_L14_001DD860, 4");
__asm__(".extern D_L14_001DD864, 4");
__asm__(".extern D_L14_001DD868, 1");
__asm__(".extern D_L14_001DD86C, 4");
__asm__(".extern D_L14_001DD898, 4");
__asm__(".extern D_L14_001DD89C, 4");
__asm__(".extern D_L14_001DD8A0, 4");
extern s32 beam_cannon_glow0_idle_color;
extern f32 beam_cannon_glow0_start_size;
extern u8 D_L14_001DD868;
extern f32 D_L14_001DD86C;
extern s32 beam_cannon_glow1_idle_color;
extern f32 beam_cannon_glow1_start_size;
extern f32 D_L14_001DD8A0;
extern void moby_build_attachment_transforms(void *, void *, s32, s32, s32, s32, s32, s32);
extern void attachment_set_extra(void *, s32, s32, void *, s32);
extern void mat3_from_euler_vu0(void *, void *);
extern void beam_cannon_get_flash_point(struct Moby *, struct BeamCannonVars *, f32 *);
extern s32 particle_spawn_on_moby(void *, void *, s32, s32, s32, s32, s32, s32, f32, f32, f32, s32, s32);
extern void moby_set_state(void *, s32, s32);
/* Initializes the beam cannon: sets up its attachment links, ties the two barrel transforms to
   their joints, spawns the two muzzle glows and enters state 1. Returns 4. */
s32 beam_cannon_init(struct Moby *moby, struct BeamCannonVars *pvars) {
    f32 muzzle[3];
    f32 saved_yaw;
    s32 glow;
    f32 f;
    f32 g;
    s32 q;
    u16 *entry;
    struct BeamCannonLink *link;
    moby->update_dist = 0xFF;
    moby->draw_dist = 0x1FF;
    saved_yaw = moby->rotation.z;
    qzero(&moby->rotation);
    moby_build_attachment_transforms(moby, pvars->links, 5, -1, pvars->tie_group, -1, 7, 0);
    pvars->unk_AD = 1;
    entry = D_L14_001D6764[pvars->tie_group];
    while (entry != 0 && ((s16)entry[-1] >= 0 || entry == D_L14_001D6764[pvars->tie_group])) {
        link = D_L14_001E05D4 + ((*entry & 0x7FFF) << 5);
        if (link == 0) {
            break;
        }
        if (D_L14_0023B0C0[pvars->unk_04] == link->unk_1D) {
            attachment_set_extra(pvars->links, 1, link->unk_12, pvars->unk_1F0, 0xA0);
        } else if (D_L14_0023B0C0[pvars->unk_08] == link->unk_1D) {
            attachment_set_extra(pvars->links, 1, link->unk_12, pvars->unk_210, 0xA0);
        }
        entry++;
    }
    moby->rotation.z = saved_yaw;
    mat3_from_euler_vu0(moby->matrix, &moby->rotation);
    pvars->unk_20 = 0;
    pvars->unk_24 = 0;
    pvars->unk_28 = 0;
    pvars->unk_38 = 0;
    pvars->unk_3C = 0;
    pvars->unk_40 = 0;
    pvars->unk_44 = 0;
    pvars->unk_48 = -1;
    beam_cannon_get_flash_point(moby, pvars, muzzle);
    glow = particle_spawn_on_moby(muzzle, moby, beam_cannon_glow0_idle_color, -1, 1, -1, 0, 0x1FF, beam_cannon_glow0_start_size * 210000.0f, D_L14_001DD86C, 1.0f, D_L14_001DD868, 0);
    f = beam_cannon_glow1_start_size * 210000.0f;
    g = D_L14_001DD8A0;
    q = beam_cannon_glow1_idle_color;
    pvars->glow = glow;
    pvars->glow2 = particle_spawn_on_moby(muzzle, moby, q, -1, 0, -1, 1, 0x1FF, f, g, 1.0f, 0, 0);
    moby_set_state(moby, 1, 1);
    return 4;
}
/* localdecomp:end func_L14_003617F8 */

/* localdecomp:start func_L14_00361A50 */
extern f32 rand_range(f32, f32);
extern f32 angle_wrap_front(f32);
extern f32 angle_sub(f32, f32);
extern f32 angle_add(f32, f32);
/* Picks a new random aim: a pitch and a yaw within the ranges in pvars, with the yaw then pushed
   15 degrees further from the current facing. */
void beam_cannon_pick_random_aim(struct Moby *moby, struct BeamCannonModeVars *pvars) {
    pvars->angle = rand_range(-(pvars->unk_0C * DEG_TO_RAD(1.0f)), pvars->unk_10 * 0.1f * DEG_TO_RAD(1.0f));
    pvars->yaw = angle_wrap_front(rand_range(pvars->unk_50 * DEG_TO_RAD(1.0f), pvars->unk_54 * DEG_TO_RAD(1.0f)));
    if (angle_sub(pvars->yaw, moby->rotation.z) < 0.0f) {
        pvars->yaw = angle_add(pvars->yaw, -(DEG_TO_RAD(900.0f) * NTSC_FRAME_TIME));
    } else {
        pvars->yaw = angle_add(pvars->yaw, DEG_TO_RAD(900.0f) * NTSC_FRAME_TIME);
    }
}
/* localdecomp:end func_L14_00361A50 */

/* localdecomp:start func_L14_00361B30 */
__asm__(".extern D_L14_001DD840, 4");
__asm__(".extern D_L14_001DD844, 4");
__asm__(".extern D_L14_001DD848, 4");
__asm__(".extern D_L14_001DD84C, 4");
__asm__(".extern D_L14_001DD85C, 4");
extern f32 beam_cannon_yaw_speed;
extern f32 beam_cannon_yaw_accel;
extern f32 beam_cannon_pitch_speed;
extern f32 beam_cannon_pitch_accel;
extern f32 beam_cannon_aim_tolerance;
extern u8 sound_slots_base[];
extern f32 angle_approach(void *, void *, s32, f32, f32, f32, f32);
extern f32 angle_between(f32, f32);
extern void sound_stop(s32);
extern s32 sound_slot_active_for_moby(void *, s32);
extern s32 level_l01_sound_play(s32, s32, void *, s32);
/* Turns the cannon's yaw and barrel pitch towards the aim angles, keeping a turning sound
   playing until both arrive. Returns 1 once aimed. */
s32 beam_cannon_turn_to_aim(struct Moby *moby, struct BeamCannonTurnVars *pvars) {
    s32 yaw_done = 0;
    s32 pitch_done = 0;
    s32 sound_slot;
    struct SoundSlot *slot;
    f32 t;
    angle_approach(&moby->rotation.z, &pvars->rate_20, 0, pvars->slew_1C, beam_cannon_yaw_accel * 0.017453292f * 0.00040000002f, beam_cannon_yaw_accel * 0.017453292f * 0.00040000002f, beam_cannon_yaw_speed * 0.017453292f * 0.020000001f);
    mat3_from_euler_vu0(moby->matrix, &moby->rotation);
    angle_approach(&pvars->unk_1F4, &pvars->rate_24, 0, pvars->slew_18, beam_cannon_pitch_accel * 0.017453292f * 0.00040000002f, beam_cannon_pitch_accel * 0.017453292f * 0.00040000002f, beam_cannon_pitch_speed * 0.017453292f * 0.020000001f);
    pvars->unk_214 = pvars->unk_1F4;
    if (fabs_asm(angle_between(pvars->slew_1C, moby->rotation.z)) < beam_cannon_aim_tolerance) {
        pvars->rate_20 = 0;
        yaw_done = 1;
    }
    if (fabs_asm(angle_between(pvars->slew_18, pvars->unk_1F4)) < beam_cannon_aim_tolerance) {
        pvars->rate_24 = 0;
        pitch_done = 1;
    }
    if (yaw_done != 0 && pitch_done != 0) {
        sound_slot = pvars->sound_slot;
        if (sound_slot != -1) {
            slot = sound_slots_base + (sound_slot << 7);
            if (slot->owner == moby && slot->state != 0) {
                sound_stop(sound_slot);
            }
        }
        pvars->sound_slot = -1;
    } else if (sound_slot_active_for_moby(moby, pvars->sound_slot) == 0) {
        pvars->sound_slot = level_l01_sound_play(0x10, 4, moby, 0);
    }
    return yaw_done && pitch_done;
}
/* localdecomp:end func_L14_00361B30 */

/* localdecomp:start func_L14_00361D00 */
extern u8 *D_L14_001E05DC;
__asm__(".extern D_L14_001DD820, 4");
extern f32 beam_cannon_muzzle_distance;
extern void vec_set_length(void *, void *, f32);
extern void vec_scale(f32 *, void *, f32);
/* Gets the muzzle of the first barrel: the joint's first axis as the aim direction, and the
   point that far along it (plus recoil) from the moby. Writes nothing if the link is not found. */
void beam_cannon_get_muzzle(struct Moby *moby, struct BeamCannonBeamVars *pvars, void *out_muzzle, void *out_dir) {
    vu0_v4 offset;
    struct BeamCannonGetMuzzleLink *link;
    for (link = (struct BeamCannonGetMuzzleLink *)&pvars->unk_48[24];; link = (struct BeamCannonGetMuzzleLink *)(link->unk_50)) {
        if (link->unk_40 == (s32)&pvars->unk_48[424]) {
            vec_set_length(out_dir, D_L14_001E05DC + (link->unk_48 << 6), 1.0f);
            vec_scale((f32 *)&offset, out_dir, beam_cannon_muzzle_distance + pvars->unk_200);
            vec_add_ba(out_muzzle, &offset, &moby->position);
            return;
        }
        if (link->unk_4A == 1) {
            break;
        }
    }
}
/* localdecomp:end func_L14_00361D00 */

/* localdecomp:start func_L14_00361DC0 */
extern vu0_q coll_hit_point_koros;
__asm__(".extern D_L14_001DD8DC, 4");
extern f32 beam_cannon_beam_range;
extern s32 coll_line(void *, void *, s32, s32, s32);
/* Finds where the shot ends: traces from 5 units past the muzzle to the maximum range and stores
   the hit point, or the far end, at pvar +0x230. */
void beam_cannon_find_beam_end(struct Moby *moby, struct BeamCannonVars *pvars) {
    vu0_v4 muzzle;
    vu0_v4 dir;
    vu0_v4 trace_start;
    vu0_v4 trace_end;
    beam_cannon_get_muzzle(moby, pvars, &muzzle, &dir);
    vec_scale((f32 *)&trace_start, &dir, 5.0f);
    vec_add_ab(&trace_start, &trace_start, &muzzle);
    vec_scale((f32 *)&trace_end, &dir, beam_cannon_beam_range);
    vec_add_ab(&trace_end, &trace_end, &muzzle);
    if (coll_line(&trace_start, &trace_end, 2, 0, 0) != 0) {
        *(vu0_q *)&pvars->trace_end = coll_hit_point_koros;
    } else {
        pvars->trace_end = trace_end;
    }
}
/* localdecomp:end func_L14_00361DC0 */

/* localdecomp:start func_L14_00361E90 */
__asm__(".extern D_L14_001DD824, 4");
extern f32 beam_cannon_flash_distance;
extern f32 vec3_dot(void *, void *);

typedef struct {
    /* 0x00 */ u8 pad_00[0x30];
    /* 0x30 */ vu0_v4 local_point;
} BeamCannonSetGlowsGlow0;

typedef struct {
    /* 0x00 */ u8 pad_00[0x30];
    /* 0x30 */ vu0_v4 local_point;
} BeamCannonSetGlowsGlow1;


/* Writes the muzzle flash point (a set distance along the barrel from the muzzle) in the moby's
   local coordinates. */
void beam_cannon_get_flash_point(struct Moby *moby, struct BeamCannonVars *pvars, f32 *out_local) {
    vu0_v4 muzzle;
    vu0_v4 dir;
    vu0_v4 point;
    vu0_v4 offset;
    beam_cannon_get_muzzle(moby, pvars, &muzzle, &dir);
    vec_scale((f32 *)&offset, &dir, beam_cannon_flash_distance);
    vec_add_ba(&point, &offset, &muzzle);
    vec_sub_ba(&point, &point, &moby->position);
    out_local[0] = vec3_dot(&point, moby->matrix);
    out_local[1] = vec3_dot(&point, &moby->matrix[1]);
    out_local[2] = vec3_dot(&point, &moby->matrix[2]);
}
/* localdecomp:end func_L14_00361E90 */

/* localdecomp:start func_L14_00361F40 */
typedef struct {
    /* 0x00 */ u8 pad[0x10];
    /* 0x10 */ vu0_v4 v;
} BeamCannonGlowBody;
/* Moves both muzzle glow particles to the current muzzle flash point, keeping each vector's
   fourth component. */
void beam_cannon_move_glows(void *moby, s32 pvars) {
    vu0_v4 local_point;
    u8 *glow0;
    u8 *glow1;
    BeamCannonGlowBody *body;
    f32 w;
    beam_cannon_get_flash_point(moby, pvars, (f32 *)&local_point);
    glow0 = (u8 *)((struct BeamCannonVars *)pvars)->glow;
    body = (BeamCannonGlowBody *)(glow0 + 0x20);
    w = body->v.w;
    ((BeamCannonSetGlowsGlow0 *)glow0)->local_point = local_point;
    body->v.w = w;
    glow1 = (u8 *)((struct BeamCannonVars *)pvars)->glow2;
    body = (BeamCannonGlowBody *)(glow1 + 0x20);
    w = body->v.w;
    ((BeamCannonSetGlowsGlow1 *)glow1)->local_point = local_point;
    body->v.w = w;
}
/* localdecomp:end func_L14_00361F40 */

/* localdecomp:start func_L14_00361F98 */
__asm__(".extern D_L14_001DD830, 4");
__asm__(".extern D_L14_001DD838, 4");
__asm__(".extern D_L14_001DD860, 4");
__asm__(".extern D_L14_001DD870, 4");
__asm__(".extern D_L14_001DD874, 4");
__asm__(".extern D_L14_001DD878, 4");
__asm__(".extern D_L14_001DD87C, 4");
__asm__(".extern D_L14_001DD880, 4");
__asm__(".extern D_L14_001DD884, 4");
__asm__(".extern D_L14_001DD888, 4");
__asm__(".extern D_L14_001DD88C, 4");
__asm__(".extern D_L14_001DD890, 4");
__asm__(".extern D_L14_001DD894, 4");
__asm__(".extern D_L14_001DD898, 4");
__asm__(".extern D_L14_001DD8A4, 4");
__asm__(".extern D_L14_001DD8A8, 4");
__asm__(".extern D_L14_001DD8AC, 4");
__asm__(".extern D_L14_001DD8B0, 4");
__asm__(".extern D_L14_001DD8B4, 4");
__asm__(".extern D_L14_001DD8B8, 4");
__asm__(".extern D_L14_001DD8BC, 4");
__asm__(".extern D_L14_001DD8C0, 4");
__asm__(".extern D_L14_001DD8C4, 4");
__asm__(".extern D_L14_001DD8C8, 4");
extern s32 beam_cannon_charge_time;
extern s32 beam_cannon_fire_time;
extern f32 beam_cannon_glow0_charge_size_start;
extern f32 beam_cannon_glow0_charge_size_end;
extern f32 beam_cannon_glow0_charge_flicker;
extern s32 beam_cannon_glow0_charge_color_start;
extern s32 beam_cannon_glow0_charge_color_end;
extern f32 beam_cannon_glow0_fire_size_end;
extern f32 beam_cannon_glow0_fire_size_start;
extern f32 beam_cannon_glow0_fire_flicker;
extern s32 beam_cannon_glow0_fire_color_start;
extern s32 beam_cannon_glow0_fire_color_end;
extern f32 beam_cannon_glow1_charge_size_start;
extern f32 beam_cannon_glow1_charge_size_end;
extern f32 beam_cannon_glow1_charge_flicker;
extern s32 beam_cannon_glow1_charge_color_start;
extern s32 beam_cannon_glow1_charge_color_end;
extern f32 beam_cannon_glow1_fire_size_end;
extern f32 beam_cannon_glow1_fire_size_start;
extern f32 beam_cannon_glow1_fire_flicker;
extern s32 beam_cannon_glow1_fire_color_start;
extern s32 beam_cannon_glow1_fire_color_end;
extern s32 colour_lerp(s32, s32, f32);
typedef struct {
    u8 pad0[4];
    s32 color;
    u8 pad8[4];
    f32 size;
} BeamCannonGlowParticle;
/* Sets the size and color of the two muzzle glows for the cannon's state: growing while charging
   (3), flickering while held (4), shrinking while firing (5), and the idle color otherwise. */
void beam_cannon_set_glows(void *moby_ptr, s32 pvars_addr) {
    struct Moby *moby = moby_ptr;
    struct BeamCannonVars *pvars = (struct BeamCannonVars *)pvars_addr;
    f32 progress;
    f32 size;
    switch (moby->state) {
    case 3:
        progress = 1.0f - (f32)*(s32 *)&pvars->frames_left / (f32)beam_cannon_charge_time;
        size = beam_cannon_glow0_charge_size_start + (beam_cannon_glow0_charge_size_end - beam_cannon_glow0_charge_size_start) * progress;
        size *= rand_range(1.0f, beam_cannon_glow0_charge_flicker + 1.0f);
        ((BeamCannonGlowParticle *)pvars->glow)->size = size * 210000.0f;
        ((BeamCannonGlowParticle *)pvars->glow)->color = colour_lerp(beam_cannon_glow0_charge_color_start, beam_cannon_glow0_charge_color_end, progress);
        size = beam_cannon_glow1_charge_size_start + (beam_cannon_glow1_charge_size_end - beam_cannon_glow1_charge_size_start) * progress;
        size *= rand_range(1.0f, beam_cannon_glow1_charge_flicker + 1.0f);
        ((BeamCannonGlowParticle *)pvars->glow2)->size = size * 210000.0f;
        ((BeamCannonGlowParticle *)pvars->glow2)->color = colour_lerp(beam_cannon_glow1_charge_color_start, beam_cannon_glow1_charge_color_end, progress);
        break;
    case 4:
        size = beam_cannon_glow0_charge_size_end * rand_range(1.0f, beam_cannon_glow0_charge_flicker + 1.0f);
        ((BeamCannonGlowParticle *)pvars->glow)->size = size * 210000.0f;
        size = beam_cannon_glow1_charge_size_end * rand_range(1.0f, beam_cannon_glow1_charge_flicker + 1.0f);
        ((BeamCannonGlowParticle *)pvars->glow2)->size = size * 210000.0f;
        ((BeamCannonGlowParticle *)pvars->glow)->color = beam_cannon_glow0_charge_color_end;
        ((BeamCannonGlowParticle *)pvars->glow2)->color = beam_cannon_glow1_charge_color_end;
        break;
    case 5:
        progress = 1.0f - (f32)*(s32 *)&pvars->frames_left / (f32)beam_cannon_fire_time;
        progress *= 0.75f;
        if (progress < 1.0f) {
            size = beam_cannon_glow0_fire_size_start - (beam_cannon_glow0_fire_size_start - beam_cannon_glow0_fire_size_end) * progress;
            size *= rand_range(1.0f, beam_cannon_glow0_fire_flicker + 1.0f);
            ((BeamCannonGlowParticle *)pvars->glow)->size = size * 210000.0f;
            ((BeamCannonGlowParticle *)pvars->glow)->color = colour_lerp(beam_cannon_glow0_fire_color_start, beam_cannon_glow0_fire_color_end, progress);
            progress *= 1.25f;
            if (progress < 1.0f) {
                size = beam_cannon_glow1_fire_size_start - (beam_cannon_glow1_fire_size_start - beam_cannon_glow1_fire_size_end) * progress;
                size *= rand_range(1.0f, beam_cannon_glow1_fire_flicker + 1.0f);
                ((BeamCannonGlowParticle *)pvars->glow2)->size = size * 210000.0f;
                ((BeamCannonGlowParticle *)pvars->glow2)->color = colour_lerp(beam_cannon_glow1_fire_color_start, beam_cannon_glow1_fire_color_end, progress);
            } else {
                ((BeamCannonGlowParticle *)pvars->glow2)->color = beam_cannon_glow1_idle_color;
            }
            break;
        }
    default:
        ((BeamCannonGlowParticle *)pvars->glow)->color = beam_cannon_glow0_idle_color;
        ((BeamCannonGlowParticle *)pvars->glow2)->color = beam_cannon_glow1_idle_color;
        break;
    }
}
/* localdecomp:end func_L14_00361F98 */
