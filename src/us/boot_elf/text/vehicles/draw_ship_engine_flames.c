#include "common.h"
#include "names/us/boot_elf.h"

/* NTSC-U version of `draw_ship_engine_flames`: (boot_elf): 0.02 -> 0.0166667. */
#include "common.h"
#include "structs/moby.h"


u8 scene_advance_frame_us(void);
extern s32 D_U_001DA3B8;
extern void moby_joint_matrix(u8 *, s32, u8 *);
extern s32 level_frame_counter_us;
extern void moby_joint_matrix();
extern void packet_set_gs_register(s32, unsigned long);
extern void fx_strip_vu1_setup(void);
extern void vec4_transform();
extern void vec_scale(f32 *, void *, f32);
extern s32 colour_lerp(s32, s32, f32);
extern f32 ship_flame_full_strength_us;
extern f32 ship_flame_min_strength_us;
extern s32 ship_flame_scroll_period_us;
extern s32 ship_flame_offsets_us;
extern s32 ship_flame_layer_count_us;
extern s32 ship_flame_cycle_frames_us;
extern f32 ship_flame_inner_length_start_us;
extern f32 ship_flame_inner_length_end_us;
extern f32 ship_flame_inner_width_start_us;
extern f32 ship_flame_inner_width_end_us;
extern f32 ship_flame_outer_length_start_us;
extern f32 ship_flame_outer_length_end_us;
extern f32 ship_flame_outer_width_start_us;
extern f32 ship_flame_outer_width_end_us;
extern s32 ship_flame_color_start_us;
extern s32 ship_flame_color_end_us;
extern s32 ship_flame_texture_us;
extern f32 ship_flame_strength_us;
extern void fx_ring_fan(void *, s32, s32, s32, s32, f32);
/* localdecomp:start func_U_003C0658 */
/* from the NTSC decomp's func_003C0658 */
#include "vu0.h"
__asm__(".extern D_U_001D8E90, 4");
__asm__(".extern D_U_001D8FF8, 4");
__asm__(".extern D_U_001D8FC4, 4");
__asm__(".extern D_U_001D8EB0, 4");
__asm__(".extern D_U_001D8FCC, 4");
__asm__(".extern D_U_001D8FC8, 4");
__asm__(".extern D_U_001D8FD0, 4");
__asm__(".extern D_U_001D8FD4, 4");
__asm__(".extern D_U_001D8FD8, 4");
__asm__(".extern D_U_001D8FDC, 4");
__asm__(".extern D_U_001D8FE8, 4");
__asm__(".extern D_U_001D8FEC, 4");
__asm__(".extern D_U_001D8FF0, 4");
__asm__(".extern D_U_001D8FF4, 4");
__asm__(".extern D_U_001D8FE0, 4");
__asm__(".extern D_U_001D8FE4, 4");
__asm__(".extern D_U_001D8FC0, 4");
/* When the flame strength is above a threshold, draws the animated flames at four points of a
   moby: layered textured shapes whose length, width, color and alpha change as they travel. The
   two points with odd index run half a cycle out of step. */
void draw_ship_engine_flames_boot_us(void *p) {
    vu0_v4 m0[3];
    vu0_v4 m30;
    vu0_v4 m40[3];
    vu0_v4 m70;
    vu0_v4 m80[4];
    f32 k, ph, t, s, w;
    s32 i, j, n, col, al, lo;
    u8 ob;
    k = ship_flame_strength_us / (ship_flame_full_strength_us * 0.0166666675f);
    if (ship_flame_min_strength_us < k) {
        moby_joint_matrix(p, 0, m80);
        k = 1.0f;
        ph = (f32)(level_frame_counter_us % ship_flame_scroll_period_us) / (f32)ship_flame_scroll_period_us;
        packet_set_gs_register(8, 0);
        packet_set_gs_register(0x14, 0xFF9000000260UL);
        packet_set_gs_register(0x47, 0x533F1);
        fx_strip_vu1_setup();
        for (i = 0; i < 4; i++) {
            m0[0] = m80[1];
            m0[1] = m80[2];
            m0[2] = m80[0];
            vec4_transform(&m30, (vu0_v4 *)&ship_flame_offsets_us + i, m80);
            for (j = 0; j < ship_flame_layer_count_us; j++) {
                n = ship_flame_cycle_frames_us;
                t = (f32)((D_U_001DA3B8 + n / ship_flame_layer_count_us * j) % n) / (f32)n;
                ob = i & 1;
                if (ob) {
                    t += 0.5f;
                    if (1.0f < t) t -= 1.0f;
                }
                t = t * t;
                if (i < 2) {
                    w = (ship_flame_inner_length_end_us - ship_flame_inner_length_start_us) * t * k + ship_flame_inner_length_start_us;
                    s = (ship_flame_inner_width_end_us - ship_flame_inner_width_start_us) * t + ship_flame_inner_width_start_us;
                } else {
                    w = (ship_flame_outer_length_end_us - ship_flame_outer_length_start_us) * t * k + ship_flame_outer_length_start_us;
                    s = (ship_flame_outer_width_end_us - ship_flame_outer_width_start_us) * t + ship_flame_outer_width_start_us;
                }
                col = colour_lerp(ship_flame_color_start_us, ship_flame_color_end_us, t);
                lo = col & 0xFFFFFF;
                al = (s32)((f32)((u32)(col & 0xFF000000) >> 24) * k);
                col = lo | (al << 24);
                vec_scale((f32 *)&m40[0], &m0[0], s);
                vec_scale((f32 *)&m40[1], &m0[1], s);
                vec_scale((f32 *)&m40[2], &m0[2], w);
                vec_sub_ab(&m70, &m30, &m40[2]);
                fx_ring_fan(m40, ship_flame_texture_us, col, 4, 1, ph + t + (f32)(i & 1) * 0.5f);
            }
        }
        packet_set_gs_register(0x47, 0x5360B);
    }
}
/* localdecomp:end func_U_003C0658 */
