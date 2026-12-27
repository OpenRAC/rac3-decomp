#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/effects/explosion_screen_flash_draw.h"
#include "structs/shared_effects_records.h"
#include "structs/moby.h"
#include "structs/globals_render.h"

typedef struct {
    u8 pad0[0x28];
    s32 slot;
} S_311A18m;

/* localdecomp:start func_L01_00311C60 */
typedef struct {
    u8 pad0[0x24];
    s32 flash_alpha;
} ExplosionFlashVars;
extern s32 gs_buffer_addresses[];
extern struct ScreenState screen_state[];
extern void packet_set_gs_register(s32 reg, long value);
extern void fx_screen_rect(s32, s32, s32, s32, s32);

/* Draws a full-screen white flash with the alpha held in the pvars, with depth writes off while
   it draws. Does nothing when the alpha is 0. */
void explosion_screen_flash_draw(struct Moby *moby) {
    ExplosionFlashVars *pvars = (ExplosionFlashVars *)*(S_311A18m **)&moby->pvar;

    if (pvars->flash_alpha != 0) {
        packet_set_gs_register(0x4E, (gs_buffer_addresses[2] >> 13) | 0x1000000 | 0x100000000);
        fx_screen_rect(0, screen_state->height, 0, screen_state->width, (pvars->flash_alpha << 24) | 0xFFFFFF);
        packet_set_gs_register(0x4E, 0x1000000 | (gs_buffer_addresses[2] >> 13));
    }
}
/* localdecomp:end func_L01_00311C60 */

/* localdecomp:start func_L01_00311D08 */


extern s32 entity_slot_is_held(s32 a0, s32 a1);
extern void explosion_effect_data_forget();
extern void moby_remove(struct Moby *a0);
extern s32 sphere_frustum_classify(vu0_q *a0, f32 f12);
extern void dread_blast_ring_draw_l01(struct Moby *a0);
extern void dread_blast_ring_small_draw_l01_00311D08(struct Moby *a0);
extern void explosion_screen_flash_draw(struct Moby *a0);
extern void dread_blast_column_draw_l01(struct Moby *a0);
extern void dread_blast_ball_draw_l01(struct Moby *a0);
extern void explosion_emitter_draw(struct Moby *a0);

/* Draw callback of the explosion effect: removes the moby if it has lost its effect slot, skips
   it when outside the view, and otherwise draws the shells, flash, ring, dome and particles. The
   shells and flash are left out in the last state. */
void explosion_effect_draw(struct Moby *moby) {
    S_311A18m *pvars;
    vu0_q sphere;

    pvars = *(S_311A18m **)&moby->pvar;
    if (moby == 0) {
        return;
    }
    if (moby->state == 254) {
        return;
    }
    if (moby->state == 253) {
        return;
    }
    if (pvars == 0) {
        return;
    }
    if (entity_slot_is_held(moby->oclass, pvars->slot) == 0) {
        explosion_effect_data_forget();
        moby_remove(moby);
        return;
    }
    sphere = *(vu0_q *)&moby->position;
    ((vu0_v4 *) &sphere)->w = 2.0f;
    if (sphere_frustum_classify(&sphere, 100.0f) == -1) {
        return;
    }
    if (moby->state != 6) {
        dread_blast_ring_draw_l01(moby);
        dread_blast_ring_small_draw_l01_00311D08(moby);
        explosion_screen_flash_draw(moby);
    }
    dread_blast_column_draw_l01(moby);
    dread_blast_ball_draw_l01(moby);
    explosion_emitter_draw(moby);
}
/* localdecomp:end func_L01_00311D08 */

/* localdecomp:start func_L01_00311DE8 */
#include "vu0.h"

typedef struct {
    vu0_v4 m[4];
    s32 unk_40, unk_44, unk_48, unk_4C;
    f32 uv[4][2];
    long unk_70, tex0, unk_80, unk_88;
} DreadBlastRingQuad;
extern long fx_tex0(s32);
extern void gravity_direction(void *, void *, s32);
extern void vec_scale(void *, void *, f32);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern void vec_set_length(void *, void *, f32);
extern void fx_quad_draw(void *, void *, s32);
extern s32 D_L01_001DC6AC_00311DE8, D_L01_001DC6B0_00311DE8, D_L01_001DC6B4_00311DE8, D_L01_001DC6B8_00311DE8, D_L01_001DC6BC_00311DE8, D_L01_001DC6C0_00311DE8, D_L01_001DC6C4_00311DE8;
extern f32 D_L01_001DC6C8_00311DE8;
__asm__(".extern D_L01_001DC6AC_00311DE8, 4");
__asm__(".extern D_L01_001DC6B0_00311DE8, 4");
__asm__(".extern D_L01_001DC6B4_00311DE8, 4");
__asm__(".extern D_L01_001DC6B8_00311DE8, 4");
__asm__(".extern D_L01_001DC6BC_00311DE8, 4");
__asm__(".extern D_L01_001DC6C0_00311DE8, 4");
__asm__(".extern D_L01_001DC6C4_00311DE8, 4");
__asm__(".extern D_L01_001DC6C8_00311DE8, 4");
extern s16 D_L01_002A83F0_00311DE8[][4][2];
extern vu0_v4 D_L01_002A7EF0_00311DE8[];
extern f32 D_L01_002A87F0_00311DE8[][2];

/* Draws the outer shell of the explosion, a 64-quad mesh scaled to twice the blast radius and a
   quarter as tall, in the flash alpha and lifted half a unit along up. */
void dread_blast_ring_draw_l01(struct Moby *moby) {
    DreadBlastRingQuad quad;
    vu0_v4 scale_matrix[3];
    vu0_v4 up;
    struct DreadBlastRingDrawL01Vars *pvars;
    s32 rgba;
    s32 i;
    s32 j;
    s32 vertex;
    s32 uv_index;

    pvars = *(S_311A18m **)&moby->pvar;
    quad.tex0 = fx_tex0(D_L01_001DC6C0_00311DE8);
    quad.unk_88 = D_L01_001DC6AC_00311DE8 | ((long)D_L01_001DC6B0_00311DE8 << 2) | ((long)D_L01_001DC6B4_00311DE8 << 4) |
            ((long)D_L01_001DC6B8_00311DE8 << 6) | ((long)D_L01_001DC6BC_00311DE8 << 32);
    quad.unk_80 = 0xFF9000000260L;
    qzero(&scale_matrix[0]);
    qzero(&scale_matrix[1]);
    qzero(&scale_matrix[2]);
    quad.unk_70 = 0;
    scale_matrix[0].x = pvars->unk_10 + pvars->unk_10;
    scale_matrix[1].y = pvars->unk_10 + pvars->unk_10;
    scale_matrix[2].z = pvars->unk_10 * 0.25f;
    rgba = D_L01_001DC6C4_00311DE8 + (pvars->unk_24 << 24);
    quad.unk_4C = rgba;
    quad.unk_48 = rgba;
    quad.unk_44 = rgba;
    quad.unk_40 = rgba;
    gravity_direction(&*(vu0_q *)&moby->position, &up, 1);
    for (i = 0; i < 64; i++) {
        for (j = 0; j < 4; j++) {
            vertex = D_L01_002A83F0_00311DE8[i][j][0];
            uv_index = D_L01_002A83F0_00311DE8[i][j][1];
            vec_scale(&quad.m[j], &D_L01_002A7EF0_00311DE8[vertex], D_L01_001DC6C8_00311DE8);
            quad.uv[j][0] = D_L01_002A87F0_00311DE8[uv_index][0];
            quad.uv[j][1] = D_L01_002A87F0_00311DE8[uv_index][1];
            vec_rotate_by_matrix(&quad.m[j], &quad.m[j], scale_matrix);
            vec_rotate_by_matrix(&quad.m[j], &quad.m[j], moby->matrix);
            vec_add_ab(&quad.m[j], &quad.m[j], &*(vu0_q *)&moby->position);
            vec_set_length(&up, &up, 0.5f);
            vec_add_ab(&quad.m[j], &quad.m[j], &up);
        }
        fx_quad_draw(&quad, 0, 0);
    }
}
/* localdecomp:end func_L01_00311DE8 */

/* localdecomp:start func_L01_00312030 */
#include "vu0.h"

extern s32 D_L01_001DC6AC_00312030, D_L01_001DC6B0_00312030, D_L01_001DC6B4_00312030, D_L01_001DC6B8_00312030, D_L01_001DC6BC_00312030, D_L01_001DC6C0_00312030, D_L01_001DC6C4_00312030;
extern f32 D_L01_001DC6C8_00312030;
__asm__(".extern D_L01_001DC6AC_00312030, 4");
__asm__(".extern D_L01_001DC6B0_00312030, 4");
__asm__(".extern D_L01_001DC6B4_00312030, 4");
__asm__(".extern D_L01_001DC6B8_00312030, 4");
__asm__(".extern D_L01_001DC6BC_00312030, 4");
__asm__(".extern D_L01_001DC6C0_00312030, 4");
__asm__(".extern D_L01_001DC6C4_00312030, 4");
__asm__(".extern D_L01_001DC6C8_00312030, 4");
extern s16 D_L01_002A83F0_00312030[][4][2];
extern vu0_v4 D_L01_002A7EF0_00312030[];
extern f32 D_L01_002A87F0_00312030[][2];

/* Draws the inner shell of the explosion: the same 64-quad mesh as the outer one at the blast
   radius and an eighth as tall. */
void dread_blast_ring_small_draw_l01(struct Moby *moby) {
    DreadBlastRingQuad quad;
    vu0_v4 scale_matrix[3];
    vu0_v4 up;
    struct DreadBlastRingSmallDrawL01Vars *pvars;
    s32 rgba;
    s32 i;
    s32 j;
    s32 vertex;
    s32 uv_index;

    pvars = *(S_311A18m **)&moby->pvar;
    quad.tex0 = fx_tex0(D_L01_001DC6C0_00312030);
    quad.unk_88 = D_L01_001DC6AC_00312030 | ((long)D_L01_001DC6B0_00312030 << 2) | ((long)D_L01_001DC6B4_00312030 << 4) |
            ((long)D_L01_001DC6B8_00312030 << 6) | ((long)D_L01_001DC6BC_00312030 << 32);
    quad.unk_80 = 0xFF9000000260L;
    qzero(&scale_matrix[0]);
    qzero(&scale_matrix[1]);
    qzero(&scale_matrix[2]);
    quad.unk_70 = 0;
    scale_matrix[0].x = pvars->unk_10;
    scale_matrix[1].y = pvars->unk_10;
    scale_matrix[2].z = pvars->unk_10 * 0.125f;
    rgba = D_L01_001DC6C4_00312030 + (pvars->unk_24 << 24);
    quad.unk_4C = rgba;
    quad.unk_48 = rgba;
    quad.unk_44 = rgba;
    quad.unk_40 = rgba;
    gravity_direction(&*(vu0_q *)&moby->position, &up, 1);
    for (i = 0; i < 64; i++) {
        for (j = 0; j < 4; j++) {
            vertex = D_L01_002A83F0_00312030[i][j][0];
            uv_index = D_L01_002A83F0_00312030[i][j][1];
            vec_scale(&quad.m[j], &D_L01_002A7EF0_00312030[vertex], D_L01_001DC6C8_00312030);
            quad.uv[j][0] = D_L01_002A87F0_00312030[uv_index][0];
            quad.uv[j][1] = D_L01_002A87F0_00312030[uv_index][1];
            vec_rotate_by_matrix(&quad.m[j], &quad.m[j], scale_matrix);
            vec_rotate_by_matrix(&quad.m[j], &quad.m[j], moby->matrix);
            vec_add_ab(&quad.m[j], &quad.m[j], &*(vu0_q *)&moby->position);
            vec_set_length(&up, &up, 0.5f);
            vec_add_ab(&quad.m[j], &quad.m[j], &up);
        }
        fx_quad_draw(&quad, 0, 0);
    }
}
/* localdecomp:end func_L01_00312030 */

/* localdecomp:start func_L01_00312270 */
#include "vu0.h"

typedef struct {
    vu0_v4 m[4];
    s32 c[4];
    f32 uv[4][2];
    long unk_70, tex0, unk_80, unk_88;
} DreadBlastColumnQuad;
extern f32 fast_cos(f32);
extern void vec3_cross(void *, void *, void *);
extern f32 vec3_dot(void *, void *);
extern s32 D_L01_001DC6CC_00312270, D_L01_001DC6D0_00312270, D_L01_001DC6D4_00312270, D_L01_001DC6D8_00312270, D_L01_001DC6DC_00312270, D_L01_001DC6E0_00312270, D_L01_001DC6E4_00312270;
extern f32 D_L01_001DC6E8_00312270, explosion_texture_scroll_u, explosion_texture_scroll_v_00312270;
__asm__(".extern D_L01_001DC6CC_00312270, 4");
__asm__(".extern D_L01_001DC6D0_00312270, 4");
__asm__(".extern D_L01_001DC6D4_00312270, 4");
__asm__(".extern D_L01_001DC6D8_00312270, 4");
__asm__(".extern D_L01_001DC6DC_00312270, 4");
__asm__(".extern D_L01_001DC6E0_00312270, 4");
__asm__(".extern D_L01_001DC6E4_00312270, 4");
__asm__(".extern D_L01_001DC6E8_00312270, 4");
__asm__(".extern D_L01_001DC6A0_00312270, 4");
__asm__(".extern D_L01_001DC6A4_00312270, 4");
extern s16 D_L01_002A9780_00312270[][4][2];
extern vu0_v4 D_L01_002A8AA0_00312270[];
extern f32 D_L01_002AA500_00312270[][2];
extern vu0_v4 camera_transform_00312270;

/* Draws the explosion's 215-quad ring mesh, its width flaring with height and its texture
   scrolling. Marked rim vertices get no alpha, and only quads passing the facing test against
   the camera are drawn. */
void dread_blast_column_draw_l01(struct Moby *moby) {
    DreadBlastColumnQuad quad;
    vu0_v4 scale_matrix[3];
    vu0_v4 view_dir;
    vu0_v4 center;
    vu0_v4 edge1;
    vu0_v4 edge2;
    vu0_v4 *p;
    struct DreadBlastColumnDrawL01Vars *pvars;
    s32 rgba;
    s32 i;
    s32 j;
    s32 vertex;
    s32 uv_index;

    pvars = *(S_311A18m **)&moby->pvar;
    quad.tex0 = fx_tex0(D_L01_001DC6E0_00312270);
    quad.unk_88 = D_L01_001DC6CC_00312270 | ((long)D_L01_001DC6D0_00312270 << 2) | ((long)D_L01_001DC6D4_00312270 << 4) |
            ((long)D_L01_001DC6D8_00312270 << 6) | ((long)D_L01_001DC6DC_00312270 << 32);
    quad.unk_80 = 0xFF9000000260L;
    quad.unk_70 = 0;
    rgba = D_L01_001DC6E4_00312270 + (pvars->unk_1C << 24);
    qzero(&scale_matrix[0]);
    qzero(&scale_matrix[1]);
    qzero(&scale_matrix[2]);
    scale_matrix[0].x = 1.0f;
    quad.c[3] = rgba;
    quad.c[2] = rgba;
    quad.c[1] = rgba;
    quad.c[0] = rgba;
    scale_matrix[1].y = 1.0f;
    scale_matrix[2].z = pvars->unk_10 * 0.865f;
    for (i = 0; i < 215; i++) {
        for (j = 0; j < 4; j++) {
            vertex = D_L01_002A9780_00312270[i][j][0];
            uv_index = D_L01_002A9780_00312270[i][j][1];
            p = &D_L01_002A8AA0_00312270[vertex];
            vec_scale(&quad.m[j], p, D_L01_001DC6E8_00312270);
            quad.uv[j][0] = D_L01_002AA500_00312270[uv_index][0] + explosion_texture_scroll_u;
            quad.uv[j][1] = D_L01_002AA500_00312270[uv_index][1] + explosion_texture_scroll_v_00312270;
            if (p->z == -0.001052f) {
                quad.c[j] = D_L01_001DC6E4_00312270;
            } else {
                quad.c[j] = D_L01_001DC6E4_00312270 | (pvars->unk_1C << 24);
            }
        }
        vec_rotate_by_matrix(&quad.m[0], &quad.m[0], scale_matrix);
        vec_rotate_by_matrix(&quad.m[1], &quad.m[1], scale_matrix);
        vec_rotate_by_matrix(&quad.m[2], &quad.m[2], scale_matrix);
        vec_rotate_by_matrix(&quad.m[3], &quad.m[3], scale_matrix);
        qzero(&center);
        for (j = 0; j < 4; j++) {
            quad.uv[j][0] -= quad.m[j].z * 0.125f;
            quad.m[j].x *= fast_cos(quad.m[j].z) + 2.0f;
            quad.m[j].y *= fast_cos(quad.m[j].z) + 2.0f;
            vec_rotate_by_matrix(&quad.m[j], &quad.m[j], moby->matrix);
            quad.m[j].x += ((vu0_v4 *) &*(vu0_q *)&moby->position)->x;
            quad.m[j].y += ((vu0_v4 *) &*(vu0_q *)&moby->position)->y;
            quad.m[j].z += ((vu0_v4 *) &*(vu0_q *)&moby->position)->z;
            vec_add_ba(&center, &center, &quad.m[j]);
        }
        vec_scale(&center, &center, 0.25f);
        vec_sub_ab(&view_dir, &center, &camera_transform_00312270);
        vec_set_length(&view_dir, &view_dir, 1.0f);
        vec_sub_ab(&edge1, &quad.m[2], &quad.m[0]);
        vec_sub_ab(&edge2, &quad.m[2], &quad.m[1]);
        vec3_cross(&center, &edge1, &edge2);
        vec_set_length(&center, &center, 1.0f);
        if (0.0f < vec3_dot(&view_dir, &center)) {
            fx_quad_draw(&quad, 0, 0);
        }
    }
}
/* localdecomp:end func_L01_00312270 */

/* localdecomp:start func_L01_003126C8 */
#include "vu0.h"

extern f32 vec_length_xy(void *);
extern f32 quad_ease_out(f32);
extern u8 *allocate_owned_effect_particle_003126C8(s32, s32, f32, f32, void *);
extern s32 D_L01_001DC6EC_003126C8, D_L01_001DC6F0_003126C8, D_L01_001DC6F4_003126C8, D_L01_001DC6F8_003126C8, D_L01_001DC6FC_003126C8, D_L01_001DC700_003126C8, D_L01_001DC704_003126C8;
extern f32 D_L01_001DC708_003126C8, explosion_texture_scroll_v_003126C8;
__asm__(".extern D_L01_001DC6EC_003126C8, 4");
__asm__(".extern D_L01_001DC6F0_003126C8, 4");
__asm__(".extern D_L01_001DC6F4_003126C8, 4");
__asm__(".extern D_L01_001DC6F8_003126C8, 4");
__asm__(".extern D_L01_001DC6FC_003126C8, 4");
__asm__(".extern D_L01_001DC700_003126C8, 4");
__asm__(".extern D_L01_001DC704_003126C8, 4");
__asm__(".extern D_L01_001DC708_003126C8, 4");
__asm__(".extern D_L01_001DC6A4_003126C8, 4");
extern s16 D_L01_002AB460_003126C8[][4][2];
extern vu0_v4 D_L01_002AAC00_003126C8[];
extern f32 D_L01_002ABD60_003126C8[][2];
extern vu0_v4 camera_transform_003126C8;
extern s32 explosion_effect_data_003126C8;
extern u8 **explosion_dome_particles;

typedef struct {
    /* 0x00 */ u8 pad_00[0x7C];
    /* 0x7C */ s32 unk_7C;
} ExplosionScreenFlashDrawParticle;


/* Draws the explosion's 143-quad dome, raised more near its axis, and keeps one particle at the
   center of each quad that faces the camera. No new particles start in the last state. */
void dread_blast_ball_draw_l01(struct Moby *moby) {
    DreadBlastColumnQuad quad;
    vu0_v4 scale_matrix[3];
    vu0_v4 view_dir;
    vu0_v4 center;
    vu0_v4 pos;
    vu0_v4 edge1;
    vu0_v4 edge2;
    struct DreadBlastBallDrawL01Vars *pvars;
    ExplosionScreenFlashDrawParticle *particle;
    f32 t;
    s32 rgba;
    s32 i;
    s32 j;
    s32 vertex;
    s32 uv_index;

    pvars = *(S_311A18m **)&moby->pvar;
    quad.tex0 = fx_tex0(D_L01_001DC700_003126C8);
    qzero(&scale_matrix[0]);
    qzero(&scale_matrix[1]);
    qzero(&scale_matrix[2]);
    quad.unk_80 = 0xFF9000000260L;
    quad.unk_88 = D_L01_001DC6EC_003126C8 | ((long)D_L01_001DC6F0_003126C8 << 2) | ((long)D_L01_001DC6F4_003126C8 << 4) |
            ((long)D_L01_001DC6F8_003126C8 << 6) | ((long)D_L01_001DC6FC_003126C8 << 32);
    quad.unk_70 = 0;
    scale_matrix[0].x = pvars->unk_10 * 0.0625f + 1.0f;
    scale_matrix[1].y = pvars->unk_10 * 0.0625f + 1.0f;
    scale_matrix[2].z = 1.0f;
    rgba = D_L01_001DC704_003126C8 + (pvars->unk_1C << 24);
    quad.c[3] = rgba;
    quad.c[2] = rgba;
    quad.c[1] = rgba;
    quad.c[0] = rgba;
    for (i = 0; i < 143; i++) {
        for (j = 0; j < 4; j++) {
            vertex = D_L01_002AB460_003126C8[i][j][0];
            uv_index = D_L01_002AB460_003126C8[i][j][1];
            vec_scale(&quad.m[j], &D_L01_002AAC00_003126C8[vertex], D_L01_001DC708_003126C8);
            quad.uv[j][0] = D_L01_002ABD60_003126C8[uv_index][0];
            quad.uv[j][1] = D_L01_002ABD60_003126C8[uv_index][1] - explosion_texture_scroll_v_003126C8;
        }
        qzero(&center);
        for (j = 0; j < 4; j++) {
            vec_rotate_by_matrix(&quad.m[j], &quad.m[j], scale_matrix);
            t = 1.5f - vec_length_xy(&quad.m[j]) / 1.5f;
            t = 0.0f < t ? t : 0.0f;
            quad.m[j].z += quad_ease_out(t / 1.5f) * 1.5f * pvars->unk_10 * 0.00825f;
            quad.m[j].z += pvars->unk_10 * 0.15f;
            vec_rotate_by_matrix(&quad.m[j], &quad.m[j], moby->matrix);
            quad.m[j].x += ((vu0_v4 *) &*(vu0_q *)&moby->position)->x;
            quad.m[j].y += ((vu0_v4 *) &*(vu0_q *)&moby->position)->y;
            quad.m[j].z += ((vu0_v4 *) &*(vu0_q *)&moby->position)->z;
            vec_add_ba(&center, &center, &quad.m[j]);
        }
        vec_scale(&center, &center, 0.25f);
        pos = center;
        vec_sub_ba(&view_dir, &center, &camera_transform_003126C8);
        vec_set_length(&view_dir, &view_dir, 1.0f);
        vec_sub_ab(&edge1, &quad.m[2], &quad.m[0]);
        vec_sub_ab(&edge2, &quad.m[2], &quad.m[1]);
        vec3_cross(&center, &edge1, &edge2);
        vec_set_length(&center, &center, 1.0f);
        if (0.0f < vec3_dot(&view_dir, &center)) {
            particle = explosion_dome_particles[i];
            if (particle == 0) {
                if (moby->state != 6) {
                    explosion_dome_particles[i] = allocate_owned_effect_particle_003126C8(explosion_effect_data_003126C8, 1, 0.0f, 0.0f, &pos);
                }
            } else if (particle->unk_7C == 0) {
                if (moby->state != 6) {
                    explosion_dome_particles[i] = allocate_owned_effect_particle_003126C8(explosion_effect_data_003126C8, 1, 0.0f, 0.0f, &pos);
                } else {
                    explosion_dome_particles[i] = 0;
                }
            }
            if (explosion_dome_particles[i] != 0) {
                *(vu0_v4 *)explosion_dome_particles[i] = pos;
            }
            fx_quad_draw(&quad, 0, 0);
        }
    }
}
/* localdecomp:end func_L01_003126C8 */

/* localdecomp:start func_L01_00312B60 */
typedef union {
    vu0_q q;
    f32 f[4];
} ExplosionEmitterVector;
extern f32 rand_angle(void);
extern void allocate_owned_effect_particle(void *, s32, f32, f32, s32);
extern f32 angle_add(f32, f32);
extern u8 *explosion_effect_data_00312B60;
__asm__(".extern D_L01_001E1730_00312B60, 16");

/* Claims the effect slot's particle emitter for moby `owner`, if free, at `pos` with axis
   `normal`, lasting `frames` frames at scale `size`, and throws an opening ring of 48 particles
   around the axis. */
void explosion_emitter_start(struct Moby *owner, s32 frames, ExplosionEmitterVector *pos, ExplosionEmitterVector *normal, f32 size) {
    ExplosionEmitterVector ahead;
    u8 *slot_data = explosion_effect_data_00312B60;
    s32 i = 0, j;
    f32 angle;
    for (i = 0; i <= 0; i++) {
        struct ExplosionEmitterRecord *emitter = slot_data + i * 0x50;
        if (emitter->owner == 0) {
            emitter->owner = owner;
            emitter->frames = frames;
            emitter->size = size;
            emitter->unk_38 = 0;
            *(vu0_q *)&emitter->source = normal->q;
            *(vu0_q *)&emitter->unk_20 = pos->q;
            emitter->unk_20.z = owner->position.z;
            vec_set_length(&ahead, normal, 2.0f);
            vec_add_ab(&ahead, &ahead, &emitter->unk_20);
            vec3_cross(emitter->unk_10, &emitter->unk_20, &ahead);
            angle = rand_angle();
            for (j = 47; j >= 0; j--) {
                allocate_owned_effect_particle(emitter, 2, angle, 0.0f, 0);
                angle = angle_add(angle, 0.13368479907512665f);
            }
            emitter->unk_40 = 0;
            emitter->unk_44 = 0;
            return;
        }
    }
}
/* localdecomp:end func_L01_00312B60 */
