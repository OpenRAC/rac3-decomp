#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "vu0.h"
#include "structs/vector.h"

extern vu0_v4 D_L01_001E2A40_0033F150[];
extern vu0_v4 hero_gravity_down_us[];
extern void vec_set_length_us(void *, void *, f32);

/* localdecomp:start func_L01_0033F150 */
typedef unsigned int MeshQuad_0033F920 __attribute__((mode(TI)));
typedef union {
    MeshQuad_0033F920 q;
    f32 v[4];
} ChargeOrbMeshVector;
extern s32 D_L01_001DD138;
__asm__(".extern D_L01_001DD138, 4");
extern s32 D_L01_001DD13C[] __attribute__((section(".sdata")));
extern s32 D_L01_001DD150;
__asm__(".extern D_L01_001DD150, 4");
extern s32 D_L01_001DD154[] __attribute__((section(".sdata")));
extern s32 charge_orb_mesh_texture_us;
__asm__(".extern D_L01_001DD158, 4");
extern f32 charge_orb_mesh_scroll_us;
__asm__(".extern D_L01_001DD15C, 4");
extern f32 D_L01_001DD160_0033F150;
__asm__(".extern D_L01_001DD160_0033F150, 4");
extern f32 D_L01_001DD164_0033F150;
__asm__(".extern D_L01_001DD164_0033F150, 4");
extern u32 charge_orb_mesh_color_us;
__asm__(".extern D_L01_001DD168, 4");
extern s8 charge_orb_mesh_alpha_us[] __attribute__((section(".sdata")));
extern f32 charge_orb_mesh_first_vertices_us[][3];
extern f32 charge_orb_mesh_second_vertices_us[][3];
extern f32 charge_orb_mesh_first_uvs_us[][2];
extern f32 charge_orb_mesh_second_uvs_us[][2];
extern u32 charge_orb_mesh_first_colors_us[];
extern u32 charge_orb_mesh_second_colors_us[];
extern void random_point_near_us(s32, unsigned long);
extern void fx_strip_vu1_setup_us(void);
extern void fx_strip_us(s32, void *, s32, void *, s32);

#define MeshStorePoint_0033F920(point, value) \
    (point)->x = (value)->v[0]; \
    (point)->y = (value)->v[1]; \
    (point)->z = (value)->v[2]

/* Draws the four-sided glowing mesh that faces the camera, as eight flipped copies of two vertex
 * sets, fading with opacity: rac2's mesh_draw_four_signs_pal (rac2 src/pal/levels/shared/
 * L00_003B7FC0-cc-g8.c), with the NTSC-U scroll rate. */
void charge_orb_mesh_draw_us(void *object, f32 opacity)
{
    ChargeOrbMeshVector transform[4];
    Vec3f positions[148];
    f32 uv[148][2];
    ChargeOrbMeshVector temp;
    s32 alpha;
    u8 *origin;

    charge_orb_mesh_scroll_us += D_L01_001DD160_0033F150;
    if (charge_orb_mesh_scroll_us >= 7.0f) charge_orb_mesh_scroll_us -= 7.0f;
    origin = (u8 *)object + 0x10;
    random_point_near_us(6, fx_tex0_us(charge_orb_mesh_texture_us));
    random_point_near_us(0x42, 0x8000000048UL);
    random_point_near_us(8, 0);
    random_point_near_us(0x14, 0xFF9000000260UL);
    fx_strip_vu1_setup_us();
    vec_sub_ba(&transform[0], D_L01_001E2A40_0033F150, origin);
    vec_set_length_us(&transform[0], &transform[0], 1.0f);
    vec3_cross_us(&transform[1], &transform[0], hero_gravity_down_us);
    vec_set_length_us(&transform[1], &transform[1], -1.0f);
    vec3_cross_us(&transform[2], &transform[1], &transform[0]);
    transform[3].q = *(MeshQuad_0033F920 *)origin;
    {
    s32 i;
    for (i = 0; i < 148; ++i) {
        temp.v[0] = 0.0f;
        temp.v[1] = charge_orb_mesh_first_vertices_us[i][1] * D_L01_001DD164_0033F150;
        temp.v[2] = charge_orb_mesh_first_vertices_us[i][0] * D_L01_001DD164_0033F150;
        temp.v[3] = 1.0f;
        vec4_transform_us(&temp, &temp, transform);
        MeshStorePoint_0033F920(&positions[i], &temp);
        uv[i][0] = charge_orb_mesh_first_uvs_us[i][1] + charge_orb_mesh_scroll_us;
        uv[i][1] = charge_orb_mesh_first_uvs_us[i][0];
        if (charge_orb_mesh_first_colors_us[i] & 0xFF000000) {
            alpha = (s32)((f32)charge_orb_mesh_alpha_us[0] * opacity);
            if (alpha < 1) alpha = 1;
            charge_orb_mesh_first_colors_us[i] = (alpha << 24) | charge_orb_mesh_color_us;
        } else {
            charge_orb_mesh_first_colors_us[i] = charge_orb_mesh_color_us;
        }
    }
    fx_strip_us(D_L01_001DD138, positions, D_L01_001DD150, uv, 1);
    }
    {
    s32 i;
    for (i = 0; i < 60; ++i) {
        temp.v[0] = 0.0f;
        temp.v[1] = charge_orb_mesh_second_vertices_us[i][1] * D_L01_001DD164_0033F150;
        temp.v[2] = charge_orb_mesh_second_vertices_us[i][0] * D_L01_001DD164_0033F150;
        temp.v[3] = 1.0f;
        vec4_transform_us(&temp, &temp, transform);
        MeshStorePoint_0033F920(&positions[i], &temp);
        uv[i][0] = charge_orb_mesh_second_uvs_us[i][1] + charge_orb_mesh_scroll_us;
        uv[i][1] = charge_orb_mesh_second_uvs_us[i][0];
        if (charge_orb_mesh_second_colors_us[i] & 0xFF000000) {
            alpha = (s32)((f32)charge_orb_mesh_alpha_us[0] * opacity);
            if (alpha < 1) alpha = 1;
            charge_orb_mesh_second_colors_us[i] = (alpha << 24) | charge_orb_mesh_color_us;
        } else {
            charge_orb_mesh_second_colors_us[i] = charge_orb_mesh_color_us;
        }
    }
    fx_strip_us(D_L01_001DD13C[0], positions, D_L01_001DD154[0], uv, 1);
    }
    {
    s32 i;
    for (i = 0; i < 148; ++i) {
        temp.v[0] = 0.0f;
        temp.v[1] = -charge_orb_mesh_first_vertices_us[i][1] * D_L01_001DD164_0033F150;
        temp.v[2] = charge_orb_mesh_first_vertices_us[i][0] * D_L01_001DD164_0033F150;
        temp.v[3] = 1.0f;
        vec4_transform_us(&temp, &temp, transform);
        MeshStorePoint_0033F920(&positions[i], &temp);
        uv[i][0] = charge_orb_mesh_first_uvs_us[i][1] + charge_orb_mesh_scroll_us;
        uv[i][1] = charge_orb_mesh_first_uvs_us[i][0];
    }
    fx_strip_us(D_L01_001DD138, positions, D_L01_001DD150, uv, 1);
    }
    {
    s32 i;
    for (i = 0; i < 60; ++i) {
        temp.v[0] = 0.0f;
        temp.v[1] = -charge_orb_mesh_second_vertices_us[i][1] * D_L01_001DD164_0033F150;
        temp.v[2] = charge_orb_mesh_second_vertices_us[i][0] * D_L01_001DD164_0033F150;
        temp.v[3] = 1.0f;
        vec4_transform_us(&temp, &temp, transform);
        MeshStorePoint_0033F920(&positions[i], &temp);
        uv[i][0] = charge_orb_mesh_second_uvs_us[i][1] + charge_orb_mesh_scroll_us;
        uv[i][1] = charge_orb_mesh_second_uvs_us[i][0];
    }
    fx_strip_us(D_L01_001DD13C[0], positions, D_L01_001DD154[0], uv, 1);
    }
    {
    s32 i;
    for (i = 0; i < 148; ++i) {
        temp.v[0] = 0.0f;
        temp.v[1] = charge_orb_mesh_first_vertices_us[i][1] * D_L01_001DD164_0033F150;
        temp.v[2] = -charge_orb_mesh_first_vertices_us[i][0] * D_L01_001DD164_0033F150;
        temp.v[3] = 1.0f;
        vec4_transform_us(&temp, &temp, transform);
        MeshStorePoint_0033F920(&positions[i], &temp);
        uv[i][0] = charge_orb_mesh_first_uvs_us[i][1] + charge_orb_mesh_scroll_us;
        uv[i][1] = charge_orb_mesh_first_uvs_us[i][0];
    }
    fx_strip_us(D_L01_001DD138, positions, D_L01_001DD150, uv, 1);
    }
    {
    s32 i;
    for (i = 0; i < 60; ++i) {
        temp.v[0] = 0.0f;
        temp.v[1] = charge_orb_mesh_second_vertices_us[i][1] * D_L01_001DD164_0033F150;
        temp.v[2] = -charge_orb_mesh_second_vertices_us[i][0] * D_L01_001DD164_0033F150;
        temp.v[3] = 1.0f;
        vec4_transform_us(&temp, &temp, transform);
        MeshStorePoint_0033F920(&positions[i], &temp);
        uv[i][0] = charge_orb_mesh_second_uvs_us[i][1] + charge_orb_mesh_scroll_us;
        uv[i][1] = charge_orb_mesh_second_uvs_us[i][0];
    }
    fx_strip_us(D_L01_001DD13C[0], positions, D_L01_001DD154[0], uv, 1);
    }
    {
    s32 i;
    for (i = 0; i < 148; ++i) {
        temp.v[0] = 0.0f;
        temp.v[1] = -charge_orb_mesh_first_vertices_us[i][1] * D_L01_001DD164_0033F150;
        temp.v[2] = -charge_orb_mesh_first_vertices_us[i][0] * D_L01_001DD164_0033F150;
        temp.v[3] = 1.0f;
        vec4_transform_us(&temp, &temp, transform);
        MeshStorePoint_0033F920(&positions[i], &temp);
        uv[i][0] = charge_orb_mesh_first_uvs_us[i][1] + charge_orb_mesh_scroll_us;
        uv[i][1] = charge_orb_mesh_first_uvs_us[i][0];
    }
    fx_strip_us(D_L01_001DD138, positions, D_L01_001DD150, uv, 1);
    }
    {
    s32 i;
    for (i = 0; i < 60; ++i) {
        temp.v[0] = 0.0f;
        temp.v[1] = -charge_orb_mesh_second_vertices_us[i][1] * D_L01_001DD164_0033F150;
        temp.v[2] = -charge_orb_mesh_second_vertices_us[i][0] * D_L01_001DD164_0033F150;
        temp.v[3] = 1.0f;
        vec4_transform_us(&temp, &temp, transform);
        MeshStorePoint_0033F920(&positions[i], &temp);
        uv[i][0] = charge_orb_mesh_second_uvs_us[i][1] + charge_orb_mesh_scroll_us;
        uv[i][1] = charge_orb_mesh_second_uvs_us[i][0];
    }
    fx_strip_us(D_L01_001DD13C[0], positions, D_L01_001DD154[0], uv, 1);
    }
}
/* localdecomp:end func_L01_0033F150 */
