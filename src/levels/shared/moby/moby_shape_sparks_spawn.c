#include "common.h"

/* localdecomp:start func_L01_00409070 */
#include "vu0.h"
typedef int Quad_00409070 __attribute__((mode(TI)));
typedef struct { f32 x,y,z,w; } __attribute__((aligned(16))) Vec_00409070;
typedef struct { Vec_00409070 a, b; } Scratch_00409070;
extern u8 D_L01_001D66B0[8];
typedef struct { u8 pad[0xD4]; u8 *texture; } Textures_00409070;
extern Textures_00409070 D_L01_00221098[];
extern s32 func_003C2B88(void *, void *);
extern void func_00382580(void *, f32, f32);
extern f32 func_L01_00443A18(f32, f32);
extern f32 func_003824E0(f32, f32);
extern s32 func_00382498(s32, s32);
extern u8 *func_L01_004713C8(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
extern void func_0038CDF8(void *, void *, void *, f32);
/* Gets points from func_003C2B88 in the scratchpad and spawns two sprite particles at each, a
   small one in core_colour and one six times larger in glow_colour. An entry with a second point
   puts them at a random spot between the two. Returns 0 when there are none. */
s32 func_L01_00409070(void *source, s32 core_colour, s32 glow_colour) {
    Vec_00409070 pos, second, point;
    s32 count = func_003C2B88(source, 0);
    Scratch_00409070 *entry;
    s32 i;
    s32 spin;
    s32 glow_life;
    u8 *particle;
    if (count == 0) return 0;
    entry = (Scratch_00409070 *)0x70000000;
    for (i = 0; i < count; i++, entry++) {
        if (entry->b.w == 0.0f) {
            f32 f, g;
            *(Quad_00409070 *)&pos = *(Quad_00409070 *)&entry->a;
            pos.w = 1.0f;
            func_00382580(&second, 0.0f, entry->a.w);
            vec_add_ab(&pos, &pos, &second);
            spin = func_L01_00443A18(2.0f, 5.0f);
            f = func_003824E0(0.7f, 1.0f) * entry->a.w;
            func_L01_004713C8(&pos, D_L01_001D66B0, (func_00382498(10, 15) * 5 + 2) / 6, core_colour, spin, 0x7F, 0x7F, f * 210000.0f, 2100.0f, -0.0012f, 1);
            spin = -(spin * 2);
            glow_life = func_00382498(10, 15);
            g = f * 6.0f;
            particle = func_L01_004713C8(&pos, D_L01_001D66B0, (glow_life * 5 + 2) / 6, glow_colour, spin, 0x30, 0x30, g * 210000.0f, 4200.0f, -0.0012f, 0);
            if (particle) particle[2] = *D_L01_00221098[0].texture;
        } else {
            f32 f, g;
            *(Quad_00409070 *)&pos = *(Quad_00409070 *)&entry->a;
            *(Quad_00409070 *)&second = *(Quad_00409070 *)&entry->b;
            pos.w = 1.0f;
            second.w = 1.0f;
            func_0038CDF8(&point, &pos, &second, func_003824E0(0.0f, 1.0f));
            point.x += func_003824E0(-entry->a.w * 0.4f, entry->a.w * 0.4f);
            point.y += func_003824E0(-entry->a.w * 0.4f, entry->a.w * 0.4f);
            point.z += func_003824E0(-entry->a.w * 0.4f, entry->a.w * 0.4f);
            spin = func_L01_00443A18(2.0f, 5.0f);
            f = func_003824E0(0.7f, 1.0f) * entry->a.w;
            func_L01_004713C8(&point, D_L01_001D66B0, (func_00382498(10, 15) * 5 + 2) / 6, core_colour, spin, 0x7F, 0x7F, f * 210000.0f, 2100.0f, -0.0012f, 1);
            spin = -(spin * 2);
            glow_life = func_00382498(10, 15);
            g = f * 6.0f;
            particle = func_L01_004713C8(&point, D_L01_001D66B0, (glow_life * 5 + 2) / 6, glow_colour, spin, 0x30, 0x30, g * 210000.0f, 4200.0f, -0.0012f, 0);
            if (particle) particle[2] = *D_L01_00221098[0].texture;
        }
    }
    return 1;
}
/* localdecomp:end func_L01_00409070 */
