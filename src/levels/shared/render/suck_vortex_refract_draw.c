#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001d6694.h"
#include "names/levels/single/d_l01_001d66b0.h"
#include "names/levels/single/d_l01_001d673c.h"
#include "names/levels/single/d_l01_001d7c50.h"
#include "names/levels/single/d_l01_001dfb40.h"
#include "names/levels/single/d_l01_001e29e0.h"
#include "names/levels/single/d_l01_00221098.h"
#include "names/variants/levels/shared/render/suck_vortex_refract_draw.h"

/* localdecomp:start func_L01_00363E68 */
#include "vu0.h"
typedef struct {
    vu0_v4 v[4]; u32 color[4]; f32 uv[4][2];
    u8 pad70[0x18]; unsigned long tag;
} SuckRefractQuad;
typedef struct {
    SuckRefractQuad draw;
    vu0_v4 basis[3]; vu0_v4 pos; vu0_v4 delta; vu0_v4 matrix[3];
} SuckRefractWork;
typedef int u128_00363E68 __attribute__((mode(TI)));
extern u128_00363E68 camera_transform_00363E68[];
extern vu0_v4 hero_gravity_down;
extern vu0_v4 billboard_quad_corners[];
extern void fx_quad_setup(void *, s32, s32, s32);
extern void vec_set_length_00376178(void *, void *, f32);
extern void vec3_cross(void *, void *, void *);
extern void mat3_from_euler_vu0(void *, void *);
extern void matrix_multiply(void *, void *, void *);
extern void vec_scale_00363E68(u128_00363E68 *, u128_00363E68 *, f32);
extern void vec4_transform(void *, void *, void *);
extern s32 packet_set_gs_register(s32, unsigned long);
extern void fx_quad_draw(void *, s32, s32);
extern void world_to_screen_uv(void *, f32 *, f32 *);

/* Draws one refraction quad of the Suck Cannon vortex, turned toward the camera, pushed `offset`
   along that direction and rolled by `angle`. Each corner samples the screen at its projected
   position, scaled from the quad's center by `stretch`. */
void suck_vortex_refract_draw(void *position, s32 texture, f32 size, f32 offset, f32 angle, f32 stretch) {
    SuckRefractWork work;
    s32 i;
    fx_quad_setup(&work.draw, texture, 1, 0x80);
    work.draw.tag = 0x800000004A;
    work.draw.color[3] = 0x80808080;
    work.draw.color[2] = 0x80808080;
    work.draw.color[1] = 0x80808080;
    work.draw.color[0] = 0x80808080;
    *(u128_00363E68 *)&work.pos = *(u128_00363E68 *)position;
    work.draw.uv[0][0] = 0; work.draw.uv[0][1] = 0;
    work.draw.uv[1][0] = 0; work.draw.uv[1][1] = 1;
    work.draw.uv[2][0] = 1; work.draw.uv[2][1] = 0;
    work.draw.uv[3][0] = 1; work.draw.uv[3][1] = 1;
    vec_sub_ab(&work.basis[0], camera_transform_00363E68, &work.pos);
    vec_set_length_00376178(&work.basis[0], &work.basis[0], 1.0f);
    vec3_cross(&work.basis[1], &work.basis[0], &hero_gravity_down);
    vec_set_length_00376178(&work.basis[1], &work.basis[1], 1.0f);
    vec3_cross(&work.basis[2], &work.basis[1], &work.basis[0]);
    if (angle != 0.0f) {
        *(u128_00363E68 *)&work.delta = 0;
        work.delta.x = angle;
        mat3_from_euler_vu0(work.matrix, &work.delta);
        matrix_multiply(work.basis, work.basis, work.matrix);
    }
    vec_scale_00363E68((u128_00363E68 *)&work.delta, (u128_00363E68 *)work.basis, offset);
    vec_add_ab(&work.pos, &work.pos, &work.delta);
    for (i = 0; i < 4; i++) {
        vec_scale_00363E68((u128_00363E68 *)&work.draw.v[i], (u128_00363E68 *)&billboard_quad_corners[i], size);
        vec4_transform(&work.draw.v[i], &work.draw.v[i], work.basis);
    }
    packet_set_gs_register(0x47, 0x31001);
    fx_quad_draw(&work.draw, 0, 0);
    {
        s32 k;
        s32 j;
        *(u128_00363E68 *)&work.matrix[0] = *(u128_00363E68 *)&work.draw.v[0];
        for (k = 1; k < 4; k++) vec_add_ba(&work.matrix[0], &work.matrix[0], &work.draw.v[k]);
        vec_scale_00363E68((u128_00363E68 *)&work.matrix[0], (u128_00363E68 *)&work.matrix[0], 0.25f);
        for (j = 0; j < 4; j++) {
            vec_sub_ab(&work.matrix[1], &work.draw.v[j], &work.matrix[0]);
            vec_scale_00363E68((u128_00363E68 *)&work.matrix[1], (u128_00363E68 *)&work.matrix[1], stretch);
            vec_add_ab(&work.matrix[1], &work.matrix[0], &work.matrix[1]);
            world_to_screen_uv(&work.matrix[1], &work.draw.uv[j][0], &work.draw.uv[j][1]);
        }
    }
    fx_quad_setup(&work.draw, -1, 1, 0x80);
    work.draw.tag = 0x2000000054;
    packet_set_gs_register(0x47, 0x53001);
    fx_quad_draw(&work.draw, 0, 0);
    packet_set_gs_register(0x47, 0x5360B);
}
/* localdecomp:end func_L01_00363E68 */

/* localdecomp:start func_L01_00364180 */
#include "vu0.h"
typedef int s128 __attribute__((mode(TI)));
typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} __attribute__((aligned(16))) S_38C110v;
extern void matrix_from_angles(s128 *, S_38C110v *);
typedef struct {
    vu0_v4 pos[4];
    s32 col[4];
    f32 uv[8];
    long w70, w78, w80, w88;
} SuckTubeQuad;
/* The quad packet and the scratch rows share one frame object, as Work_00363E68 above does: the rows'
 * addresses are then frame-pointer sums, which keeps retail's order of the hoisted &m[i]. */
typedef struct {
    SuckTubeQuad p;
    vu0_v4 m[4];
} SuckTubeWork;
typedef struct { u8 b0; u8 b1; u8 pad[0xEE]; } Row_00364180;
/* NTSC-U uses the unsuffixed names for different data in all 34 levels. */
extern s32 D_L01_001DD760_00364180;
extern s32 D_L01_001DD764_00364180;
extern s32 D_L01_001DD768_00364180;
extern s32 D_L01_001DD76C_00364180;
extern s32 suck_tube_texture_id;
extern f32 suck_tube_u_scroll;
extern f32 suck_tube_v_scroll;
extern f32 suck_tube_v_scroll_speed;
extern f32 D_L01_001DD7AC;
extern f32 D_L01_001DD7B0;
extern s32 suck_arc_texture_id;
extern f32 suck_refract_roll_first_a;
extern f32 suck_refract_roll_first_b;
extern f32 suck_refract_roll_third_a;
extern f32 suck_refract_roll_third_b;
extern f32 D_L01_001DD7C8_00364180;
extern f32 D_L01_001DD7CC_00364180;
extern f32 D_L01_001DD7D0_00364180;
extern f32 D_L01_001DD7D4;
__asm__(".extern D_L01_001DD760_00364180, 4");
__asm__(".extern D_L01_001DD764_00364180, 4");
__asm__(".extern D_L01_001DD768_00364180, 4");
__asm__(".extern D_L01_001DD76C_00364180, 4");
__asm__(".extern D_L01_001DD770, 4");
__asm__(".extern D_L01_001DD77C, 4");
__asm__(".extern D_L01_001DD780, 4");
__asm__(".extern D_L01_001DD784, 4");
__asm__(".extern D_L01_001DD7AC, 4");
__asm__(".extern D_L01_001DD7B0, 4");
__asm__(".extern D_L01_001DD7B4, 4");
__asm__(".extern D_L01_001DD7B8, 4");
__asm__(".extern D_L01_001DD7BC, 4");
__asm__(".extern D_L01_001DD7C0, 4");
__asm__(".extern D_L01_001DD7C4, 4");
__asm__(".extern D_L01_001DD7C8_00364180, 4");
__asm__(".extern D_L01_001DD7CC_00364180, 4");
__asm__(".extern D_L01_001DD7D0_00364180, 4");
__asm__(".extern D_L01_001DD7D4, 4");
extern s32 suck_vortex_run_frames;
__asm__(".extern D_L01_001DD7DC, 4");
extern s32 level_custom_gravity;
__asm__(".extern D_L01_001D673C, 16");
extern u8 item_weapon_rows[];
extern u8 *hero_moby[];
extern Row_00364180 weapon_table_l01_00364180[];
extern s16 suck_ring_alpha_00364180[] __attribute__((section(".sdata")));
extern f32 D_L01_001E1B30_00364180[] __attribute__((section(".sdata")));
extern vu0_v4 camera_position_00364180;
extern vu0_v4 camera_matrix;
extern vu0_v4 suck_ring_centers[];
extern vu0_v4 suck_ring_points[][20];

static __inline__ void qcopy_00364180(vu0_v4 *d, vu0_v4 *s) { *d = *s; }

/* Draw callback for the Suck Cannon vortex tube: textured quads between neighboring rings, only
   where they face the camera, with each ring's counter as alpha and a bluer tint from upgrade
   level 2. After 30 frames it also draws the refraction quads, and it finishes with an arc
   around each ring that is still bright enough. */
void suck_vortex_tube_draw(void)
{
    extern s32 fx_tex0(s32);
    extern f32 rand_range(f32, f32);
    extern f32 angle_add(f32, f32);
    extern f32 fast_atan2(f32, f32);
    extern void vec_set_length(void *, void *, f32);
    extern f32 vec3_dot(void *, void *);
    extern f32 vec_length_xy(void *);
    extern s32 sphere_frustum_classify(void *, f32);
    extern void suck_vortex_refract_draw(void *position, s32 texture, f32 size, f32 offset, f32 angle, f32 stretch);
    extern void suck_arc_draw(S_38C110v *, void *, f32, f32, f32, f32, s32, f32, s32, f32);
    SuckTubeWork work;
    vu0_v4 arc_angles;
    vu0_v4 ring_direction;
    f32 u_step, v_step, u, next_u, v, scroll;
    s32 ring, segment, next_segment, i, upgrade_level, base_color, color;
    Row_00364180 *weapon_row;

    work.p.w78 = fx_tex0(suck_tube_texture_id);
    u = suck_tube_u_scroll;
    work.p.w80 = 0x8000000260L;
    work.p.w88 = (long)D_L01_001DD760_00364180 | ((long)D_L01_001DD764_00364180 << 2) | ((long)D_L01_001DD768_00364180 << 4) |
              ((long)D_L01_001DD76C_00364180 << 6) | 0x8000000000L;
    work.p.w70 = 0;
    scroll = u + 0.001f;
    suck_tube_u_scroll = scroll;
    if (7.0f < scroll) {
        suck_tube_u_scroll = scroll - 7.0f;
    }
    u_step = 0.3f;
    v_step = 0.05f;
    u = u + u_step;
    for (ring = 1; ring < 10; ring++) {
        v = suck_tube_v_scroll;
        scroll = v + suck_tube_v_scroll_speed;
        suck_tube_v_scroll = scroll;
        if (7.0f < scroll) {
            suck_tube_v_scroll = scroll - 7.0f;
        }
        weapon_row = weapon_table_l01_00364180 + item_weapon_rows[0x87];
        upgrade_level = weapon_row->b1;
        base_color = 0x404040;
        if (upgrade_level >= 2) base_color = 0x406080;
        next_u = u + u_step;
        for (segment = 0; segment < 20; segment++) {
            next_segment = (segment + 1) % 20;
            qcopy_00364180(&work.p.pos[0], suck_ring_points[ring] + segment);
            qcopy_00364180(&work.p.pos[1], suck_ring_points[ring] + next_segment);
            qcopy_00364180(&work.p.pos[2], suck_ring_points[ring - 1] + segment);
            qcopy_00364180(&work.p.pos[3], suck_ring_points[ring - 1] + next_segment);
            vec_sub_ba(&work.m[0], &work.p.pos[0], &work.p.pos[1]);
            vec_sub_ab(&work.m[1], &work.p.pos[2], &work.p.pos[1]);
            vec3_cross(&work.m[2], &work.m[1], &work.m[0]);
            vec_sub_ab(&work.m[3], &work.p.pos[1], &camera_position_00364180);
            if (0.0f <= vec3_dot(&work.m[2], &work.m[3])) {
                v = v + v_step;
            } else {
                color = suck_ring_alpha_00364180[ring];
                for (i = 0; i < 2; i++) {
                    if (color < 0) {
                        color = 0;
                    }
                    if (color > 0x20) {
                        color = 0x20;
                    }
                    color = (color << 24) | base_color;
                    work.p.col[i * 2] = color;
                    work.p.col[i * 2 + 1] = color;
                    color = suck_ring_alpha_00364180[ring - 1];
                }
                if (ring == 1) {
                    work.p.col[3] = 0x20404040;
                    work.p.col[2] = 0x20404040;
                } else if (ring == 9) {
                    work.p.col[1] = 0x404040;
                    work.p.col[0] = 0x404040;
                }
                work.p.uv[0] = u;
                work.p.uv[1] = v;
                work.p.uv[2] = u;
                work.p.uv[3] = v + v_step;
                work.p.uv[4] = u - u_step;
                work.p.uv[5] = v;
                work.p.uv[6] = u - u_step;
                work.p.uv[7] = v + v_step;
                v += v_step;
                fx_quad_draw(&work.p, 0, 0);
            }
        }
        u = next_u;
    }
    packet_set_gs_register(0x47, 0x5360B);
    /* A float frame counter; the refraction quads start once it passes 30. */
    scroll = *(f32 *)&suck_vortex_run_frames + 1.0f;
    *(f32 *)&suck_vortex_run_frames = scroll;
    if (30.0f < scroll && level_custom_gravity == 0) {
        suck_refract_roll_first_a = angle_add(suck_refract_roll_first_a, rand_range(-1.5f, -3.0f) * 0.017453292f);
        suck_refract_roll_first_b = angle_add(suck_refract_roll_first_b, rand_range(-3.5f, -6.0f) * 0.017453292f);
        suck_refract_roll_third_a = angle_add(suck_refract_roll_third_a, rand_range(-1.5f, -6.5f) * 0.017453292f);
        suck_refract_roll_third_b = angle_add(suck_refract_roll_third_b, rand_range(-3.5f, -6.0f) * 0.017453292f);
        D_L01_001DD7C8_00364180 = angle_add(D_L01_001DD7C8_00364180, rand_range(-4.5f, -6.0f) * 0.017453292f);
        D_L01_001DD7CC_00364180 = angle_add(D_L01_001DD7CC_00364180, rand_range(-5.0f, -8.0f) * 0.017453292f);
        D_L01_001DD7D0_00364180 -= 0.008f;
        if (D_L01_001DD7D0_00364180 < 0.7f) {
            D_L01_001DD7D0_00364180 = 1.7f;
        }
        D_L01_001DD7D4 -= 0.008f;
        if (D_L01_001DD7D4 < 0.7f) {
            D_L01_001DD7D4 = 1.7f;
        }
        if (0.4f < vec3_dot(&camera_matrix, hero_moby[0] + 0xC0)) {
            suck_vortex_refract_draw(&suck_ring_centers[1], 0x36, 0.7f, 0.0f, suck_refract_roll_first_a, 0.8f);
            suck_vortex_refract_draw(&suck_ring_centers[1], 0x36, 0.7f, 0.0f, suck_refract_roll_first_b, 0.8f);
        }
        *(vu0_q *)&work.m[0] = *(vu0_q *)&suck_ring_centers[4];
        work.m[0].w = 0.5f;
        if (sphere_frustum_classify(&work.m[0], 96.0f) > 0) {
            suck_vortex_refract_draw(&suck_ring_centers[3], 0x36, 1.0f, 0.0f, suck_refract_roll_third_a, 0.8f);
            suck_vortex_refract_draw(&suck_ring_centers[3], 0x36, 1.0f, 0.0f, suck_refract_roll_third_b, 0.8f);
            suck_vortex_refract_draw(&suck_ring_centers[5], 0x36, 1.4f, 0.0f, D_L01_001DD7C8_00364180, 0.8f);
            suck_vortex_refract_draw(&suck_ring_centers[5], 0x36, 1.4f, 0.0f, D_L01_001DD7CC_00364180, 0.8f);
        }
    }
    D_L01_001DD7AC = angle_add(D_L01_001DD7AC, rand_range(-1.0f, -2.0f) * 0.017453292f);
    D_L01_001DD7B0 = angle_add(D_L01_001DD7B0, rand_range(-2.0f, -4.0f) * 0.017453292f);
    for (ring = 1; ring < 10 && suck_ring_alpha_00364180[ring] > 0x20; ring++) {
        f32 *angle = &D_L01_001E1B30_00364180[ring];

        *angle = angle_add(*angle, rand_range(17.0f, 25.0f) * 0.017453292f);
        vec_sub_ab(&ring_direction, &suck_ring_centers[ring], &suck_ring_centers[ring - 1]);
        vec_set_length(&ring_direction, &ring_direction, 1.0f);
        arc_angles.x = 0.0f;
        arc_angles.y = fast_atan2(vec_length_xy(&ring_direction), ring_direction.z) + -1.5707964f;
        arc_angles.z = fast_atan2(ring_direction.x, ring_direction.y);
        arc_angles.w = 1.0f;
        matrix_from_angles((s128 *)work.m, (S_38C110v *)&arc_angles);
        suck_arc_draw((S_38C110v *)&suck_ring_centers[ring], work.m, *angle, (f32)ring * 0.17f + 0.35f, 15.0f, 35.0f, suck_arc_texture_id,
                          D_L01_001DD7AC, 0x20604040, rand_range(40.0f, 150.0f));
    }
}
/* localdecomp:end func_L01_00364180 */

/* localdecomp:start func_L01_003649E8 */
#include "vu0.h"
typedef struct { vu0_v4 r[3]; } AimBasis;
typedef struct {
    u8 pad0[0x34];
    u16 x34;
} SuckHeroMoby;
typedef struct {
    u8 pad0[0x6C0];
    AimBasis m6C0;
    u8 pad6F0[0x25C0 - 0x6F0];
    SuckHeroMoby *p25C0;
    s32 state;
    u8 pad25C8[0x2874 - 0x25C8];
    s16 x2874;
} SuckHeroView;
typedef struct {
    u8 pad0[0xC0];
    vu0_v4 xC0;
    vu0_v4 xD0;
    vu0_v4 xE0;
} SuckCannonMoby;
typedef struct {
    u8 pad0[0xC];
    s32 active;
    u8 pad10[0x1C - 0x10];
    void *part;
} Bolt_003649E8;
extern SuckHeroView hero_003649E8;
extern AimBasis camera_forward_003649E8;
extern vu0_v4 D_L01_001E1AC0_003649E8 __attribute__((section(".sdata")));
extern vu0_v4 D_L01_001E1AD0_003649E8 __attribute__((section(".sdata")));
extern f32 suck_wander_angle;
extern f32 suck_ring_spacing;
extern s16 suck_ring_alpha_003649E8[] __attribute__((section(".sdata")));
extern vu0_v4 suck_ring_centers_003649E8[];
extern Bolt_003649E8 suck_vortex_bolts_003649E8[];
extern s32 suck_vortex_restart_pending;
extern s32 suck_bolts_clear_pending;
extern f32 suck_tube_v_scroll_speed;
extern s32 suck_wander_frame;
extern f32 suck_ring_pulse_phase;
__asm__(".extern D_L01_001DD774, 4");
__asm__(".extern D_L01_001DD778, 4");
__asm__(".extern D_L01_001DD784, 4");
__asm__(".extern D_L01_001DD788, 4");
__asm__(".extern D_L01_001DD78C, 4");

/* Resets the trail effect: the ring centres along the player's facing, the class slots and timers. */
void suck_vortex_start(SuckCannonMoby *moby, vu0_v4 *muzzle_pos) {
    extern void vec_scale_003649E8(void *, void *, f32);
    extern void vec_set_length(void *, void *, f32);
    extern f32 rand_angle(void);
    extern void vec_rotate_axis(void *, void *, void *, f32);
    AimBasis aim_basis;
    vu0_v4 ring_step;
    vu0_v4 up_axis;
    vu0_v4 wobble_offset;
    vu0_v4 wobble_axis;
    f32 wobble_angle;
    s32 i;

    if (suck_vortex_restart_pending == 0) {
        return;
    }
    suck_ring_spacing = 1.0f;
    suck_vortex_restart_pending = 0;
    if ((hero_003649E8.state == 0x1D || hero_003649E8.state == 1) && (hero_003649E8.p25C0->x34 & 1)) {
        aim_basis = camera_forward_003649E8;
    } else if (hero_003649E8.x2874 == 1) {
        vec_scale_003649E8(&aim_basis.r[0], &moby->xD0, -1.0f);
        aim_basis.r[1] = moby->xC0;
        aim_basis.r[2] = moby->xE0;
    } else {
        aim_basis = hero_003649E8.m6C0;
    }
    vec_set_length(&ring_step, &aim_basis.r[0], suck_ring_spacing);
    vec_set_length(&up_axis, &aim_basis.r[2], 1.0f);
    suck_ring_centers_003649E8[0] = *muzzle_pos;
    suck_ring_alpha_003649E8[0] = 0;
    for (i = 1; i < 10; i++) {
        suck_ring_alpha_003649E8[i] = 0;
        vec_add_ab(&suck_ring_centers_003649E8[i], &suck_ring_centers_003649E8[i - 1], &ring_step);
    }
    *(vu0_q *)&wobble_offset = 0;
    *(vu0_q *)&wobble_axis = 0;
    wobble_offset.z = 0.1f;
    wobble_offset.w = 1.0f;
    wobble_axis.x = 1.0f;
    wobble_axis.w = 1.0f;
    qzero(&D_L01_001E1AC0_003649E8);
    wobble_angle = rand_angle();
    vec_rotate_axis(&D_L01_001E1AD0_003649E8, &wobble_offset, &wobble_axis, wobble_angle);
    suck_wander_angle = wobble_angle;
    suck_tube_v_scroll_speed = 0.006f;
    suck_wander_frame = 0;
    suck_ring_pulse_phase = 0;
    if (suck_bolts_clear_pending != 0) {
        suck_bolts_clear_pending = 0;
        for (i = 0; i < 200; i++) {
            suck_vortex_bolts_003649E8[i].part = 0;
            suck_vortex_bolts_003649E8[i].active = 0;
        }
    }
}
/* localdecomp:end func_L01_003649E8 */

/* localdecomp:start func_L01_00364C20 */
typedef struct {
    s16 ring;
    s16 seg;
    f32 dist;
    u8 pad8[4];
    s32 fast;
    f32 t;
    f32 rate;
    f32 speed;
    u8 *part;
} SuckVortexBolt;
extern SuckVortexBolt suck_vortex_bolts_00364C20[];
extern vu0_v4 suck_ring_points[][20];
extern vu0_v4 suck_ring_unit_circle[];
extern f32 suck_ring_bend_spring[] __attribute__((section(".sdata")));
extern vu0_v4 coll_hit_point_l01;
typedef struct {
    u8 pad0;
    u8 level;
    u8 pad2[0xEE];
} WeaponUpgradeRow;
extern WeaponUpgradeRow weapon_table_l01_00364C20[];
extern u8 *particle_type_textures_00364C20[];
extern u8 item_weapon_rows[];
void suck_vortex_tube_draw(void);
__asm__(".extern D_L01_001DD788, 4");
__asm__(".extern D_L01_001DD78C, 4");

/* The Suck Cannon's vortex: bends the ten ring centres toward the aim, rebuilds the rings and moves
 * the 200 bolt particles along them. */
void suck_vortex_update(SuckCannonMoby *moby, vu0_v4 *muzzle_pos) {
    extern void vec_scale(vu0_q *, vu0_q *, f32);
    extern void vec_set_length(void *, void *, f32);
    extern void vec_rotate_by_matrix(void *, void *, void *);
    extern void vec3_lerp(void *, void *, void *, f32);
    extern void vec_rotate_axis(void *, void *, void *, f32);
    extern f32 vec3_dot(void *, void *);
    extern f32 vec_length(void *);
    extern f32 vec_distance_xy(void *, void *);
    extern f32 fast_sin(f32);
    extern f32 fast_asin(f32);
    extern f32 angle_add(f32, f32);
    extern f32 angle_sub(f32, f32);
    extern f32 camera_angle_spring(f32 *, f32, f32, f32, f32, f32);
    extern f32 rand_range(f32, f32);
    extern s32 rand_below(s32);
    extern s32 rand_int(s32, s32);
    extern s32 coll_line(void *, void *, s32, void *, s32);
    extern void draw_callback_add(void *, void *);
    extern u8 *particle_spawn_smoke(void *, f32, f32, f32, s32, f32, void *, u32, s32);
    extern void particle_free(void *);
    extern void math_lerp_vec4(void *, void *, void *, f32);
    vu0_v4 ring_step;
    vu0_v4 fwd;
    AimBasis aim_basis;
    vu0_v4 reach_point;
    vu0_v4 wander_from;
    vu0_v4 wander_to;
    vu0_v4 up;
    vu0_v4 d;
    vu0_v4 e;
    vu0_v4 base_basis[3];
    vu0_v4 bend_axis;
    vu0_v4 bend;
    vu0_v4 v100;
    vu0_v4 v110;
    vu0_v4 ring_frame[3];
    vu0_v4 v150;
    vu0_v4 v160;
    vu0_v4 v170;
    f32 ring_fraction;
    f32 wander_t;
    f32 overshoot;
    f32 bend_angle;
    f32 wander_angle;
    f32 sprung_angle;
    f32 len;
    f32 bend_length;
    f32 ring_radius;
    f32 size;
    s32 hit_ring;
    s32 a;
    s32 b;
    s32 i;
    s32 j;
    s32 bolt;
    s32 spawn_ring;
    s32 seg;

    suck_vortex_start(moby, muzzle_pos);
    if ((hero_003649E8.state == 0x1D || hero_003649E8.state == 1) && (hero_003649E8.p25C0->x34 & 1)) {
        aim_basis = camera_forward_003649E8;
    } else if (hero_003649E8.x2874 == 1) {
        vec_scale((vu0_q *)&aim_basis.r[0], (vu0_q *)&moby->xD0, -1.0f);
        aim_basis.r[1] = moby->xC0;
        aim_basis.r[2] = moby->xE0;
    } else {
        aim_basis = hero_003649E8.m6C0;
    }
    vec_set_length(&ring_step, &aim_basis.r[0], suck_ring_spacing);
    vec_set_length(&fwd, &aim_basis.r[2], 1.0f);
    suck_ring_centers_003649E8[0] = *muzzle_pos;
    vec_set_length(&reach_point, &aim_basis.r[0], suck_ring_spacing * 10.0f);
    vec_add_ab(&reach_point, &reach_point, muzzle_pos);
    /* If something blocks the reach of the vortex, the rings beyond the hit fade out. */
    if (coll_line(muzzle_pos, &reach_point, 0x14, hero_003649E8.p25C0, 0)) {
        hit_ring = vec_distance_xy(&coll_hit_point_l01, muzzle_pos) / suck_ring_spacing;
        for (a = hit_ring; a < 10; a++) {
            if (suck_ring_alpha_003649E8[a] > 0x20) {
                suck_ring_alpha_003649E8[a] = 0x20;
            }
            suck_ring_alpha_003649E8[a] -= 4;
            if (suck_ring_alpha_003649E8[a] < 0) {
                suck_ring_alpha_003649E8[a] = 0;
            }
        }
        for (b = hit_ring - 1; b >= 0; b--) {
            suck_ring_alpha_003649E8[b] = suck_ring_alpha_003649E8[b + 1] + 0x20;
        }
    } else {
        suck_ring_alpha_003649E8[0] += 4;
        for (b = 1; b < 10; b++) {
            suck_ring_alpha_003649E8[b] = suck_ring_alpha_003649E8[b - 1] - 0x20;
        }
    }
    vec_rotate_by_matrix(&wander_from, &D_L01_001E1AC0_003649E8, &aim_basis);
    vec_add_ba(&wander_from, &wander_from, &ring_step);
    vec_rotate_by_matrix(&wander_to, &D_L01_001E1AD0_003649E8, &aim_basis);
    vec_add_ab(&wander_to, &wander_to, &ring_step);
    wander_t = (f32)suck_wander_frame / 50.0f;
    suck_wander_frame++;
    ring_step.x = wander_from.x + (wander_to.x - wander_from.x) * wander_t;
    ring_step.y = wander_from.y + (wander_to.y - wander_from.y) * wander_t;
    ring_step.z = wander_from.z + (wander_to.z - wander_from.z) * wander_t;
    if (suck_wander_frame >= 50) {
        D_L01_001E1AC0_003649E8 = D_L01_001E1AD0_003649E8;
        vec_set_length(&up, &aim_basis.r[0], suck_ring_spacing);
        *(vu0_q *)&d = 0;
        *(vu0_q *)&e = 0;
        d.z = 0.1f;
        d.w = 1.0f;
        e.x = 1.0f;
        e.w = 1.0f;
        wander_angle = angle_add(suck_wander_angle, rand_range(45.0f, 315.0f) * 0.01745329238474369f);
        vec_rotate_axis(&D_L01_001E1AD0_003649E8, &d, &e, wander_angle);
        suck_wander_angle = wander_angle;
        suck_wander_frame = 0;
    }
    suck_ring_pulse_phase = angle_add(suck_ring_pulse_phase, 0.1f);
    base_basis[2] = up = aim_basis.r[2];
    vec3_cross(&base_basis[1], &ring_step, &base_basis[2]);
    vec_set_length(&base_basis[1], &base_basis[1], 1.0f);
    vec3_cross(&base_basis[0], &base_basis[2], &base_basis[1]);
    for (j = 0; j < 20; j++) {
        vec_scale((vu0_q *)&d, (vu0_q *)&suck_ring_unit_circle[j], 0.1f);
        vec_rotate_by_matrix(&d, &d, base_basis);
        vec_add_ab(&suck_ring_points[0][j], &suck_ring_centers_003649E8[0], &d);
    }
    for (i = 1; i < 10; i++) {
        vec_sub_ab(&d, &suck_ring_centers_003649E8[i], &suck_ring_centers_003649E8[i - 1]);
        e = ring_step;
        vec3_cross(&bend_axis, &e, &d);
        len = vec3_dot(&d, &e);
        bend_angle = 1.5707963705062866f - fast_asin(len / (vec_length(&d) * suck_ring_spacing));
        sprung_angle = camera_angle_spring(&suck_ring_bend_spring[i], 0.0f, bend_angle, 0.05999999865889549f, 0.20000000298023224f, 0.0f);
        overshoot = angle_sub(bend_angle, sprung_angle);
        if (fabs_asm(overshoot) > 0.3141592741012573f) {
            sprung_angle = angle_add(sprung_angle, angle_sub(overshoot, 0.3141592741012573f));
        }
        vec_rotate_axis(&bend, &d, &bend_axis, sprung_angle);
        vec_set_length(&v100, &bend, suck_ring_spacing);
        vec3_lerp(&bend, &bend, &v100, 1.0f);
        bend_length = vec_length(&bend);
        if (bend_length > 2.0f) {
            vec_scale((vu0_q *)&bend, (vu0_q *)&bend, 2.0f / bend_length);
        }
        if (i >= 6) {
            vec3_lerp(&bend, &bend, &d, (f32)i / 10.0f + 0.0f);
        }
        vec_add_ab(&suck_ring_centers_003649E8[i], &suck_ring_centers_003649E8[i - 1], &bend);
        v110 = ring_step;
        if (fabs_asm(ring_step.z) > suck_ring_spacing * 0.75f) {
            ring_frame[2] = up;
            vec3_cross(&v150, &ring_frame[2], &ring_step);
            vec_sub_ba(&v170, &suck_ring_centers_003649E8[i - 2], &suck_ring_centers_003649E8[i - 1]);
            vec3_cross(&v160, &ring_frame[2], &v170);
            if (vec3_dot(&v150, &v160) > 0.0f) {
                vec_scale((vu0_q *)&ring_frame[2], (vu0_q *)&ring_frame[2], -1.0f);
            }
        } else {
            ring_frame[2] = aim_basis.r[2];
        }
        vec_set_length(&ring_frame[0], &v110, 1.0f);
        vec3_cross(&ring_frame[1], &ring_frame[0], &ring_frame[2]);
        vec_set_length(&ring_frame[1], &ring_frame[1], 1.0f);
        vec3_cross(&ring_frame[2], &ring_frame[1], &ring_frame[0]);
        up = ring_frame[2];
        for (j = 0; j < 20; j++) {
            ring_radius = (f32)i * 0.20000000298023224f + 0.10000000149011612f;
            ring_radius += fast_sin(angle_add(suck_ring_pulse_phase + (f32)i * 0.699999988079071f, 0.0f)) * 0.10000000149011612f;
            vec_scale((vu0_q *)&v150, (vu0_q *)&suck_ring_unit_circle[j], ring_radius);
            vec_rotate_by_matrix(&v150, &v150, ring_frame);
            vec_add_ab(&suck_ring_points[i][j], &suck_ring_centers_003649E8[i], &v150);
        }
        vec_set_length(&ring_step, &bend, suck_ring_spacing);
    }
    draw_callback_add(suck_vortex_tube_draw, moby);
    {
        s32 upgrade_level;
        u32 color;
        s32 spawn_count;
        u32 tint;
        u8 *particle;
        u8 *q;

        upgrade_level = (weapon_table_l01_00364C20 + item_weapon_rows[0x87])->level;
        color = 0x7F7F7F7F;
        if (upgrade_level >= 2) {
            color = 0x7F406080;
        }
        spawn_count = 0;
        for (bolt = 0; bolt < 200; bolt++) {
            if (suck_vortex_bolts_00364C20[bolt].part == 0 && spawn_count < 5) {
                for (spawn_ring = 9; spawn_ring >= 0 && suck_ring_alpha_003649E8[spawn_ring] < 0x20; spawn_ring--) {
                }
                if (spawn_ring > 0) {
                    if (spawn_ring >= 2 && rand_below(10) == 0) {
                        d = suck_ring_centers_003649E8[spawn_ring];
                        qzero(&e);
                        tint = 0x2F7F7F7F;
                        size = rand_range(0.09000000357627869f, 0.20999999344348907f) * 210000.0f;
                        if (upgrade_level >= 2) {
                            size = rand_range(0.12999999523162842f, 0.25f) * 210000.0f;
                            tint = 0x273538;
                        }
                        particle = particle_spawn_smoke(&d, 0.0f, 1.0f, 1.0f, rand_int(1, 6), size, &e, tint, 0);
                        suck_vortex_bolts_00364C20[bolt].part = particle;
                        if (particle != 0) {
                            u8 *qa;
                            if (upgrade_level >= 2) {
                                particle[2] = particle_type_textures_00364C20[0x61][rand_below(3) + 10];
                                particle[3] = 0x44;
                            } else {
                                particle[2] = particle_type_textures_00364C20[0x61][3];
                                particle[3] = rand_below(4) ? 0x48 : 0x44;
                            }
                            qa = particle + 0x20;
                            *(s16 *)(particle + 0xA) = 200;
                            qa[0xA] = 0x2F;
                            *(s32 *)(qa + 4) = 2;
                            qa[0xB] = 200;
                            spawn_count++;
                        }
                        suck_vortex_bolts_00364C20[bolt].fast = 1;
                        suck_vortex_bolts_00364C20[bolt].ring = spawn_ring;
                        suck_vortex_bolts_00364C20[bolt].dist = 0.0f;
                        suck_vortex_bolts_00364C20[bolt].t = 0.0f;
                        suck_vortex_bolts_00364C20[bolt].seg = rand_below(20);
                        suck_vortex_bolts_00364C20[bolt].rate = rand_range(0.20000000298023224f, 0.5f);
                        suck_vortex_bolts_00364C20[bolt].speed = rand_range(0.5f, 0.8999999761581421f);
                    } else {
                        d = suck_ring_centers_003649E8[spawn_ring];
                        qzero(&e);
                        particle = particle_spawn_smoke(&d, 0.0f, 1.0f, 1.0f, 6, rand_range(90000.0f, 270000.0f), &e, color, 0);
                        suck_vortex_bolts_00364C20[bolt].part = particle;
                        if (particle != 0) {
                            particle[3] = rand_below(4) ? 0x48 : 0x44;
                            *(s16 *)(particle + 0xA) = 200;
                            q = particle + 0x20;
                            *(s32 *)(q + 4) = 2;
                            q[0xA] = 0x1A;
                            q[0xB] = 200;
                            spawn_count++;
                        }
                        suck_vortex_bolts_00364C20[bolt].ring = spawn_ring;
                        suck_vortex_bolts_00364C20[bolt].dist = 0.0f;
                        suck_vortex_bolts_00364C20[bolt].t = 0.0f;
                        suck_vortex_bolts_00364C20[bolt].seg = rand_below(20);
                        suck_vortex_bolts_00364C20[bolt].rate = rand_range(0.10000000149011612f, 0.30000001192092896f);
                        suck_vortex_bolts_00364C20[bolt].speed = rand_range(0.10000000149011612f, 0.4000000059604645f);
                    }
                }
            }
            if (suck_vortex_bolts_00364C20[bolt].part != 0) {
                vec_sub_ba(&d, &suck_ring_centers_003649E8[suck_vortex_bolts_00364C20[bolt].ring - 1], &suck_ring_centers_003649E8[suck_vortex_bolts_00364C20[bolt].ring]);
                len = vec_length(&d);
                suck_vortex_bolts_00364C20[bolt].dist += suck_vortex_bolts_00364C20[bolt].speed;
                *(s16 *)(suck_vortex_bolts_00364C20[bolt].part + 0xA) = 200;
                if (suck_vortex_bolts_00364C20[bolt].dist > len) {
                    if (--suck_vortex_bolts_00364C20[bolt].ring <= 0) {
                        particle_free(suck_vortex_bolts_00364C20[bolt].part);
                        suck_vortex_bolts_00364C20[bolt].part = 0;
                        suck_vortex_bolts_00364C20[bolt].fast = 0;
                    } else {
                        suck_vortex_bolts_00364C20[bolt].dist -= len;
                        vec_sub_ba(&d, &suck_ring_centers_003649E8[suck_vortex_bolts_00364C20[bolt].ring - 1], &suck_ring_centers_003649E8[suck_vortex_bolts_00364C20[bolt].ring]);
                        len = vec_length(&d);
                    }
                }
                if (suck_vortex_bolts_00364C20[bolt].part != 0) {
                    ring_fraction = suck_vortex_bolts_00364C20[bolt].dist / len;
                    if (suck_vortex_bolts_00364C20[bolt].ring == 2) {
                        *(s16 *)(suck_vortex_bolts_00364C20[bolt].part + 0xA) = 100;
                    } else if (suck_vortex_bolts_00364C20[bolt].ring < 2) {
                        *(s16 *)(suck_vortex_bolts_00364C20[bolt].part + 0xA) = (1.0f - ring_fraction) * 100.0f;
                        if (*(s16 *)(suck_vortex_bolts_00364C20[bolt].part + 0xA) < 0x3D) {
                            *(s16 *)(suck_vortex_bolts_00364C20[bolt].part + 0xA) = 0x3C;
                        }
                    }
                    if (suck_vortex_bolts_00364C20[bolt].ring == 1) {
                        vec_sub_ba(&e, muzzle_pos, suck_vortex_bolts_00364C20[bolt].part + 0x10);
                        vec_set_length(&e, &e, suck_vortex_bolts_00364C20[bolt].speed);
                        vec_add_ba(suck_vortex_bolts_00364C20[bolt].part + 0x10, suck_vortex_bolts_00364C20[bolt].part + 0x10, &e);
                        *(f32 *)(suck_vortex_bolts_00364C20[bolt].part + 0xC) *= 0.9399999976158142f;
                    } else {
                        vec_scale((vu0_q *)&d, (vu0_q *)&d, ring_fraction);
                        vec_add_ba(suck_vortex_bolts_00364C20[bolt].part + 0x10, &suck_ring_centers_003649E8[suck_vortex_bolts_00364C20[bolt].ring], &d);
                        seg = suck_vortex_bolts_00364C20[bolt].seg;
                        vec_sub_ba(&e, &suck_ring_points[suck_vortex_bolts_00364C20[bolt].ring][seg], &suck_ring_centers_003649E8[suck_vortex_bolts_00364C20[bolt].ring]);
                        vec_sub_ba(&bend_axis, &suck_ring_points[suck_vortex_bolts_00364C20[bolt].ring - 1][seg], &suck_ring_centers_003649E8[suck_vortex_bolts_00364C20[bolt].ring - 1]);
                        math_lerp_vec4(&bend, &e, &bend_axis, ring_fraction);
                        seg = (seg + 19) % 20;
                        vec_sub_ba(&v100, &suck_ring_points[suck_vortex_bolts_00364C20[bolt].ring][seg], &suck_ring_centers_003649E8[suck_vortex_bolts_00364C20[bolt].ring]);
                        vec_sub_ba(&v110, &suck_ring_points[suck_vortex_bolts_00364C20[bolt].ring - 1][seg], &suck_ring_centers_003649E8[suck_vortex_bolts_00364C20[bolt].ring - 1]);
                        math_lerp_vec4(&ring_frame[0], &v100, &v110, ring_fraction);
                        math_lerp_vec4(&bend, &bend, &ring_frame[0], suck_vortex_bolts_00364C20[bolt].t);
                        suck_vortex_bolts_00364C20[bolt].t += suck_vortex_bolts_00364C20[bolt].rate;
                        if (suck_vortex_bolts_00364C20[bolt].t >= 1.0f) {
                            suck_vortex_bolts_00364C20[bolt].t -= 1.0f;
                            suck_vortex_bolts_00364C20[bolt].seg = seg;
                        }
                        if (suck_vortex_bolts_00364C20[bolt].fast != 0) {
                            vec_scale((vu0_q *)&bend, (vu0_q *)&bend, 2.0f);
                        }
                        vec_add_ba(suck_vortex_bolts_00364C20[bolt].part + 0x10, suck_vortex_bolts_00364C20[bolt].part + 0x10, &bend);
                    }
                }
            }
        }
    }
}
/* localdecomp:end func_L01_00364C20 */

/* localdecomp:start func_L01_00365E28 */
typedef int s128_365E28 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_365E28;
typedef struct { f32 x, y, z; } SuckArcPoint;
typedef struct { f32 u, v; } SuckArcUv;
extern SuckArcPoint suck_arc_points[];
extern s32 suck_arc_colors[];
extern SuckArcUv suck_arc_uvs[];
extern s32 packet_set_gs_register(s32 a, unsigned long b);
/* GetEffectTex returns the whole 64-bit TEX0, but this caller was compiled against a 32-bit
   declaration: a long one moves the register allocation of the two table addresses below. The
   value still reaches `packet_set_gs_register` whole in $v0; a native build must keep all 64 bits itself. */
extern s32 fx_tex0(s32 a);
extern void fx_strip_vu1_setup(void);
extern f32 angle_wrap_front(f32 a);
extern f32 fast_cos(f32 a);
extern void dir_from_angles(V4_365E28 *v, f32 a, f32 b, f32 c);
extern void vec4_transform(void *a, void *b, void *c);
extern void fx_strip(s32 n, void *a, void *b, void *c, s32 d);

/* suck_arc_strip_draw: one Suck Cannon vortex arc: a strip of 21 pairs of points on a ball, drawn
   in an effect texture; the pair's two points sit at the two latitudes */
void suck_arc_strip_draw(s128_365E28 *matrix, f32 span, f32 from_lat, f32 to_lat, s32 texture, f32 unused_f, s32 colour, s32 added) {
    V4_365E28 local_point;
    V4_365E28 world_point;
    f32 step, longitude, u, degrees_to_radians, segment_count;
    s32 i, column;

    packet_set_gs_register(8, 0);
    packet_set_gs_register(0x14, 0xFF9000000260UL);
    packet_set_gs_register(0x47, 0x513F1);
    packet_set_gs_register(6, fx_tex0(texture));
    if (added != 0) {
        packet_set_gs_register(0x42, 0x8000000048UL);
    } else {
        packet_set_gs_register(0x42, 0x8000000041UL);
    }
    degrees_to_radians = 0.0174532924f;
    fx_strip_vu1_setup();
    segment_count = 20.0f;
    step = span * degrees_to_radians / segment_count;
    for (i = 0; i < 42; i += 2) {
        column = i / 2;
        longitude = angle_wrap_front((f32)column * step);
        fast_cos(longitude);
        u = (f32)column / segment_count;
        suck_arc_colors[i] = colour;
        suck_arc_colors[i + 1] = colour;
        suck_arc_uvs[i].u = u;
        suck_arc_uvs[i].v = 0.0f;
        suck_arc_uvs[i + 1].u = u;
        suck_arc_uvs[i + 1].v = 1.0f;
        dir_from_angles(&local_point, 1.0f, longitude, from_lat * degrees_to_radians);
        local_point.w = 1.0f;
        vec4_transform(&world_point, &local_point, matrix);
        suck_arc_points[i].x = world_point.x;
        suck_arc_points[i].y = world_point.y;
        suck_arc_points[i].z = world_point.z;
        dir_from_angles(&local_point, 1.0f, longitude, to_lat * degrees_to_radians);
        local_point.w = 1.0f;
        vec4_transform(&world_point, &local_point, matrix);
        suck_arc_points[i + 1].x = world_point.x;
        suck_arc_points[i + 1].y = world_point.y;
        suck_arc_points[i + 1].z = world_point.z;
    }
    fx_strip(0x2A, suck_arc_points, suck_arc_colors, suck_arc_uvs, 1);
}
/* localdecomp:end func_L01_00365E28 */

/* localdecomp:start func_L01_003660B0 */
/* s128, S_38C110v and `matrix_from_angles` are declared above, with `suck_vortex_tube_draw`. */
extern void mat4_multiply(s128 *, void *, s128 *);
extern void vec_scale(s128 *, s128 *, f32);
extern void suck_arc_strip_draw(s128 *, f32, f32, f32, s32, f32, s32, s32);

/* Draws one Suck Cannon vortex arc around a ring: builds a ball at `center`, in the ring's
   orientation turned by `angle` and scaled to `radius`, and draws a strip of `span` degrees
   between the two latitudes on it. */
void suck_arc_draw(S_38C110v *center, void *ring_basis, f32 angle, f32 radius, f32 from_latitude, f32 to_latitude, s32 texture, f32 unused_value, s32 color, f32 span) {
    S_38C110v angles;
    s128 turn_matrix[4];
    s128 ball_matrix[4];

    angles.x = 0.0f;
    angles.y = 0.0f;
    angles.z = angle;
    angles.w = 1.0f;
    matrix_from_angles(turn_matrix, &angles);
    mat4_multiply(ball_matrix, ring_basis, turn_matrix);
    vec_scale(&ball_matrix[0], &ball_matrix[0], radius);
    vec_scale(&ball_matrix[1], &ball_matrix[1], radius);
    vec_scale(&ball_matrix[2], &ball_matrix[2], radius);
    *(S_38C110v *)&ball_matrix[3] = *center;
    suck_arc_strip_draw(ball_matrix, span, from_latitude, to_latitude, texture, unused_value, color, 1);
}
/* localdecomp:end func_L01_003660B0 */

/* localdecomp:start func_L01_003661D8 */
extern s16 suck_ring_alpha;
extern void suck_vortex_tube_draw();
extern void draw_callback2_add(void *, void *);
/* Fades the Suck Cannon vortex out: while the first ring is still visible, caps every ring's
   alpha counter at 64, lowers it by 8 and keeps the tube drawing. */
void suck_vortex_fade(void *moby) {
    s32 i;
    if (suck_ring_alpha > 0) {
        for (i = 0; i < 10; i++) {
            if ((&suck_ring_alpha)[i] > 64) {
                (&suck_ring_alpha)[i] = 64;
            }
            (&suck_ring_alpha)[i] -= 8;
        }
        draw_callback2_add(suck_vortex_tube_draw, moby);
    }
}
/* localdecomp:end func_L01_003661D8 */

/* localdecomp:start func_L01_00366240 */
#include "vu0.h"
typedef struct {
    s16 ring;
    s16 pad2;
    f32 distance;
    u8 pad8[4];
    s32 fast;
    u8 pad10[12];
    u8 *particle;
} Rope_00366240;
extern f32 suck_tube_v_scroll_speed;
extern s32 suck_bolts_clear_pending;
extern s32 suck_vortex_run_frames;
extern s32 suck_vortex_restart_pending;
extern Rope_00366240 suck_vortex_bolts[];
extern vu0_v4 D_L01_0028E390[];
__asm__(".extern D_L01_001DD784, 4");
__asm__(".extern D_L01_001DD778, 4");
__asm__(".extern D_L01_001DD774, 4");
__asm__(".extern D_L01_001DD7DC, 4");
/* Ends the suction: releases all 200 bolt particles with a velocity along and away from the
   rope, shortens their life, flags the vortex to restart from scratch and fades the tube. */
void suck_vortex_release(void *moby) {
    extern f32 vec_length(void *);
    extern void vec_set_length_00366240(void *, void *, f32);
    extern void vec_scale(s128 *, s128 *, f32);
    extern void suck_vortex_fade(void *);
    vu0_v4 along, rope_point, drift;
    s32 i;
    u8 *particle;
    f32 length;
    suck_tube_v_scroll_speed *= 0.5f;
    suck_vortex_run_frames = 0;
    suck_vortex_restart_pending = 1;
    suck_bolts_clear_pending = 1;
    for (i = 0; i < 200; i++) {
        particle = suck_vortex_bolts[i].particle;
        if (particle != 0) {
            suck_vortex_bolts[i].particle = 0;
            vec_sub_ba(&along, &D_L01_0028E390[suck_vortex_bolts[i].ring], &D_L01_0028E390[suck_vortex_bolts[i].ring + 1]);
            length = vec_length(&along);
            vec_scale((s128 *)&along, (s128 *)&along, suck_vortex_bolts[i].distance / length);
            vec_add_ba(&rope_point, &D_L01_0028E390[suck_vortex_bolts[i].ring + 1], &along);
            vec_sub_ba(&drift, particle + 0x10, &rope_point);
            vec_set_length_00366240(&drift, &drift, 0.03f);
            vec_scale((s128 *)&along, (s128 *)&along, 0.1f / length);
            vec_add_ab(particle + 0x30, &drift, &along);
            if (suck_vortex_bolts[i].fast != 0) *(s16 *)(particle + 0xA) = 10;
            else *(s16 *)(particle + 0xA) = 70;
            suck_vortex_bolts[i].fast = 0;
        }
    }
    suck_vortex_fade(moby);
}
/* localdecomp:end func_L01_00366240 */

LINKER_REMNANT("asm/levels", func_L01_003663F0);

/* localdecomp:start func_L01_00366400 */
/* The sound-slot checks: slot handles live in the player at 0x27D4-0x27DC; a handle is valid while
   its 128-byte slot (`sound_slots_base`) still names this moby as owner and is active. */
typedef int Q_00366400 __attribute__((mode(TI)));
typedef struct {
    u8 pad0[0x1224];
    s32 x1224;
    u8 pad1228[0x25C0 - 0x1228];
    u8 *x25C0;
    s32 x25C4;
    u8 pad25C8[0x27D4 - 0x25C8];
    s32 x27D4;
    s32 x27D8;
    s32 x27DC;
} RefractorHeroView;
extern RefractorHeroView hero_00366400;
extern u8 sound_slots_base[];
extern u8 *refractor_beam_receiver;
extern s32 refractor_flash_timer, refractor_last_hit_moby, refractor_last_hit_frame, refractor_power_timer, refractor_power_frame, refractor_beam_state;
extern s32 refractor_beam_sources[] __attribute__((section(".sdata")));
extern s32 refractor_beam_indices[] __attribute__((section(".sdata")));
__asm__(".extern D_L01_001E1B80_00366400, 16");
extern s32 refractor_beam_styles_00366400[] __attribute__((section(".sdata")));
extern f32 refractor_beam_power, refractor_sphere_radius, refractor_unfold_segments;
extern s32 refractor_power_source, refractor_blend_frames, refractor_unfold_delay;
extern u8 refractor_spinner_speed_00366400[] __attribute__((section(".sdata")));
extern u8 D_L01_001E1C74_00366400[] __attribute__((section(".sdata")));
extern u8 D_L01_001E1C80_00366400[] __attribute__((section(".sdata")));
extern Q_00366400 refractor_beam_start_00366400 __attribute__((section(".sdata")));
extern Q_00366400 refractor_beam_end_00366400 __attribute__((section(".sdata")));
static __inline__ u8 *slot_00366400(s32 idx) {
    return sound_slots_base + (idx << 7);
}
extern void sound_stop(s32);
#define slot_free_00366400(self, h) { \
    if ((h) != -1 && *(u8 **)(slot_00366400(h) + 0xDC) == (self) && slot_00366400(h)[0xD0] != 0) { \
        func_003A4F28(h); \
    } \
    (h) = -1; \
}
#define slot_bad_00366400(self, h) ((h) == -1 || *(u8 **)(slot_00366400(h) + 0xDC) != (self) || slot_00366400(h)[0xD0] == 0)
/* Per-frame update of what is probably the Refractor gadget: keeps its sounds playing, runs the
   unfold, active and fold states that grow and shrink its sphere, then updates the spinning
   part, muzzle, sphere, reflected beam and glow and queues the draw callback. Hero states 0x17
   to 0x1A fold it; item mode 3 or hero state 0x74 shuts it off. */
void refractor_update(u8 *moby) {
    extern void *class_vtable_get(s32, s32, s32);
    extern s32 moby_play_sound(s32, s32, void *);
    extern void moby_set_state(void *, s32, s32);
    extern s32 timer_tick(void *);
    extern void refractor_spinner_init(void *, void *, void *, void *, s32);
    extern void refractor_spinner_update(void *, void *, void *, s32, s32);
    extern void refractor_blend_update(void);
    extern void refractor_muzzle_update(void *);
    extern void refractor_sphere_update(void);
    extern void refractor_beam_update(void *);
    extern void refractor_glow_spawn(void *);
    extern void refractor_draw(void);
    extern void draw_callback_add(void *, void *);
    s32 i;

    if (hero_00366400.x1224 == 3 || hero_00366400.x25C4 == 0x74) {
        if (refractor_beam_receiver != 0) {
            void **vt = (void **)class_vtable_get(0x1860, 0, 8);
            ((void (*)(void *, void *, s32))vt[1])(refractor_beam_receiver, moby, 0);
            refractor_beam_receiver = 0;
        }
        slot_free_00366400(moby, hero_00366400.x27D4);
        slot_free_00366400(moby, hero_00366400.x27D8);
        slot_free_00366400(moby, hero_00366400.x27DC);
        return;
    }
    if (slot_bad_00366400(moby, hero_00366400.x27D4)) {
        hero_00366400.x27D4 = moby_play_sound(1, 4, moby);
    }
    switch (moby[0x20]) {
    case 0:
        {
            s32 slot;
            for (slot = 0; slot < 4; slot++) {
                refractor_beam_sources[slot] = 0;
                refractor_beam_indices[slot] = -1;
                refractor_beam_styles_00366400[slot] = 0;
            }
        }
        refractor_sphere_radius = 0.75f;
        refractor_unfold_segments = 1.0f;
        refractor_beam_power = 0.0f;
        refractor_power_source = 0;
        refractor_blend_frames = 0;
        refractor_spinner_init(moby, refractor_spinner_speed_00366400, D_L01_001E1C74_00366400, D_L01_001E1C80_00366400, 0);
        refractor_flash_timer = 0;
        refractor_beam_receiver = 0;
        refractor_last_hit_moby = 0;
        refractor_last_hit_frame = 0;
        refractor_power_timer = 0;
        refractor_power_frame = 0;
        refractor_beam_state = 0;
        refractor_beam_start_00366400 = *(Q_00366400 *)(moby + 0x10);
        refractor_beam_end_00366400 = *(Q_00366400 *)(moby + 0x10);
        refractor_unfold_delay = 12;
        moby_play_sound(0, 0, moby);
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        if (timer_tick(&refractor_unfold_delay) != 0) {
            moby_set_state(moby, 2, -1);
        } else {
            if ((u32)(hero_00366400.x25C4 - 0x17) >= 4) {
                return;
            }
            moby_set_state(moby, 5, -1);
            return;
        }
        break;
    case 2:
        if ((u32)(hero_00366400.x25C4 - 0x17) < 4) {
            moby_set_state(moby, 4, -1);
        } else {
            if (refractor_sphere_radius < 1.2000000476837158f) {
                refractor_sphere_radius += 0.03999999910593033f;
                if (1.2000000476837158f < refractor_sphere_radius) {
                    refractor_sphere_radius = 1.2000000476837158f;
                }
            }
            if (refractor_unfold_segments < 14.0f) {
                refractor_unfold_segments += 0.48000001907348633f;
                if (14.0f < refractor_unfold_segments) {
                    refractor_unfold_segments = 14.0f;
                }
            }
            if (refractor_sphere_radius == 1.2000000476837158f && refractor_unfold_segments == 14.0f) {
                moby_set_state(moby, 3, -1);
            }
        }
        break;
    case 3:
        if (refractor_beam_state == 1) {
            if (slot_bad_00366400(moby, hero_00366400.x27D8)) {
                hero_00366400.x27D8 = moby_play_sound(2, 4, moby);
            }
        } else {
            slot_free_00366400(moby, hero_00366400.x27D8);
        }
        for (i = 0; i < 4; i++) {
            if (refractor_beam_styles_00366400[i] != 0) {
                break;
            }
        }
        if (i < 4) {
            if (slot_bad_00366400(moby, hero_00366400.x27DC)) {
                hero_00366400.x27DC = moby_play_sound(3, 4, moby);
            }
        } else {
            slot_free_00366400(moby, hero_00366400.x27DC);
        }
        if ((u32)(hero_00366400.x25C4 - 0x17) < 4) {
            moby_set_state(moby, 4, -1);
            refractor_unfold_segments -= 0.8400000333786011f;
            if (refractor_unfold_segments < 1.0f) {
                refractor_unfold_segments = 1.0f;
                refractor_sphere_radius = 0.75f;
                moby_set_state(moby, 5, -1);
            }
        }
        break;
    case 4:
        refractor_unfold_segments -= 0.8400000333786011f;
        if (refractor_unfold_segments < 1.0f) {
            refractor_unfold_segments = 1.0f;
            refractor_sphere_radius = 0.75f;
            moby_set_state(moby, 5, -1);
        }
        break;
    case 5:
        slot_free_00366400(moby, hero_00366400.x27D4);
        slot_free_00366400(moby, hero_00366400.x27D8);
        slot_free_00366400(moby, hero_00366400.x27DC);
        if ((u32)(hero_00366400.x25C4 - 0x17) < 4) {
            return;
        }
        refractor_unfold_delay = 12;
        moby_set_state(moby, 1, -1);
        break;
    default:
        break;
    }
    timer_tick(&refractor_flash_timer);
    {
        s32 spin_up = refractor_beam_power > 0.0f;
        refractor_spinner_update(refractor_spinner_speed_00366400, D_L01_001E1C74_00366400, D_L01_001E1C80_00366400, 1, spin_up);
    }
    refractor_blend_update();
    refractor_muzzle_update(moby);
    refractor_sphere_update();
    refractor_beam_update(moby);
    refractor_glow_spawn(moby);
    draw_callback_add(refractor_draw, hero_00366400.x25C0);
}
/* localdecomp:end func_L01_00366400 */

/* localdecomp:start func_L01_00366BE0 */
#include "vu0.h"
extern vu0_v4 refractor_muzzle_point_00366BE0[1] __attribute__((section(".sdata")));
extern vu0_v4 refractor_muzzle_dir_00366BE0[1] __attribute__((section(".sdata")));
typedef struct { u8 pad0[0x80]; vu0_v4 v80; u8 pad1[0x25C0 - 0x90]; u8 *object; } RefractorMuzzleHeroView;
extern RefractorMuzzleHeroView hero_00366BE0;
/* Stores the muzzle point and direction from the gadget's joint 0. If that point is more than 5
   units from the hero, uses a point 1.5 along the up row of the hero's moby and that moby's
   +0xC0 row instead. */
void refractor_muzzle_update(u8 *moby) {
    extern void mat3_from_euler_vu0(void *, void *);
    extern void moby_joint_matrix(void *, s32, void *);
    extern f32 vec_distance(void *, void *);
    vu0_v4 joint_matrix[4];
    vu0_q row, negated_row, c;
    mat3_from_euler_vu0(moby + 0xC0, moby + 0xF0);
    moby_joint_matrix(moby, 0, joint_matrix);
    refractor_muzzle_point_00366BE0[0] = joint_matrix[3];
    __asm__("lqc2 %0, %1" : "=j"(row) : "m"(joint_matrix[1]));
    __asm__("vsub.xyz %0, vf0, %1" : "=j"(negated_row) : "j"(row));
    __asm__("sqc2 %1, %0" : "=m"(refractor_muzzle_dir_00366BE0[0]) : "j"(negated_row));
    if (vec_distance(refractor_muzzle_point_00366BE0, &hero_00366BE0.v80) > 5.0f) {
        vec_scale((s128 *)refractor_muzzle_point_00366BE0, (s128 *)(hero_00366BE0.object + 0xE0), 1.5f);
        vec_add_ab(refractor_muzzle_point_00366BE0, refractor_muzzle_point_00366BE0, &hero_00366BE0.v80);
        refractor_muzzle_dir_00366BE0[0] = *(vu0_v4 *)(hero_00366BE0.object + 0xC0);
    }
}
/* localdecomp:end func_L01_00366BE0 */

/* localdecomp:start func_L01_00366CD0 */
extern s128 hero_position;
extern f32 refractor_blend;
extern s128 refractor_sphere_center_00366CD0 __attribute__((section(".sdata")));
extern s128 refractor_muzzle_point __attribute__((section(".sdata")));
extern s128 refractor_muzzle_dir __attribute__((section(".sdata")));
/* Places the center of the gadget's sphere half a unit up from the hero, then pulls it toward
   the muzzle point. While the blend value is above 0 it pulls further and shifts it back against
   the muzzle direction. */
void refractor_sphere_update(void) {
    extern void gravity_up(s128 *, s128 *);
    extern void vec3_lerp(s128 *, s128 *, s128 *, f32);
    s128 up, offset;
    gravity_up(&hero_position, &up);
    vec_scale(&refractor_sphere_center_00366CD0, &up, 0.5f);
    vec_add_ab(&refractor_sphere_center_00366CD0, &refractor_sphere_center_00366CD0, &hero_position);
    if (refractor_blend > 0.0f) {
        vec3_lerp(&refractor_sphere_center_00366CD0, &refractor_sphere_center_00366CD0, &refractor_muzzle_point, refractor_blend * 0.4f + 0.4f);
        vec_scale(&offset, &refractor_muzzle_dir, refractor_blend * -0.55f);
        vec_add_ab(&refractor_sphere_center_00366CD0, &offset, &refractor_sphere_center_00366CD0);
    } else {
        vec3_lerp(&refractor_sphere_center_00366CD0, &refractor_sphere_center_00366CD0, &refractor_muzzle_point, 0.4f);
    }
}
/* localdecomp:end func_L01_00366CD0 */

/* localdecomp:start func_L01_00366DE0 */
extern s32 hero_state[];
extern s32 refractor_blend_frames;
extern f32 refractor_blend;

/* Moves a 0 to 33 frame counter up while `hero_state` is 1 and down otherwise, and stores it as a
   0 to 1 blend value. */
void refractor_blend_update(void) {
    s32 raised;
    s32 lowered;

    if (hero_state[0] == 1) {
        raised = refractor_blend_frames + 1;
        refractor_blend_frames = raised;
        if (raised >= 0x22) {
            refractor_blend_frames = 0x21;
        }
    } else {
        lowered = refractor_blend_frames - 1;
        refractor_blend_frames = lowered;
        if (lowered < 0) {
            refractor_blend_frames = 0;
        }
    }
    refractor_blend = (f32) refractor_blend_frames / 33.0f;
}
/* localdecomp:end func_L01_00366DE0 */

/* localdecomp:start func_L01_00366E48 */
extern void fill_words(void *, s32, s32);
extern void joint_layer_hook(s32, s32, void *);
/* Resets the spinning part: zeroes its speed and angle, clears its 64-byte joint modifier and
   attaches it to the moby's joint. */
void refractor_spinner_init(s32 moby, s32 *speed, s32 *angle, void *joint_mod, s32 joint) {
    *speed = 0;
    *angle = 0;
    fill_words(joint_mod, 0, 64);
    joint_layer_hook(moby, joint, joint_mod);
}
/* localdecomp:end func_L01_00366E48 */

/* localdecomp:start func_L01_00366EA8 */
/* Spins the gadget's moving part: ramps the speed up to 1 while active and otherwise settles it
   at 0.1, advances the angle and writes the rotation quaternion about axis `index` into the
   joint modifier. */
void refractor_spinner_update(f32 *speed, f32 *angle, f32 *joint_mod, s32 index, s32 active) {
    extern f32 angle_add(f32, f32);
    extern f32 fast_sin(f32);
    extern f32 fast_cos(f32);
    if (active) {
        *speed += 0.05400000512599945f;
        if (*speed > 1.0f) *speed = 1.0f;
    } else {
        if (*speed < 0.1f) {
            *speed += 0.012f;
            if (*speed > 0.1f) *speed = 0.1f;
        } else {
            *speed -= 0.007200000341981649f;
            if (*speed < 0.1f) *speed = 0.1f;
        }
    }
    *angle = angle_add(*angle, *speed * 0.37699115f);
    joint_mod[index + 4] = fast_sin(*angle * 0.5f);
    joint_mod[7] = fast_cos(*angle * 0.5f);
}
/* localdecomp:end func_L01_00366EA8 */

/* localdecomp:start func_L01_00366FC8 */
typedef struct {
    u8 pad[0x1200];
    u8 *p1200;
    u8 pad2[0x24];
    s32 mode1228;
} RefractorHeldItemView;

extern RefractorHeldItemView hero;

/* Returns 1 when the hero's item mode is 18 and the held moby exists and is not in state 1 or 5,
   which is when the gadget's sphere is in play. */
s32 refractor_is_deployed(void) {
    RefractorHeldItemView *ratchet = &hero;
    if (ratchet->mode1228 != 18 || ratchet->p1200 == 0 || ratchet->p1200[32] == 1 || ratchet->p1200[32] == 5) {
        return 0;
    }
    return 1;
}
/* localdecomp:end func_L01_00366FC8 */

/* localdecomp:start func_L01_00367018 */
extern s128 refractor_sphere_center[1] __attribute__((section(".sdata")));
extern f32 refractor_sphere_radius;
/* When the gadget is deployed, returns 1 and writes its sphere's center and radius; otherwise
   returns 0. */
s32 refractor_get_sphere(s128 *center, f32 *radius) {
    extern s32 refractor_is_deployed(void);
    if (!refractor_is_deployed()) return 0;
    *center = refractor_sphere_center[0];
    *radius = refractor_sphere_radius;
    return 1;
}
/* localdecomp:end func_L01_00367018 */

LINKER_REMNANT("asm/levels", func_L01_00367078);

/* localdecomp:start func_L01_00367080 */
#include "vu0.h"
static __inline__ void sub_00367080(s128 *d, s128 *a, s128 *b) {
    vec_sub_ba(d, a, b);
}
static __inline__ void add_00367080(s128 *d, s128 *a, s128 *b) {
    vec_add_ab(d, a, b);
}
/* Clips a beam segment against the gadget's sphere. Returns 0 if it misses; otherwise bit 0
   means the segment starts before the sphere and bit 1 that it ends beyond it, with the entry
   point in the first output and the exit point in the second (copied to the first too when only
   bit 1 is set). */
s32 refractor_clip_segment(s128 *start, s128 *end, s128 *entry_point, s128 *exit_point) {
    extern s32 refractor_get_sphere(s128 *, f32 *);
    extern void segment_closest_point(s128 *, s128 *, s128 *, s128 *);
    extern f32 vec_distance_squared_00367080(s128 *, s128 *);
    extern f32 fast_asin(f32);
    extern f32 fast_cos(f32);
    extern void vec_set_length_00367080(s128 *, s128 *, f32);
    extern f32 vec3_dot(s128 *, s128 *);
    struct { s128 plane, direction, center; f32 radius; } local;
    f32 distance, half_chord, start_along, end_along, closest_along;
    s32 sides;
    if (!refractor_get_sphere(&local.plane, &local.radius)) return 0;
    local.radius += -0.07f;
    segment_closest_point(&local.center, start, end, &local.plane);
    distance = vec_distance_squared_00367080(&local.center, &local.plane);
    if (distance > local.radius) return 0;
    half_chord = fast_cos(fast_asin(distance / local.radius)) * local.radius;
    sides = 0;
    sub_00367080(&local.direction, end, start);
    vec_set_length_00367080(&local.direction, &local.direction, 1.0f);
    start_along = vec3_dot(&local.direction, start);
    end_along = vec3_dot(&local.direction, end);
    closest_along = vec3_dot(&local.direction, &local.center);
    if (start_along < closest_along - half_chord) {
        vec_scale(entry_point, &local.direction, -half_chord);
        sides = 1;
        add_00367080(entry_point, entry_point, &local.center);
    }
    if (closest_along + half_chord < end_along) {
        vec_scale(exit_point, &local.direction, half_chord);
        add_00367080(exit_point, exit_point, &local.center);
        if ((sides ^ 1) & 1) *entry_point = *exit_point;
        sides |= 2;
    }
    return sides;
}
/* localdecomp:end func_L01_00367080 */

/* localdecomp:start func_L01_00367260 */
#include "vu0.h"
extern s32 refractor_beam_sources[] __attribute__((section(".sdata")));
extern s32 refractor_beam_indices[] __attribute__((section(".sdata")));
extern s32 refractor_beam_styles[] __attribute__((section(".sdata")));
extern vu0_v4 refractor_beam_hit_points[] __attribute__((section(".sdata")));
extern vu0_v4 refractor_beam_directions[] __attribute__((section(".sdata")));
extern s32 refractor_beam_colors[] __attribute__((section(".sdata")));
/* Adds or refreshes one of the four beams hitting the sphere, identified by source and beam
   index, with its hit point, direction, style (1 to 6) and color (-1 for the default). Style 0
   removes every beam of that source. */
void refractor_set_incoming_beam(s32 source, s32 beam_index, s32 style, vu0_v4 *start, vu0_v4 *hit_point, s32 color) {
    extern void vec_set_length_00367260(void *, void *, f32);
    s32 i;
    if (style == 0) {
        for (i = 0; i < 4; i++) {
            if (source == refractor_beam_sources[i]) refractor_beam_styles[i] = 0;
        }
        return;
    }
    for (i = 0; i < 4; i++) {
        if (source == refractor_beam_sources[i] && beam_index == refractor_beam_indices[i]) {
            refractor_beam_sources[i] = source;
            refractor_beam_indices[i] = beam_index;
            refractor_beam_styles[i] = style;
            refractor_beam_colors[i] = color;
            refractor_beam_hit_points[i] = *hit_point;
            vec_sub_ab(&refractor_beam_directions[i], hit_point, start);
            vec_set_length_00367260(&refractor_beam_directions[i], &refractor_beam_directions[i], 1.0f);
            return;
        }
    }
    for (i = 0; i < 4; i++) {
        if (refractor_beam_styles[i] == 0) {
            refractor_beam_sources[i] = source;
            refractor_beam_indices[i] = beam_index;
            refractor_beam_styles[i] = style;
            refractor_beam_colors[i] = color;
            refractor_beam_hit_points[i] = *hit_point;
            vec_sub_ab(&refractor_beam_directions[i], hit_point, start);
            vec_set_length_00367260(&refractor_beam_directions[i], &refractor_beam_directions[i], 1.0f);
            return;
        }
    }
}
/* localdecomp:end func_L01_00367260 */

/* localdecomp:start func_L01_00367430 */
extern s32 refractor_power_source;
extern s32 refractor_power_frame;
extern s32 frame_counter;
extern f32 refractor_beam_power;
extern s32 refractor_power_timer;
extern s32 level_current;
extern f32 refractor_beam_params[];
/* Lets a laser source feed the gadget so that it sends a beam back out: records the source and
   power, keeping the stronger one within a frame, for 8 frames. Power above 2 also widens the
   outgoing beam. A power of 0 or less only cancels the current source's own feed. */
void refractor_power_beam(s32 source, f32 power) {
    if (power <= 0.0f && source != refractor_power_source) return;
    if (power < refractor_beam_power && refractor_power_frame == frame_counter) return;
    refractor_power_source = source;
    refractor_power_timer = 8;
    refractor_power_frame = frame_counter;
    refractor_beam_power = power;
    if (power > 2.0f) {
        if (level_current == 16) refractor_beam_params[5] = 0.08f;
        else refractor_beam_params[5] = (power - 2.0f) * 0.05f + 0.08f;
        if (refractor_beam_params[5] > 1.0f) refractor_beam_params[5] = 1.0f;
        refractor_beam_params[6] = 0.08f / refractor_beam_params[5];
        refractor_beam_params[7] = 0.55f;
    } else {
        refractor_beam_params[5] = 0.08f;
        refractor_beam_params[7] = 0.0f;
    }
}
/* localdecomp:end func_L01_00367430 */

LINKER_REMNANT("asm/levels", func_L01_00367580);

/* localdecomp:start func_L01_00367590 */
#include "vu0.h"

extern s32 level_current;
extern s32 refractor_beam_start;
extern s32 refractor_beam_end;
extern f32 vec_distance(void *, void *);
extern void vec_set_length(void *, void *, f32);

/* Limits the outgoing beam to 40 units from its start, or 80 in level 11. */
void refractor_clamp_beam_end(void) {
    f32 max_length = 40.0f;
    f32 delta[4];

    if (level_current == 11) {
        max_length = 80.0f;
    }
    if (max_length <= vec_distance(&refractor_beam_start, &refractor_beam_end)) {
        vec_sub_ab(delta, &refractor_beam_end, &refractor_beam_start);
        vec_set_length(delta, delta, level_current == 11 ? 80.0f : 40.0f);
        vec_add_ab(&refractor_beam_end, &refractor_beam_start, delta);
    }
}
/* localdecomp:end func_L01_00367590 */

/* localdecomp:start func_L01_00367658 */
extern f32 refractor_spinner_speed;

/* Returns 1 once the spinning part has reached full speed. */
s32 refractor_spinner_at_speed(void) {
    s32 at_speed;

    at_speed = 0;
    if (!(refractor_spinner_speed < 1.0f)) {
        at_speed = 1;
    }
    return at_speed;
}
/* localdecomp:end func_L01_00367658 */

/* localdecomp:start func_L01_00367688 */
#include "vu0.h"
typedef struct { u8 p0[0x10]; s32 x10; } Obj24_00367688;
typedef struct { u8 p0[0x24]; Obj24_00367688 *p24; u8 p28[0x70]; s32 x98; } BeamTraceHeroMoby;
typedef struct { u8 pad[0x25C0]; BeamTraceHeroMoby *body_moby; } BeamTraceHeroView;
extern BeamTraceHeroView hero_00367688;
extern s32 level_current;
extern vu0_q coll_hit_point_l01_00367688;
extern void vec_scale(s128 *, s128 *, f32);
extern void segment_clip_positive_00367688(void *, void *);
extern void moby_update_bounds(void *);
extern void camera_moby_collision_disable_00367688(s32);
extern void camera_moby_collision_restore_00367688(s32);
extern s32 coll_line(void *, void *, s32, void *, s32);

/* Traces a line from `from` along `dir` for 40 units (80 in level 11), ignoring the hero's own
   collision, and writes the hit point, or the far end, to `out`. */
void refractor_trace_beam(vu0_q *from, vu0_q *dir, vu0_q *out) {
    vu0_q end;
    f32 length = 40.0f;
    if (level_current == 11) length = 80.0f;
    vec_scale((s128 *)&end, (s128 *)dir, length);
    vec_add_ab(&end, &end, from);
    segment_clip_positive_00367688(from, &end);
    hero_00367688.body_moby->x98 = 0;
    moby_update_bounds(hero_00367688.body_moby);
    camera_moby_collision_disable_00367688(0);
    if (coll_line(from, &end, 0, 0, 0)) *out = coll_hit_point_l01_00367688;
    else *out = end;
    hero_00367688.body_moby->x98 = hero_00367688.body_moby->p24->x10;
    moby_update_bounds(hero_00367688.body_moby);
    camera_moby_collision_restore_00367688(0);
}
/* localdecomp:end func_L01_00367688 */

/* localdecomp:start func_L01_00367780 */
extern f32 refractor_beam_params_00367780[];
extern s32 refractor_power_timer_00367780;
extern s32 refractor_power_source_00367780;
extern f32 refractor_beam_power_00367780;
extern s32 frame_counter_00367780;
#include "vu0.h"
typedef struct BeamHitMoby {
    u8 pad0[0x24];
    struct { u8 pad[0x46]; u8 x46; } *p24;
    u8 pad28[0x34 - 0x28];
    u16 flags34;
    u8 pad36[0x68 - 0x36];
    s32 *p68;
    u8 pad6C[0xAA - 0x6C];
    s16 oclass;
    u8 padAC[0xB8 - 0xAC];
    struct BeamHitMoby *pB8;
    u8 padBC[0x100 - 0xBC];
} BeamHitMoby;
typedef struct {
    u8 pad[0x25C0];
    struct BeamUpdateHeroMoby *p25C0;
    s32 x25C4;
} BeamUpdateHeroView;
typedef struct BeamUpdateHeroMoby {
    u8 pad0[0x24];
    struct { u8 pad[0x10]; s32 x10; } *p24;
    u8 pad28[0x98 - 0x28];
    s32 x98;
} BeamUpdateHeroMoby;
typedef struct {
    void (*f0)(void *, void *);
    void (*f4)(void *, void *, s32);
} BeamReceiverOps;
typedef struct {
    BeamHitMoby *(*f0)(void *, void *);
    s32 (*f4)(void *, void *, void *);
} BeamSourceOps;
typedef struct {
    u8 pad0[0x18];
    BeamHitMoby *m18;
    u8 pad1C[4];
    vu0_v4 v20;
} BeamCollHit;
typedef struct {
    u8 pad0[0x18];
    BeamHitMoby *m18;
    s16 x1C;
} BeamDamageRecord;
typedef struct {
    s128 v;
    u8 pad10[8];
    u8 x18;
    s16 x1A;
    u8 pad1C[0x14];
} BeamDamageInfo;
extern BeamHitMoby *refractor_beam_receiver_00367780;
extern vu0_v4 refractor_muzzle_point_00367780[1] __attribute__((section(".sdata")));
typedef struct {
    vu0_v4 pos;
    vu0_v4 v;
    s32 state;
    s32 timer;
} RefractorBeam;
extern RefractorBeam refractor_beam_start_00367780 __attribute__((section(".sdata")));
extern vu0_v4 refractor_muzzle_dir_00367780[1] __attribute__((section(".sdata")));
extern u8 camera_position_00367780[];
extern BeamCollHit coll_result;
extern BeamHitMoby *moby_array;
extern BeamHitMoby *refractor_last_hit_moby_00367780;
extern s32 refractor_last_hit_frame_00367780;
extern u8 annihilation_alt_scale_flag[];
extern f32 challenge_health_scales[];
extern f32 challenge_health_scale_alt;
extern BeamReceiverOps *class_vtable_get_00367780(s32, s32, s32);
extern BeamSourceOps *class_vtable_get_kind0(s32, s32);
extern void refractor_trace_beam_00367780(void *, void *, void *);
extern void vec_set_length(void *, void *, f32);
extern void segment_clip_positive_00367780(void *, void *);
extern void moby_update_bounds(void *);
extern void camera_moby_collision_disable_00367780(s32);
extern void camera_moby_collision_restore_00367780(s32);
extern void refractor_clamp_beam_end_00367780(void);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern s32 challenge_mode_active(void);
extern void vec3_cross(void *, void *, void *);
extern f32 rand_range_signed_00367780(f32, f32);
extern void damage_info_fill(void *, void *, s32, f32, void *);
extern s32 ball_damage(void *, s32, f32, s32, void *);
extern s32 moby_is_class_500_to_540(void *);
extern BeamDamageRecord *moby_damage_record(void *);
extern s32 class_sound_play(s32, s32, void *, s32);
extern s32 timer_tick(void *);

/* Per-frame update of the outgoing beam. While powered and spun up, traces it, clamps it and
   acts on what it hits: hands it on to receiving objects, or damages the moby and sometimes
   plays a sound. Once power stops, keeps the beam end updated in a second state, and clears the
   power after its timer runs out. */
void refractor_beam_update(BeamHitMoby *moby) {
    BeamHitMoby *hit_moby;
    BeamHitMoby *new_target;
    BeamSourceOps *source_iface;
    BeamReceiverOps *target_iface;
    vu0_v4 tmp;
    s32 i;

    if (refractor_beam_receiver_00367780 != 0) {
        class_vtable_get_00367780(0x1860, 0, 8)->f4(refractor_beam_receiver_00367780, moby, 0);
        refractor_beam_receiver_00367780 = 0;
    }
    if (refractor_beam_power_00367780 > 0.0f && func_L01_00367658_00367780()) {
        refractor_beam_start_00367780.pos = refractor_muzzle_point_00367780[0];
        if (((BeamUpdateHeroView *)&hero)->x25C4 == 1) {
            refractor_trace_beam_00367780(camera_position_00367780, camera_position_00367780 + 0x20, &refractor_beam_start_00367780.v);
            vec_sub_ba(&tmp, &refractor_beam_start_00367780.v, &refractor_beam_start_00367780.pos);
            vec_set_length(&tmp, &tmp, 1.0f);
            vec_add_ab(&refractor_beam_start_00367780.v, &refractor_beam_start_00367780.v, &tmp);
        } else {
            vec_set_length(&refractor_beam_start_00367780.v, refractor_muzzle_dir_00367780, level_current == 11 ? 80.0f : 40.0f);
            vec_add_ab(&refractor_beam_start_00367780.v, &refractor_beam_start_00367780.v, &refractor_beam_start_00367780.pos);
        }
        segment_clip_positive_00367780(&refractor_beam_start_00367780.pos, &refractor_beam_start_00367780.v);
        ((BeamUpdateHeroView *)&hero)->p25C0->x98 = 0;
        moby_update_bounds(((BeamUpdateHeroView *)&hero)->p25C0);
        camera_moby_collision_disable_00367780(0);
        refractor_clamp_beam_end_00367780();
        if (coll_line(&refractor_beam_start_00367780.pos, &refractor_beam_start_00367780.v, 0, ((BeamUpdateHeroView *)&hero)->p25C0, 0)) {
            vu0_v4 *hit_point = &coll_result.v20;
            refractor_beam_start_00367780.v = *hit_point;
            if (coll_result.m18 != 0) {
                if (coll_result.m18->oclass == 0x1751) {
                    BeamHitMoby *parent = (BeamHitMoby *)coll_result.m18->p68[0x12C / 4];
                    if (parent != 0) coll_result.m18 = parent;
                }
                if (coll_result.m18->oclass == 0x1BA8) {
                    i = coll_result.m18->p68[0];
                    if (i != -1) coll_result.m18 = &moby_array[i];
                }
                if (coll_result.m18->oclass == 0x1860 && refractor_power_source_00367780 != 0
                    && ((BeamHitMoby *)refractor_power_source_00367780)->oclass == 0x11C1) {
                    source_iface = class_vtable_get_kind0(0x11C1, 8);
                    new_target = source_iface->f0((void *)refractor_power_source_00367780, coll_result.m18);
                    if (new_target != 0) {
                        target_iface = (BeamReceiverOps *)class_vtable_get_kind0(0x1860, 8);
                        target_iface->f0(new_target, &tmp);
                        if (source_iface->f4(&refractor_beam_start_00367780.pos, &tmp, &tmp)) {
                            refractor_beam_start_00367780.v = tmp;
                            target_iface->f0(new_target, &refractor_beam_start_00367780.v);
                            refractor_beam_receiver_00367780 = new_target;
                            if (new_target->pB8 != 0 && new_target->pB8->oclass == 0x1751) {
                                class_vtable_get_00367780(0x1860, 0, 8)->f4(new_target, moby, 1);
                            }
                        }
                    }
                } else {
                    vu0_v4 push;
                    vu0_v4 damage_center;
                    BeamDamageInfo hit_info;
                    BeamDamageRecord *damage_record;
                    f32 damage;
                    s32 play_sound;

                    hit_moby = coll_result.m18;
                    if (hit_moby->oclass != 0x185F && hit_moby->oclass != 0x1B92 && (hit_moby->flags34 & 0x4000)) {
                        vec_scale((s128 *)&damage_center, (s128 *)refractor_muzzle_dir_00367780, refractor_beam_params_00367780[5] * 0.5f);
                        vec_add_ab(&damage_center, &damage_center, &refractor_beam_start_00367780.v);
                        if (challenge_mode_active()) {
                            if (level_current != 7 || annihilation_alt_scale_flag[0] == 0) {
                                damage = refractor_beam_power_00367780 * challenge_health_scales[level_current];
                            } else {
                                damage = refractor_beam_power_00367780 * challenge_health_scale_alt;
                            }
                        } else {
                            damage = refractor_beam_power_00367780;
                        }
                        play_sound = 1;
                        qzero(&tmp);
                        tmp.z = 1.0f;
                        vec3_cross(&push, refractor_muzzle_dir_00367780, &tmp);
                        vec_scale((s128 *)&push, (s128 *)&push, rand_range_signed_00367780(0.15f, 0.3f));
                        damage_info_fill(&hit_info, moby, 0x210000, damage, &push);
                        hit_info.x18 = 9;
                        hit_info.x1A = moby->oclass;
                        ball_damage(&damage_center, 0, refractor_beam_params_00367780[5] * 1.2f, 0, &hit_info);
                        if (class_vtable_get_kind0(0x11C1, 8) == 0) {
                            play_sound = 0;
                        } else if (moby_is_class_500_to_540(hit_moby) || (hit_moby->p24 != 0 && hit_moby->p24->x46 == 0x16)
                                   || (damage_record = moby_damage_record(hit_moby)) == 0) {
                            if (hit_moby == refractor_last_hit_moby_00367780 && frame_counter_00367780 - refractor_last_hit_frame_00367780 <= 0x31) play_sound = 0;
                        } else if (damage_record->m18 == moby && damage_record->x1C <= 0x30) {
                            play_sound = 0;
                        }
                        if (play_sound) {
                            refractor_last_hit_moby_00367780 = hit_moby;
                            refractor_last_hit_frame_00367780 = frame_counter_00367780;
                            class_sound_play(2, 0, moby, 0x1937);
                        }
                    }
                }
            }
        }
        ((BeamUpdateHeroView *)&hero)->p25C0->x98 = ((BeamUpdateHeroView *)&hero)->p25C0->p24->x10;
        moby_update_bounds(((BeamUpdateHeroView *)&hero)->p25C0);
        camera_moby_collision_restore_00367780(0);
        if (refractor_beam_start_00367780.state != 1) {
            if (refractor_beam_start_00367780.state == 2) refractor_beam_start_00367780.timer = 0;
            else refractor_beam_start_00367780.timer = frame_counter_00367780;
            refractor_beam_start_00367780.state = 1;
        }
    } else if (refractor_beam_start_00367780.state != 0) {
        refractor_beam_start_00367780.pos = refractor_muzzle_point_00367780[0];
        vec_set_length(&refractor_beam_start_00367780.v, refractor_muzzle_dir_00367780, level_current == 11 ? 80.0f : 40.0f);
        vec_add_ab(&refractor_beam_start_00367780.v, &refractor_beam_start_00367780.v, &refractor_beam_start_00367780.pos);
        segment_clip_positive_00367780(&refractor_beam_start_00367780.pos, &refractor_beam_start_00367780.v);
        refractor_clamp_beam_end_00367780();
        if (coll_line(&refractor_beam_start_00367780.pos, &refractor_beam_start_00367780.v, 0, ((BeamUpdateHeroView *)&hero)->p25C0, 0)) {
            vu0_v4 *hit_point = &coll_result.v20;
            refractor_beam_start_00367780.v = *hit_point;
        }
        if (refractor_beam_start_00367780.state == 1) {
            refractor_beam_start_00367780.state = 2;
            refractor_beam_start_00367780.timer = frame_counter_00367780;
        }
    }
    if (timer_tick(&refractor_power_timer_00367780)) refractor_beam_power_00367780 = 0.0f;
    refractor_power_source_00367780 = 0;
}
/* localdecomp:end func_L01_00367780 */

/* localdecomp:start func_L01_00367EE0 */
extern s32 refractor_beam_state;
extern f32 refractor_blend;
extern f32 refractor_spinner_speed;
extern f32 refractor_unfold_segments;
extern f32 refractor_beam_power;
/* Spawns this frame's glow sprites at the gadget's muzzle: flares that grow as the part spins
   up, a second set in front while the blend value is above 0, and a colored flare while the
   sphere is out, purple when powered. */
void refractor_glow_spawn(void *moby) {
 extern void moby_joint_point_local(void *,s32,S_38C110v *);
 extern void vec_scale(s128 *,s128 *,f32);
 extern f32 rand_range(f32,f32);
 extern s32 colour_lerp(s32,s32,f32);
 extern void particle_spawn_on_moby(void *,void *,u32,s32,s32,f32,f32,s32,s32,s32,f32,s32,s32);
 S_38C110v muzzle;
 S_38C110v front_point;
 s32 color;
 s32 mode;
 moby_joint_point_local(moby,0,&muzzle);
 muzzle.y-=0.2f;
 mode=refractor_beam_state;
 if(mode==1) {
  f32 spin_speed=refractor_spinner_speed;
  if(refractor_blend>0.0f) {
   vec_scale((s128 *)&front_point,&refractor_muzzle_dir,0.75f);
   __asm__("lqc2 $vf1,%1\n\tlqc2 $vf2,%2\n\tvadd.xyz $vf1,$vf1,$vf2\n\tsqc2 $vf1,%0" : "=m"(*(S_38C110v *)&front_point) : "m"(*(S_38C110v *)&front_point),"i"(&refractor_muzzle_point) : "vf1","vf2","memory");
   spin_speed=refractor_spinner_speed;
  }
  if(spin_speed<1.0f) {
   s32 mask=0xFFFFFF;
   color=((s32)(spin_speed*64.0f)<<24)+0xFF2020;
   if(refractor_blend<1.0f)
    particle_spawn_on_moby(&muzzle,moby,color,-1,1,rand_range(1.0f,1.0375f)*0.5625f*210000.0f,0.5f,2,5,-1,1.0f,mode,0);
   if(refractor_blend>0.0f) {
    color=(color & mask)+((s32)((f32)(s32)((u32)color>>24)*refractor_blend)<<24);
    particle_spawn_on_moby(&front_point,0,color,-1,1,rand_range(1.0f,1.0375f)*1.125f*210000.0f,0.0f,2,0,-1,1.0f,mode,0);
   }
  } else {
   if(refractor_blend<1.0f)
    particle_spawn_on_moby(&muzzle,moby,0x60FF2020,-1,1,rand_range(1.0f,1.0375f)*0.5625f*210000.0f,0.5f,2,5,-1,1.0f,mode,0);
   if(refractor_blend>0.0f) {
    color=((s32)(refractor_blend*96.0f)<<24)+0xFF2020;
    particle_spawn_on_moby(&front_point,0,color,-1,1,rand_range(1.0f,1.0375f)*1.125f*210000.0f,0.0f,2,0,-1,1.0f,mode,0);
   }
   if(refractor_blend<1.0f)
    particle_spawn_on_moby(&muzzle,moby,0x50FF4050,-1,0,rand_range(1.0f,1.0375f)*0.5625f*210000.0f,0.5f,2,5,-1,1.0f,0,0);
   if(refractor_blend>0.0f) {
    color=((s32)(refractor_blend*80.0f)<<24)+0xFF4050;
    particle_spawn_on_moby(&front_point,0,color,-1,0,rand_range(1.0f,1.0375f)*1.8f*210000.0f,0.0f,2,0,-1,1.0f,mode,0);
   }
  }
 }
 if(refractor_unfold_segments>1.0f) {
  color=0x28FF2020;
  if(refractor_beam_power>0.0f) color=0x38D020FF;
  if(refractor_unfold_segments<14.0f) color=colour_lerp(color&-16777216,color,refractor_unfold_segments/14.0f);
  muzzle.y-=0.3f;
  particle_spawn_on_moby(&muzzle,moby,color,-1,1,(rand_range(1.0f,1.0375f)+refractor_blend*0.25f)*0.61875f*210000.0f,0.0f,2,0,-1,1.0f,1,0);
 }
}
/* localdecomp:end func_L01_00367EE0 */

/* localdecomp:start func_L01_00368478 */
#include "vu0.h"
extern s32 frame_counter;
extern f32 refractor_sphere_radius;
/* Draws one laser beam from the record's origin to its target as two counter-rotating ribbons,
   with a color pulsing between its two colors and a scrolling texture. */
void refractor_beam_ribbons_draw(u8 *beam) {
    extern f32 fast_fmod(f32,f32);
    extern f32 fast_sin(f32);
    extern s32 colour_lerp(s32,s32,f32);
    extern f32 vec_length_xy(void *);
    extern f32 fast_atan2(f32,f32);
    extern f32 angle_wrap_front(f32);
    extern void fx_ring_fan(void *,s32,f32,s32,s32,s32);
    S_38C110v angles, delta;
    s128 ribbon_matrix[4], beam_basis[4], roll_matrix[4];
    s32 color;
    f32 scroll, roll;
    color=colour_lerp(*(s32 *)(beam+8),*(s32 *)(beam+12),
          (fast_sin(fast_fmod((f32)frame_counter,112.83333587646484f)/112.83333587646484f*6.2831855f)+1.0f)*0.5f);
    scroll=fast_fmod((f32)frame_counter,(*(f32 *)(beam+4)*60.0f*5.0f+2.0f)/6.0f)/
             ((*(f32 *)(beam+4)*60.0f*5.0f+2.0f)/6.0f);
    roll=fast_fmod((f32)frame_counter,(*(f32 *)(beam+4)*60.0f*10.0f*5.0f+2.0f)/6.0f)/
          ((*(f32 *)(beam+4)*60.0f*10.0f*5.0f+2.0f)/6.0f)*6.2831855f;
    vec_sub_ba(&delta, (S_38C110v *)(beam+0x30), (S_38C110v *)(beam+0x20));
    angles.x=0.0f;
    angles.y=-fast_atan2(vec_length_xy(&delta),delta.z)+1.5707964f;
    angles.z=fast_atan2(delta.x,delta.y);
    angles.w=1.0f;
    matrix_from_angles(beam_basis,&angles);
    qzero(&angles);
    angles.z=angle_wrap_front(roll);
    matrix_from_angles(roll_matrix,&angles);
    mat4_multiply(ribbon_matrix,beam_basis,roll_matrix);
    ribbon_matrix[3]=*(s128 *)(beam+0x20);
    vec_scale(&ribbon_matrix[0],&ribbon_matrix[0],refractor_sphere_radius);
    vec_scale(&ribbon_matrix[1],&ribbon_matrix[1],refractor_sphere_radius);
    vec_scale(&ribbon_matrix[2],&ribbon_matrix[2],refractor_sphere_radius);
    fx_ring_fan(ribbon_matrix,*(s32 *)beam,scroll,color,*(s32 *)(beam+0x10),1);
    scroll+=0.5f;
    angles.z=angle_wrap_front(-roll);
    matrix_from_angles(roll_matrix,&angles);
    mat4_multiply(ribbon_matrix,beam_basis,roll_matrix);
    ribbon_matrix[3]=*(s128 *)(beam+0x20);
    vec_scale(&ribbon_matrix[0],&ribbon_matrix[0],refractor_sphere_radius);
    vec_scale(&ribbon_matrix[1],&ribbon_matrix[1],refractor_sphere_radius);
    vec_scale(&ribbon_matrix[2],&ribbon_matrix[2],refractor_sphere_radius);
    fx_ring_fan(ribbon_matrix,*(s32 *)beam,scroll,color,*(s32 *)(beam+0x10),1);
}
/* localdecomp:end func_L01_00368478 */

/* localdecomp:start func_L01_003687C8 */
#include "vu0.h"
typedef struct {
    s32 mode;
    f32 width;
    u32 color0, color1;
    s32 count;
    u8 pad[12];
    vu0_v4 origin, target;
} RefractorBeamRibbon;
extern s32 refractor_beam_styles_003687C8[] __attribute__((section(".sdata")));
extern s32 refractor_beam_colors_003687C8[] __attribute__((section(".sdata")));
extern vu0_v4 refractor_beam_hit_points_003687C8[] __attribute__((section(".sdata")));
extern vu0_v4 refractor_beam_directions_003687C8[] __attribute__((section(".sdata")));
extern f32 refractor_sphere_radius_003687C8;
extern f32 refractor_blend;
__asm__(".extern D_L01_001E1C28_003687C8, 4");
/* Draws the beams hitting the sphere. Styles 1 to 3 are blue by default and 4 to 6 pink; styles
   2 and 5 add a second ribbon to the point mirrored past the closest approach to the center, and
   styles 3 and 6 draw only that thinner ribbon, to the hit point. */
void refractor_incoming_beams_draw(s32 unused, vu0_v4 *center) {
    extern s32 colour_lerp(s32, s32, f32);
    extern void refractor_beam_ribbons_draw_003687C8(RefractorBeamRibbon *);
    extern void vec_scale(s128 *, s128 *, f32);
    extern void segment_closest_point_003687C8(vu0_v4 *, vu0_v4 *, vu0_v4 *, vu0_v4 *);
    vu0_v4 ahead, closest, past;
    RefractorBeamRibbon beam;
    s32 i;
    s32 *styles = refractor_beam_styles_003687C8;
    s32 *colors = refractor_beam_colors_003687C8;
    beam.origin = *center;
    for (i = 0; i < 4; i++) {
        if (styles[i] == 0) continue;
        switch (styles[i]) {
        case 1: case 2: case 3:
            beam.mode = 23;
            beam.width = 0.25f;
            if (colors[i] != -1) {
                beam.color0 = colors[i];
                beam.color1 = colour_lerp(colors[i] & 0xFFFFFF, 0, 0.25f) + (colors[i] & 0xFF000000);
            } else {
                beam.color0 = 0x306020FF;
                beam.color1 = 0x304820E0;
            }
            if (refractor_blend > 0.0f) {
                beam.color0 -= (s32)(refractor_blend * 16.0f) << 24;
                beam.color1 = (beam.color1 & 0xFFFFFF) + (beam.color0 & 0xFF000000);
            }
            beam.count = 6;
            break;
        case 4: case 5: case 6:
            beam.mode = 47;
            beam.width = 0.3f;
            if (colors[i] != -1) {
                beam.color0 = colors[i];
                beam.color1 = colour_lerp(colors[i] & 0xFFFFFF, 0, 0.25f) + (colors[i] & 0xFF000000);
            } else {
                beam.color0 = 0x68F02060;
                beam.color1 = 0x68802040;
            }
            if (refractor_blend > 0.0f) {
                beam.color0 -= (s32)(refractor_blend * 32.0f) << 24;
                beam.color1 = (beam.color1 & 0xFFFFFF) + (beam.color0 & 0xFF000000);
            }
            beam.count = 4;
            break;
        }
        beam.target = refractor_beam_hit_points_003687C8[i];
        if (styles[i] != 3 && styles[i] != 6) {
            refractor_beam_ribbons_draw_003687C8(&beam);
        }
        switch (styles[i]) {
        case 2: case 3:
            beam.count -= 3;
            break;
        case 5: case 6:
            beam.count -= 1;
            break;
        default:
            continue;
        }
        if (styles[i] != 3 && styles[i] != 6) {
            vu0_v4 *hit_point = &refractor_beam_hit_points_003687C8[i];
            vec_scale((s128 *)&ahead, (s128 *)&refractor_beam_directions_003687C8[i], refractor_sphere_radius_003687C8);
            vec_add_ba(&ahead, &ahead, hit_point);
            segment_closest_point_003687C8(&closest, hit_point, &ahead, center);
            vec_sub_ab(&past, &closest, hit_point);
            vec_add_ab(&beam.target, &closest, &past);
        }
        beam.color0 += 0x20000000;
        beam.width = -beam.width;
        beam.color1 += 0x20000000;
        refractor_beam_ribbons_draw_003687C8(&beam);
    }
}
/* localdecomp:end func_L01_003687C8 */

/* localdecomp:start func_L01_00368B30 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_368B30;
typedef struct {
    V4_368B30 pos[4];
    u32 rgba[4];
    f32 uv[4][2];
    unsigned long count;
    unsigned long tex;
    unsigned long tex0;
    unsigned long alpha;
} RefractorFlashQuad;
typedef struct { u8 pad0[0x150]; s16 x150; s16 x152; } FlashScreenSize;
extern s128 hero_position;
extern FlashScreenSize screen_state;
extern s32 frame_counter;
extern f32 refractor_sphere_radius_00368B30;
extern V4_368B30 refractor_muzzle_point_00368B30 __attribute__((section(".sdata")));
extern V4_368B30 refractor_muzzle_dir_00368B30 __attribute__((section(".sdata")));
extern f32 refractor_blend;
extern f32 refractor_unfold_segments;
extern s32 refractor_flash_timer;
extern s32 refractor_beam_start;
extern s32 refractor_beam_end;
extern s32 refractor_beam_state;
extern f32 refractor_beam_params[];
extern V4_368B30 camera_transform_00368B30;

/* Draw callback of the gadget: the pulsing sphere, a second inner shape while unfolded, the
   glows at the end of the outgoing beam, the incoming beams, a screen flash and a flare quad at
   the muzzle while a countdown runs. */
void refractor_draw(u8 *moby) {
    extern void gravity_up(void *, void *);
    extern f32 fast_fmod(f32, f32);
    extern f32 fast_sin(f32);
    extern s32 colour_lerp(s32, s32, f32);
    extern void vec3_cross(void *, void *, void *);
    extern void vec_set_length(void *, void *, f32);
    extern void vec_scale(s128 *, s128 *, f32);
    extern void fx_ring_fan(void *, s32, f32, s32, s32, s32);
    extern void fx_beam_rings(void *, void *);
    extern void packet_set_gs_register_00368B30(s32, unsigned long);
    extern f32 rand_angle(void);
    extern void fx_billboard(void *, s32, u32, s32, f32, f32, f32);
    extern void fx_screen_rect(s32, s32, s32, s32, long);
    extern void gravity_direction(void *, void *, s32);
    extern void fx_quad_setup(void *, s32, s32, s32);
    extern void fx_quad_draw(void *, s32, s32);
    V4_368B30 up;
    V4_368B30 sphere_matrix[4];
    V4_368B30 b;
    V4_368B30 flare_pos;
    RefractorFlashQuad quad;
    V4_368B30 from_camera;
    V4_368B30 e;
    V4_368B30 quad_center;
    V4_368B30 side;
    V4_368B30 quad_up;
    V4_368B30 k;
    f32 pulse;
    f32 phase;
    f32 flare_alpha;
    s32 color;
    s32 segments;
    s32 color_a;
    s32 color_b;

    gravity_up(&hero_position, &up);
    segments = refractor_unfold_segments;
    pulse = fast_fmod((f32)frame_counter, 150.33333f) / 150.33333f;
    pulse = (fast_sin(pulse * 6.2831855f) + 1.0f) * 0.5f;
    color = colour_lerp(0x38B43264, 0x38801028, pulse);
    phase = fast_fmod((f32)frame_counter, 19.083334f) / 19.083334f;
    if (refractor_blend > 0.0f) {
        color -= (s32)(refractor_blend * 24.0f) << 24;
    }
    sphere_matrix[2] = refractor_muzzle_dir_00368B30;
    vec3_cross(&sphere_matrix[1], &up, &refractor_muzzle_dir_00368B30);
    vec_set_length(&sphere_matrix[1], &sphere_matrix[1], 1.0f);
    vec3_cross(&sphere_matrix[0], &refractor_muzzle_dir_00368B30, &sphere_matrix[1]);
    sphere_matrix[3] = *(V4_368B30 *)refractor_sphere_center;
    vec_scale(&sphere_matrix[0], &sphere_matrix[0], refractor_sphere_radius_00368B30);
    vec_scale(&sphere_matrix[1], &sphere_matrix[1], refractor_sphere_radius_00368B30);
    vec_scale(&sphere_matrix[2], &sphere_matrix[2], refractor_sphere_radius_00368B30);
    fx_ring_fan(&sphere_matrix[0], 0x30, phase, color, segments, 1);
    if (moby[0x20] != 4) {
        color_a = 0xB43264;
        color_b = 0x801028;
        if (refractor_blend > 0.0f) {
            color = (0x7F - (s32)(refractor_blend * 32.0f)) << 24;
            color_a = color + color_a;
            color_b = color + color_b;
        } else {
            color_a = 0x7FB43264;
            color_b = 0x7F801028;
        }
        color = colour_lerp(color_a, color_b, pulse);
        phase = fast_fmod((f32)frame_counter, 14.333333f) / 14.333333f;
        vec_neg(&sphere_matrix[2], &sphere_matrix[2]);
        vec_neg(&sphere_matrix[1], &sphere_matrix[1]);
        vec_scale(&sphere_matrix[3], &refractor_muzzle_dir_00368B30, 0.7f);
        vec_add_ab(&sphere_matrix[3], &sphere_matrix[3], &refractor_muzzle_point_00368B30);
        vec_set_length(&sphere_matrix[0], &sphere_matrix[0], 0.5f);
        vec_set_length(&sphere_matrix[1], &sphere_matrix[1], 0.5f);
        vec_set_length(&sphere_matrix[2], &sphere_matrix[2], 0.5f);
        fx_ring_fan(&sphere_matrix[0], 0x30, phase, color, 4, 1);
    }
    fx_beam_rings(&refractor_beam_start, refractor_beam_params);
    if (refractor_beam_state == 1) {
        packet_set_gs_register_00368B30(0x47, 0x53001);
        fx_billboard(&refractor_beam_end, 0x39, 0xFFFF2040, 1, 2.0f * refractor_beam_params[5], refractor_beam_params[5], rand_angle());
        fx_billboard(&refractor_beam_end, 0x39, 0x4FFF2040, 1, refractor_beam_params[5] * 2.5f, refractor_beam_params[5], rand_angle());
        fx_billboard(&refractor_beam_end, 0x31, 0x60FF4060, 1, refractor_beam_params[5] * 3.0f, refractor_beam_params[5], rand_angle());
    }
    refractor_incoming_beams_draw((s32)moby, (vu0_v4 *)refractor_sphere_center);
    if (refractor_flash_timer != 0) {
        if (refractor_flash_timer >= 0x1D) {
            packet_set_gs_register_00368B30(0x42, 0x48);
            fx_screen_rect(0, screen_state.x152, 0, screen_state.x150, (s32)0x80808080);
        }
        vec_scale(&flare_pos, &refractor_muzzle_dir_00368B30, 0.75f);
        vec_add_ab(&flare_pos, &flare_pos, &refractor_muzzle_point_00368B30);
        gravity_direction(&flare_pos, &b, 1);
        flare_alpha = (f32)refractor_flash_timer / 30.0f;
        fx_quad_setup(&quad, 0xB, 4, 0x80);
        quad.uv[0][0] = 0.0f;
        quad.uv[0][1] = 0.0f;
        quad.uv[1][0] = 0.0f;
        quad.uv[1][1] = 1.0f;
        quad.uv[2][0] = 1.0f;
        quad.uv[2][1] = 0.0f;
        quad.uv[3][0] = 1.0f;
        quad.uv[3][1] = 1.0f;
        quad.rgba[0] = quad.rgba[1] = quad.rgba[2] = quad.rgba[3] = ((s32)(flare_alpha * 255.0f) << 24) | 0xFFFFFF;
        vec_sub_ba(&from_camera, &flare_pos, &camera_transform_00368B30);
        vec_set_length(&e, &from_camera, 0.1f);
        vec_add_ba(&quad_center, &camera_transform_00368B30, &e);
        vec3_cross(&side, &from_camera, &b);
        vec_set_length(&side, &side, 0.08f);
        vec3_cross(&quad_up, &side, &from_camera);
        vec_set_length(&quad_up, &quad_up, 0.08f);
        vec_add_ba(&k, &quad_center, &quad_up);
        vec_add_ab(&quad.pos[0], &k, &side);
        vec_sub_ab(&quad.pos[1], &k, &side);
        vec_sub_ab(&k, &quad_center, &quad_up);
        vec_add_ba(&quad.pos[2], &k, &side);
        vec_sub_ab(&quad.pos[3], &k, &side);
        fx_quad_draw(&quad, 0, 0);
    }
}
/* localdecomp:end func_L01_00368B30 */

LINKER_REMNANT("asm/levels", func_L01_003691D0);

/* localdecomp:start func_L01_003691D8 */
typedef struct { u8 pad0[0x24]; f32 scale; } RedGlowClass;
typedef struct {
 u8 pad0[0x10]; s128 pos; u8 state; u8 pad21[3]; RedGlowClass *cls;
 u8 pad28[4]; f32 scale; u8 pad30[4]; u16 flags;
 u8 pad36[0x62]; s32 data; u8 pad9C[0x24]; s128 rot[3]; f32 angles[4];
} RedGlowMoby;
extern s128 camera_transform[];
/* Update of a red glowing object. In state 1 it turns and queues its glow while within 40 units
   of view; state 2 sets off an explosion if near, hides and disables the moby and moves to state
   3. */
void red_glow_update(RedGlowMoby *moby) {
 extern void red_glow_draw_003691D8(void *);
 extern s32 sphere_frustum_classify(void *,f32);
 extern f32 angle_add(f32,f32);
 extern void mat3_from_euler_vu0(void *,void *);
 extern void draw_callback_add_003691D8(void *,void *);
 extern f32 vec_distance_squared(void *,void *);
 extern void moby_sounds_stop(void *,s32);
 extern void explosion_spawn(void *,s32,s32,s32,s32,s32,s32,s32,f32,f32,f32,f32,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32);
 S_38C110v bounds;
 if(moby->flags & 0x80) return;
 switch(moby->state) {
 case 3: break;
 case 1:
  *(s128 *)&bounds=moby->pos;
  bounds.w=moby->scale/moby->cls->scale/1.5f*1.4f;
  if(sphere_frustum_classify(&bounds,40.0f)==-1) return;
  moby->angles[2]=angle_add(moby->angles[2],0.03141593f);
  mat3_from_euler_vu0(moby->rot,moby->angles);
  draw_callback_add_003691D8(red_glow_draw_003691D8,moby);
  break;
 case 2:
  if(vec_distance_squared(camera_transform,&moby->pos)<1600.0f) {
   explosion_spawn(&moby->pos,0,25,20,20,20,0,0,0.2f,0.0f,0.0f,2.0f,
    1,1,1,0,0,1,0,0,0xF78E38,0xF76300,0xFF7F40,0xFF2000,0xFF8F00,0xFF6430,0x7FFFA060,0x28FF0000,0xFF6430,0);
  }
  moby->data=0;
  moby->state=3;
  moby->flags=(moby->flags|0x41)&0xEFFF;
  moby_sounds_stop(moby,1);
  break;
 }
}
/* localdecomp:end func_L01_003691D8 */

LINKER_REMNANT("asm/levels", func_L01_003693E8);

/* localdecomp:start func_L01_003693F8 */
#include "vu0.h"
/* Draw callback for that object: three red glows at its position, fading out between 32 and 40
   units, plus particles that start around it and drift inward. */
void red_glow_draw(RedGlowMoby *moby) {
    extern f32 vec_distance_squared(void *, void *);
    extern s32 colour_lerp(s32, s32, f32);
    extern f32 rand_angle(void);
    extern f32 rand_range(f32, f32);
    extern s32 rand_int(s32, s32);
    extern void fx_billboard(void *, s32, u32, s32, f32, f32, f32);
    extern f32 rand_range_signed(f32, f32);
    extern void rand_direction(void *, f32, f32);
    extern void vec_set_length(void *, void *, f32);
    extern void particle_spawn_sprite(void *, void *, s32, u32, s32, s32, s32, f32, f32, f32, s32);
    vu0_v4 spawn_point;
    vu0_v4 velocity;
    s128 *center;
    f32 distance, fade, scale, glow_size;
    s32 count, life;
    u32 color;
    distance = vec_distance_squared(camera_transform, &moby->pos);
    if (distance > 1600.0f) return;
    if (distance > 1024.0f) { distance = sqrt_asm(distance) - 32.0f; fade = distance * 0.125f; }
    else fade = 0.0f;
    packet_set_gs_register(0x47, 0x53001);
    scale = moby->scale / moby->cls->scale / 1.5f * 1.4f;
    color = colour_lerp(0x7FFF2020, 0x7F000000, fade);
    glow_size = scale * 1.25f;
    center = &moby->pos;
    fx_billboard(center, 0x39, color, 1, glow_size, 0.05f, rand_angle());
    color = colour_lerp(0x4FFF2020, 0x7F000000, fade);
    fx_billboard(center, 0x39, color, 1, glow_size, 0.05f, rand_angle());
    color = colour_lerp(0x7F503040, 0x7F000000, fade);
    fx_billboard(center, 0x31, color, 1, glow_size, 0.05f, rand_angle());
    count = rand_range_signed(2.0f, 5.0f);
    rand_direction(&spawn_point, scale * 0.8f, scale);
    vec_add_ab(&spawn_point, &spawn_point, &moby->pos);
    vec_sub_ab(&velocity, &moby->pos, &spawn_point);
    vec_set_length(&velocity, &velocity, 0.0150000006f);
    color = colour_lerp(0x00FF2020, 0xFF000000, fade);
    life = (rand_int(55, 70) * 5 + 2) / 6;
    particle_spawn_sprite(&spawn_point, &velocity, life, color, count, 0, 95, rand_range(0.025f, 0.04f) * 210000.0f,
        25200.0f, 0.0f, 6);
}
/* localdecomp:end func_L01_003693F8 */

/* localdecomp:start func_L01_00369700 */
#include "vu0.h"
typedef struct { u8 pad0; u8 kind; u8 pad2[0xEE]; } Row_00369700;
typedef struct { u8 pad0[0x1A4]; u8 *table; } ParticleTextureTable;
extern s32 infector_empty_sound_armed;
extern u16 D_001A8BB0[];
extern u8 item_weapon_rows[];
extern Row_00369700 weapon_table_l01[];
__asm__(".extern D_L01_001DD7F0, 4");
extern s128 infector_muzzle_offset[] __attribute__((section(".sdata")));

extern s32 game_mode_current;
extern u8 *hero_pad;
extern s128 camera_forward[];
extern ParticleTextureTable particle_type_textures;
extern u8 zero_vector[] __attribute__((section(".sdata")));
typedef struct {
    u8 p0[0x80];
    s128 x80;
    u8 p90[0x1210 - 0x90];
    s32 x1210;
    u8 p1214[0x1220 - 0x1214];
    s32 x1220;
    u8 p1224[0x16B0 - 0x1224];
    s32 x16B0;
    u8 p16B4[0x25C0 - 0x16B4];
    u8 *x25C0;
    s32 x25C4;
    u8 p25C8[0x25ED - 0x25C8];
    u8 x25ED;
    u8 p25EE[0x2874 - 0x25EE];
    s16 x2874;
} H_00369700;
#define H369700 (*(H_00369700 *)&D_001A4BE0)
/* Update of the Infector (class 0x1861): sets the model variant from the upgrade level, throws a
   shot and its spray when fire is pressed and ammo allows, and puffs green drips and smoke from
   the muzzle. The drip speed is the y component of the offset vector `infector_muzzle_offset`. */
void infector_update(u8 *moby) {
    extern s32 hero_ground_carry_check(u8 *);
    extern void help_show(s32, s32);
    extern void hero_change_state(s32, s32);
    extern void vec_rotate_by_matrix(void *, void *, void *);
    extern s32 timer_tick(void *);
    extern void moby_anim_blend_flags(u8 *, s32, s32, s32, s32);
    extern s32 ammo_use(s32, s32);
    extern s32 moby_play_sound(s32, s32, u8 *);
    extern void hero_fire_anim(s32);
    extern void moby_anim_blend(u8 *, s32, s32, s32);
    extern void infector_shot_spawn_00369700(void *, void *, void *) __asm__("func_L01_00369D80");
    extern void infector_throw_spray(u8 *, void *, void *);
    extern void hero_fire_stop(void);
    extern s32 ammo_get(s32);
    extern s32 rand_int(s32, s32);
    extern u8 *particle_spawn_sprite(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
    extern void gravity_up(void *, void *);
    extern f32 rand_range(f32, f32);
    extern void vec_set_length(void *, void *, f32);
    extern s32 func_0013D3E0(void);
    extern void particle_spawn_spark(void *, void *, s32, f32, f32);
    Row_00369700 *weapon_row;
    s128 muzzle_pos;
    s128 direction;
    u8 *pvars = *(u8 **)(moby + 0x68);
    hero_ground_carry_check(moby);
    if (moby[0x20] == 0) {
        *(s32 *)pvars = 0;
        moby[0x20] = 1;
        *(s32 *)(pvars + 12) = 0;
        infector_empty_sound_armed = 1;
        *(s32 *)(pvars + 24) = 25;
    }
    if (D_001A8BB0[0] == 0 && (&weapon_table_l01[item_weapon_rows[0x37]])->kind == 0) help_show(0x1517, 0x122);
    if (H369700.x25C4 == 1) hero_change_state(29, 1);
    vec_rotate_by_matrix(&muzzle_pos, infector_muzzle_offset, moby + 0xC0);
    vec_add_ab(&muzzle_pos, &muzzle_pos, moby + 0x10);
    weapon_row = &weapon_table_l01[item_weapon_rows[0x37]];
    if (weapon_row->kind >= 3) *(s16 *)(moby + 0x7C) = 7;
    if ((&weapon_table_l01[item_weapon_rows[0x37]])->kind == 2) *(s16 *)(moby + 0x7C) = 3;
    else if ((&weapon_table_l01[item_weapon_rows[0x37]])->kind == 1) *(s16 *)(moby + 0x7C) = 1;
    if ((&weapon_table_l01[item_weapon_rows[0x37]])->kind != 0) ((f32 *)infector_muzzle_offset)[1] = -0.8199999928474426f;
    else ((f32 *)infector_muzzle_offset)[1] = -0.75f;
    timer_tick(pvars);
    if (moby[0x42] == moby[0x43] && (moby[0x60] & 2)) moby_anim_blend_flags(moby, 1, 0, 2, 0);
    if (game_mode_current == 0 && H369700.x25ED == 0 &&
        ((*(s32 *)(hero_pad + 0x1A4) & H369700.x1210) ||
         ((*(s32 *)(hero_pad + 0x1A0) & 8) && H369700.x25C4 == 29)) &&
        H369700.x1220 >= 19) {
        if (*(s32 *)pvars == 0) {
            if (ammo_use(-1, 1)) {
                moby_play_sound(0, 0, moby);
                infector_empty_sound_armed = 1;
                hero_fire_anim(-1);
                moby_anim_blend(moby, 2, 0, 0);
                *(s32 *)pvars = 37;
                if (H369700.x2874) vec_scale(&direction, (s128 *)(moby + 0xD0), -1.0f);
                else if (H369700.x25C4 == 29 || H369700.x16B0 != 0) direction = camera_forward[0];
                else direction = *(s128 *)(H369700.x25C0 + 0xC0);
                infector_shot_spawn_00369700(moby, &muzzle_pos, &direction);
                infector_throw_spray(moby, &muzzle_pos, &direction);
            } else {
                if ((*(s32 *)(hero_pad + 0x1A4) & H369700.x1210) || infector_empty_sound_armed == 1) {
                    moby_play_sound(2, 0, moby);
                    infector_empty_sound_armed = 0;
                }
                hero_fire_stop();
            }
        }
    } else hero_fire_stop();
    if (H369700.x25ED == 0 && H369700.x1220 >= 19 && ammo_get(-1)) {
        s32 i;
        for (i = 0; i < 1; i++) {
            s32 life = (rand_int(10, 20) * 5 + 2) / 6;
            u8 *particle = particle_spawn_sprite(&muzzle_pos, zero_vector, life, 0x5A182, rand_int(1, 4), 0x30, 0, 63000.00390625f, 31500.001953125f, 0.000800000037997961f, 0);
            if (particle) particle[2] = *particle_type_textures.table;
        }
        gravity_up(&H369700.x80, &direction);
        vec_set_length(&direction, &direction, rand_range(0.004999999888241291f, 0.014999999664723873f));
        ((f32 *)&muzzle_pos)[0] += rand_range(-0.07500000298023224f, 0.07500000298023224f);
        ((f32 *)&muzzle_pos)[1] += rand_range(-0.07500000298023224f, 0.07500000298023224f);
        ((f32 *)&muzzle_pos)[2] += rand_range(-0.07500000298023224f, 0.07500000298023224f);
        if (func_0013D3E0() % 12 == 0) particle_spawn_spark(&muzzle_pos, &direction, 0x4005A182, -1.0f, 0.0f);
    }
}
/* localdecomp:end func_L01_00369700 */

/* localdecomp:start func_L01_00369C48 */
#include "vu0.h"
typedef int Q_00369C48 __attribute__((mode(TI)));
/* Spawns a green gas cloud at a random point within 0.6 units around `center`. */
void infector_splash_gas(vu0_v4 *center) {
    extern f32 rand_angle(void);
    extern f32 rand_range(f32, f32);
    extern f32 fast_cos(f32);
    extern f32 fast_sin(f32);
    extern s32 rand_int(s32, s32);
    extern u8 *particle_spawn_gas_cloud(void *, s32, s32, f32, f32, s32);
    vu0_v4 point;
    s32 i;
    f32 angle, radius, size, b;
    s32 life;
    u8 *particle;
    for (i=0; i>=0; i--) {
        angle=rand_angle();
        radius=rand_range(0.0f,0.6f);
        size=rand_range(0.0f,1.2f);
        b=rand_range(1.0f,4.0f);
        life=rand_int(70,130);
        point.x=fast_cos(angle)*radius;
        point.y=fast_sin(angle)*radius;
        point.z=0.0f;
        {
            Q_00369C48 qa, qb, qr;
            __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(*center));
            __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(point));
            __asm__("vadd.xyz %0, %1, %2" : "=j"(qr) : "j"(qb), "j"(qa));
            __asm__("sqc2 %1, %0" : "=m"(point) : "j"(qr));
        }
        particle=particle_spawn_gas_cloud(&point,0x5005B182,0x5B182,size,b,life);
        if(particle) particle[3]=68;
    }
}
/* localdecomp:end func_L01_00369C48 */

/* localdecomp:start func_L01_00369D80 */
typedef struct {
    u8 pad[0x1C];
    s32 f1C;
} S_00369D80_1C;

typedef struct {
    u8 pad[0x68];
    S_00369D80_1C *f68;
    u8 pad2[0x4C];
    s32 fB8;
} S_00369D80;

extern s32 rand_int(s32, s32);
extern void *infector_blob_spawn(void *, void *, s32);

/* Spawns the Infector's shot at the position with a fifth of the given direction, passes on the
   owner, and sets a random timer in the weapon's pvars. Note that it scales `direction` in
   place. */
void infector_shot_spawn(S_00369D80 *weapon, void *position, void *direction) {
    S_00369D80_1C *pvars;
    void *shot;
    s32 ticks;

    pvars = weapon->f68;
    ticks = rand_int(15, 45);
    pvars->f1C = (ticks * 5 + 2) / 6;
    vec_scale(direction, direction, 0.2f);
    shot = infector_blob_spawn(position, direction, 0);
    if (shot != 0) {
        ((S_00369D80 *)shot)->fB8 = weapon->fB8;
    }
}
/* localdecomp:end func_L01_00369D80 */
