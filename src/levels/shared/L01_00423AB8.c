#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L01_00423AB8 */
typedef struct {
    s16 class_id;
    s16 point;
    f32 scale;
} B_00420D88;

typedef struct {
    u8 b0;
    u8 b1;
    u8 pad2[30];
    f32 f20;
    f32 f24;
    f32 f28;
    u8 pad2C[20];
} T_00420D88;

extern u8 D_001D5471;
typedef struct {
    u8 pad0[68];
    s16 count;
    u8 pad46[346];
    u8 *list[1];
} G_00420D88;

extern G_00420D88 D_L01_001E6D80;
extern T_00420D88 D_L01_00244500[];
extern void func_0011A264(void *buf, s32 c, s32 n);
extern void func_L01_0043A430(u8 *m, s32 arg, T_00420D88 *e);

/* With D_001D5471 set, scales joints of the playing scene's mobys by class from a small table.
   The table is zeroed just before use, so as written nothing matches. */
void func_L01_00423AB8(void) {
    B_00420D88 entries[2];
    u8 *moby;
    T_00420D88 *layer;
    s32 i;
    s32 j;
    s32 layer_index;
    f32 scale;

    if (D_001D5471 == 0) {
        return;
    }
    func_0011A264(entries, 0, 8);
    for (i = 0; i < D_L01_001E6D80.count; i++) {
        moby = D_L01_001E6D80.list[i];
        if (*(s32 *)(moby + 84) == 0) {
            for (j = 0; entries[j].class_id != 0; j++) {
                if (*(s16 *)(moby + 170) != entries[j].class_id) {
                    continue;
                }
                scale = entries[j].scale;
                for (layer_index = 0; layer_index < 7; layer_index++) {
                    if (D_L01_00244500[layer_index].b1 == 0) {
                        break;
                    }
                }
                if (layer_index < 7) {
                    layer = &D_L01_00244500[layer_index];
                    func_L01_0043A430(moby, entries[j].point, layer);
                    layer->f20 = scale;
                    layer->f24 = scale;
                    layer->f28 = scale;
                }
            }
        }
    }
}
/* localdecomp:end func_L01_00423AB8 */

/* localdecomp:start func_L01_00423C48 */
extern vu0_v4 D_L01_001E29C0[];
extern void func_0038D000(void *, void *, void *);
extern void func_003C4C18(void *, f32);
extern f32 func_003824E0(f32, f32);
extern s32 func_L01_003303B8(u8 *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern s32 func_L01_004AAC98(s32, s32, void *, s32);

/* Spawns a small explosion with its sound in front of the camera: offset is given in camera
   space, plus a random jitter whose z is scaled by b, and c scales the size. */
void func_L01_00423C48(vu0_v4 *offset, f32 jitter, f32 z_scale, f32 size) {
    vu0_v4 world_offset;
    vu0_v4 position;
    vu0_v4 x;
    vu0_q q;
    s32 effect;

    world_offset = *offset;
    qzero(&position);
    func_0038D000(&world_offset, &world_offset, &D_L01_001E29C0[2]);
    func_003C4C18(&position, jitter);
    z_scale = z_scale * position.z;
    /* x = D[0]: lqc2 into a VU0 register, stored by the compiler (a plain sqc2) */
    __asm__("lqc2 %0, %1" : "=j"(q) : "m"(D_L01_001E29C0[0]));
    *(vu0_q *)&x = q;
    position.z = z_scale;
    /* w += v; w = x + w: one VU0 sequence */
    __asm__(
        "lqc2 $vf2, %1\n\t"
        "lqc2 $vf1, %0\n\t"
        "vadd.xyz $vf1, $vf1, $vf2\n\t"
        "sqc2 $vf1, %0\n\t"
        "lqc2 $vf1, %0\n\t"
        "lqc2 $vf2, %2\n\t"
        "vadd.xyz $vf1, $vf2, $vf1\n\t"
        "sqc2 $vf1, %0"
        : "+m"(position) : "m"(world_offset), "m"(x) : "memory");
    effect = func_L01_003303B8((u8 *)&position, 0, 0x19, 0x14, 0x14, 0x14, 0x2D, 2, size * func_003824E0(0.2f, 0.4f), 0.0f, 0.0f, 2.0f, 1, 1, 1, 0, 1, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
    if (effect != 0) {
        func_L01_004AAC98(0, 0, (void *)effect, 0x1F7B);
    }
}
/* localdecomp:end func_L01_00423C48 */

/* localdecomp:start func_L01_00423DF0 */
extern s32 D_L01_001E6DB4[];
extern void func_0013D3D0(s32);

/* Calls func_0013D3D0(100) when the playing scene is on frame 1. */
void func_L01_00423DF0(void) {
    if (D_L01_001E6DB4[0] == 1) {
        func_0013D3D0(100);
    }
}
/* localdecomp:end func_L01_00423DF0 */
