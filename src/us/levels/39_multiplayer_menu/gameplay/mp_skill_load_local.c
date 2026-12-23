#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_006DF018 (src/levels/39_multiplayer_menu/L39_006DC228.c) */
extern u8 mp_network_state_us[];
extern void *mp_lobby_context_us;
extern void *mp_lobby_context_us;
extern u8 mp_network_state_us[];
extern void *mp_lobby_context_us;
extern void *mp_lobby_context_us;
extern void *mp_lobby_context_us;
extern u8 mp_network_state_us[];
extern void *mp_lobby_context_us;
extern u8 mp_network_state_us[];
extern void *mp_lobby_context_us;
extern void *mp_lobby_context_us;
extern void *mp_lobby_context_us;
extern void *mp_lobby_context_us;
extern u8 mp_network_state_us[];
extern void *mp_lobby_context_us;
extern void *mp_lobby_context_us;
extern void *mp_lobby_context_us;
extern void *mp_lobby_context_us;

/* localdecomp:start func_L39_006DC4B8 */
typedef struct { s32 words[13]; } LoadLocalBlock;
typedef struct { char pad[0x18]; s32 busy; char pad2[0x2C]; LoadLocalBlock data; } LoadLocalAccountReply;
typedef struct { char pad[0x30]; s32 *id; char pad2[0x14]; void *list; } LoadLocalLobby;
typedef struct { char pad[0x88]; f32 a[4]; f32 b[4]; } LoadLocalNetwork;
__asm__(".extern D_L39_0024D860, 16");
extern void *mp_lobby_context_us;
extern LoadLocalBlock mp_local_skill_profile_us;
extern f32 net_rating_settings_us[];
extern LoadLocalAccountReply *mp_player_lookup_account_info_us(void *, s32);

/* Looks up a record by id, and when it exists and is not busy copies its data to `mp_local_skill_profile_us` and
 * fills any of four slots with a value of 0 or less from two globals. */
void mp_skill_load_local_us(void) {
    LoadLocalLobby *g = (LoadLocalLobby *)mp_lobby_context_us;
    LoadLocalAccountReply *r = mp_player_lookup_account_info_us(g->list, *g->id);
    LoadLocalNetwork *p;
    s32 i;

    if (r != 0 && r->busy == 0) {
        mp_local_skill_profile_us = r->data;
        p = (LoadLocalNetwork *)mp_network_state_us;
        for (i = 0; i < 4; i++) {
            if (p->a[i] <= 0.0f) {
                p->a[i] = net_rating_settings_us[0xE0 / 4];
                p->b[i] = net_rating_settings_us[0xDC / 4];
            }
        }
    }
}
/* localdecomp:end func_L39_006DC4B8 */
