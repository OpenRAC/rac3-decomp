#include "common.h"

/* localdecomp:start func_L05_0041DF08 */
typedef struct { u8 pad0[0x30]; s32 f30; u8 pad34[0x44 - 0x34]; s16 count; u8 pad46[0x1A0 - 0x46]; u8 *mobys[1]; } L_41DF08;
extern L_41DF08 D_L05_001E6A40;
extern u8 *D_L05_0023A330[];
extern s32 D_001D545C;
__asm__(".extern D_L05_001D6A90, 4");
extern f32 D_L05_001D6A90;
extern f32 D_L05_001D6A94;
extern f32 D_L05_001D6A98;
extern void func_L01_00423AB8(void);
extern void func_003A58C0(void *, s32);
extern void func_003A7AF8(void *);
extern void func_L01_00404A10(void *, void *);
extern void func_L01_00451DB8(void *, void *, s32, s32, f32);
extern void func_L01_00404808(void *, void *);
extern void func_L01_00424168(void *);
extern void func_L04_004CA0B0(void);

/* Per-frame hook for the level's cutscenes: applies class-specific effects to the scene's mobys
   (flags, color pulses, draw callbacks) and runs an extra lighting step in scene 4 of level 5. */
void func_L05_0041DF08(void)
{
    s32 i;
    u8 *moby;
    s16 class_id;
    s32 j;

    func_L01_00423AB8();
    for (i = 0; i < D_L05_001E6A40.count; i++) {
        moby = D_L05_001E6A40.mobys[i];
        if (moby != 0 && *(s16 *)(moby + 0xAA) == 0xE29) {
            *(u16 *)(moby + 0x34) |= 0x800;
        }
        if (*(s16 *)(moby + 0xAA) == 0xD54) {
            moby[0x63] = 0;
            for (j = 0; D_L05_0023A330[j] != 0; j++) {
                if (D_L05_0023A330[j][0x63] != 0) {
                    D_L05_0023A330[j][0x63] = 1;
                }
            }
            func_003A58C0(moby, 0);
            func_L01_00404A10(func_003A7AF8, moby);
        }
        if (moby != 0) {
            class_id = *(s16 *)(moby + 0xAA);
            if (class_id == 0xFA0) {
                if (*(u8 **)(moby + 0x68) != 0) {
                    func_L01_00451DB8(moby, *(u8 **)(moby + 0x68) + 0xC, 0x80AAAAD2, 0x80396464, 0.07330383f);
                }
            } else if (class_id == 0x1DEE || class_id == 0x19BC) {
                func_L01_00451DB8(moby, &D_L05_001D6A90, 0x80505080, 0x80404038, 0.038397245f);
            } else if (class_id == 0x1977) {
                func_L01_00451DB8(moby, &D_L05_001D6A94, 0x8080AAAA, 0x80464646, 0.045378566f);
            } else if (class_id == 0x1766) {
                func_L01_00451DB8(moby, &D_L05_001D6A98, 0x80AAAAFF, 0x80646496, 0.13264504f);
            } else if (class_id == 0x195B || class_id == 0x1B58 || class_id == 0x195C || class_id == 0x175A) {
                func_L01_00404808(func_L01_00424168, moby);
            }
        }
    }
    if (D_001D545C == 5 && D_L05_001E6A40.f30 == 4) {
        func_L04_004CA0B0();
    }
}
/* localdecomp:end func_L05_0041DF08 */
