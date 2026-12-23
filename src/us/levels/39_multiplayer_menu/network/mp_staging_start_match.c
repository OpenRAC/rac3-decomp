#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_006C4448 (src/levels/39_multiplayer_menu/L39_006C4448.c) */
/* localdecomp:start func_L39_006C1930 */
__asm__(".extern D_L39_002417C0, 16");
__asm__(".extern D_L39_002412A0, 16");


typedef struct {
    u8 pad[0xF0];
    void (*fF0)(void *);
} StagingWidgetMethods;

extern u8 *mp_match_settings_ptr_us;
extern s32 *mp_local_player_count_us;
extern s32 D_L39_00240640_006C1930;

extern s32 mp_staging_local_player_us(void *, s32, void **);
extern void mp_local_profile_reapply(void *);
extern void mp_menu_elements_free(void);
extern void mp_staging_remember_players_us(void *);
extern void func_0019C060(void);
extern void func_0019BFF8(s32);
extern void func_0019CB68(s32);
extern void level_request_mp(s32, s32);

/* Probably runs a per-frame step for the state object: processes 8 slots with `mp_local_profile_reapply`,
 * calls its virtual function and helpers, sets the frame count, and computes a CRC-32 over 32 bytes
 * of the global state. */
void mp_staging_start_match_us(u8 *obj) {
    void *buf;
    s32 i;
    s32 n;

    if (mp_match_settings_ptr_us == 0) {
        return;
    }
    for (i = 0; i < 8; i++) {
        if (mp_staging_local_player_us(obj, i, &buf) != 0) {
            mp_local_profile_reapply(buf);
        }
    }
    (*(StagingWidgetMethods **)(obj + 0x60))->fF0(obj);
    mp_menu_elements_free();
    mp_staging_remember_players_us(obj);
    n = *(s16 *)(mp_match_settings_ptr_us + 0x17C);
    if (*mp_local_player_count_us >= 2 && n <= 0x2D) {
        n += 10;
    }
    func_0019C060();
    func_0019BFF8(0);
    if (*(s32 *)(mp_match_settings_ptr_us + 0x180) != 2) {
        func_0019CB68(0);
    }
    level_request_mp(n, 0);
    D_L39_00240640_006C1930 = -1;
    {
        s32 j;
        s32 k;
        for (j = 0; j < 32 && mp_match_settings_ptr_us != 0; j++) {
            D_L39_00240640_006C1930 ^= mp_match_settings_ptr_us[j];
            for (k = 7; k >= 0; k--) {
                if (D_L39_00240640_006C1930 & 1) {
                    D_L39_00240640_006C1930 = (D_L39_00240640_006C1930 >> 1) ^ 0xEDB88320;
                } else {
                    D_L39_00240640_006C1930 = D_L39_00240640_006C1930 >> 1;
                }
            }
        }
    }
}
/* localdecomp:end func_L39_006C1930 */
