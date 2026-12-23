#include "common.h"

/* declared by functions of L39_005DA870.c, which this file was cut from */
extern s32 *D_L39_00241120;
extern void func_L01_005169C8(s32, f32);

/* localdecomp:start func_L39_005DB370 */
extern s32 *D_L39_00241120;
extern s32 func_L01_00516470(s32, f32, f32);
extern s32 func_L01_00517538(s32, f32, f32);
extern void func_L39_005DB618(void);
extern void func_L39_005DB700(void);

/* Places and sizes the player HUD's elements for the layouts other than two views, then applies
   the gauge layout for one view or for more. */
void func_L39_005DB370(void)
{
    func_L01_00516470(0x20006, 0.076f, 0.08885f);
    func_L01_00516470(0x20007, 0.074f, 0.189f);
    func_L01_00516470(0x20008, 0.074f, 0.258f);
    func_L01_00517538(0x20006, 0.057749998f, 0.07107692f);
    func_L01_00517538(0x20007, 0.040599998f, 0.04996923f);
    func_L01_00517538(0x20008, 0.040599998f, 0.04996923f);
    func_L01_00516470(0x20005, 0.3235f, 0.058f);
    func_L01_00517538(0x20005, 1.1f, 1.1f);
    if (*D_L39_00241120 != 1)
        func_L01_00517538(0x20005, 0.5f, 0.5f);
    func_L01_00516470(0x20011, 0.412f, 0.422f);
    func_L01_00516470(0x20010, 0.412f, 0.422f);
    func_L01_00517538(0x20011, 0.8f, 0.78f);
    func_L01_00517538(0x20010, 0.8f, 0.78f);
    func_L01_00516470(0x20012, 0.074f, 0.224f);
    func_L01_00517538(0x20012, 0.05f, 0.005f);
    func_L01_00516470(0x2000B, 0.124f, 0.073f);
    func_L01_00517538(0x2000B, 0.0f, 0.0f);
    if (*D_L39_00241120 == 1)
        func_L39_005DB618();
    else
        func_L39_005DB700();
}
/* localdecomp:end func_L39_005DB370 */

/* localdecomp:start func_L39_005DB618 */
__asm__(".extern D_001D8044_sda, 4");
extern f32 D_001D8044_sda;
__asm__(".extern D_001D8048_sda, 4");
extern f32 D_001D8048_sda;
__asm__(".extern D_001D804C_sda, 4");
extern f32 D_001D804C_sda;
__asm__(".extern D_001D8050_sda, 4");
extern f32 D_001D8050_sda;
__asm__(".extern D_001D8054_sda, 4");
extern f32 D_001D8054_sda;
__asm__(".extern D_001D8058_sda, 4");
extern f32 D_001D8058_sda;
__asm__(".extern D_001D805C_sda, 4");
extern f32 D_001D805C_sda;
__asm__(".extern D_001D8060_sda, 4");
extern f32 D_001D8060_sda;
__asm__(".extern D_001D8064_sda, 4");
extern f32 D_001D8064_sda;
__asm__(".extern D_001D8068_sda, 4");
extern f32 D_001D8068_sda;
__asm__(".extern D_001D806C_sda, 4");
extern f32 D_001D806C_sda;
__asm__(".extern D_001D8070_sda, 4");
extern f32 D_001D8070_sda;
extern s32 func_L01_00516470(s32, f32, f32);
extern s32 func_L01_00517538(s32, f32, f32);

/* Places the HUD's label, gauge and bar elements for a single view. */
void func_L39_005DB618(void) {
    func_L01_00516470(0x2000A, D_001D8044_sda, D_001D8048_sda);
    func_L01_00517538(0x2000A, D_001D804C_sda, D_001D8050_sda);
    func_L01_00516470(0x20009, D_001D8054_sda, D_001D8058_sda);
    func_L01_00517538(0x20009, D_001D805C_sda, D_001D8060_sda);
    func_L01_005169C8(0x20009, 0.0f);
    func_L01_00516470(0x2000E, D_001D8064_sda, D_001D8068_sda);
    func_L01_00516470(0x2000D, D_001D8064_sda, D_001D8068_sda);
    func_L01_00517538(0x2000E, D_001D806C_sda, D_001D8070_sda);
    func_L01_00517538(0x2000D, D_001D806C_sda, D_001D8070_sda);
    func_L01_00516470(0x2000F, 0.9265f, 0.689f);
}
/* localdecomp:end func_L39_005DB618 */

/* localdecomp:start func_L39_005DB700 */
__asm__(".extern D_001D8074_sda, 4");
extern f32 D_001D8074_sda;
__asm__(".extern D_001D8078_sda, 4");
extern f32 D_001D8078_sda;
__asm__(".extern D_001D807C_sda, 4");
extern f32 D_001D807C_sda;
__asm__(".extern D_001D8080_sda, 4");
extern f32 D_001D8080_sda;
__asm__(".extern D_001D8084_sda, 4");
extern f32 D_001D8084_sda;
__asm__(".extern D_001D8088_sda, 4");
extern f32 D_001D8088_sda;
__asm__(".extern D_001D808C_sda, 4");
extern f32 D_001D808C_sda;
__asm__(".extern D_001D8090_sda, 4");
extern f32 D_001D8090_sda;
__asm__(".extern D_001D8094_sda, 4");
extern f32 D_001D8094_sda;
__asm__(".extern D_001D8098_sda, 4");
extern f32 D_001D8098_sda;
__asm__(".extern D_001D809C_sda, 4");
extern f32 D_001D809C_sda;
__asm__(".extern D_001D80A0_sda, 4");
extern f32 D_001D80A0_sda;
extern s32 func_L01_00516470(s32, f32, f32);
extern s32 func_L01_00517538(s32, f32, f32);

/* Places the HUD's label, gauge and bar elements for the multi-view layout that is not two
   views. */
void func_L39_005DB700(void) {
    func_L01_00517538(0x20005, 0.5f, 0.5f);
    func_L01_00516470(0x2000A, D_001D8074_sda, D_001D8078_sda);
    func_L01_00517538(0x2000A, D_001D807C_sda, D_001D8080_sda);
    func_L01_00516470(0x20009, D_001D8084_sda, D_001D8088_sda);
    func_L01_00517538(0x20009, D_001D808C_sda, D_001D8090_sda);
    func_L01_005169C8(0x20009, 0.0f);
    func_L01_00516470(0x2000E, D_001D8094_sda, D_001D8098_sda);
    func_L01_00516470(0x2000D, D_001D8094_sda, D_001D8098_sda);
    func_L01_00517538(0x2000E, D_001D809C_sda, D_001D80A0_sda);
    func_L01_00517538(0x2000D, D_001D809C_sda, D_001D80A0_sda);
    func_L01_00516470(0x2000F, 0.9265f, 0.572f);
}
/* localdecomp:end func_L39_005DB700 */

/* localdecomp:start func_L39_005DB800 */
__asm__(".extern D_001D80A4_sda, 4");
__asm__(".extern D_001D80A8_sda, 4");
__asm__(".extern D_001D80AC_sda, 4");
__asm__(".extern D_001D80B0_sda, 4");
__asm__(".extern D_001D80B4_sda, 4");
__asm__(".extern D_001D80B8_sda, 4");
__asm__(".extern D_001D80BC_sda, 4");
__asm__(".extern D_001D80C0_sda, 4");
__asm__(".extern D_001D80C4_sda, 4");
__asm__(".extern D_001D80C8_sda, 4");
__asm__(".extern D_001D80CC_sda, 4");
__asm__(".extern D_001D80D0_sda, 4");
__asm__(".extern D_001D80D4_sda, 4");
__asm__(".extern D_001D80D8_sda, 4");
__asm__(".extern D_001D80DC_sda, 4");
__asm__(".extern D_001D80E0_sda, 4");
__asm__(".extern D_001D80E4_sda, 4");
__asm__(".extern D_001D80E8_sda, 4");
__asm__(".extern D_001D80EC_sda, 4");
__asm__(".extern D_001D80F0_sda, 4");
__asm__(".extern D_001D80F4_sda, 4");
__asm__(".extern D_001D80F8_sda, 4");
__asm__(".extern D_001D80FC_sda, 4");
__asm__(".extern D_001D8100_sda, 4");
__asm__(".extern D_001D8104_sda, 4");
__asm__(".extern D_001D8108_sda, 4");
__asm__(".extern D_001D810C_sda, 4");
__asm__(".extern D_001D8110_sda, 4");
__asm__(".extern D_001D8114_sda, 4");
__asm__(".extern D_001D8118_sda, 4");
__asm__(".extern D_001D811C_sda, 4");
__asm__(".extern D_001D8120_sda, 4");
__asm__(".extern D_001D8124_sda, 4");
__asm__(".extern D_001D8128_sda, 4");
__asm__(".extern D_001D812C_sda, 4");
__asm__(".extern D_001D8130_sda, 4");
__asm__(".extern D_001D8134_sda, 4");
__asm__(".extern D_001D8138_sda, 4");
extern f32 D_001D80A4_sda;
extern f32 D_001D80A8_sda;
extern f32 D_001D80AC_sda;
extern f32 D_001D80B0_sda;
extern f32 D_001D80B4_sda;
extern f32 D_001D80B8_sda;
extern f32 D_001D80BC_sda;
extern f32 D_001D80C0_sda;
extern f32 D_001D80C4_sda;
extern f32 D_001D80C8_sda;
extern f32 D_001D80CC_sda;
extern f32 D_001D80D0_sda;
extern f32 D_001D80D4_sda;
extern f32 D_001D80D8_sda;
extern f32 D_001D80DC_sda;
extern f32 D_001D80E0_sda;
extern f32 D_001D80E4_sda;
extern f32 D_001D80E8_sda;
extern f32 D_001D80EC_sda;
extern f32 D_001D80F0_sda;
extern f32 D_001D80F4_sda;
extern f32 D_001D80F8_sda;
extern f32 D_001D80FC_sda;
extern f32 D_001D8100_sda;
extern f32 D_001D8104_sda;
extern f32 D_001D8108_sda;
extern f32 D_001D810C_sda;
extern f32 D_001D8110_sda;
extern f32 D_001D8114_sda;
extern f32 D_001D8118_sda;
extern f32 D_001D811C_sda;
extern f32 D_001D8120_sda;
extern f32 D_001D8124_sda;
extern f32 D_001D8128_sda;
extern f32 D_001D812C_sda;
extern f32 D_001D8130_sda;
extern f32 D_001D8134_sda;
extern f32 D_001D8138_sda;
extern s32 func_L01_00516470(s32, f32, f32);
extern s32 func_L01_00517538(s32, f32, f32);

/* Places and sizes all the player HUD's elements for the two-view layout, from tunable globals. */
void func_L39_005DB800(void)
{
    func_L01_00516470(0x20004, D_001D80A4_sda, D_001D80A8_sda);
    func_L01_00517538(0x20003, D_001D80AC_sda, D_001D80B0_sda);
    func_L01_00516470(0x20003, D_001D80A4_sda, D_001D80A8_sda);
    func_L01_00517538(0x20004, D_001D80AC_sda, D_001D80B0_sda);
    func_L01_00516470(0x20006, D_001D80B4_sda, D_001D80B8_sda);
    func_L01_00516470(0x20007, D_001D80BC_sda, D_001D80C0_sda);
    func_L01_00516470(0x20008, D_001D80C4_sda, D_001D80C8_sda);
    func_L01_00517538(0x20006, D_001D80D4_sda, D_001D80D8_sda);
    func_L01_00517538(0x20007, D_001D80D4_sda, D_001D80D8_sda);
    func_L01_00517538(0x20008, D_001D80D4_sda, D_001D80D8_sda);
    func_L01_00516470(0x20005, D_001D80CC_sda, D_001D80D0_sda);
    func_L01_00517538(0x20005, D_001D80DC_sda, D_001D80E0_sda);
    func_L01_00516470(0x2000A, D_001D80E4_sda, D_001D80E8_sda);
    func_L01_00517538(0x2000A, D_001D80EC_sda, D_001D80F0_sda);
    func_L01_00516470(0x20009, D_001D80F4_sda, D_001D80F8_sda);
    func_L01_00517538(0x20009, D_001D80FC_sda, D_001D8100_sda);
    func_L01_00516470(0x2000B, D_001D8104_sda, D_001D8108_sda);
    func_L01_00517538(0x2000B, 0.0f, 0.0f);
    func_L01_00516470(0x20011, D_001D8114_sda, D_001D8118_sda);
    func_L01_00517538(0x20011, D_001D810C_sda, D_001D8110_sda);
    func_L01_00516470(0x20010, D_001D8114_sda, D_001D8118_sda);
    func_L01_00517538(0x20010, D_001D810C_sda, D_001D8110_sda);
    func_L01_00516470(0x20012, D_001D811C_sda, D_001D8120_sda);
    func_L01_00517538(0x20012, D_001D8124_sda, D_001D8128_sda);
    func_L01_00516470(0x2000E, D_001D812C_sda, D_001D8130_sda);
    func_L01_00516470(0x2000D, D_001D812C_sda, D_001D8130_sda);
    func_L01_00517538(0x2000E, D_001D8134_sda, D_001D8138_sda);
    func_L01_00517538(0x2000D, D_001D8134_sda, D_001D8138_sda);
    func_L01_00516470(0x2000F, 0.929f, 0.56f);
}
/* localdecomp:end func_L39_005DB800 */
