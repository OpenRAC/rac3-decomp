#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_32.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "structs/vidcomic_4_records.h"
#include "structs/sound.h"
#include "structs/gameplay_types.h"

/* The PAL code carried from `flame_jet_ribbons_draw` binds the unsuffixed 1DF200, 1DF268
 * and 1DF280 names 0x40 bytes higher on this disc. */
/* localdecomp:start func_L32_003BCCF8 */
#include "vu0.h"
extern s32 moby_state_entered(void *);
extern void sound_stop_us(s32);
extern s32 class_sound_play(s32, s32, s32, s32);
extern void particle_emitter_update(void *, void *);
extern f32 cycle_phase_curve(s32, s32, s32, f32, f32, f32);
extern void damage_record_init(void *, void *, void *, s32, s32, f32);
extern s32 coll_line_us(void *, void *, s32, void *, void *);
extern f32 rand_range_us(f32, f32);
extern void vec_jitter_us(void *, f32);
extern s32 rand_int_us(s32, s32);
extern s32 colour_lerp_us(s32, s32, f32);
extern void particle_spawn_flame(void *, void *, s32, s32, s32, s32, s32, s32, f32, f32, f32);
extern f32 angle_add_us(f32, f32);
extern s32 timer_tick_us(void *);
extern void moby_remove_us(void *);
extern u8 sound_slots_base_us[];
extern u8 D_L32_001E2590_003BCCF8[] __attribute__((section(".sdata")));
extern u8 D_L32_001D66B0_003BCCF8[] __attribute__((section(".sdata")));
__asm__(".extern D_L32_001DF1F4, 4");
extern f32 flame_jet_fire_rate_us;
__asm__(".extern D_L32_001DF1F8, 4");
extern f32 flame_jet_damage_us;
__asm__(".extern D_L32_001DF200_003BCCF8, 4");
extern f32 D_L32_001DF200_003BCCF8;
__asm__(".extern D_L32_001DF204, 4");
extern f32 flame_jet_column_half_width_us;
__asm__(".extern D_L32_001DF208, 4");
extern s32 flame_jet_burn_frames_us;
__asm__(".extern D_L32_001DF20C, 4");
extern s32 flame_jet_damage_frames_us;
__asm__(".extern D_L32_001DF214_003BCCF8, 4");
extern s32 D_L32_001DF214_003BCCF8;
__asm__(".extern D_L32_001DF220_003BCCF8, 4");
extern f32 D_L32_001DF220_003BCCF8;
__asm__(".extern D_L32_001DF224_003BCCF8, 4");
extern f32 D_L32_001DF224_003BCCF8;
__asm__(".extern D_L32_001DF254, 4");
extern s32 flame_jet_fire_alpha_us;
__asm__(".extern D_L32_001DF258, 4");
extern s32 flame_jet_fire_color_a_us;
__asm__(".extern D_L32_001DF25C, 4");
extern s32 flame_jet_fire_color_b_us;
__asm__(".extern D_L32_001DF260, 4");
extern f32 flame_jet_fire_gravity_us;
__asm__(".extern D_L32_001DF264, 4");
extern s32 flame_jet_fire_life_max_us;
__asm__(".extern D_L32_001DF268_003BCCF8, 4");
extern s32 D_L32_001DF268_003BCCF8;
__asm__(".extern D_L32_001DF26C, 4");
extern f32 flame_jet_fire_jitter_us;
__asm__(".extern D_L32_001DF270, 4");
extern f32 flame_jet_fire_size_max_us;
__asm__(".extern D_L32_001DF274, 4");
extern f32 flame_jet_fire_size_min_us;
__asm__(".extern D_L32_001DF278, 4");
extern f32 flame_jet_fire_end_size_scale_us;
__asm__(".extern D_L32_001DF27C, 4");
extern f32 flame_jet_fire_speed_x_max_us;
__asm__(".extern D_L32_001DF280_003BCCF8, 4");
extern f32 D_L32_001DF280_003BCCF8;
__asm__(".extern D_L32_001DF284, 4");
extern f32 flame_jet_fire_speed_z_max_us;
__asm__(".extern D_L32_001DF288, 4");
extern f32 flame_jet_fire_speed_z_min_us;
typedef struct {
    f32 unk_00;
    s32 unk_04;
    s32 unk_08;
    f32 angle;
    f32 angle2;
    u8 pad14[0x28];
    s32 unk_3C;
} FlameJetBurnVars;

/* The burning state of the flame jet: plays its sound, damages along three upward lines, fills
   the column with fire particles, spins the base sprites and removes the moby when the timer
   ends. The column grows in height at the start. */
void flame_jet_burn_us(struct Moby *o) {
    FlameJetBurnVars *v = o->pvar;
    f32 scale;
    f32 h;
    s32 i;
    vu0_v4 p;
    vu0_v4 q;
    FlameJetDamage s;

    if (moby_state_entered(o) != 0) {
        v->unk_04 = flame_jet_burn_frames_us;
        if (v->unk_3C != -1) {
            struct SoundSlot *t = sound_slots_base_us + v->unk_3C * 0x80;
            if (t->owner == o && t->state != 0) {
                sound_stop_us(v->unk_3C);
            }
        }
        v->unk_3C = -1;
        class_sound_play(0xC, 0, (s32)o, 0x19D1);
    }
    if (v->unk_04 >= flame_jet_burn_frames_us - D_L32_001DF214_003BCCF8) {
        particle_emitter_update(D_L32_001E2590_003BCCF8, o);
    }
    if (flame_jet_burn_frames_us - D_L32_001DF214_003BCCF8 < v->unk_04) {
        scale = cycle_phase_curve(1, 0, 4, (f32)(v->unk_04 - flame_jet_burn_frames_us + D_L32_001DF214_003BCCF8),
                                  (f32)(D_L32_001DF214_003BCCF8 + 1), 1.0f);
    } else {
        scale = 1.0f;
    }
    h = D_L32_001DF200_003BCCF8 * scale;
    if (flame_jet_burn_frames_us - flame_jet_damage_frames_us < v->unk_04) {
        for (i = 0; i < 3; i++) {
            p = o->position;
            p.x += flame_jet_column_half_width_us * (f32)(i - 1);
            q = p;
            q.z += h;
            damage_record_init(&s, o, D_L32_001D66B0_003BCCF8, 1, 0, flame_jet_damage_us);
            s.flags |= 0x30000;
            coll_line_us(&p, &q, 1, o, &s);
        }
    }
    v->unk_00 += flame_jet_fire_rate_us;
    while (v->unk_00 > 1.0f) {
        f32 z;
        f32 w;
        f32 r;
        s32 n1, n2, c;

        v->unk_00 -= 1.0f;
        p = o->position;
        z = rand_range_us(0.0f, h);
        p.z += z;
        if (h - flame_jet_column_half_width_us < z && flame_jet_column_half_width_us < z) {
            f32 d = z - h + flame_jet_column_half_width_us;
            w = flame_jet_column_half_width_us * flame_jet_column_half_width_us;
            w -= d * d;
            w = sqrt_asm(w);
            p.x += rand_range_us(-w, w);
        } else {
            p.x += rand_range_us(-flame_jet_column_half_width_us, flame_jet_column_half_width_us);
        }
        vec_jitter_us(&p, flame_jet_fire_jitter_us);
        q.x = rand_range_us(D_L32_001DF280_003BCCF8, flame_jet_fire_speed_x_max_us);
        q.y = rand_range_us(0.0f, 0.0166666675f);
        q.z = rand_range_us(flame_jet_fire_speed_z_min_us, flame_jet_fire_speed_z_max_us);
        n2 = rand_int_us(0, 2) - 1;
        n1 = rand_int_us(D_L32_001DF268_003BCCF8, flame_jet_fire_life_max_us);
        c = colour_lerp_us(flame_jet_fire_color_a_us, flame_jet_fire_color_b_us, rand_range_us(0.0f, 1.0f));
        r = rand_range_us(flame_jet_fire_size_min_us, flame_jet_fire_size_max_us);
        particle_spawn_flame(&p, &q, n1, c, n2, flame_jet_fire_alpha_us, 0, 0, r, flame_jet_fire_end_size_scale_us * r, flame_jet_fire_gravity_us);
    }
    v->angle = angle_add_us(v->angle, D_L32_001DF220_003BCCF8);
    v->angle2 = angle_add_us(v->angle2, D_L32_001DF224_003BCCF8);
    if (timer_tick_us(&v->unk_04) != 0) {
        moby_remove_us(o);
    }
}
/* localdecomp:end func_L32_003BCCF8 */
