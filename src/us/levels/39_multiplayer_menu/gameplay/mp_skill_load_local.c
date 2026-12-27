#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/gameplay_types.h"

extern u8 mp_network_state_us[];
extern void *mp_lobby_context_us;

/* localdecomp:start func_L39_006DC4B8 */
typedef struct {
    /* 0x00 */ char pad[0x18];
    /* 0x18 */ s32 busy;
    /* 0x1C */ char pad2[0x2C];
    /* 0x48 */ LoadLocalBlock data;
} LoadLocalAccountReply;
typedef struct {
    /* 0x00 */ char pad[0x30];
    /* 0x30 */ s32 *id;
    /* 0x34 */ char pad2[0x14];
    /* 0x48 */ void *list;
} LoadLocalLobby;
typedef struct {
    /* 0x00 */ char pad[0x88];
    /* 0x88 */ f32 a[4];
    /* 0x98 */ f32 b[4];
} LoadLocalNetwork;
__asm__(".extern D_L39_0024D860, 16");
extern LoadLocalBlock mp_local_skill_profile_us;
extern f32 net_rating_settings_us[];
extern LoadLocalAccountReply *mp_player_lookup_account_info_us(void *, s32);

/* Looks up a record by id, and when it exists and is not busy copies its data to `mp_local_skill_profile_us` and
 * fills any of four slots with a value of 0 or less from two globals. */
void mp_skill_load_local_us(void) {
    LoadLocalLobby *g = mp_lobby_context_us;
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
