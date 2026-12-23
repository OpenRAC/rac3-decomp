#include "common.h"

/* localdecomp:start func_L08_00407380 */
typedef int u128_t_407380 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_407380;
typedef struct {
    u8 pad0[0x30];
    s32 mode;
    s32 timer;
    u8 pad38[0xC];
    s16 count;
    u8 pad46[0x1A0 - 0x46];
    u8 *mobys[1];
} G_407380;
extern G_407380 D_L08_001E6080;
extern u8 *D_L08_002386F0[];
extern u8 D_L08_001D6A90[4];
extern u8 D_L08_001D6A94[4];
extern u8 D_L08_001D6A98[4];
__asm__(".extern D_L08_001D6A90, 4");
extern s32 D_001D545C;
__asm__(".extern D_001D545C, 16");
extern void func_L01_00423AB8(void);
extern void func_003A58C0(void *, s32);
extern void func_003A7AF8(void *);
extern void func_L01_00404A10(void *, void *);
extern void func_L01_00451DB8(void *, void *, s32, s32, f32);
extern void func_L01_00424168(void *);
extern void func_L01_00404808(void *, void *);
extern void func_L08_004070C0(s32, void *, s32, s32, s32, s32, s32, s32, s32, f32, f32);

/* from func_L10_00407D40 (the same code in level 10) */
void func_L08_00407380(void) {
    s32 i;
    u8 *moby;
    s32 class_id;
    s32 j;
    V4_407380 offset;

    func_L01_00423AB8();
    for (i = 0; i < D_L08_001E6080.count; i++) {
        moby = D_L08_001E6080.mobys[i];
        if (moby != 0 && *(s16 *)(moby + 0xAA) == 0xE29) {
            *(u16 *)(moby + 0x34) |= 0x800;
        }
        if (*(s16 *)(moby + 0xAA) == 0xD54) {
            moby[0x63] = 0;
            for (j = 0; D_L08_002386F0[j] != 0; j++) {
                if (D_L08_002386F0[j][0x63] != 0) {
                    D_L08_002386F0[j][0x63] = 1;
                }
            }
            func_003A58C0(moby, 0);
            func_L01_00404A10(func_003A7AF8, moby);
        }
        if (moby == 0) {
            continue;
        }
        class_id = *(s16 *)(moby + 0xAA);
        if (class_id == 0xFA0) {
            if (*(u8 **)(moby + 0x68) != 0) {
                func_L01_00451DB8(moby, *(u8 **)(moby + 0x68) + 0xC, 0x80AAAAD2, 0x80396464, 0.073303834f);
            }
        } else if (class_id == 0x1DEE || class_id == 0x19BC) {
            func_L01_00451DB8(moby, D_L08_001D6A90, 0x80505080, 0x80404038, 0.038397245f);
        } else if (class_id == 0x1977) {
            func_L01_00451DB8(moby, D_L08_001D6A94, 0x8080AAAA, 0x80464646, 0.045378566f);
        } else if (class_id == 0x1766) {
            func_L01_00451DB8(moby, D_L08_001D6A98, 0x80AAAAFF, 0x80646496, 0.13264504f);
        } else if (class_id == 0x195B || class_id == 0x1B58 || class_id == 0x195C || class_id == 0x175A) {
            func_L01_00404808(func_L01_00424168, moby);
        }
    }
    if (D_001D545C == 8) {
        if (D_L08_001E6080.mode == 1 && D_L08_001E6080.timer == 0x2C2) {
            *(u128_t_407380 *)&offset = 0;
            offset.x = -0.6f;
            offset.z = -1.0f;
            func_L08_004070C0(2, &offset, 0xF, 5, 0x64, 0x32, 0x20208000, 0x20408020, 0x50408020, 1.0f, 1.0f);
        }
    }
}
/* localdecomp:end func_L08_00407380 */
