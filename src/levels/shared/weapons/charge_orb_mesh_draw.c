#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001e29c0.h"
#include "names/variants/levels/shared/weapons/charge_orb_mesh_draw.h"
#include "vu0.h"

typedef struct {
    u8 pad0[0x18];
    f32 f18;
} SkillPointCrate;
typedef void (*Fn_33CA98)(u8 *);


/* localdecomp:start func_L01_0033F388 */
typedef struct {
    s32 w0;
    s16 frames_left;
    s16 h6;
    s16 active;
    s16 hA;
} ChargeOrbPulse;
extern ChargeOrbPulse charge_orb_pulses[];
extern s32 charge_orb_pulse_timer[] __attribute__((section(".sdata")));
extern s32 D_L01_001E18C4[] __attribute__((section(".sdata")));
extern s32 charge_orb_pulse_frames[] __attribute__((section(".sdata")));
extern f32 charge_orb_pulse_frames_inverse[] __attribute__((section(".sdata")));
extern s32 charge_orb_pulses_reset_pending;
extern s32 charge_orb_pulse_interval;
extern f32 D_L01_001DD058;
extern f32 D_L01_001DD094;
extern u16 charge_orb_pulse_alpha;
__asm__(".extern D_L01_001DD050, 4");
__asm__(".extern D_L01_001DD054, 4");
__asm__(".extern D_L01_001DD058, 4");
__asm__(".extern D_L01_001DD094, 4");
__asm__(".extern D_L01_001DD098, 2");
extern s32 func_L01_0040DFC0(s32 *);
extern s32 func_L01_0040DFF0(u8 *);

/* Updates the pool of ten pulse quads: clears it on the first call after a reset, starts a new
   pulse in a free slot each time the interval timer expires, and counts down the live ones until
   their slots are freed. */
void charge_orb_pulses_update(void) {
    s32 i;
    s32 pulse_frames;

    if (charge_orb_pulses_reset_pending != 0) {
        for (i = 9; i >= 0; i--) {
            charge_orb_pulses[i].active = 0;
        }
        charge_orb_pulses_reset_pending = 0;
        charge_orb_pulse_timer[0] = 0;
        pulse_frames = (s32)(D_L01_001DD058 / (D_L01_001DD094 * 0.020000001f));
        charge_orb_pulse_frames[0] = pulse_frames;
        charge_orb_pulse_frames_inverse[0] = 1.0f / (f32)pulse_frames;
    }
    if (D_L01_001E18C4[0] == 0) {
        if (func_L01_0040DFC0(charge_orb_pulse_timer) != 0) {
            for (i = 0; i < 10; i++) {
                if (charge_orb_pulses[i].active == 0) {
                    charge_orb_pulse_timer[0] = (charge_orb_pulse_interval * 5 + 2) / 6;
                    charge_orb_pulses[i].active = 1;
                    charge_orb_pulses[i].frames_left = charge_orb_pulse_frames[0];
                    charge_orb_pulses[i].h6 = charge_orb_pulse_alpha;
                    break;
                }
            }
        }
    }
    for (i = 0; i < 10; i++) {
        if (charge_orb_pulses[i].active != 0) {
            if (func_L01_0040DFF0((u8 *)&charge_orb_pulses[i].frames_left) != 0) {
                charge_orb_pulses[i].active = 0;
            }
        }
    }
}
/* localdecomp:end func_L01_0033F388 */

/* localdecomp:start func_L01_0033F530 */
typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} __attribute__((aligned(16))) V_0033F530;
typedef struct {
    V_0033F530 verts[4];
    u32 colors[4];
    f32 uv[8];
    unsigned long zero;
    unsigned long texture;
    unsigned long alpha;
    unsigned long prim;
} ChargeOrbQuadPacket;
typedef struct {
    u8 pad[8];
    s16 charge_frames;
} ChargeOrbDrawVars;
typedef struct {
    u8 pad[0x10];
    V_0033F530 pos;
    u8 state;
    u8 pad21[0x68 - 0x21];
    ChargeOrbDrawVars *p;
} ChargeOrbDrawMoby;
extern s32 charge_orb_push_frames;
__asm__(".extern D_L01_001DD040, 4");
extern s32 charge_orb_pulse_alpha_0033F530;
__asm__(".extern D_L01_001DD098_0033F530, 4");
extern s32 charge_orb_pulse_color;
__asm__(".extern D_L01_001DD09C, 4");
extern f32 charge_orb_quad_corners;
__asm__(".extern D_L01_001DD0A0, 4");
extern f32 charge_orb_pulse_end_size;
__asm__(".extern D_L01_001DD0E0, 4");
extern f32 charge_orb_pulse_start_size;
__asm__(".extern D_L01_001DD0E4, 4");
extern f32 charge_orb_core_size;
__asm__(".extern D_L01_001DD0E8, 4");
extern s32 charge_orb_core_alpha;
__asm__(".extern D_L01_001DD0EC, 4");
extern s32 charge_orb_core_color;
__asm__(".extern D_L01_001DD0F0, 4");
extern f32 charge_orb_core_camera_offset;
__asm__(".extern D_L01_001DD0F4, 4");
extern V_0033F530 camera_position[];
extern V_0033F530 hero_gravity_down[];
extern long fx_tex0(s32);
extern void vec_set_length(void *, void *, f32);
extern void vec_scale(void *, void *, f32);
extern void vec3_cross(void *, void *, void *);
extern void vec4_transform(void *, void *, void *);
extern void fx_quad_draw(void *, s32, s32);
extern f32 rand_range_signed(f32, f32);
extern void charge_orb_mesh_draw(void *, f32);
extern void charge_orb_arcs_draw(void);

/* Draw callback for the orb. Except while it is braking, draws the live pulse quads and a
   jittering core facing the camera, fading in at the start of the charge, and then the glowing
   mesh. The lightning arcs are always drawn. */
void charge_orb_draw(ChargeOrbDrawMoby *moby) {
    ChargeOrbQuadPacket packet;
    V_0033F530 to_camera;
    V_0033F530 side;
    V_0033F530 up;
    V_0033F530 core_pos;
    V_0033F530 corner;
    V_0033F530 *core_pos_ptr;
    s32 i;
    s32 j;
    s32 next;
    V_0033F530 *source;
    V_0033F530 *dest;
    V_0033F530 *source2;
    V_0033F530 *dest2;
    s32 j2;
    u32 color;
    u32 color2;
    f32 fade;
    f32 age_fraction;
    f32 size;
    ChargeOrbDrawVars *vars = moby->p;

    if (moby->state != 2) {
        if (vars->charge_frames >= ((charge_orb_push_frames - 30) * 5 + 2) / 6) {
            fade = (f32)((charge_orb_push_frames * 5 + 2) / 6 - vars->charge_frames) / 25.0f;
        } else {
            fade = 1.0f;
        }
        packet.texture = fx_tex0(8);
        packet.prim = 0x8000000048UL;
        packet.alpha = 0xff9000000260UL;
        packet.zero = 0;
        packet.uv[0] = 0;
        packet.uv[1] = 0;
        packet.uv[2] = 0;
        packet.uv[3] = 1;
        packet.uv[4] = 1;
        packet.uv[5] = 0;
        packet.uv[6] = 1;
        packet.uv[7] = 1;
        vec_sub_ba(&to_camera, camera_position, &moby->pos);
        vec_set_length(&to_camera, &to_camera, 1.0f);
        core_pos = moby->pos;
        vec_scale(&up, hero_gravity_down, -1.0f);
        vec3_cross(&side, &to_camera, &up);
        vec_set_length(&side, &side, 1.0f);
        vec3_cross(&up, &side, &to_camera);
        core_pos_ptr = &core_pos;
        i = 0;
        do {
            next = i + 1;
            if (charge_orb_pulses[i].active) {
                age_fraction = (f32)charge_orb_pulses[i].frames_left * charge_orb_pulse_frames_inverse[0];
                if (age_fraction > 1.0f) age_fraction = 1.0f;
                color = (charge_orb_pulse_color & 0xffffff) | ((s32)(fade * ((f32)charge_orb_pulse_alpha_0033F530 + (0.0f - (f32)charge_orb_pulse_alpha_0033F530) * age_fraction)) << 24);
                size = charge_orb_pulse_end_size + (charge_orb_pulse_start_size - charge_orb_pulse_end_size) * age_fraction;
                packet.colors[3] = color;
                packet.colors[2] = color;
                packet.colors[1] = color;
                packet.colors[0] = color;
                for (j = 0; j < 4; j++) {
                    vec_scale(&corner, &((V_0033F530 *)&charge_orb_quad_corners)[j], size);
                    vec4_transform(&packet.verts[j], &corner, &to_camera);
                }
                fx_quad_draw(&packet, 0, 0);
            }
            i = next;
        } while (i < 10);
        packet.texture = fx_tex0(11);
        color2 = (charge_orb_core_color & 0xffffff) | charge_orb_core_alpha;
        packet.prim = 0x8000000044UL;
        packet.colors[3] = color2;
        packet.colors[2] = color2;
        packet.colors[1] = color2;
        packet.colors[0] = color2;
        vec_set_length(core_pos_ptr, &to_camera, charge_orb_core_camera_offset);
        vec_add_ab(&core_pos, &core_pos, &moby->pos);
        size = charge_orb_core_size + rand_range_signed(0.0f, 0.1f);
        for (j2 = 0; j2 < 4; j2++) {
            vec_scale(&corner, &((V_0033F530 *)&charge_orb_quad_corners)[j2], size);
            vec4_transform(&packet.verts[j2], &corner, &to_camera);
        }
        fx_quad_draw(&packet, 0, 0);
        charge_orb_mesh_draw(moby, fade);
    }
    charge_orb_arcs_draw();
}
/* localdecomp:end func_L01_0033F530 */

/* localdecomp:start func_L01_0033F920 */
typedef unsigned int MeshQuad_0033F920 __attribute__((mode(TI)));
typedef union { MeshQuad_0033F920 q; f32 v[4]; } ChargeOrbMeshVector;
typedef struct { f32 x, y, z; } ChargeOrbMeshPoint;
extern s32 D_L01_001DD0F8;
__asm__(".extern D_L01_001DD0F8, 4");
extern s32 D_L01_001DD0FC[] __attribute__((section(".sdata")));
extern s32 D_L01_001DD110;
__asm__(".extern D_L01_001DD110, 4");
extern s32 D_L01_001DD114[] __attribute__((section(".sdata")));
extern s32 charge_orb_mesh_texture;
__asm__(".extern D_L01_001DD118, 4");
extern f32 charge_orb_mesh_scroll;
__asm__(".extern D_L01_001DD11C, 4");
extern f32 charge_orb_mesh_scroll_speed;
__asm__(".extern D_L01_001DD120, 4");
extern f32 charge_orb_mesh_scale;
__asm__(".extern D_L01_001DD124, 4");
extern u32 charge_orb_mesh_color;
__asm__(".extern D_L01_001DD128, 4");
extern s8 charge_orb_mesh_alpha[] __attribute__((section(".sdata")));
extern f32 charge_orb_mesh_first_vertices[][3];
extern f32 charge_orb_mesh_second_vertices[][3];
extern f32 charge_orb_mesh_first_uvs[][2];
extern f32 charge_orb_mesh_second_uvs[][2];
extern u32 charge_orb_mesh_first_colors[];
extern u32 charge_orb_mesh_second_colors[];
extern void packet_set_gs_register(s32, unsigned long);
extern void fx_strip_vu1_setup(void);
extern void fx_strip(s32, void *, s32, void *, s32);

#define MeshStorePoint_0033F920(point, value) \
    (point)->x = (value)->v[0]; \
    (point)->y = (value)->v[1]; \
    (point)->z = (value)->v[2]

/* Draws the four-sided glowing mesh that faces the camera, as eight flipped copies of two vertex
 * sets, fading with opacity: rac2's mesh_draw_four_signs_pal (rac2 src/pal/levels/shared/
 * L00_003B7FC0-cc-g8.c), with PAL's x1.2 scroll rate. */
void charge_orb_mesh_draw(void *object, f32 opacity)
{
    ChargeOrbMeshVector transform[4];
    ChargeOrbMeshPoint positions[148];
    f32 uv[148][2];
    ChargeOrbMeshVector temp;
    s32 alpha;
    u8 *origin;

    charge_orb_mesh_scroll += charge_orb_mesh_scroll_speed * 1.2f;
    if (charge_orb_mesh_scroll >= 7.0f) charge_orb_mesh_scroll -= 7.0f;
    origin = (u8 *)object + 0x10;
    packet_set_gs_register(6, fx_tex0(charge_orb_mesh_texture));
    packet_set_gs_register(0x42, 0x8000000048UL);
    packet_set_gs_register(8, 0);
    packet_set_gs_register(0x14, 0xFF9000000260UL);
    fx_strip_vu1_setup();
    vec_sub_ba(&transform[0], camera_position, origin);
    vec_set_length(&transform[0], &transform[0], 1.0f);
    vec3_cross(&transform[1], &transform[0], hero_gravity_down);
    vec_set_length(&transform[1], &transform[1], -1.0f);
    vec3_cross(&transform[2], &transform[1], &transform[0]);
    transform[3].q = *(MeshQuad_0033F920 *)origin;
    {
    s32 i;
    for (i = 0; i < 148; ++i) {
        temp.v[0] = 0.0f;
        temp.v[1] = charge_orb_mesh_first_vertices[i][1] * charge_orb_mesh_scale;
        temp.v[2] = charge_orb_mesh_first_vertices[i][0] * charge_orb_mesh_scale;
        temp.v[3] = 1.0f;
        vec4_transform(&temp, &temp, transform);
        MeshStorePoint_0033F920(&positions[i], &temp);
        uv[i][0] = charge_orb_mesh_first_uvs[i][1] + charge_orb_mesh_scroll;
        uv[i][1] = charge_orb_mesh_first_uvs[i][0];
        if (charge_orb_mesh_first_colors[i] & 0xFF000000) {
            alpha = (s32)((f32)charge_orb_mesh_alpha[0] * opacity);
            if (alpha < 1) alpha = 1;
            charge_orb_mesh_first_colors[i] = (alpha << 24) | charge_orb_mesh_color;
        } else {
            charge_orb_mesh_first_colors[i] = charge_orb_mesh_color;
        }
    }
    fx_strip(D_L01_001DD0F8, positions, D_L01_001DD110, uv, 1);
    }
    {
    s32 i;
    for (i = 0; i < 60; ++i) {
        temp.v[0] = 0.0f;
        temp.v[1] = charge_orb_mesh_second_vertices[i][1] * charge_orb_mesh_scale;
        temp.v[2] = charge_orb_mesh_second_vertices[i][0] * charge_orb_mesh_scale;
        temp.v[3] = 1.0f;
        vec4_transform(&temp, &temp, transform);
        MeshStorePoint_0033F920(&positions[i], &temp);
        uv[i][0] = charge_orb_mesh_second_uvs[i][1] + charge_orb_mesh_scroll;
        uv[i][1] = charge_orb_mesh_second_uvs[i][0];
        if (charge_orb_mesh_second_colors[i] & 0xFF000000) {
            alpha = (s32)((f32)charge_orb_mesh_alpha[0] * opacity);
            if (alpha < 1) alpha = 1;
            charge_orb_mesh_second_colors[i] = (alpha << 24) | charge_orb_mesh_color;
        } else {
            charge_orb_mesh_second_colors[i] = charge_orb_mesh_color;
        }
    }
    fx_strip(D_L01_001DD0FC[0], positions, D_L01_001DD114[0], uv, 1);
    }
    {
    s32 i;
    for (i = 0; i < 148; ++i) {
        temp.v[0] = 0.0f;
        temp.v[1] = -charge_orb_mesh_first_vertices[i][1] * charge_orb_mesh_scale;
        temp.v[2] = charge_orb_mesh_first_vertices[i][0] * charge_orb_mesh_scale;
        temp.v[3] = 1.0f;
        vec4_transform(&temp, &temp, transform);
        MeshStorePoint_0033F920(&positions[i], &temp);
        uv[i][0] = charge_orb_mesh_first_uvs[i][1] + charge_orb_mesh_scroll;
        uv[i][1] = charge_orb_mesh_first_uvs[i][0];
    }
    fx_strip(D_L01_001DD0F8, positions, D_L01_001DD110, uv, 1);
    }
    {
    s32 i;
    for (i = 0; i < 60; ++i) {
        temp.v[0] = 0.0f;
        temp.v[1] = -charge_orb_mesh_second_vertices[i][1] * charge_orb_mesh_scale;
        temp.v[2] = charge_orb_mesh_second_vertices[i][0] * charge_orb_mesh_scale;
        temp.v[3] = 1.0f;
        vec4_transform(&temp, &temp, transform);
        MeshStorePoint_0033F920(&positions[i], &temp);
        uv[i][0] = charge_orb_mesh_second_uvs[i][1] + charge_orb_mesh_scroll;
        uv[i][1] = charge_orb_mesh_second_uvs[i][0];
    }
    fx_strip(D_L01_001DD0FC[0], positions, D_L01_001DD114[0], uv, 1);
    }
    {
    s32 i;
    for (i = 0; i < 148; ++i) {
        temp.v[0] = 0.0f;
        temp.v[1] = charge_orb_mesh_first_vertices[i][1] * charge_orb_mesh_scale;
        temp.v[2] = -charge_orb_mesh_first_vertices[i][0] * charge_orb_mesh_scale;
        temp.v[3] = 1.0f;
        vec4_transform(&temp, &temp, transform);
        MeshStorePoint_0033F920(&positions[i], &temp);
        uv[i][0] = charge_orb_mesh_first_uvs[i][1] + charge_orb_mesh_scroll;
        uv[i][1] = charge_orb_mesh_first_uvs[i][0];
    }
    fx_strip(D_L01_001DD0F8, positions, D_L01_001DD110, uv, 1);
    }
    {
    s32 i;
    for (i = 0; i < 60; ++i) {
        temp.v[0] = 0.0f;
        temp.v[1] = charge_orb_mesh_second_vertices[i][1] * charge_orb_mesh_scale;
        temp.v[2] = -charge_orb_mesh_second_vertices[i][0] * charge_orb_mesh_scale;
        temp.v[3] = 1.0f;
        vec4_transform(&temp, &temp, transform);
        MeshStorePoint_0033F920(&positions[i], &temp);
        uv[i][0] = charge_orb_mesh_second_uvs[i][1] + charge_orb_mesh_scroll;
        uv[i][1] = charge_orb_mesh_second_uvs[i][0];
    }
    fx_strip(D_L01_001DD0FC[0], positions, D_L01_001DD114[0], uv, 1);
    }
    {
    s32 i;
    for (i = 0; i < 148; ++i) {
        temp.v[0] = 0.0f;
        temp.v[1] = -charge_orb_mesh_first_vertices[i][1] * charge_orb_mesh_scale;
        temp.v[2] = -charge_orb_mesh_first_vertices[i][0] * charge_orb_mesh_scale;
        temp.v[3] = 1.0f;
        vec4_transform(&temp, &temp, transform);
        MeshStorePoint_0033F920(&positions[i], &temp);
        uv[i][0] = charge_orb_mesh_first_uvs[i][1] + charge_orb_mesh_scroll;
        uv[i][1] = charge_orb_mesh_first_uvs[i][0];
    }
    fx_strip(D_L01_001DD0F8, positions, D_L01_001DD110, uv, 1);
    }
    {
    s32 i;
    for (i = 0; i < 60; ++i) {
        temp.v[0] = 0.0f;
        temp.v[1] = -charge_orb_mesh_second_vertices[i][1] * charge_orb_mesh_scale;
        temp.v[2] = -charge_orb_mesh_second_vertices[i][0] * charge_orb_mesh_scale;
        temp.v[3] = 1.0f;
        vec4_transform(&temp, &temp, transform);
        MeshStorePoint_0033F920(&positions[i], &temp);
        uv[i][0] = charge_orb_mesh_second_uvs[i][1] + charge_orb_mesh_scroll;
        uv[i][1] = charge_orb_mesh_second_uvs[i][0];
    }
    fx_strip(D_L01_001DD0FC[0], positions, D_L01_001DD114[0], uv, 1);
    }
}
/* localdecomp:end func_L01_0033F920 */
