#include "common.h"

/* localdecomp:start func_L12_00425A50 */
typedef int u128_t_425A50 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_425A50;
typedef struct {
    u8 pad0[0x30];
    s32 mode;
    s32 timer;
    u8 pad38[0xC];
    s16 count;
    u8 pad46[0x1A0 - 0x46];
    u8 *mobys[1];
} G_425A50;
extern G_425A50 D_L12_001E6AC0;
extern u8 *D_L12_0023A9B0[];
extern u8 D_L12_001D6AE0[4];
extern u8 D_L12_001D6AE4[4];
extern u8 D_L12_001D6AE8[4];
extern s32 D_001D545C;
extern u8 D_L12_001E2720[];
__asm__(".extern D_L12_001D6AE0, 4");
extern void func_L01_00423AB8(void);
extern void func_003A58C0(void *, s32);
extern void func_003A7AF8(void *);
extern void func_L01_00404A10(void *, void *);
extern void func_L01_00451DB8(void *, void *, s32, s32, f32);
extern void func_L01_00424168(void *);
extern void func_L01_00404808(void *, void *);
extern void func_L01_00423DF0(void);
extern void func_L01_00423C48(void *, f32, f32, f32);
extern void func_0038CF68(void *, void *, f32);
extern s32 func_00382468(s32);
extern void func_L12_004258A8(u8 *, void *, void *, void *);

/* Per-frame hook of the playing cutscene: applies the class joint scales, updates and draws the
   player's ship, pulses the color of some classes and queues glow callbacks for others. On level
   12, scene mode 2 sets +0xB4 on every scene moby, and early in mode 3 it fills the view with
   crossing bolts and small explosions. */
void func_L12_00425A50(void) {
    s32 i;
    u8 *moby;
    s32 oclass;
    s32 j;
    u8 **p;
    G_425A50 *scene;
    V4_425A50 ahead;
    V4_425A50 near_side;
    V4_425A50 far_side;
    V4_425A50 camera_offset;

    func_L01_00423AB8();
    for (i = 0; i < D_L12_001E6AC0.count; i++) {
        moby = D_L12_001E6AC0.mobys[i];
        if (moby != 0 && *(s16 *)(moby + 0xAA) == 0xE29) {
            *(u16 *)(moby + 0x34) |= 0x800;
        }
        if (*(s16 *)(moby + 0xAA) == 0xD54) {
            moby[0x63] = 0;
            for (j = 0; D_L12_0023A9B0[j] != 0; j++) {
                if (D_L12_0023A9B0[j][0x63] != 0) {
                    D_L12_0023A9B0[j][0x63] = 1;
                }
            }
            func_003A58C0(moby, 0);
            func_L01_00404A10(func_003A7AF8, moby);
        }
        if (moby == 0) {
            continue;
        }
        oclass = *(s16 *)(moby + 0xAA);
        if (oclass == 0xFA0) {
            if (*(u8 **)(moby + 0x68) != 0) {
                func_L01_00451DB8(moby, *(u8 **)(moby + 0x68) + 0xC, 0x80AAAAD2, 0x80396464, 0.073303834f);
            }
        } else if (oclass == 0x1DEE || oclass == 0x19BC) {
            func_L01_00451DB8(moby, D_L12_001D6AE0, 0x80505080, 0x80404038, 0.038397245f);
        } else if (oclass == 0x1977) {
            func_L01_00451DB8(moby, D_L12_001D6AE4, 0x8080AAAA, 0x80464646, 0.045378566f);
        } else if (oclass == 0x1766) {
            func_L01_00451DB8(moby, D_L12_001D6AE8, 0x80AAAAFF, 0x80646496, 0.13264504f);
        } else if (oclass == 0x195B || oclass == 0x1B58 || oclass == 0x195C || oclass == 0x175A) {
            func_L01_00404808(func_L01_00424168, moby);
        }
    }
    if (D_001D545C == 0xC) {
        scene = &D_L12_001E6AC0;
        if (scene->mode == 2) {
            for (i = 0; i < D_L12_001E6AC0.count; i++) {
                *(s16 *)(D_L12_001E6AC0.mobys[i] + 0xB4) = 1;
            }
        } else if (scene->mode == 3 && scene->timer < 0x308) {
            func_L01_00423DF0();
            func_0038CF68(&ahead, D_L12_001E2720, 10.0f);
            if (func_00382468(2) == 0) {
                func_0038CF68(&near_side, D_L12_001E2720 + 0x10, -15.0f);
                func_0038CF68(&far_side, D_L12_001E2720 + 0x10, -25.0f);
            } else {
                func_0038CF68(&near_side, D_L12_001E2720 + 0x10, 15.0f);
                func_0038CF68(&far_side, D_L12_001E2720 + 0x10, 25.0f);
            }
            if (func_00382468(5) == 0) {
                func_L12_004258A8(D_L12_001E6AC0.mobys[0], &ahead, &near_side, &far_side);
            }
            if (D_L12_001E6AC0.timer % 20 == 0 && func_00382468(3) == 0) {
                *(u128_t_425A50 *)&camera_offset = 0;
                camera_offset.x = 18.0f;
                camera_offset.z = -2.0f;
                func_L01_00423C48(&camera_offset, 8.0f, 0.5f, 2.0f);
            }
        }
    }
}
/* localdecomp:end func_L12_00425A50 */
