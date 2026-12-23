#include "common.h"
#include "names/us/levels/level_39.h"

/* NTSC-U counterpart of func_L39_006C4148 (src/levels/39_multiplayer_menu/L39_006C4148.c) */
/* localdecomp:start func_L39_006C1630 */
typedef struct {
    s32 id;
    s32 age;
    char name[0x20];
} StagingRecentPlayer;

extern u8 *mp_match_settings_ptr_us;
extern StagingRecentPlayer mp_recent_players_us_l39[11];
typedef struct {
    u8 pad0[8];
    s32 w8;
    u8 pad[0x7C9];
    u8 b7D5[8];
} StagingClientIdData;
extern StagingClientIdData D_001A5E50_006C1630;
extern char *func_001206F4(char *, char *);

/* Ages the 11 recent entries of `mp_recent_players_us_l39` and updates the per-slot flags for 8 players from
 * the ids in `mp_match_settings_ptr_us`, recording new ids in the table with replacement of the oldest. */
void mp_staging_remember_players_us(void *obj) {
    s32 i;
    s32 k;
    s32 j;

    if (mp_match_settings_ptr_us == 0) {
        return;
    }
    for (j = 0; j < 11; j++) {
        mp_recent_players_us_l39[j].age++;
    }
    for (i = 0; i < 8; i++) {
        s16 v;
        if (*(s16 *)(mp_match_settings_ptr_us + (i << 1) + 0xE0) == -1) {
            D_001A5E50_006C1630.b7D5[i] = 2;
        } else {
            D_001A5E50_006C1630.b7D5[i] = 0;
        }
        v = *(s16 *)(mp_match_settings_ptr_us + (i << 1) + 0xE0);
        if (v != -1 && v != D_001A5E50_006C1630.w8) {
            s32 *ids = (s32 *)(mp_match_settings_ptr_us + 0x150);
            s32 found = 0;
            s32 best = 0;
            s32 bi = -1;
            for (k = 0; k < 11; k++) {
                if (mp_recent_players_us_l39[k].id == *(s32 *)((u8 *)ids + (i << 2))) {
                    mp_recent_players_us_l39[k].age = 1;
                    found = 1;
                }
                if (best < mp_recent_players_us_l39[k].age) {
                    best = mp_recent_players_us_l39[k].age;
                    bi = k;
                }
                if (mp_recent_players_us_l39[k].id < 0) {
                    bi = k;
                    break;
                }
            }
            if (!found && bi >= 0) {
                mp_recent_players_us_l39[bi].id = *(s32 *)(mp_match_settings_ptr_us + (i << 2) + 0x150);
                mp_recent_players_us_l39[bi].age = 1;
                func_001206F4(mp_recent_players_us_l39[bi].name, (char *)(mp_match_settings_ptr_us + i * 16));
            }
        }
    }
}
/* localdecomp:end func_L39_006C1630 */
