#include "common.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"

/* localdecomp:start func_L01_0045FE28 */
extern s32 func_003883C8(u8 *);
extern void func_003C7CE0(u8 *);
extern u8 *particle_fading_anim_textures_us[];

/* Fades a particle by its timer: sets the alpha byte of its colour from the timer and its +0x20
 * value, picks a texture byte from a table by timer, and frees it with particle_free when
 * timer_tick_short expires. */
void particle_update_fading_anim_us(u8 *object) {
    s32 alpha = *(s16 *)(object + 0xA) * *(s32 *)(object + 0x20) / 27;
    *(u32 *)(object + 4) = (*(u32 *)(object + 4) & 0xFFFFFFu) | (alpha << 24);
    if (func_003883C8(object + 0xA)) {
        func_003C7CE0(object);
    } else {
        object[2] = particle_fading_anim_textures_us[0][(27 - *(s16 *)(object + 0xA)) * 9 / 27];
    }
}
/* localdecomp:end func_L01_0045FE28 */
