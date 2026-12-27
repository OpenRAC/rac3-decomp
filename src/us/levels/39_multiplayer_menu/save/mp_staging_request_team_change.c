#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/multiplayer_menu_records.h"
#include "structs/globals_network.h"
#include "structs/mp_match.h"

extern void dme_send_app_us(s32, s32, s32, s32, s32, void *);

/* localdecomp:start func_L39_006C1848 */
__asm__(".extern D_L39_002407C0, 16");
extern s32 mp_slot_update_channel_us;
__asm__(".extern D_L39_002417C0, 16");
extern struct MpMatchSettings *mp_match_settings_ptr_us;
extern struct MpNetworkState mp_network_state_us;
extern s32 mp_staging_row_to_slot(void *, s32);

typedef struct {
    s32 same;
    u8 unk_04;
    u8 unk_05;
    u8 unk_06;
    u8 pad[0x19];
} StagingPlayerData4;

/* In multiplayer, finds the n-th active entry of the current 8-slot list, counts how many earlier
 * slots share its value, and sends a 0x20-byte packet with `dme_send_app_us`(0x50, ...); returns early
 * if networking or the list is off. */
void mp_staging_request_team_change_us(struct MpStagingScreen *a, s32 n) {
    StagingPlayerData4 loc;
    s16 *p;
    s16 *q;
    s32 same;
    s32 cnt;
    s32 i;
    s32 e;
    s32 k;
    s16 *list;
    if (mp_network_state_us.host == 0) {
        return;
    }
    if (mp_match_settings_ptr_us == 0) {
        return;
    }
    k = mp_staging_row_to_slot(a, n);
    list = mp_match_settings_ptr_us->clients;
    q = list + k;
    p = list;
    e = *q;
    same = -1;
    cnt = -1;
    i = 0;
    do {
        if (*p == e) {
            same++;
        }
        if (*p >= 0) {
            cnt++;
        }
        if (cnt == n) {
            break;
        }
        p++;
    } while (++i < 8);
    loc.same = same;
    loc.unk_06 = 4;
    loc.unk_05 = 0;
    loc.unk_04 = 0;
    dme_send_app_us(0x50, mp_network_state_us.connection, *q, mp_slot_update_channel_us, 0x20, &loc);
}
/* localdecomp:end func_L39_006C1848 */
