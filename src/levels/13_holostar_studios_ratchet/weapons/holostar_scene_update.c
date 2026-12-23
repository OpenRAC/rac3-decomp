#include "common.h"

/* localdecomp:start func_L13_004053F0 */
typedef struct { u8 pad0[0x30]; s32 f30; u8 pad34[0x44 - 0x34]; s16 count; u8 pad46[0x1A0 - 0x46]; u8 *mobys[1]; } L_4053F0;
extern L_4053F0 D_L13_001E6480;
extern u8 *D_L13_00238AF0[];
extern s32 D_001D545C;
__asm__(".extern D_L13_001D6A90, 4");
extern f32 D_L13_001D6A90;
extern f32 D_L13_001D6A94;
extern f32 D_L13_001D6A98;
extern void func_L01_00423AB8(void);
extern void func_003A58C0(void *, s32);
extern void func_003A7AF8(void *);
extern void func_L01_00404A10(void *, void *);
extern void func_L01_00451DB8(void *, void *, s32, s32, f32);
extern void func_L01_00404808(void *, void *);
extern void func_L01_00424168(void *);
extern void func_L03_00411778(s32 arg0, s32 arg1);

/* Per-frame hook of the playing cutscene: applies the class joint scales, updates and draws the
   player's ship, pulses the color of some classes and queues glow callbacks for others. On level
   13, scene mode 1 also calls func_L03_00411778 for the span between frames 0x712 and 0x788. */
void func_L13_004053F0(void)
{
    s32 i;
    u8 *moby;
    s16 oclass;
    s32 j;

    func_L01_00423AB8();
    for (i = 0; i < D_L13_001E6480.count; i++) {
        moby = D_L13_001E6480.mobys[i];
        if (moby != 0 && *(s16 *)(moby + 0xAA) == 0xE29) {
            *(u16 *)(moby + 0x34) |= 0x800;
        }
        if (*(s16 *)(moby + 0xAA) == 0xD54) {
            moby[0x63] = 0;
            for (j = 0; D_L13_00238AF0[j] != 0; j++) {
                if (D_L13_00238AF0[j][0x63] != 0) {
                    D_L13_00238AF0[j][0x63] = 1;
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
                func_L01_00451DB8(moby, &D_L13_001D6A90, 0x80505080, 0x80404038, 0.038397245f);
            } else if (oclass == 0x1977) {
                func_L01_00451DB8(moby, &D_L13_001D6A94, 0x8080AAAA, 0x80464646, 0.045378566f);
            } else if (oclass == 0x1766) {
                func_L01_00451DB8(moby, &D_L13_001D6A98, 0x80AAAAFF, 0x80646496, 0.13264504f);
            } else if (oclass == 0x195B || oclass == 0x1B58 || oclass == 0x195C || oclass == 0x175A) {
                func_L01_00404808(func_L01_00424168, moby);
            }
        }
    }
    if (D_001D545C == 0xD && D_L13_001E6480.f30 == 1) {
        func_L03_00411778(0x712, 0x788);
    }
}
/* localdecomp:end func_L13_004053F0 */
