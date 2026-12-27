#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "structs/multiplayer_menu_records.h"
#include "structs/globals_ui.h"
#include "structs/mp_match.h"

/* localdecomp:start func_L39_006C4448 */
__asm__(".extern D_L39_00241640, 16");
__asm__(".extern D_L39_00241120, 16");


typedef struct {
    u8 pad[0xF0];
    void (*close)(void *);
} StagingWidgetMethods;

extern struct MpMatchSettings *mp_match_settings_ptr;
extern s32 *mp_local_player_count;
extern s32 mp_target_uid_mask;

extern s32 mp_staging_local_player(void *, s32, void **);
extern void mp_local_profile_reapply(void *);
extern void mp_menu_elements_free(void);
extern void mp_staging_remember_players(void *);
extern void net_stop_voice_timer(void);
extern void net_start_voice_timer(s32);
extern void voice_set_team_route(s32);
extern void level_request_mp(s32, s32);

typedef struct {
    /* 0x00 */ u8 pad_00[0x60];
    /* 0x60 */ void *unk_60;
} MpStagingStartMatchScreen;


/*
 * Release staging resources, record recent players, shut down menu voice and enter the selected
 * map.
 */
void mp_staging_start_match(MpStagingStartMatchScreen *screen) {
    void *names;
    s32 i;
    s32 localPlayers;

    if (mp_match_settings_ptr == 0) {
        return;
    }
    for (i = 0; i < 8; i++) {
        if (mp_staging_local_player(screen, i, &names) != 0) {
            mp_local_profile_reapply(names);
        }
    }
    (((StagingWidgetMethods *)screen->unk_60))->close(screen);
    mp_menu_elements_free();
    mp_staging_remember_players(screen);
    localPlayers = *(s16 *)&mp_match_settings_ptr->level;
    if (*mp_local_player_count >= 2 && localPlayers <= 0x2D) {
        localPlayers += 10;
    }
    net_stop_voice_timer();
    net_start_voice_timer(0);
    if (mp_match_settings_ptr->mode != 2) {
        voice_set_team_route(0);
    }
    level_request_mp(localPlayers, 0);
    mp_target_uid_mask = -1;
    {
        s32 j;
        s32 slot;
        for (j = 0; j < 32 && mp_match_settings_ptr != 0; j++) {
            mp_target_uid_mask ^= ((u8 *)mp_match_settings_ptr)[j];
            for (slot = 7; slot >= 0; slot--) {
                if (mp_target_uid_mask & 1) {
                    mp_target_uid_mask = (mp_target_uid_mask >> 1) ^ 0xEDB88320;
                } else {
                    mp_target_uid_mask = mp_target_uid_mask >> 1;
                }
            }
        }
    }
}
/* localdecomp:end func_L39_006C4448 */
