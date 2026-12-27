#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "structs/multiplayer_menu_records.h"
#include "structs/globals_ui.h"
#include "structs/mp_match.h"

/* localdecomp:start func_L39_006C1930 */
__asm__(".extern D_L39_002417C0, 16");
__asm__(".extern D_L39_002412A0, 16");


typedef struct {
    u8 pad[0xF0];
    void (*unk_F0)(void *);
} StagingWidgetMethods;

extern struct MpMatchSettings *mp_match_settings_ptr_us;
extern s32 *mp_local_player_count_us;
extern s32 D_L39_00240640_006C1930;

extern s32 mp_staging_local_player_us(void *, s32, void **);
extern void mp_local_profile_reapply(void *);
extern void mp_menu_elements_free(void);
extern void mp_staging_remember_players_us(void *);
extern void net_stop_voice_timer_us(void);
extern void net_start_voice_timer_us(s32);
extern void voice_set_team_route_us(s32);
extern void level_request_mp_us(s32, s32);

/* Probably runs a per-frame step for the state object: processes 8 slots with `mp_local_profile_reapply`,
 * calls its virtual function and helpers, sets the frame count, and computes a CRC-32 over 32 bytes
 * of the global state. */
void mp_staging_start_match_us(struct Moby *obj) {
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
    (*(StagingWidgetMethods **)&obj->anim_flags)->unk_F0(obj);
    mp_menu_elements_free();
    mp_staging_remember_players_us(obj);
    n = *(s16 *)&mp_match_settings_ptr_us->level;
    if (*mp_local_player_count_us >= 2 && n <= 0x2D) {
        n += 10;
    }
    net_stop_voice_timer_us();
    net_start_voice_timer_us(0);
    if (mp_match_settings_ptr_us->mode != 2) {
        voice_set_team_route_us(0);
    }
    level_request_mp_us(n, 0);
    D_L39_00240640_006C1930 = -1;
    {
        s32 j;
        s32 k;
        for (j = 0; j < 32 && mp_match_settings_ptr_us != 0; j++) {
            D_L39_00240640_006C1930 ^= ((u8 *)mp_match_settings_ptr_us)[j];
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
