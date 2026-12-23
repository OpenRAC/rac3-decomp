#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L12_0040DEE0 */
typedef struct { f32 x, y, z; } P_40DEE0;
typedef struct { f32 a, b; } T_40DEE0;
__asm__(".extern D_001D6500, 4");
__asm__(".extern D_001D64D0, 4");
extern f32 D_001D6500;
extern f32 D_001D64D0;
extern s32 D_L12_001DBBA0;
extern vu0_v4 D_L12_001E2700;
extern P_40DEE0 D_L12_001E8F00[];
extern s32 D_L12_001E9008[];
extern T_40DEE0 D_L12_001E9060[];
extern void func_L12_00449F60(void *, void *);
extern void func_L01_0040EE50(void *, void *);
extern void func_003A9440(s32, unsigned long);
extern long func_00389598(s32);
extern void func_0038C750(void);
extern void func_0038D028(void *, void *, void *);
extern void func_0038D000(void *, void *, void *);
extern void func_0038CF68(void *, void *, f32);
extern f32 func_0038CE68(void *, void *);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern s32 func_0038DBD8(s32, s32, f32);
extern void func_003D3A24(s32, void *, void *, void *, s32);
/* Draws a textured sphere, or a cap of one, under matrix m as triangle strips from the pole
   down, up to ten rings. Color depends on how squarely each vertex faces the camera (k1
   threshold, k2 slope) and t scrolls the texture. A negative cnt draws -cnt rings without the
   ring-to-ring fade. */
void func_L12_0040DEE0(void *matrix, s32 texture, s32 rgba, s32 rings, s32 mode, f32 scroll, f32 facing_threshold, f32 facing_slope) {
    f32 local_pos[4];
    f32 world_pos[4];
    f32 normal[4];
    f32 view_dir[4];
    u8 normal_matrix[0x30];
    s32 i, n, ring_color, pole_color, faded_color, mask;
    f32 ring_angle_step, ring_angle, fade, fade_step, ring_radius, facing;
    s32 segment;
    func_L12_00449F60(normal_matrix, matrix);
    func_L01_0040EE50(normal_matrix, normal_matrix);
    func_003A9440(8, 0);
    ring_angle_step = 0.31415927f;
    func_003A9440(0x14, 0xFF9000000260UL);
    func_003A9440(6, func_00389598(texture));
    if (mode != 0) {
        if (mode == 2) {
            func_003A9440(0x47, 0x513F1);
            D_L12_001DBBA0 |= 1;
        } else {
            func_003A9440(0x47, 0x53001);
        }
        func_003A9440(0x42, 0x8000000048UL);
        mask = 0xFF000000;
        faded_color = rgba & mask;
    } else {
        func_003A9440(0x47, 0x513F1);
        func_003A9440(0x42, 0x8000000044UL);
        faded_color = rgba & 0xFFFFFF;
    }
    func_0038C750();
    scroll = scroll - (f32)(s32)scroll + 7.0f;
    local_pos[0] = 0;
    local_pos[1] = 0;
    local_pos[2] = 1.0f;
    local_pos[3] = 1.0f;
    func_0038D028(world_pos, local_pos, matrix);
    func_0038D000(normal, local_pos, normal_matrix);
    func_0038CF68(normal, normal, 1.0f);
    vec_sub_ab(view_dir, world_pos, &D_L12_001E2700);
    func_0038CF68(view_dir, view_dir, 1.0f);
    facing = (fabs_asm(func_0038CE68(normal, view_dir)) - facing_threshold) * facing_slope;
    if (facing > 1.0f) {
        facing = 1.0f;
    } else if (facing < 0.0f) {
        facing = 0.0f;
    }
    pole_color = func_0038DBD8(faded_color, rgba, facing);
    for (i = 0; i < 22; i++) {
        D_L12_001E9060[i].a = (f32)((i / 2) & 1);
        if ((i ^ 1) & 1) {
            D_L12_001E8F00[i].x = world_pos[0];
            D_L12_001E8F00[i].y = world_pos[1];
            D_L12_001E8F00[i].z = world_pos[2];
            D_L12_001E9008[i] = pole_color;
            D_L12_001E9060[i].b = scroll;
        }
    }
    if (rings < 0) {
        fade_step = 0;
        rings = -rings;
    } else {
        fade_step = 1.0f / (f32)rings;
    }
    fade = 0;
    if (rings > 10) rings = 10;
    n = rings;
    ring_angle = fade;
    while (n != 0) {
        ring_angle += ring_angle_step;
        fade += fade_step;
        scroll -= 1.0f;
        ring_radius = func_0038D0B0(ring_angle);
        local_pos[2] = func_0038D098(ring_angle);
        ring_color = func_0038DBD8(rgba, faded_color, fade);
        for (i = 1, segment = 0; i < 22; i += 2, segment++) {
            local_pos[0] = ring_radius * (&D_001D64D0)[segment];
            local_pos[1] = ring_radius * (&D_001D6500)[segment];
            func_0038D028(world_pos, local_pos, matrix);
            D_L12_001E8F00[i].x = world_pos[0];
            D_L12_001E8F00[i].y = world_pos[1];
            D_L12_001E8F00[i].z = world_pos[2];
            func_0038D000(normal, local_pos, normal_matrix);
            func_0038CF68(normal, normal, 1.0f);
            vec_sub_ab(view_dir, world_pos, &D_L12_001E2700);
            func_0038CF68(view_dir, view_dir, 1.0f);
            facing = (fabs_asm(func_0038CE68(normal, view_dir)) - facing_threshold) * facing_slope;
            if (facing > 1.0f) {
                facing = 1.0f;
            } else if (facing < 0.0f) {
                facing = 0.0f;
            }
            D_L12_001E9008[i] = func_0038DBD8(faded_color, ring_color, facing);
            D_L12_001E9060[i].b = scroll;
        }
        func_003D3A24(0x16, D_L12_001E8F00, D_L12_001E9008, D_L12_001E9060, 1);
        n--;
        if (n == 0) break;
        ring_angle += ring_angle_step;
        fade += fade_step;
        scroll -= 1.0f;
        ring_radius = func_0038D0B0(ring_angle);
        local_pos[2] = func_0038D098(ring_angle);
        ring_color = func_0038DBD8(rgba, faded_color, fade);
        for (i = 0, segment = 0; i < 22; i += 2, segment++) {
            local_pos[0] = ring_radius * (&D_001D64D0)[segment];
            local_pos[1] = ring_radius * (&D_001D6500)[segment];
            func_0038D028(world_pos, local_pos, matrix);
            D_L12_001E8F00[i].x = world_pos[0];
            D_L12_001E8F00[i].y = world_pos[1];
            D_L12_001E8F00[i].z = world_pos[2];
            func_0038D000(normal, local_pos, normal_matrix);
            func_0038CF68(normal, normal, 1.0f);
            vec_sub_ab(view_dir, world_pos, &D_L12_001E2700);
            func_0038CF68(view_dir, view_dir, 1.0f);
            facing = (fabs_asm(func_0038CE68(normal, view_dir)) - facing_threshold) * facing_slope;
            if (facing > 1.0f) {
                facing = 1.0f;
            } else if (facing < 0.0f) {
                facing = 0.0f;
            }
            D_L12_001E9008[i] = func_0038DBD8(faded_color, ring_color, facing);
            D_L12_001E9060[i].b = scroll;
        }
        func_003D3A24(0x16, D_L12_001E8F00, D_L12_001E9008, D_L12_001E9060, 1);
        n--;
    }
}
/* localdecomp:end func_L12_0040DEE0 */
