#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L01_003A45F0 */
/* Forgets the moby that launched this one by clearing pvars +0x3B8. */
void mecha_tyhrranoid_clear_launcher(u8 *moby) {
    *(s32 *)(*(u8 **)(moby + 0x68) + 0x3B8) = 0;
}
/* localdecomp:end func_L01_003A45F0 */

/* localdecomp:start func_L01_003A4600 */
extern s32 moby_pool_link(u8 *);
extern void moby_anim_blend(u8 *, s32, s32, s32);

/* Copies behavior settings from another moby's pvars (probably its spawner's) into this
   Mecha-Tyhrranoid's, and resets its animation. The two float settings are copied only when
   positive. */
void mecha_tyhrranoid_copy_spawn_settings(u8 *moby, u8 *source) {
    u8 *pvars = *(u8 **)(moby + 104);
    u8 *link = moby_pool_link(moby);
    s32 *source_pvars = *(s32 **)(source + 104);
    u8 *linked_pvars = *(u8 **)(*(u8 **)(link + 8) + 104);

    *(s32 *)(pvars + 720) = source_pvars[0];
    if (0.0f < ((f32 *)source_pvars)[1]) {
        *(f32 *)(pvars + 724) = ((f32 *)source_pvars)[1];
    }
    *(s32 *)(pvars + 728) = source_pvars[2];
    if (0.0f < ((f32 *)source_pvars)[3]) {
        *(f32 *)(pvars + 732) = ((f32 *)source_pvars)[3];
    }
    *(s32 *)(pvars + 748) = source_pvars[4];
    *(s32 *)(pvars + 760) = source_pvars[5];
    *(s32 *)(pvars + 764) = source_pvars[6];
    *(s32 *)(pvars + 936) = source_pvars[7];
    *(s32 *)(pvars + 944) = source_pvars[8];
    *(s32 *)(pvars + 960) = source_pvars[23];
    *(s32 *)(pvars + 968) = source_pvars[10];
    *(s32 *)(pvars + 972) = source_pvars[11];
    *(s32 *)(pvars + 976) = source_pvars[26];
    *(s32 *)(pvars + 1040) = source_pvars[29];
    *(s32 *)(pvars + 1044) = source_pvars[30];
    *(s32 *)(pvars + 1060) = source_pvars[34];
    *(s32 *)(pvars + 948) = *(s32 *)(linked_pvars + 120);
    if (moby[67] != 0) {
        moby_anim_blend(moby, 0, 0, 0);
    }
}
/* localdecomp:end func_L01_003A4600 */
