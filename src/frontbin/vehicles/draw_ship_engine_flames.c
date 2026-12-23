#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/vehicles/draw_ship_engine_flames.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations carried from the file this was cut from */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
extern void ship_moby_update();


typedef int Q_3BAE98 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3BAE98;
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
extern s32 level_frame_counter;
extern void packet_set_gs_register(s32, unsigned long);
extern void fx_strip_vu1_setup(void);
extern void vec4_transform();
extern s32 colour_lerp(s32, s32, f32);
extern void vec_scale(f32 *, void *, f32);
extern void fx_ring_fan(void *, s32, s32, s32, s32, f32);
/* localdecomp:start func_003C03A8 */
/* from the NTSC decomp's func_003C0658 (the US draft in nonmatching/boot_elf/) */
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
extern s32 ship_screen_frame_count;
extern f32 ship_flame_strength;
extern s32 level_frame_counter;
extern void moby_joint_matrix();
extern void packet_set_gs_register(s32, unsigned long);
extern void fx_strip_vu1_setup(void);
extern void vec4_transform();
extern s32 colour_lerp(s32, s32, f32);
extern void vec_scale(f32 *, void *, f32);
extern void fx_ring_fan(void *, s32, s32, s32, s32, f32);
/* When the flame strength is above a threshold, draws the animated flames at four points of a
   moby: layered textured shapes whose length, width, color and alpha change as they travel. The
   two points with odd index run half a cycle out of step. */
void draw_ship_engine_flames(void *moby) {
    V4_3BAE98 m0[3];
    V4_3BAE98 nozzle_pos;
    V4_3BAE98 m40[3];
    V4_3BAE98 m70;
    V4_3BAE98 moby_matrix[4];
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
            vec4_transform(&nozzle_pos, (V4_3BAE98 *)&ship_flame_offsets + i, moby_matrix);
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
/* localdecomp:end func_003C03A8 */

/* localdecomp:start func_003C0720 */
/* from boot_elf func_003C0AD8 (twin), callees renamed through config/frontend_pairs.tsv */
#include "vu0.h"
extern f32 ship_distance_fade;
extern u8 ship_distance_fade_on;
extern s32 ship_exhaust_particle_offsets;
__asm__(".extern D_001D8E40, 4");
extern vu0_v4 front_published_camera[];
extern void ship_moby_draw(void *);
extern void front_draw_callback_add(void (*)(), s32);
extern void moby_joint_matrix();
extern f32 vec_length(void *);
extern f32 rand_range(f32, f32);
extern void spawn_exhaust_particle(void *, void *, void *);
/* Update function of the class 0x1E01 moby: queues its effect drawing, computes a fade for when
   it is far from the camera relative to its size, and spawns two exhaust particles. */
void ship_moby_update(u8 *moby) {
    vu0_v4 matrix[4], to_camera, exhaust_position, exhaust_velocity;
    vu0_v4 *exhaust_offsets;
    vu0_v4 *velocity, *position;
    f32 scale, relative_distance;
    s32 i;
    front_draw_callback_add(ship_moby_draw,(s32)moby);
    moby_joint_matrix(moby,0,(u8 *)matrix);
    ship_distance_fade_on=0;
    *(f32 *)(&ship_distance_fade_on+4)=1.0f;
    scale=vec_length(matrix);
    vec_sub_ab(&to_camera,moby+0x10,front_published_camera);
    relative_distance=vec_length(&to_camera)/scale;
    /* The fade goes from 1 at a ratio of 20 down to 0 at 60. */
    if(relative_distance>20.0f) {
        ship_distance_fade_on=1;
        *(f32 *)(&ship_distance_fade_on+4)=1.0f-(relative_distance-20.0f)/40.0f;
        if(*(f32 *)(&ship_distance_fade_on+4)<0.0f) *(f32 *)(&ship_distance_fade_on+4)=0.0f;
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
/* localdecomp:end func_003C0720 */
