#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_33.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_33.h"
#include "names/levels/shared.h"
#include "names/variants/levels/33_vidcomic_2/gameplay/vidcomic/vidcomic_electric_arc_update.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/vidcomic_2_records.h"
#include "structs/sound.h"
#include "structs/cuboid.h"

/* localdecomp:start func_L33_003AEF48 */
extern void vidcomic_electric_arc_init(struct Moby *);
extern void moby_set_state(void *, s32, s32);
extern s32 vidcomic_electric_arc_is_on(struct Moby *);
extern s32 vidcomic_point_in_view(void *, f32);
extern void draw_callback_add(void *, void *);
extern s32 moby_play_sound(s32, s32, void *);
extern void sound_stop(s32);
extern void vidcomic_electric_arc_draw(void *);
extern void vidcomic_electric_arc_damage(struct Moby *);
extern u8 sound_slots_base[];

/* Update of an electric arc hazard between two points. While it is enabled, in its on time and
   either end is near the view, it keeps its sound playing, queues its drawing and damages
   whatever crosses it; otherwise it stops the sound. */
void vidcomic_electric_arc_update(struct Moby *moby) {
    struct VidcomicElectricArcVars *pvars = moby->pvar;
    s32 sound_slot;
    s32 slot;
    struct SoundSlot *sound;

    if (moby->state == 0) {
        vidcomic_electric_arc_init(moby);
        moby_set_state(moby, 1, -1);
    }
    if (pvars->unk_110 != 0 && vidcomic_electric_arc_is_on(moby) != 0 &&
        (vidcomic_point_in_view(pvars, 1.1f) != 0 || vidcomic_point_in_view(&pvars->point, 1.1f) != 0)) {
        slot = pvars->sound_slot;
        if (slot == -1) {
            goto make;
        }
        sound = sound_slots_base + slot * 0x80;
        if (sound->owner != moby) {
            goto make;
        }
        if (sound->state == 0) {
            goto make;
        }
        goto have;
make:
        pvars->sound_slot = moby_play_sound(0, 4, moby);
have:
        draw_callback_add(vidcomic_electric_arc_draw, moby);
        vidcomic_electric_arc_damage(moby);
        return;
    }
    sound_slot = pvars->sound_slot;
    if (sound_slot != -1) {
        sound = sound_slots_base + sound_slot * 0x80;
        if (sound->owner == moby && sound->state != 0) {
            sound_stop(sound_slot);
        }
    }
    pvars->sound_slot = -1;
}
/* localdecomp:end func_L33_003AEF48 */

/* localdecomp:start func_L33_003AF098 */
extern f32 cycle_phase_curve(s32, s32, s32, f32, f32, f32);
extern f32 lerp(f32, f32, f32);
extern s32 colour_lerp(s32, s32, f32);
__asm__(".extern D_L33_001DEE14_003AF098, 4");
__asm__(".extern D_L33_001DEE10_003AF098, 4");
__asm__(".extern D_L33_001DEE0C_003AF098, 4");
__asm__(".extern D_L33_001DEE08_003AF098, 4");
__asm__(".extern D_L33_001DEE04_003AF098, 4");
__asm__(".extern D_L33_001DEE1C_003AF098, 4");
__asm__(".extern D_L33_001DEE50_003AF098, 4");
__asm__(".extern D_L33_001DEE4C_003AF098, 4");
__asm__(".extern D_L33_001DEE5C_003AF098, 4");
__asm__(".extern D_L33_001DEE58_003AF098, 4");
__asm__(".extern D_L33_001DEE18_003AF098, 4");
__asm__(".extern D_L33_001DEE30_003AF098, 4");
__asm__(".extern D_L33_001DEE2C_003AF098, 4");
__asm__(".extern D_L33_001DEE28_003AF098, 4");
__asm__(".extern D_L33_001DEE24_003AF098, 4");
__asm__(".extern D_L33_001DEE20_003AF098, 4");
__asm__(".extern D_L33_001DEE44_003AF098, 4");
__asm__(".extern D_L33_001DEE40_003AF098, 4");
__asm__(".extern D_L33_001DEE3C_003AF098, 4");
__asm__(".extern D_L33_001DEE38_003AF098, 4");
__asm__(".extern D_L33_001DEE34_003AF098, 4");
extern s32 frame_counter;
extern f32 D_L33_001DEE14_003AF098;
extern f32 D_L33_001DEE10_003AF098;
extern f32 vidcomic_electric_arc_brightness_min_pulse_end_003AF098;
extern f32 D_L33_001DEE08_003AF098;
extern f32 vidcomic_electric_arc_brightness_max_pulse_end_003AF098;
extern s32 D_L33_001DEE1C_003AF098;
extern s32 D_L33_001DEE50_003AF098;
extern s32 D_L33_001DEE4C_003AF098;
extern s32 D_L33_001DEE5C_003AF098;
extern s32 D_L33_001DEE58_003AF098;
extern f32 D_L33_001DEE18_003AF098;
extern f32 D_L33_001DEE30_003AF098;
extern f32 D_L33_001DEE2C_003AF098;
extern f32 vidcomic_electric_arc_width_min_pulse_end_003AF098;
extern f32 D_L33_001DEE24_003AF098;
extern f32 vidcomic_electric_arc_width_max_pulse_end_003AF098;
extern f32 D_L33_001DEE44_003AF098;
extern f32 D_L33_001DEE40_003AF098;
extern f32 vidcomic_electric_arc_halo_scale_min_pulse_end_003AF098;
extern f32 D_L33_001DEE38_003AF098;
extern f32 vidcomic_electric_arc_halo_scale_max_pulse_end_003AF098;

typedef struct {
    s32 unk_00;
    f32 unk_04, unk_08, unk_0C, unk_10, unk_14, unk_18, unk_1C, unk_20, unk_24, unk_28, unk_2C, unk_30;
    s32 unk_34;
    s32 unk_38;
} VidcomicElectricArcStyle;
extern VidcomicElectricArcStyle vidcomic_electric_arc_style_3AF430 __attribute__((section(".sdata")));

/* Animates the arc's look for this frame: copies the end points into the curve record, then
   pulses its widths and colors along repeating curves, each with its own random phase. */
void vidcomic_electric_arc_animate(struct Moby *moby) {
    struct VidcomicElectricArcVars *pvars = moby->pvar;
    vu0_q start = *(vu0_q *)&pvars->curve_0;
    vu0_q end = *(vu0_q *)&pvars->point;
    f32 phase_a, color_phase, phase_b, phase_c;

    *(vu0_q *)&pvars->curve_30 = start;
    *(vu0_q *)&pvars->unk_40 = end;
    phase_a = pvars->unk_E4 + cycle_phase_curve(0, 0, 5, (f32)frame_counter, D_L33_001DEE14_003AF098, 1.0f);
    phase_a -= cvtsw_asm(cvtws_asm(phase_a));
    vidcomic_electric_arc_style_3AF430.unk_2C = lerp(D_L33_001DEE10_003AF098, vidcomic_electric_arc_brightness_min_pulse_end_003AF098, phase_a);
    vidcomic_electric_arc_style_3AF430.unk_30 = lerp(D_L33_001DEE08_003AF098, vidcomic_electric_arc_brightness_max_pulse_end_003AF098, phase_a);
    color_phase = pvars->unk_E0 + cycle_phase_curve(0, 0, 5, (f32)frame_counter, (f32)D_L33_001DEE1C_003AF098, 1.0f);
    color_phase -= cvtsw_asm(cvtws_asm(color_phase));
    pvars->unk_50 = colour_lerp(D_L33_001DEE50_003AF098, D_L33_001DEE4C_003AF098, color_phase);
    pvars->unk_58 = colour_lerp(D_L33_001DEE5C_003AF098, D_L33_001DEE58_003AF098, color_phase);
    color_phase += D_L33_001DEE18_003AF098;
    color_phase -= cvtsw_asm(cvtws_asm(color_phase));
    pvars->unk_54 = colour_lerp(D_L33_001DEE50_003AF098, D_L33_001DEE4C_003AF098, color_phase);
    pvars->unk_5C = colour_lerp(D_L33_001DEE5C_003AF098, D_L33_001DEE58_003AF098, color_phase);
    phase_b = pvars->unk_EC + cycle_phase_curve(0, 0, 5, (f32)frame_counter, D_L33_001DEE30_003AF098, 1.0f);
    phase_b -= cvtsw_asm(cvtws_asm(phase_b));
    vidcomic_electric_arc_style_3AF430.unk_1C = lerp(D_L33_001DEE2C_003AF098, vidcomic_electric_arc_width_min_pulse_end_003AF098, phase_b);
    vidcomic_electric_arc_style_3AF430.unk_20 = lerp(D_L33_001DEE24_003AF098, vidcomic_electric_arc_width_max_pulse_end_003AF098, phase_b);
    phase_c = pvars->unk_EC + cycle_phase_curve(0, 0, 5, (f32)frame_counter, D_L33_001DEE44_003AF098, 1.0f);
    phase_c -= cvtsw_asm(cvtws_asm(phase_c));
    vidcomic_electric_arc_style_3AF430.unk_24 = lerp(D_L33_001DEE40_003AF098, vidcomic_electric_arc_halo_scale_min_pulse_end_003AF098, phase_c);
    vidcomic_electric_arc_style_3AF430.unk_28 = lerp(D_L33_001DEE38_003AF098, vidcomic_electric_arc_halo_scale_max_pulse_end_003AF098, phase_c);
}
/* localdecomp:end func_L33_003AF098 */

/* localdecomp:start func_L33_003AF2B8 */

/* Returns 1 when the current point in the arc's cycle (level time modulo the period at
   pvars+0x114) falls inside one of its four on windows. */
s32 vidcomic_electric_arc_is_on(struct Moby *moby) {
    struct VidcomicElectricArcVars *pvars = moby->pvar;
    s32 i;
    s32 is_on;
    f32 phase;

    phase = (f32)(frame_counter % pvars->unk_114) / (f32)pvars->unk_114;
    is_on = 0;
    for (i = 0; i < 4 && !is_on; i++) {
        f32 *window_start = (f32 *)pvars->window_start;
        f32 *window_end = (f32 *)&pvars->window_start[16];
        is_on = 0;
        if (window_start[i] <= phase && phase <= window_end[i]) {
            is_on = 1;
        }
    }
    return is_on;
}
/* localdecomp:end func_L33_003AF2B8 */

/* localdecomp:start func_L33_003AF340 */
#include "vu0.h"

typedef struct {
    vu0_q q;
    char *obj;
    s32 flags;
    u8 unk_18;
    u8 unk_19;
    u16 oclass;
    f32 unk_1C;
    u8 pad20[0x10];
} __attribute__((aligned(16))) S_003AF340;

__asm__(".extern D_L33_001DEE78, 4");
__asm__(".extern D_L33_001DF6C0_3AF340, 4");
extern s32 coll_line(void *, void *, s32, void *, s32);
extern void damage_queue(void *, void *);
extern s32 moby_play_sound_003AF340(s32, s32, void *);
extern u8 vidcomic_spitter_coll_result[];
extern s32 vidcomic_electric_arc_rehit_sound_frames;
extern s32 frame_counter_3AF340;
extern s32 hero_moby[];

typedef struct {
    /* 0x00 */ u8 pad_00[0x18];
    /* 0x18 */ s32 unk_18;
} VidcomicElectricArcUpdateHit;


/* Traces a line between the arc's end points and queues damage on a moby it crosses. Plays a
   sound on the hero when a new moby is caught, or the same one again after a pause. */
void vidcomic_electric_arc_damage(struct Moby *moby) {
    struct VidcomicElectricArcVars *pvars = moby->pvar;
    VidcomicElectricArcUpdateHit *hit;
    s32 hit_moby;
    S_003AF340 damage;

    if (coll_line(pvars, &pvars->point, 0x11, 0, 0) == 0) {
        return;
    }
    hit = vidcomic_spitter_coll_result;
    if (hit->unk_18 == 0) {
        return;
    }
    damage.flags = 0x1010001;
    qzero(&damage.q);
    damage.unk_18 = 3;
    damage.unk_1C = 20.0f;
    damage.unk_19 = 2;
    damage.oclass = moby->oclass;
    damage.obj = moby;
    damage_queue(((void *)hit->unk_18), &damage);
    if (pvars->frame_counter_3_af340 + vidcomic_electric_arc_rehit_sound_frames < frame_counter) {
        pvars->hit_moby = 0;
    }
    hit_moby = hit->unk_18;
    if (hit_moby != pvars->hit_moby) {
        pvars->frame_counter_3_af340 = frame_counter_3AF340;
        pvars->hit_moby = hit_moby;
        moby_play_sound_003AF340(0x1E, 0, (void *)hero_moby[0]);
    }
}
/* localdecomp:end func_L33_003AF340 */

/* localdecomp:start func_L33_003AF430 */

__asm__(".extern D_L33_001DFC00, 4");
__asm__(".extern D_L33_001DEE48, 4");
__asm__(".extern D_L33_001DEE54, 4");
__asm__(".extern D_L33_001DEE60, 4");
__asm__(".extern D_L33_001DEE68, 4");
__asm__(".extern D_L33_001DEE64, 4");
__asm__(".extern D_L33_001DEE70, 4");
__asm__(".extern D_L33_001DEE6C, 4");
__asm__(".extern D_L33_001DEE74, 4");
__asm__(".extern D_L33_001DEE28, 4");
__asm__(".extern D_L33_001DEE20, 4");
__asm__(".extern D_L33_001DEE3C, 4");
__asm__(".extern D_L33_001DEE34, 4");
__asm__(".extern D_L33_001DEE0C, 4");
__asm__(".extern D_L33_001DEE04, 4");
extern u8 *cuboid_table_base_vidcomic;
extern s32 vidcomic_electric_arc_style_ready;
extern s32 vidcomic_electric_arc_point_count;
extern f32 D_L33_001DEE60;
extern f32 vidcomic_electric_arc_turn_rate_min;
extern f32 vidcomic_electric_arc_turn_rate_max;
extern f32 vidcomic_electric_arc_handle_size_min;
extern f32 vidcomic_electric_arc_handle_size_max;
extern f32 vidcomic_electric_arc_point_jitter;
extern f32 vidcomic_electric_arc_width_min_pulse_end;
extern f32 vidcomic_electric_arc_width_max_pulse_end;
extern f32 vidcomic_electric_arc_halo_scale_min_pulse_end;
extern f32 vidcomic_electric_arc_halo_scale_max_pulse_end;
extern f32 vidcomic_electric_arc_brightness_min_pulse_end;
extern f32 vidcomic_electric_arc_brightness_max_pulse_end;
extern char vidcomic_electric_arc_style;
extern void moby_sounds_stop(void *, s32);
extern f32 rand_range(f32, f32);
extern void fx_curve_wobble_init(void *, void *);


/* Sets up the arc: hides the moby itself, takes the end points from the two cuboids in the
   settings (or the moby's position and 2 units along x), picks random animation phases and, the
   first time, fills the shared curve style. */
void vidcomic_electric_arc_init(struct Moby *moby) {
    struct VidcomicElectricArcVars *pvars;

    moby->collision = 0;
    moby->mode_flags = (moby->mode_flags | 0x41) & ~0x1000;
    pvars = moby->pvar;
    moby_sounds_stop(moby, 1);
    if (pvars->unk_20 != -1) {
        *(vu0_q *)&pvars->curve_0 = *(vu0_q *)&((Cuboid *)cuboid_table_base_vidcomic)[pvars->unk_20].position;
    } else {
        pvars->curve_0 = moby->position;
    }
    if (pvars->unk_24 != -1) {
        *(vu0_q *)&pvars->point = *(vu0_q *)&((Cuboid *)cuboid_table_base_vidcomic)[pvars->unk_24].position;
    } else {
        pvars->point = moby->position;
        pvars->point.x += 2.0f;
    }
    pvars->unk_118 = 0;
    pvars->unk_110 = 1;
    pvars->hit_moby = 0;
    pvars->frame_counter_3_af340 = 0;
    pvars->sound_slot = -1;
    pvars->unk_E4 = rand_range(0.0f, 1.0f);
    pvars->unk_E0 = rand_range(0.0f, 1.0f);
    pvars->unk_EC = rand_range(0.0f, 1.0f);
    pvars->unk_E8 = rand_range(0.0f, 1.0f);
    if (vidcomic_electric_arc_style_ready == 0) {
        vidcomic_electric_arc_style_ready = 1;
        vidcomic_electric_arc_style_3AF430.unk_00 = vidcomic_electric_arc_point_count;
        vidcomic_electric_arc_style_3AF430.unk_04 = D_L33_001DEE60;
        vidcomic_electric_arc_style_3AF430.unk_08 = vidcomic_electric_arc_turn_rate_min;
        vidcomic_electric_arc_style_3AF430.unk_0C = vidcomic_electric_arc_turn_rate_max;
        vidcomic_electric_arc_style_3AF430.unk_10 = vidcomic_electric_arc_handle_size_min;
        vidcomic_electric_arc_style_3AF430.unk_14 = vidcomic_electric_arc_handle_size_max;
        vidcomic_electric_arc_style_3AF430.unk_18 = vidcomic_electric_arc_point_jitter;
        vidcomic_electric_arc_style_3AF430.unk_1C = vidcomic_electric_arc_width_min_pulse_end;
        vidcomic_electric_arc_style_3AF430.unk_20 = vidcomic_electric_arc_width_max_pulse_end;
        vidcomic_electric_arc_style_3AF430.unk_24 = vidcomic_electric_arc_halo_scale_min_pulse_end;
        vidcomic_electric_arc_style_3AF430.unk_28 = vidcomic_electric_arc_halo_scale_max_pulse_end;
        vidcomic_electric_arc_style_3AF430.unk_2C = vidcomic_electric_arc_brightness_min_pulse_end;
        vidcomic_electric_arc_style_3AF430.unk_30 = vidcomic_electric_arc_brightness_max_pulse_end;
        vidcomic_electric_arc_style_3AF430.unk_34 = 0;
        vidcomic_electric_arc_style_3AF430.unk_38 = 0;
    }
    fx_curve_wobble_init(&pvars->curve_30, &vidcomic_electric_arc_style);
}
/* localdecomp:end func_L33_003AF430 */
