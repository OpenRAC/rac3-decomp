#include "common.h"
#include "names/boot_elf.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "structs/globals_vehicles.h"
#include "structs/hero.h"
#include "structs/particles_types.h"
#include "structs/effects_types.h"
#include "structs/moby_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void front_draw_callback_add(void (*)(), s32);
extern void ship_moby_update();
/* --- end of declarations from other files --- */

/* declarations of 3BE710.c's earlier functions (tools/port_from_us.py) */
extern f32 vec_length(void *);
extern f32 rand_range(f32, f32);
u8 scene_update(void);
extern s32 ship_screen_frame_count;
extern u8 ship_distance_fade_on;
extern void moby_joint_matrix(u8 *, s32, u8 *);
extern vu0_v4 camera_eye_position[];
extern s32 level_frame_counter;
extern void moby_joint_matrix();
extern void packet_set_gs_register(s32, unsigned long);
extern void fx_strip_vu1_setup(void);
extern void vec4_transform();
extern void vec_scale(f32 *, void *, f32);
extern s32 colour_lerp(s32, s32, f32);

extern f32 ship_flame_full_strength;
extern f32 ship_flame_min_strength;
extern s32 ship_flame_scroll_period;
extern s32 ship_flame_offsets;
extern s32 ship_flame_layer_count;
extern s32 ship_flame_cycle_frames;
extern f32 ship_flame_inner_length_start;
extern f32 ship_flame_inner_length_end;
extern f32 ship_flame_inner_width_start;
extern f32 ship_flame_inner_width_end;
extern f32 ship_flame_outer_length_start;
extern f32 ship_flame_outer_length_end;
extern f32 ship_flame_outer_width_start;
extern f32 ship_flame_outer_width_end;
extern s32 ship_flame_color_start;
extern s32 ship_flame_color_end;
extern s32 ship_flame_texture;
extern f32 ship_flame_strength;
extern void fx_ring_fan(void *, s32, s32, s32, s32, f32);
/* localdecomp:start func_003C0760 */
/* from the NTSC decomp's func_003C0658 */
#include "vu0.h"
__asm__(".extern D_001D8E60, 4");
__asm__(".extern D_001D8FC8, 4");
__asm__(".extern D_001D8F94, 4");
__asm__(".extern D_001D8E80, 4");
__asm__(".extern D_001D8F9C, 4");
__asm__(".extern D_001D8F98, 4");
__asm__(".extern D_001D8FA0, 4");
__asm__(".extern D_001D8FA4, 4");
__asm__(".extern D_001D8FA8, 4");
__asm__(".extern D_001D8FAC, 4");
__asm__(".extern D_001D8FB8, 4");
__asm__(".extern D_001D8FBC, 4");
__asm__(".extern D_001D8FC0, 4");
__asm__(".extern D_001D8FC4, 4");
__asm__(".extern D_001D8FB0, 4");
__asm__(".extern D_001D8FB4, 4");
__asm__(".extern D_001D8F90, 4");
/* When the flame strength is above a threshold, draws the animated flames at four points of a
   moby: layered textured shapes whose length, width, color and alpha change as they travel. The
   two points with odd index run half a cycle out of step. */
void draw_ship_engine_flames(void *moby) {
    vu0_v4 m0[3];
    vu0_v4 nozzle_pos;
    vu0_v4 m40[3];
    vu0_v4 m70;
    vu0_v4 moby_matrix[4];
    f32 strength, scroll, age, side_scale, length_scale;
    s32 i, j, n, color, alpha, lo;
    u8 odd;
    strength = ship_flame_strength / (ship_flame_full_strength * 0.020000001f);
    if (ship_flame_min_strength < strength) {
        moby_joint_matrix(moby, 0, moby_matrix);
        strength = 1.0f;
        scroll = (f32)(level_frame_counter % ship_flame_scroll_period) / (f32)ship_flame_scroll_period;
        packet_set_gs_register(8, 0);
        packet_set_gs_register(0x14, 0xFF9000000260UL);
        packet_set_gs_register(0x47, 0x533F1);
        fx_strip_vu1_setup();
        for (i = 0; i < 4; i++) {
            m0[0] = moby_matrix[1];
            m0[1] = moby_matrix[2];
            m0[2] = moby_matrix[0];
            vec4_transform(&nozzle_pos, (vu0_v4 *)&ship_flame_offsets + i, moby_matrix);
            for (j = 0; j < ship_flame_layer_count; j++) {
                n = ship_flame_cycle_frames;
                age = (f32)((ship_screen_frame_count + n / ship_flame_layer_count * j) % n) / (f32)n;
                odd = i & 1;
                if (odd) {
                    age += 0.5f;
                    if (1.0f < age) age -= 1.0f;
                }
                age = age * age;
                if (i < 2) {
                    length_scale = (ship_flame_inner_length_end - ship_flame_inner_length_start) * age * strength + ship_flame_inner_length_start;
                    side_scale = (ship_flame_inner_width_end - ship_flame_inner_width_start) * age + ship_flame_inner_width_start;
                } else {
                    length_scale = (ship_flame_outer_length_end - ship_flame_outer_length_start) * age * strength + ship_flame_outer_length_start;
                    side_scale = (ship_flame_outer_width_end - ship_flame_outer_width_start) * age + ship_flame_outer_width_start;
                }
                color = colour_lerp(ship_flame_color_start, ship_flame_color_end, age);
                lo = color & 0xFFFFFF;
                alpha = (s32)((f32)((u32)(color & 0xFF000000) >> 24) * strength);
                color = lo | (alpha << 24);
                vec_scale((f32 *)&m40[0], &m0[0], side_scale);
                vec_scale((f32 *)&m40[1], &m0[1], side_scale);
                vec_scale((f32 *)&m40[2], &m0[2], length_scale);
                vec_sub_ab(&m70, &nozzle_pos, &m40[2]);
                fx_ring_fan(m40, ship_flame_texture, color, 4, 1, scroll + age + (f32)(i & 1) * 0.5f);
            }
        }
        packet_set_gs_register(0x47, 0x5360B);
    }
}
/* localdecomp:end func_003C0760 */

/* localdecomp:start func_003C0AD8 */
#include "vu0.h"
extern s32 ship_exhaust_particle_offsets;

typedef struct {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ f32 unk_04;
} DrawShipEngineFlamesShipDistanceFadeOn;

__asm__(".extern D_001D8E40, 4");
/* Update function of the class 0x1E01 moby: queues its effect drawing, computes a fade for when
   it is far from the camera relative to its size, and spawns two exhaust particles. */
void ship_moby_update(u8 *moby) {
    extern void ship_moby_draw(void);
    extern void front_draw_callback_add(void (*)(), s32);
    extern void moby_joint_matrix(u8 *, s32, u8 *);
    extern f32 vec_length(void *);
    extern f32 rand_range(f32, f32);
    extern void vec4_transform();
    extern void spawn_exhaust_particle(void *, void *, void *);
    vu0_v4 matrix[4], to_camera, exhaust_position, exhaust_velocity;
    vu0_v4 *exhaust_offsets;
    vu0_v4 *velocity, *position;
    f32 scale, relative_distance;
    s32 i;
    front_draw_callback_add(ship_moby_draw,(s32)moby);
    moby_joint_matrix(moby,0,(u8 *)matrix);
    ship_distance_fade_on=0;
    ((DrawShipEngineFlamesShipDistanceFadeOn *)(&ship_distance_fade_on))->unk_04=1.0f;
    scale=vec_length(matrix);
    vec_sub_ab(&to_camera,moby+0x10,camera_eye_position);
    relative_distance=vec_length(&to_camera)/scale;
    /* The fade goes from 1 at a ratio of 20 down to 0 at 60. */
    if(relative_distance>20.0f) {
        ship_distance_fade_on=1;
        *(f32 *)&((DrawShipEngineFlamesShipDistanceFadeOn *)(&ship_distance_fade_on))->unk_04=1.0f-(relative_distance-20.0f)/40.0f;
        if(*(f32 *)&((DrawShipEngineFlamesShipDistanceFadeOn *)(&ship_distance_fade_on))->unk_04<0.0f) *(f32 *)&((DrawShipEngineFlamesShipDistanceFadeOn *)(&ship_distance_fade_on))->unk_04=0.0f;
    }
    velocity=&exhaust_velocity;
    position=&exhaust_position;
    exhaust_offsets=(vu0_v4 *)&ship_exhaust_particle_offsets;
    for(i=1;i>=0;i--) {
        vec4_transform(position,exhaust_offsets++,matrix);
        exhaust_velocity.x=0;
        exhaust_velocity.y=0;
        exhaust_velocity.z=rand_range(0.007f,0.015f);
        spawn_exhaust_particle(moby,position,velocity);
    }
}
/* localdecomp:end func_003C0AD8 */
