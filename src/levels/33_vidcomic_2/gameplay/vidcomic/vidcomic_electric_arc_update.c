#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_33.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_33.h"
#include "names/levels/shared.h"
#include "names/variants/levels/33_vidcomic_2/gameplay/vidcomic/vidcomic_electric_arc_update.h"
#include "vu0.h"

/* localdecomp:start func_L33_003AEF48 */
extern void vidcomic_electric_arc_init(char *);
extern void moby_set_state(void *, s32, s32);
extern s32 vidcomic_electric_arc_is_on(char *);
extern s32 vidcomic_point_in_view(void *, f32);
extern void draw_callback_add(void *, void *);
extern s32 moby_play_sound(s32, s32, void *);
extern void sound_stop(s32);
extern void vidcomic_electric_arc_draw(void *);
extern void vidcomic_electric_arc_damage(char *);
extern u8 sound_slots_base[];

/* Update of an electric arc hazard between two points. While it is enabled, in its on time and
   either end is near the view, it keeps its sound playing, queues its drawing and damages
   whatever crosses it; otherwise it stops the sound. */
void vidcomic_electric_arc_update(char *moby) {
    char *pvars = *(char **)(moby + 0x68);
    s32 sound_slot;
    s32 slot;
    u8 *sound;

    if (*(u8 *)(moby + 0x20) == 0) {
        vidcomic_electric_arc_init(moby);
        moby_set_state(moby, 1, -1);
    }
    if (*(s32 *)(pvars + 0x110) != 0 && vidcomic_electric_arc_is_on(moby) != 0 &&
        (vidcomic_point_in_view(pvars, 1.1f) != 0 || vidcomic_point_in_view(pvars + 0x10, 1.1f) != 0)) {
        slot = *(s32 *)(pvars + 0x11C);
        if (slot == -1) {
            goto make;
        }
        sound = sound_slots_base + slot * 0x80;
        if (*(void **)(sound + 0xDC) != moby) {
            goto make;
        }
        if (*(u8 *)(sound + 0xD0) == 0) {
            goto make;
        }
        goto have;
make:
        *(s32 *)(pvars + 0x11C) = moby_play_sound(0, 4, moby);
have:
        draw_callback_add(vidcomic_electric_arc_draw, moby);
        vidcomic_electric_arc_damage(moby);
        return;
    }
    sound_slot = *(s32 *)(pvars + 0x11C);
    if (sound_slot != -1) {
        sound = sound_slots_base + sound_slot * 0x80;
        if (*(void **)(sound + 0xDC) == moby && *(u8 *)(sound + 0xD0) != 0) {
            sound_stop(sound_slot);
        }
    }
    *(s32 *)(pvars + 0x11C) = -1;
}
/* localdecomp:end func_L33_003AEF48 */

/* localdecomp:start func_L33_003AF098 */
typedef int u128_t __attribute__((mode(TI)));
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
    s32 f0;
    f32 f4, f8, fC, f10, f14, f18, f1C, f20, f24, f28, f2C, f30;
    s32 f34;
    s32 f38;
} VidcomicElectricArcStyle;
extern VidcomicElectricArcStyle vidcomic_electric_arc_style_3AF430 __attribute__((section(".sdata")));

typedef struct { u128_t v0, v10, pad20, v30, v40; s32 f50, f54, f58, f5C; u8 pad60[0x80]; f32 fE0, fE4, fE8, fEC; } VidcomicElectricArcLook;
/* Animates the arc's look for this frame: copies the end points into the curve record, then
   pulses its widths and colors along repeating curves, each with its own random phase. */
void vidcomic_electric_arc_animate(char *moby) {
    VidcomicElectricArcLook *pvars = *(VidcomicElectricArcLook **)(moby + 0x68);
    u128_t start = *(u128_t *)((u8 *)pvars + 0x0);
    u128_t end = *(u128_t *)((u8 *)pvars + 0x10);
    f32 phase_a, color_phase, phase_b, phase_c;

    *(u128_t *)((u8 *)pvars + 0x30) = start;
    *(u128_t *)((u8 *)pvars + 0x40) = end;
    phase_a = pvars->fE4 + cycle_phase_curve(0, 0, 5, (f32)frame_counter, D_L33_001DEE14_003AF098, 1.0f);
    phase_a -= cvtsw_asm(cvtws_asm(phase_a));
    vidcomic_electric_arc_style_3AF430.f2C = lerp(D_L33_001DEE10_003AF098, vidcomic_electric_arc_brightness_min_pulse_end_003AF098, phase_a);
    vidcomic_electric_arc_style_3AF430.f30 = lerp(D_L33_001DEE08_003AF098, vidcomic_electric_arc_brightness_max_pulse_end_003AF098, phase_a);
    color_phase = pvars->fE0 + cycle_phase_curve(0, 0, 5, (f32)frame_counter, (f32)D_L33_001DEE1C_003AF098, 1.0f);
    color_phase -= cvtsw_asm(cvtws_asm(color_phase));
    pvars->f50 = colour_lerp(D_L33_001DEE50_003AF098, D_L33_001DEE4C_003AF098, color_phase);
    pvars->f58 = colour_lerp(D_L33_001DEE5C_003AF098, D_L33_001DEE58_003AF098, color_phase);
    color_phase += D_L33_001DEE18_003AF098;
    color_phase -= cvtsw_asm(cvtws_asm(color_phase));
    pvars->f54 = colour_lerp(D_L33_001DEE50_003AF098, D_L33_001DEE4C_003AF098, color_phase);
    pvars->f5C = colour_lerp(D_L33_001DEE5C_003AF098, D_L33_001DEE58_003AF098, color_phase);
    phase_b = pvars->fEC + cycle_phase_curve(0, 0, 5, (f32)frame_counter, D_L33_001DEE30_003AF098, 1.0f);
    phase_b -= cvtsw_asm(cvtws_asm(phase_b));
    vidcomic_electric_arc_style_3AF430.f1C = lerp(D_L33_001DEE2C_003AF098, vidcomic_electric_arc_width_min_pulse_end_003AF098, phase_b);
    vidcomic_electric_arc_style_3AF430.f20 = lerp(D_L33_001DEE24_003AF098, vidcomic_electric_arc_width_max_pulse_end_003AF098, phase_b);
    phase_c = pvars->fEC + cycle_phase_curve(0, 0, 5, (f32)frame_counter, D_L33_001DEE44_003AF098, 1.0f);
    phase_c -= cvtsw_asm(cvtws_asm(phase_c));
    vidcomic_electric_arc_style_3AF430.f24 = lerp(D_L33_001DEE40_003AF098, vidcomic_electric_arc_halo_scale_min_pulse_end_003AF098, phase_c);
    vidcomic_electric_arc_style_3AF430.f28 = lerp(D_L33_001DEE38_003AF098, vidcomic_electric_arc_halo_scale_max_pulse_end_003AF098, phase_c);
}
/* localdecomp:end func_L33_003AF098 */

/* localdecomp:start func_L33_003AF2B8 */
extern s32 frame_counter;

/* Returns 1 when the current point in the arc's cycle (level time modulo the period at
   pvars+0x114) falls inside one of its four on windows. */
s32 vidcomic_electric_arc_is_on(char *moby) {
    char *pvars = *(char **)(moby + 0x68);
    s32 i;
    s32 is_on;
    f32 phase;

    phase = (f32)(frame_counter % *(s32 *)(pvars + 0x114)) / (f32)*(s32 *)(pvars + 0x114);
    is_on = 0;
    for (i = 0; i < 4 && !is_on; i++) {
        f32 *window_start = (f32 *)(pvars + 0xF0);
        f32 *window_end = (f32 *)(pvars + 0x100);
        is_on = 0;
        if (window_start[i] <= phase && phase <= window_end[i]) {
            is_on = 1;
        }
    }
    return is_on;
}
/* localdecomp:end func_L33_003AF2B8 */

/* localdecomp:start func_L33_003AF340 */
/* log: first draft 40 diff (frame 0x40, por+sq); 0x30-byte struct + qzero + base pointer g: 7 diff; store p+0x2C before p+0x28 with temp v: MATCH (--as ps2as). The second `frame_counter` read is $gp-relative while the first is lui: alias with .extern size, as L33_003BD978.c does. */
#include "vu0.h"

typedef struct {
    vu0_q q;
    char *obj;
    s32 flags;
    u8 b18;
    u8 b19;
    u16 h1A;
    f32 f1C;
    u8 pad20[0x10];
} __attribute__((aligned(16))) S_003AF340;

__asm__(".extern D_L33_001DEE78, 4");
__asm__(".extern D_L33_001DF6C0_3AF340, 4");
extern s32 coll_line(void *, void *, s32, void *, s32);
extern void damage_queue(void *, void *);
extern s32 moby_play_sound_003AF340(s32, s32, void *);
extern u8 vidcomic_spitter_coll_result[];
extern s32 vidcomic_electric_arc_rehit_sound_frames;
extern s32 frame_counter;
extern s32 frame_counter_3AF340;
extern s32 hero_moby[];

/* Traces a line between the arc's end points and queues damage on a moby it crosses. Plays a
   sound on the hero when a new moby is caught, or the same one again after a pause. */
void vidcomic_electric_arc_damage(char *moby) {
    char *pvars = *(char **)(moby + 0x68);
    u8 *hit;
    s32 hit_moby;
    S_003AF340 damage;

    if (coll_line(pvars, pvars + 0x10, 0x11, 0, 0) == 0) {
        return;
    }
    hit = vidcomic_spitter_coll_result;
    if (*(s32 *)(hit + 0x18) == 0) {
        return;
    }
    damage.flags = 0x1010001;
    qzero(&damage.q);
    damage.b18 = 3;
    damage.f1C = 20.0f;
    damage.b19 = 2;
    damage.h1A = *(u16 *)(moby + 0xAA);
    damage.obj = moby;
    damage_queue(*(void **)(hit + 0x18), &damage);
    if (*(s32 *)(pvars + 0x2C) + vidcomic_electric_arc_rehit_sound_frames < frame_counter) {
        *(s32 *)(pvars + 0x28) = 0;
    }
    hit_moby = *(s32 *)(hit + 0x18);
    if (hit_moby != *(s32 *)(pvars + 0x28)) {
        *(s32 *)(pvars + 0x2C) = frame_counter_3AF340;
        *(s32 *)(pvars + 0x28) = hit_moby;
        moby_play_sound_003AF340(0x1E, 0, (void *)hero_moby[0]);
    }
}
/* localdecomp:end func_L33_003AF340 */

/* localdecomp:start func_L33_003AF430 */
typedef int u128_003AF430 __attribute__((mode(TI)));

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

typedef struct {
    u128_003AF430 pa;
    union {
        u128_003AF430 q;
        f32 f[4];
    } pb;
    s32 a;
    s32 b;
    s32 f28;
    s32 f2C;
    u8 u30[0xB0];
    f32 r[4];
    u8 padF0[0x20];
    s32 f110;
    s32 pad114;
    s32 f118;
    s32 f11C;
} P_003AF430;

/* Sets up the arc: hides the moby itself, takes the end points from the two cuboids in the
   settings (or the moby's position and 2 units along x), picks random animation phases and, the
   first time, fills the shared curve style. */
void vidcomic_electric_arc_init(char *moby) {
    P_003AF430 *pvars;

    *(s32 *)(moby + 0x98) = 0;
    *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) | 0x41) & ~0x1000;
    pvars = *(P_003AF430 **)(moby + 0x68);
    moby_sounds_stop(moby, 1);
    if (pvars->a != -1) {
        pvars->pa = *(u128_003AF430 *)(cuboid_table_base_vidcomic + pvars->a * 0x80 + 0x30);
    } else {
        pvars->pa = *(u128_003AF430 *)(moby + 0x10);
    }
    if (pvars->b != -1) {
        pvars->pb.q = *(u128_003AF430 *)(cuboid_table_base_vidcomic + pvars->b * 0x80 + 0x30);
    } else {
        pvars->pb.q = *(u128_003AF430 *)(moby + 0x10);
        pvars->pb.f[0] += 2.0f;
    }
    pvars->f118 = 0;
    pvars->f110 = 1;
    pvars->f28 = 0;
    pvars->f2C = 0;
    pvars->f11C = -1;
    pvars->r[1] = rand_range(0.0f, 1.0f);
    pvars->r[0] = rand_range(0.0f, 1.0f);
    pvars->r[3] = rand_range(0.0f, 1.0f);
    pvars->r[2] = rand_range(0.0f, 1.0f);
    if (vidcomic_electric_arc_style_ready == 0) {
        vidcomic_electric_arc_style_ready = 1;
        vidcomic_electric_arc_style_3AF430.f0 = vidcomic_electric_arc_point_count;
        vidcomic_electric_arc_style_3AF430.f4 = D_L33_001DEE60;
        vidcomic_electric_arc_style_3AF430.f8 = vidcomic_electric_arc_turn_rate_min;
        vidcomic_electric_arc_style_3AF430.fC = vidcomic_electric_arc_turn_rate_max;
        vidcomic_electric_arc_style_3AF430.f10 = vidcomic_electric_arc_handle_size_min;
        vidcomic_electric_arc_style_3AF430.f14 = vidcomic_electric_arc_handle_size_max;
        vidcomic_electric_arc_style_3AF430.f18 = vidcomic_electric_arc_point_jitter;
        vidcomic_electric_arc_style_3AF430.f1C = vidcomic_electric_arc_width_min_pulse_end;
        vidcomic_electric_arc_style_3AF430.f20 = vidcomic_electric_arc_width_max_pulse_end;
        vidcomic_electric_arc_style_3AF430.f24 = vidcomic_electric_arc_halo_scale_min_pulse_end;
        vidcomic_electric_arc_style_3AF430.f28 = vidcomic_electric_arc_halo_scale_max_pulse_end;
        vidcomic_electric_arc_style_3AF430.f2C = vidcomic_electric_arc_brightness_min_pulse_end;
        vidcomic_electric_arc_style_3AF430.f30 = vidcomic_electric_arc_brightness_max_pulse_end;
        vidcomic_electric_arc_style_3AF430.f34 = 0;
        vidcomic_electric_arc_style_3AF430.f38 = 0;
    }
    fx_curve_wobble_init(pvars->u30, &vidcomic_electric_arc_style);
}
/* localdecomp:end func_L33_003AF430 */
