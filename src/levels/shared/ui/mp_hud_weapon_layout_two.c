#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

/* declared by functions of L39_005DA870.c, which this file was cut from */
extern s32 *mp_local_player_count;
extern void gui_model_set_frame(s32, f32);

/* localdecomp:start func_L39_005DB370 */
extern s32 *mp_local_player_count;
extern s32 gui_element_set_position(s32, f32, f32);
extern s32 gui_element_set_size(s32, f32, f32);
extern void mp_hud_weapon_layout_single(void);
extern void mp_hud_weapon_layout_multi(void);

/* Places and sizes the player HUD's elements for the layouts other than two views, then applies
   the gauge layout for one view or for more. */
void mp_hud_weapon_layout(void)
{
    gui_element_set_position(0x20006, 0.076f, 0.08885f);
    gui_element_set_position(0x20007, 0.074f, 0.189f);
    gui_element_set_position(0x20008, 0.074f, 0.258f);
    gui_element_set_size(0x20006, 0.057749998f, 0.07107692f);
    gui_element_set_size(0x20007, 0.040599998f, 0.04996923f);
    gui_element_set_size(0x20008, 0.040599998f, 0.04996923f);
    gui_element_set_position(0x20005, 0.3235f, 0.058f);
    gui_element_set_size(0x20005, 1.1f, 1.1f);
    if (*mp_local_player_count != 1)
        gui_element_set_size(0x20005, 0.5f, 0.5f);
    gui_element_set_position(0x20011, 0.412f, 0.422f);
    gui_element_set_position(0x20010, 0.412f, 0.422f);
    gui_element_set_size(0x20011, 0.8f, 0.78f);
    gui_element_set_size(0x20010, 0.8f, 0.78f);
    gui_element_set_position(0x20012, 0.074f, 0.224f);
    gui_element_set_size(0x20012, 0.05f, 0.005f);
    gui_element_set_position(0x2000B, 0.124f, 0.073f);
    gui_element_set_size(0x2000B, 0.0f, 0.0f);
    if (*mp_local_player_count == 1)
        mp_hud_weapon_layout_single();
    else
        mp_hud_weapon_layout_multi();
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
extern s32 gui_element_set_position(s32, f32, f32);
extern s32 gui_element_set_size(s32, f32, f32);

/* Places the HUD's label, gauge and bar elements for a single view. */
void mp_hud_weapon_layout_single(void) {
    gui_element_set_position(0x2000A, D_001D8044_sda, D_001D8048_sda);
    gui_element_set_size(0x2000A, D_001D804C_sda, D_001D8050_sda);
    gui_element_set_position(0x20009, D_001D8054_sda, D_001D8058_sda);
    gui_element_set_size(0x20009, D_001D805C_sda, D_001D8060_sda);
    gui_model_set_frame(0x20009, 0.0f);
    gui_element_set_position(0x2000E, D_001D8064_sda, D_001D8068_sda);
    gui_element_set_position(0x2000D, D_001D8064_sda, D_001D8068_sda);
    gui_element_set_size(0x2000E, D_001D806C_sda, D_001D8070_sda);
    gui_element_set_size(0x2000D, D_001D806C_sda, D_001D8070_sda);
    gui_element_set_position(0x2000F, 0.9265f, 0.689f);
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
extern s32 gui_element_set_position(s32, f32, f32);
extern s32 gui_element_set_size(s32, f32, f32);

/* Places the HUD's label, gauge and bar elements for the multi-view layout that is not two
   views. */
void mp_hud_weapon_layout_multi(void) {
    gui_element_set_size(0x20005, 0.5f, 0.5f);
    gui_element_set_position(0x2000A, D_001D8074_sda, D_001D8078_sda);
    gui_element_set_size(0x2000A, D_001D807C_sda, D_001D8080_sda);
    gui_element_set_position(0x20009, D_001D8084_sda, D_001D8088_sda);
    gui_element_set_size(0x20009, D_001D808C_sda, D_001D8090_sda);
    gui_model_set_frame(0x20009, 0.0f);
    gui_element_set_position(0x2000E, D_001D8094_sda, D_001D8098_sda);
    gui_element_set_position(0x2000D, D_001D8094_sda, D_001D8098_sda);
    gui_element_set_size(0x2000E, D_001D809C_sda, D_001D80A0_sda);
    gui_element_set_size(0x2000D, D_001D809C_sda, D_001D80A0_sda);
    gui_element_set_position(0x2000F, 0.9265f, 0.572f);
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
extern s32 gui_element_set_position(s32, f32, f32);
extern s32 gui_element_set_size(s32, f32, f32);

/* Places and sizes all the player HUD's elements for the two-view layout, from tunable globals. */
void mp_hud_weapon_layout_two(void)
{
    gui_element_set_position(0x20004, D_001D80A4_sda, D_001D80A8_sda);
    gui_element_set_size(0x20003, D_001D80AC_sda, D_001D80B0_sda);
    gui_element_set_position(0x20003, D_001D80A4_sda, D_001D80A8_sda);
    gui_element_set_size(0x20004, D_001D80AC_sda, D_001D80B0_sda);
    gui_element_set_position(0x20006, D_001D80B4_sda, D_001D80B8_sda);
    gui_element_set_position(0x20007, D_001D80BC_sda, D_001D80C0_sda);
    gui_element_set_position(0x20008, D_001D80C4_sda, D_001D80C8_sda);
    gui_element_set_size(0x20006, D_001D80D4_sda, D_001D80D8_sda);
    gui_element_set_size(0x20007, D_001D80D4_sda, D_001D80D8_sda);
    gui_element_set_size(0x20008, D_001D80D4_sda, D_001D80D8_sda);
    gui_element_set_position(0x20005, D_001D80CC_sda, D_001D80D0_sda);
    gui_element_set_size(0x20005, D_001D80DC_sda, D_001D80E0_sda);
    gui_element_set_position(0x2000A, D_001D80E4_sda, D_001D80E8_sda);
    gui_element_set_size(0x2000A, D_001D80EC_sda, D_001D80F0_sda);
    gui_element_set_position(0x20009, D_001D80F4_sda, D_001D80F8_sda);
    gui_element_set_size(0x20009, D_001D80FC_sda, D_001D8100_sda);
    gui_element_set_position(0x2000B, D_001D8104_sda, D_001D8108_sda);
    gui_element_set_size(0x2000B, 0.0f, 0.0f);
    gui_element_set_position(0x20011, D_001D8114_sda, D_001D8118_sda);
    gui_element_set_size(0x20011, D_001D810C_sda, D_001D8110_sda);
    gui_element_set_position(0x20010, D_001D8114_sda, D_001D8118_sda);
    gui_element_set_size(0x20010, D_001D810C_sda, D_001D8110_sda);
    gui_element_set_position(0x20012, D_001D811C_sda, D_001D8120_sda);
    gui_element_set_size(0x20012, D_001D8124_sda, D_001D8128_sda);
    gui_element_set_position(0x2000E, D_001D812C_sda, D_001D8130_sda);
    gui_element_set_position(0x2000D, D_001D812C_sda, D_001D8130_sda);
    gui_element_set_size(0x2000E, D_001D8134_sda, D_001D8138_sda);
    gui_element_set_size(0x2000D, D_001D8134_sda, D_001D8138_sda);
    gui_element_set_position(0x2000F, 0.929f, 0.56f);
}
/* localdecomp:end func_L39_005DB800 */
