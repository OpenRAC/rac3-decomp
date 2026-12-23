#include "common.h"

/* localdecomp:start func_L04_00434098 */
typedef struct { u8 pad0[0x30]; s32 f30; u8 pad34[0x44 - 0x34]; s16 count; u8 pad46[0x1A0 - 0x46]; u8 *mobys[1]; } L_41DF08;
extern L_41DF08 D_L04_001E6B80;
extern u8 *D_L04_002397F0[];
extern s32 D_001D545C;
__asm__(".extern D_L04_001D6A90, 4");
extern f32 D_L04_001D6A90;
extern f32 D_L04_001D6A94;
extern f32 D_L04_001D6A98;
extern void func_L01_00423AB8(void);
extern void func_003A58C0(void *, s32);
extern void func_003A7AF8(void *);
extern void func_L01_00404A10(void *, void *);
extern void func_L01_00451DB8(void *, void *, s32, s32, f32);
extern void func_L01_00404808(void *, void *);
extern void func_L01_00424168(void *);
extern void func_L04_004CA0B0(void);

/* Per-frame update of the Marcadia cutscenes: sets up color pulses, draw callbacks and other
   fix-ups for the playing scene's mobys by class, and runs an extra effect during scene 5 on
   level 4. */
void func_L04_00434098(void)
{
    s32 i;
    u8 *moby;
    s16 oclass;
    s32 j;

    func_L01_00423AB8();
    for (i = 0; i < D_L04_001E6B80.count; i++) {
        moby = D_L04_001E6B80.mobys[i];
        if (moby != 0 && *(s16 *)(moby + 0xAA) == 0xE29) {
            *(u16 *)(moby + 0x34) |= 0x800;
        }
        if (*(s16 *)(moby + 0xAA) == 0xD54) {
            moby[0x63] = 0;
            for (j = 0; D_L04_002397F0[j] != 0; j++) {
                if (D_L04_002397F0[j][0x63] != 0) {
                    D_L04_002397F0[j][0x63] = 1;
                }
            }
            func_003A58C0(moby, 0);
            func_L01_00404A10(func_003A7AF8, moby);
        }
        if (moby != 0) {
            oclass = *(s16 *)(moby + 0xAA);
            if (oclass == 0xFA0) {
                if (*(u8 **)(moby + 0x68) != 0) {
                    func_L01_00451DB8(moby, *(u8 **)(moby + 0x68) + 0xC, 0x80AAAAD2, 0x80396464, 0.07330383f);
                }
            } else if (oclass == 0x1DEE || oclass == 0x19BC) {
                func_L01_00451DB8(moby, &D_L04_001D6A90, 0x80505080, 0x80404038, 0.038397245f);
            } else if (oclass == 0x1977) {
                func_L01_00451DB8(moby, &D_L04_001D6A94, 0x8080AAAA, 0x80464646, 0.045378566f);
            } else if (oclass == 0x1766) {
                func_L01_00451DB8(moby, &D_L04_001D6A98, 0x80AAAAFF, 0x80646496, 0.13264504f);
            } else if (oclass == 0x195B || oclass == 0x1B58 || oclass == 0x195C || oclass == 0x175A) {
                func_L01_00404808(func_L01_00424168, moby);
            }
        }
    }
    if (D_001D545C == 4 && D_L04_001E6B80.f30 == 5) {
        func_L04_004CA0B0();
    }
}
/* localdecomp:end func_L04_00434098 */
