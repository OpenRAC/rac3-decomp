#include "common.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"

/*
 * NTSC-U version of `hud_weapon_ammo_text` in src/levels/shared/ui/hud_weapon_icon_set.c.
 * Constants changed from PAL to NTSC-U: 0.06 -> 0.05; 0.94 -> 0.95.
 */
/* localdecomp:start func_L01_00477FD0 */
__asm__(".extern D_L01_001D80E4_00477FD0, 4");
extern f32 D_L01_001D80E4_00477FD0;
extern char hud_weapon_ammo_buffer_us[] __attribute__((section(".sdata")));
extern char D_L01_001D80E8_00477FD0[];
extern char D_L01_001D80F0_00477FD0[];
extern char D_L01_001D80F8_00477FD0[];
extern s32 libc_sprintf(char *, char *, ...);

/* Writes the ammo count for the weapon display and pulses its color below 15 percent of the
   maximum. */
void hud_weapon_ammo_text_us(s32 a, s32 b) {
    if (b == 0) {
        if (a == 0) {
            libc_sprintf(hud_weapon_ammo_buffer_us, D_L01_001D80E8_00477FD0);
        } else {
            libc_sprintf(hud_weapon_ammo_buffer_us, D_L01_001D80F0_00477FD0, a);
        }
        D_L01_001D80E4_00477FD0 = 0.0f;
        return;
    }
    if ((f32)a < (f32)b * 0.15f) {
        D_L01_001D80E4_00477FD0 = D_L01_001D80E4_00477FD0 + 0.0500000007f;
        if (2.0f <= D_L01_001D80E4_00477FD0) {
            D_L01_001D80E4_00477FD0 = D_L01_001D80E4_00477FD0 - 2.0f;
        }
    } else {
        if (1.0f < D_L01_001D80E4_00477FD0) {
            D_L01_001D80E4_00477FD0 = 2.0f - D_L01_001D80E4_00477FD0;
        }
        D_L01_001D80E4_00477FD0 = D_L01_001D80E4_00477FD0 * 0.949999988f;
    }
    libc_sprintf(hud_weapon_ammo_buffer_us, D_L01_001D80F8_00477FD0, a, b);
}
/* localdecomp:end func_L01_00477FD0 */
