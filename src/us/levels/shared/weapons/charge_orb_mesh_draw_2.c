#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_0033F530 (src/levels/shared/L01_0033F388.c). */
#include "common.h"
#include "vu0.h"
typedef struct {
    s32 w0;
    s16 h4;
    s16 h6;
    s16 h8;
    s16 hA;
} SkillPointCrate;
extern SkillPointCrate D_L01_00278E20_0033ED90[];
extern f32 charge_orb_pulse_frames_inverse_us[] __attribute__((section(".sdata")));


/* localdecomp:start func_L01_0033ED90 */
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
    s16 age;
} ChargeOrbDrawVars;
typedef struct {
    u8 pad[0x10];
    V_0033F530 pos;
    u8 state;
    u8 pad21[0x68 - 0x21];
    ChargeOrbDrawVars *p;
} ChargeOrbDrawMoby;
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
extern V_0033F530 D_L01_001E2A40_0033ED90[];
extern V_0033F530 hero_gravity_down_us[];
extern long func_00384EC0(s32);
extern void func_00388830(void *, void *, f32);
extern void func_003886E8(void *, void *, f32);
extern void func_00388758(void *, void *, void *);
extern void func_003888F0(void *, void *, void *);
extern void func_003CD830(void *, s32, s32);
extern f32 rand_range_signed(f32, f32);
extern void charge_orb_mesh_draw_us(void *, f32);
extern void charge_orb_arcs_draw(void);

void charge_orb_draw_us(ChargeOrbDrawMoby *m) {
    ChargeOrbQuadPacket packet;
    V_0033F530 normal;
    V_0033F530 tangent;
    V_0033F530 bitangent;
    V_0033F530 pos;
    V_0033F530 tmp;
    V_0033F530 *posptr;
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
    f32 ratio;
    f32 size;
    ChargeOrbDrawVars *p = m->p;

    if (m->state != 2) {
        if (p->age >= ((charge_orb_push_frames_us - 30))) {
            fade = (f32)((charge_orb_push_frames_us) - p->age) / 30.0f;
        } else {
            fade = 1.0f;
        }
        packet.texture = func_00384EC0(8);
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
        vec_sub_ba(&normal, D_L01_001E2A40_0033ED90, &m->pos);
        func_00388830(&normal, &normal, 1.0f);
        pos = m->pos;
        func_003886E8(&bitangent, hero_gravity_down_us, -1.0f);
        func_00388758(&tangent, &normal, &bitangent);
        func_00388830(&tangent, &tangent, 1.0f);
        func_00388758(&bitangent, &tangent, &normal);
        posptr = &pos;
        i = 0;
        do {
            next = i + 1;
            if (D_L01_00278E20_0033ED90[i].h8) {
                ratio = (f32)D_L01_00278E20_0033ED90[i].h4 * charge_orb_pulse_frames_inverse_us[0];
                if (ratio > 1.0f) ratio = 1.0f;
                color = (charge_orb_pulse_color_us & 0xffffff) | ((s32)(fade * ((f32)D_L01_001DD0D8 + (0.0f - (f32)D_L01_001DD0D8) * ratio)) << 24);
                size = charge_orb_mesh_scroll_speed + (charge_orb_mesh_scale - charge_orb_mesh_scroll_speed) * ratio;
                packet.colors[3] = color;
                packet.colors[2] = color;
                packet.colors[1] = color;
                packet.colors[0] = color;
                for (j = 0; j < 4; j++) {
                    func_003886E8(&tmp, &((V_0033F530 *)&charge_orb_pulse_end_size)[j], size);
                    func_003888F0(&packet.verts[j], &tmp, &normal);
                }
                func_003CD830(&packet, 0, 0);
            }
            i = next;
        } while (i < 10);
        packet.texture = func_00384EC0(11);
        color2 = (D_L01_001DD130_0033ED90 & 0xffffff) | charge_orb_core_alpha_us;
        packet.prim = 0x8000000044UL;
        packet.colors[3] = color2;
        packet.colors[2] = color2;
        packet.colors[1] = color2;
        packet.colors[0] = color2;
        func_00388830(posptr, &normal, D_L01_001DD134_0033ED90);
        vec_add_ab(&pos, &pos, &m->pos);
        size = charge_orb_mesh_color + rand_range_signed(0.0f, 0.1f);
        for (j2 = 0; j2 < 4; j2++) {
            func_003886E8(&tmp, &((V_0033F530 *)&charge_orb_pulse_end_size)[j2], size);
            func_003888F0(&packet.verts[j2], &tmp, &normal);
        }
        func_003CD830(&packet, 0, 0);
        charge_orb_mesh_draw_us(m, fade);
    }
    charge_orb_arcs_draw();
}
/* localdecomp:end func_L01_0033ED90 */
