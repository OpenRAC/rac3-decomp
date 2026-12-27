#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/particles/particle_types_init.h"
#include "structs/particle.h"
#include "vu0.h"

/* localdecomp:start func_L01_00462978 */
typedef void (*Updater_462978)();
extern Updater_462978 particle_update_table_l01[];
extern void func_L01_00461B28();
extern void particle_update_via_callback();
extern void particle_update_falling_streak();
extern void particle_update_fading_anim();
extern void particle_three_phase_update();
extern void particle_null_update();
extern void particle_smoke_puff_update();
extern void particle_grow_fade_platform_update();
extern void particle_configured_update();
extern void particle_grow_fade_update();
extern void particle_animated_puff_update();
extern void particle_gray_fade_update();
extern void particle_blue_shift_update();
extern void particle_fireball_update();
extern void particle_tuned_puff_update();
extern void particle_dust_update();
extern void particle_moby_front_glow_update();
extern void particle_update_fire_puff();
extern void particle_update_falling_drop();
extern void particle_update_noop();
extern void particle_update_sinking_flicker();
extern void particle_update_fire_streak();
extern void particle_update_homing_flicker();
extern void particle_update_trailing_spark();
extern void particle_update_smoke();
extern void particle_update_follow_parent();
extern void particle_update_drop();
extern void particle_update_joint_glow();
extern void particle_update_linear_fade();
extern void particle_update_warm_spark();
extern void particle_update_joint_anim_glow();
extern void particle_update_chain_link();
extern void particle_update_absorbed_streak();
extern void particle_update_moby_fading_glow();
extern void particle_update_expire();
extern void particle_update_bubble();
extern void particle_update_falling();
extern void particle_update_pulsing_glow();
extern void particle_update_fade_in_out_glow();
extern void particle_update_fading_puff();
extern void particle_update_moby_anim_glow();
extern void particle_update_splitting_smoke();
extern void particle_update_expire_unless_permanent();
extern void particle_update_fading_split_smoke();
extern void particle_update_rising_fade();
extern void particle_update_ember();
extern void particle_ripple_update();
extern void particle_spinning_puff_update();
extern void particle_fading_puff_update();
extern void particle_color_pulse_update();
extern void particle_two_point_streak_update();
extern void particle_delayed_gravity_update();
extern void particle_rising_fade_update();
extern void particle_update_gas_cloud();
extern void particle_sparkle_update();
extern void particle_damage_blast_update();
extern void particle_moby_strip_update();
extern void particle_darkening_puff_update();
extern void particle_spinning_fade_update();
extern void particle_fire_vent_update();
extern void particle_still_update();
extern void particle_drift_update();
extern void particle_point_glow_update();
extern void particle_follow_sparkle_update();
extern void particle_timed_free_update();
extern void particle_bursting_ember_update();
extern void particle_cooling_spark_update();
extern void particle_drifting_puff_update();
extern void particle_orbit_trail_update();
extern void particle_moby_joint_strip_update();
extern void particle_moby_follow_update();
extern void particle_update_slow_fade();
extern void particle_three_phase_blend_update();
extern void particle_roll_until_empty_update();
extern void particle_sinking_drift_update();
extern void particle_jet_update();
extern void particle_gravity_drag_update();
extern void particle_alpha_fade_update();
extern void particle_life_fade_update();
extern void particle_homing_spark_update();
extern void particle_moby_relative_fade_update();
extern void particle_shrink_fade_update();
extern void particle_flame_emitter_update();
extern void particle_wisp_update();
extern void particle_water_spray_update();
extern void particle_alpha_sine_update();
extern void particle_flame_update();
extern void particle_keyframe_update();
extern void particle_moby_glow_update();
extern void particle_on_moby_update();
extern void particle_glare_update();
extern void particle_glow_update();
extern void particle_burst_update();
extern void particle_growing_drop_update();
extern void particle_streak_update();
extern void particle_damped_fall_update();
extern void particle_sprite_update();
extern void particle_lerp_fall_update();
extern void particle_pushable_smoke_update();
extern void particle_floor_fall_update();
extern void particle_orbit_update();
extern void particle_ash_flake_update();
extern void particle_lifetime_update();
extern void particle_ambient_drift_update();
extern void particle_lerp_fall_platform_update();
extern void particle_ember_smoke_update();
extern void particle_ranged_ember_smoke_update();
extern void particle_update_fire_smoke();
extern void particle_update_darkening_smoke();
extern void particle_update_rising_smoke();
extern void particle_update_ray();
extern void particle_update_rippling_drift();
extern void particle_update_empty_71();
extern void particle_update_landing_spark();
extern void particle_update_moving_ray();
extern void particle_update_custom();
extern void particle_update_slowing_ray();
extern void particle_update_streak();
extern void particle_update_custom_extended();
extern void particle_update_fluttering_scrap();
extern void particle_update_attached();
extern void particle_update_phased_spin();
extern void particle_update_damaging_flame();
extern void particle_update_fading_sprite();
extern void particle_update_debris();
extern void particle_update_spinning_sprite();
extern void particle_update_tinted_debris();
extern void D_L01_00474070();

/* Fills particle_update_table, the update routine of each particle type. */
void particle_types_init(void) {
    particle_update_table_l01[0x0] = particle_update_falling_streak;
    particle_update_table_l01[0x1] = particle_update_fading_anim;
    particle_update_table_l01[0x2] = particle_three_phase_update;
    particle_update_table_l01[0x3] = particle_null_update;
    particle_update_table_l01[0x4] = particle_smoke_puff_update;
    particle_update_table_l01[0x5] = particle_grow_fade_platform_update;
    particle_update_table_l01[0x6] = particle_configured_update;
    particle_update_table_l01[0x7] = particle_grow_fade_update;
    particle_update_table_l01[0x8] = particle_animated_puff_update;
    particle_update_table_l01[0x9] = particle_gray_fade_update;
    particle_update_table_l01[0xA] = particle_blue_shift_update;
    particle_update_table_l01[0xB] = particle_fireball_update;
    particle_update_table_l01[0xC] = particle_tuned_puff_update;
    particle_update_table_l01[0xD] = particle_dust_update;
    particle_update_table_l01[0xE] = particle_moby_front_glow_update;
    particle_update_table_l01[0xF] = particle_update_fire_puff;
    particle_update_table_l01[0x10] = particle_update_falling_drop;
    particle_update_table_l01[0x11] = particle_update_noop;
    particle_update_table_l01[0x12] = particle_update_sinking_flicker;
    particle_update_table_l01[0x13] = particle_update_fire_streak;
    particle_update_table_l01[0x14] = particle_update_homing_flicker;
    particle_update_table_l01[0x15] = particle_update_trailing_spark;
    particle_update_table_l01[0x16] = func_L01_00461B28;
    particle_update_table_l01[0x17] = particle_update_smoke;
    particle_update_table_l01[0x18] = particle_update_follow_parent;
    particle_update_table_l01[0x19] = particle_update_drop;
    particle_update_table_l01[0x1A] = particle_update_joint_glow;
    particle_update_table_l01[0x1B] = particle_update_linear_fade;
    particle_update_table_l01[0x1C] = particle_update_warm_spark;
    particle_update_table_l01[0x1D] = particle_update_joint_anim_glow;
    particle_update_table_l01[0x1E] = particle_update_chain_link;
    particle_update_table_l01[0x1F] = particle_update_absorbed_streak;
    particle_update_table_l01[0x20] = particle_update_moby_fading_glow;
    particle_update_table_l01[0x21] = particle_update_expire;
    particle_update_table_l01[0x22] = particle_update_bubble;
    particle_update_table_l01[0x23] = particle_update_falling;
    particle_update_table_l01[0x24] = particle_update_pulsing_glow;
    particle_update_table_l01[0x25] = particle_update_fade_in_out_glow;
    particle_update_table_l01[0x26] = particle_update_fading_puff;
    particle_update_table_l01[0x27] = particle_update_moby_anim_glow;
    particle_update_table_l01[0x28] = particle_update_splitting_smoke;
    particle_update_table_l01[0x29] = particle_update_expire_unless_permanent;
    particle_update_table_l01[0x2A] = particle_update_fading_split_smoke;
    particle_update_table_l01[0x2B] = particle_update_rising_fade;
    particle_update_table_l01[0x2C] = particle_update_ember;
    particle_update_table_l01[0x2D] = particle_ripple_update;
    particle_update_table_l01[0x2E] = particle_spinning_puff_update;
    particle_update_table_l01[0x2F] = particle_fading_puff_update;
    particle_update_table_l01[0x30] = particle_color_pulse_update;
    particle_update_table_l01[0x31] = particle_two_point_streak_update;
    particle_update_table_l01[0x32] = particle_delayed_gravity_update;
    particle_update_table_l01[0x33] = particle_rising_fade_update;
    particle_update_table_l01[0x34] = particle_update_gas_cloud;
    particle_update_table_l01[0x35] = particle_sparkle_update;
    particle_update_table_l01[0x36] = particle_damage_blast_update;
    particle_update_table_l01[0x37] = particle_moby_strip_update;
    particle_update_table_l01[0x38] = particle_darkening_puff_update;
    particle_update_table_l01[0x39] = particle_spinning_fade_update;
    particle_update_table_l01[0x3A] = particle_fire_vent_update;
    particle_update_table_l01[0x3B] = particle_still_update;
    particle_update_table_l01[0x3C] = particle_drift_update;
    particle_update_table_l01[0x3D] = particle_point_glow_update;
    particle_update_table_l01[0x3E] = particle_follow_sparkle_update;
    particle_update_table_l01[0x3F] = particle_timed_free_update;
    particle_update_table_l01[0x40] = particle_bursting_ember_update;
    particle_update_table_l01[0x41] = particle_cooling_spark_update;
    particle_update_table_l01[0x42] = particle_drifting_puff_update;
    particle_update_table_l01[0x43] = particle_orbit_trail_update;
    particle_update_table_l01[0x44] = particle_moby_joint_strip_update;
    particle_update_table_l01[0x45] = particle_moby_follow_update;
    particle_update_table_l01[0x46] = particle_update_slow_fade;
    particle_update_table_l01[0x47] = particle_three_phase_blend_update;
    particle_update_table_l01[0x48] = particle_roll_until_empty_update;
    particle_update_table_l01[0x49] = particle_sinking_drift_update;
    particle_update_table_l01[0x4A] = particle_jet_update;
    particle_update_table_l01[0x4B] = particle_gravity_drag_update;
    particle_update_table_l01[0x4C] = particle_alpha_fade_update;
    particle_update_table_l01[0x4D] = particle_life_fade_update;
    particle_update_table_l01[0x4E] = particle_homing_spark_update;
    particle_update_table_l01[0x4F] = particle_moby_relative_fade_update;
    particle_update_table_l01[0x50] = particle_shrink_fade_update;
    particle_update_table_l01[0x51] = particle_flame_emitter_update;
    particle_update_table_l01[0x52] = particle_wisp_update;
    particle_update_table_l01[0x53] = particle_water_spray_update;
    particle_update_table_l01[0x54] = particle_alpha_sine_update;
    particle_update_table_l01[0x55] = particle_update_via_callback;
    particle_update_table_l01[0x56] = particle_keyframe_update;
    particle_update_table_l01[0x57] = particle_moby_glow_update;
    particle_update_table_l01[0x58] = particle_flame_update;
    particle_update_table_l01[0x59] = particle_on_moby_update;
    particle_update_table_l01[0x5A] = particle_glare_update;
    particle_update_table_l01[0x5B] = particle_glow_update;
    particle_update_table_l01[0x5C] = particle_burst_update;
    particle_update_table_l01[0x5D] = particle_update_via_callback;
    particle_update_table_l01[0x5E] = particle_growing_drop_update;
    particle_update_table_l01[0x5F] = particle_streak_update;
    particle_update_table_l01[0x60] = particle_damped_fall_update;
    particle_update_table_l01[0x61] = particle_sprite_update;
    particle_update_table_l01[0x62] = particle_lerp_fall_update;
    particle_update_table_l01[0x63] = particle_pushable_smoke_update;
    particle_update_table_l01[0x64] = particle_floor_fall_update;
    particle_update_table_l01[0x65] = particle_orbit_update;
    particle_update_table_l01[0x66] = particle_ash_flake_update;
    particle_update_table_l01[0x67] = particle_lifetime_update;
    particle_update_table_l01[0x68] = particle_ambient_drift_update;
    particle_update_table_l01[0x69] = particle_lerp_fall_platform_update;
    particle_update_table_l01[0x6A] = particle_ember_smoke_update;
    particle_update_table_l01[0x6B] = particle_ranged_ember_smoke_update;
    particle_update_table_l01[0x6C] = particle_update_fire_smoke;
    particle_update_table_l01[0x6D] = particle_update_darkening_smoke;
    particle_update_table_l01[0x6E] = particle_update_rising_smoke;
    particle_update_table_l01[0x6F] = particle_update_ray;
    particle_update_table_l01[0x70] = particle_update_rippling_drift;
    particle_update_table_l01[0x71] = particle_update_empty_71;
    particle_update_table_l01[0x72] = particle_update_landing_spark;
    particle_update_table_l01[0x73] = D_L01_00474070;
    particle_update_table_l01[0x74] = particle_update_moving_ray;
    particle_update_table_l01[0x75] = particle_update_custom;
    particle_update_table_l01[0x76] = particle_update_slowing_ray;
    particle_update_table_l01[0x77] = particle_update_streak;
    particle_update_table_l01[0x78] = particle_update_custom_extended;
    particle_update_table_l01[0x79] = particle_update_fluttering_scrap;
    particle_update_table_l01[0x7A] = particle_update_attached;
    particle_update_table_l01[0x7B] = particle_update_phased_spin;
    particle_update_table_l01[0x7C] = particle_update_damaging_flame;
    particle_update_table_l01[0x7D] = particle_update_fading_sprite;
    particle_update_table_l01[0x7E] = particle_update_debris;
    particle_update_table_l01[0x7F] = particle_update_spinning_sprite;
    particle_update_table_l01[0x80] = particle_update_tinted_debris;
}
/* localdecomp:end func_L01_00462978 */

LINKER_REMNANT("asm/levels", func_L01_00463030);

/* localdecomp:start func_L01_00463038 */
extern s32 level_current_veldin;
__asm__(".extern D_L01_001D545C, 16");
extern f32 sinking_particle_drift;
__asm__(".extern D_L01_001E02A0_00463038, 16");
extern f32 D_L01_001E02B0_00463038;
__asm__(".extern D_L01_001E02B0_00463038, 16");
extern f32 sinking_particle_floor_step;
__asm__(".extern D_L01_001E02A8_00463038, 16");
/* Update for particle type 0, a two-ended particle (probably a falling streak): moves both ends
   by its velocity, applies gravity, and frees it below the ground or outside the level. */
void particle_update_falling_streak(Particle *particle) {
    extern void particle_free(Particle *);
    extern f32 height_map_at(void *);
    vu0_v4 *motion=&particle->data.falling_streak.velocity;
    vu0_v4 step;
    s32 old_cell_x,old_cell_y;
    f32 oldx,oldy;
    f32 floor_z=motion->w;
    if(level_current_veldin==15) {
        if(particle->position.z<floor_z) {particle_free(particle);return;}
    } else if(particle->position.z<floor_z || particle->position.x<0.0f || particle->position.y<0.0f || particle->position.x>1024.0f || particle->position.y>1024.0f) goto kill;
    vec_add_ab(&step, motion, &sinking_particle_drift);
    oldx=particle->data.falling_streak.tail.x;
    oldy=particle->data.falling_streak.tail.y;
    old_cell_x=(s32)oldx;
    old_cell_y=(s32)oldy;
    vec_add_ab(&particle->data.falling_streak.tail, &particle->data.falling_streak.tail, &step);
    vec_add_ab(&particle->position, &particle->position, &step);
    if(particle->timer!=2 && (old_cell_x!=(s32)particle->data.falling_streak.tail.x || old_cell_y!=(s32)particle->data.falling_streak.tail.y)) {
        vu0_v4 first,second;
        first=particle->data.falling_streak.tail;
        if(height_map_at(&first)<D_L01_001E02B0_00463038) floor_z=D_L01_001E02B0_00463038;
        else {second=particle->data.falling_streak.tail;floor_z=height_map_at(&second);}
        if(particle->data.falling_streak.tail.z<floor_z) {
kill:
            particle_free(particle);
            return;
        }
    }
    ((f32 *)motion)[2]-=0.003920000046491623f;
    ((vu0_v4 *) motion)->w=floor_z+sinking_particle_floor_step;
    return;
}
/* localdecomp:end func_L01_00463038 */

/* localdecomp:start func_L01_00463218 */
extern u8 *particle_fading_anim_textures[];
extern Particle *particle_alloc(s32);

/* Spawns a type 1 particle just above position with the given starting alpha; it lives 22
   frames. a2 is unused. */
void particle_spawn_fading_anim(vu0_v4 *position, s32 alpha, s32 a2) {
    Particle *particle = particle_alloc(1);
    if (particle != 0) {
        ((vu0_v4 *) position)->z += 0.2f;
        particle->position = *position;
        particle->color = (alpha << 24) | 0x907070;
        particle->draw_range = 0x42;
        particle->blend = 0x44;
        particle->shape = 0;
        particle->texture = *particle_fading_anim_textures[0];
        particle->size = 63000.004f;
        particle->spin = 0xA0;
        particle->timer = 0x16;
        particle->data.fading_anim.start_alpha = alpha;
    }
}
/* localdecomp:end func_L01_00463218 */

/* localdecomp:start func_L01_004632D0 */
extern s32 timer_tick_short(s16 *);
extern void particle_free(Particle *);

/* Update for particle type 1: fades alpha and steps through the texture animation over 22
   frames, then frees it. */
void particle_update_fading_anim(Particle *particle) {
    s32 alpha = particle->timer * particle->data.fading_anim.start_alpha / 22;
    particle->color = (particle->color & 0xFFFFFFu) | (alpha << 24);
    if (timer_tick_short(&particle->timer)) {
        particle_free(particle);
    } else {
        particle->texture = particle_fading_anim_textures[0][(22 - particle->timer) * 9 / 22];
    }
}
/* localdecomp:end func_L01_004632D0 */
