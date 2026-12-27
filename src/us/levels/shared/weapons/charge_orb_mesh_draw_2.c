#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "vu0.h"
#include "structs/weapons_types.h"
#include "structs/moby.h"
typedef struct {
    s32 unk_00;
    s16 unk_04;
    s16 unk_06;
    s16 unk_08;
    s16 unk_0A;
} SkillPointCrate;
extern SkillPointCrate D_L01_00278E20_0033ED90[];
extern f32 charge_orb_pulse_frames_inverse_us[] __attribute__((section(".sdata")));


/* localdecomp:start func_L01_0033ED90 */
typedef struct {
    u8 pad[8];
    s16 age;
} ChargeOrbDrawVars;
extern s32 charge_orb_push_frames_us;
__asm__(".extern D_L01_001DD080, 4");
extern s32 D_L01_001DD0D8;
__asm__(".extern D_L01_001DD0D8, 4");
extern s32 charge_orb_pulse_color_us;
__asm__(".extern D_L01_001DD0DC, 4");
extern f32 charge_orb_pulse_end_size;
__asm__(".extern D_L01_001DD0E0, 4");
extern f32 charge_orb_mesh_scroll_speed;
__asm__(".extern D_L01_001DD120, 4");
extern f32 charge_orb_mesh_scale;
__asm__(".extern D_L01_001DD124, 4");
extern f32 charge_orb_mesh_color;
__asm__(".extern D_L01_001DD128, 4");
extern s32 charge_orb_core_alpha_us;
__asm__(".extern D_L01_001DD12C, 4");
extern s32 D_L01_001DD130_0033ED90;
__asm__(".extern D_L01_001DD130_0033ED90, 4");
extern f32 D_L01_001DD134_0033ED90;
__asm__(".extern D_L01_001DD134_0033ED90, 4");
extern vu0_v4 D_L01_001E2A40_0033ED90[];
extern vu0_v4 hero_gravity_down_us[];
extern long fx_tex0_us(s32);
extern void vec_set_length_us(void *, void *, f32);
extern void vec_scale_us(void *, void *, f32);
extern void vec3_cross_us(void *, void *, void *);
extern void vec4_transform_us(void *, void *, void *);
extern void fx_quad_draw_us(void *, s32, s32);
extern f32 rand_range_signed_us(f32, f32);
extern void charge_orb_mesh_draw_us(void *, f32);
extern void charge_orb_arcs_draw(void);

/* Draw callback for the orb. Except while it is braking, draws the live pulse quads and a
   jittering core facing the camera, fading in at the start of the charge, and then the glowing
   mesh. The lightning arcs are always drawn. */
void charge_orb_draw_us(struct Moby *m) {
    ChargeOrbQuadPacket packet;
    vu0_v4 normal;
    vu0_v4 tangent;
    vu0_v4 bitangent;
    vu0_v4 pos;
    vu0_v4 tmp;
    vu0_v4 *posptr;
    s32 i;
    s32 j;
    s32 next;
    vu0_v4 *source;
    vu0_v4 *dest;
    vu0_v4 *source2;
    vu0_v4 *dest2;
    s32 j2;
    u32 color;
    u32 color2;
    f32 fade;
    f32 ratio;
    f32 size;
    ChargeOrbDrawVars *p = *(ChargeOrbDrawVars **)&m->pvar;

    if (m->state != 2) {
        if (p->age >= ((charge_orb_push_frames_us - 30))) {
            fade = (f32)((charge_orb_push_frames_us) - p->age) / 30.0f;
        } else {
            fade = 1.0f;
        }
        packet.texture = fx_tex0_us(8);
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
        vec_sub_ba(&normal, D_L01_001E2A40_0033ED90, &m->position);
        vec_set_length_us(&normal, &normal, 1.0f);
        pos = m->position;
        vec_scale_us(&bitangent, hero_gravity_down_us, -1.0f);
        vec3_cross_us(&tangent, &normal, &bitangent);
        vec_set_length_us(&tangent, &tangent, 1.0f);
        vec3_cross_us(&bitangent, &tangent, &normal);
        posptr = &pos;
        i = 0;
        do {
            next = i + 1;
            if (D_L01_00278E20_0033ED90[i].unk_08) {
                ratio = (f32)D_L01_00278E20_0033ED90[i].unk_04 * charge_orb_pulse_frames_inverse_us[0];
                if (ratio > 1.0f) ratio = 1.0f;
                color = (charge_orb_pulse_color_us & 0xffffff) | ((s32)(fade * ((f32)D_L01_001DD0D8 + (0.0f - (f32)D_L01_001DD0D8) * ratio)) << 24);
                size = charge_orb_mesh_scroll_speed + (charge_orb_mesh_scale - charge_orb_mesh_scroll_speed) * ratio;
                packet.colors[3] = color;
                packet.colors[2] = color;
                packet.colors[1] = color;
                packet.colors[0] = color;
                for (j = 0; j < 4; j++) {
                    vec_scale_us(&tmp, &((vu0_v4 *)&charge_orb_pulse_end_size)[j], size);
                    vec4_transform_us(&packet.verts[j], &tmp, &normal);
                }
                fx_quad_draw_us(&packet, 0, 0);
            }
            i = next;
        } while (i < 10);
        packet.texture = fx_tex0_us(11);
        color2 = (D_L01_001DD130_0033ED90 & 0xffffff) | charge_orb_core_alpha_us;
        packet.prim = 0x8000000044UL;
        packet.colors[3] = color2;
        packet.colors[2] = color2;
        packet.colors[1] = color2;
        packet.colors[0] = color2;
        vec_set_length_us(posptr, &normal, D_L01_001DD134_0033ED90);
        vec_add_ab(&pos, &pos, &m->position);
        size = charge_orb_mesh_color + rand_range_signed_us(0.0f, 0.1f);
        for (j2 = 0; j2 < 4; j2++) {
            vec_scale_us(&tmp, &((vu0_v4 *)&charge_orb_pulse_end_size)[j2], size);
            vec4_transform_us(&packet.verts[j2], &tmp, &normal);
        }
        fx_quad_draw_us(&packet, 0, 0);
        charge_orb_mesh_draw_us(m, fade);
    }
    charge_orb_arcs_draw();
}
/* localdecomp:end func_L01_0033ED90 */
