/* NTSC-U counterpart of func_L01_0033F530 (src/levels/shared/L01_0033F388.c). */
#include "common.h"
#include "vu0.h"
typedef struct {
    s32 w0;
    s16 h4;
    s16 h6;
    s16 h8;
    s16 hA;
} R_0033F388;
extern R_0033F388 D_L01_00278E20_0033ED90[];
extern f32 D_L01_001E194C[] __attribute__((section(".sdata")));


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
} Packet_0033F530;
typedef struct {
    u8 pad[8];
    s16 age;
} P_0033F530;
typedef struct {
    u8 pad[0x10];
    V_0033F530 pos;
    u8 state;
    u8 pad21[0x68 - 0x21];
    P_0033F530 *p;
} M_0033F530;
extern s32 D_L01_001DD080;
__asm__(".extern D_L01_001DD080, 4");
extern s32 D_L01_001DD0D8;
__asm__(".extern D_L01_001DD0D8, 4");
extern s32 D_L01_001DD0DC;
__asm__(".extern D_L01_001DD0DC, 4");
extern f32 D_L01_001DD0E0;
__asm__(".extern D_L01_001DD0E0, 4");
extern f32 D_L01_001DD120;
__asm__(".extern D_L01_001DD120, 4");
extern f32 D_L01_001DD124;
__asm__(".extern D_L01_001DD124, 4");
extern f32 D_L01_001DD128;
__asm__(".extern D_L01_001DD128, 4");
extern s32 D_L01_001DD12C;
__asm__(".extern D_L01_001DD12C, 4");
extern s32 D_L01_001DD130_0033ED90;
__asm__(".extern D_L01_001DD130_0033ED90, 4");
extern f32 D_L01_001DD134_0033ED90;
__asm__(".extern D_L01_001DD134_0033ED90, 4");
extern V_0033F530 D_L01_001E2A40_0033ED90[];
extern V_0033F530 D_001A4EC0[];
extern long func_00384EC0(s32);
extern void func_00388830(void *, void *, f32);
extern void func_003886E8(void *, void *, f32);
extern void func_00388758(void *, void *, void *);
extern void func_003888F0(void *, void *, void *);
extern void func_003CD830(void *, s32, s32);
extern f32 func_L01_00440918(f32, f32);
extern void func_L01_0033F150(void *, f32);
extern void func_L01_0033FDA8(void);

void func_L01_0033ED90(M_0033F530 *m) {
    Packet_0033F530 packet;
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
    P_0033F530 *p = m->p;

    if (m->state != 2) {
        if (p->age >= ((D_L01_001DD080 - 30))) {
            fade = (f32)((D_L01_001DD080) - p->age) / 30.0f;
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
        func_003886E8(&bitangent, D_001A4EC0, -1.0f);
        func_00388758(&tangent, &normal, &bitangent);
        func_00388830(&tangent, &tangent, 1.0f);
        func_00388758(&bitangent, &tangent, &normal);
        posptr = &pos;
        i = 0;
        do {
            next = i + 1;
            if (D_L01_00278E20_0033ED90[i].h8) {
                ratio = (f32)D_L01_00278E20_0033ED90[i].h4 * D_L01_001E194C[0];
                if (ratio > 1.0f) ratio = 1.0f;
                color = (D_L01_001DD0DC & 0xffffff) | ((s32)(fade * ((f32)D_L01_001DD0D8 + (0.0f - (f32)D_L01_001DD0D8) * ratio)) << 24);
                size = D_L01_001DD120 + (D_L01_001DD124 - D_L01_001DD120) * ratio;
                packet.colors[3] = color;
                packet.colors[2] = color;
                packet.colors[1] = color;
                packet.colors[0] = color;
                for (j = 0; j < 4; j++) {
                    func_003886E8(&tmp, &((V_0033F530 *)&D_L01_001DD0E0)[j], size);
                    func_003888F0(&packet.verts[j], &tmp, &normal);
                }
                func_003CD830(&packet, 0, 0);
            }
            i = next;
        } while (i < 10);
        packet.texture = func_00384EC0(11);
        color2 = (D_L01_001DD130_0033ED90 & 0xffffff) | D_L01_001DD12C;
        packet.prim = 0x8000000044UL;
        packet.colors[3] = color2;
        packet.colors[2] = color2;
        packet.colors[1] = color2;
        packet.colors[0] = color2;
        func_00388830(posptr, &normal, D_L01_001DD134_0033ED90);
        vec_add_ab(&pos, &pos, &m->pos);
        size = D_L01_001DD128 + func_L01_00440918(0.0f, 0.1f);
        for (j2 = 0; j2 < 4; j2++) {
            func_003886E8(&tmp, &((V_0033F530 *)&D_L01_001DD0E0)[j2], size);
            func_003888F0(&packet.verts[j2], &tmp, &normal);
        }
        func_003CD830(&packet, 0, 0);
        func_L01_0033F150(m, fade);
    }
    func_L01_0033FDA8();
}
/* localdecomp:end func_L01_0033ED90 */
