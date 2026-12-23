#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_006C4360 (src/levels/39_multiplayer_menu/L39_006C40A8.c) */
extern void func_0014AD08(s32, s32, s32, s32, s32, void *);

/* localdecomp:start func_L39_006C1848 */
__asm__(".extern D_L39_002407C0, 16");
extern s32 mp_slot_update_channel_us;
__asm__(".extern D_L39_002417C0, 16");
extern u8 *mp_match_settings_ptr_us;
typedef struct { u8 p0[4]; s32 w4; u8 p8[0x160]; u8 b168; } StagingPlayerData3;
extern StagingPlayerData3 mp_network_state_us;
extern s32 mp_staging_row_to_slot(void *, s32);

typedef struct {
    s32 w0;
    u8 b4;
    u8 b5;
    u8 b6;
    u8 pad[0x19];
} StagingPlayerData4;

/* In multiplayer, finds the n-th active entry of the current 8-slot list, counts how many earlier
 * slots share its value, and sends a 0x20-byte packet with func_0014AD08(0x50, ...); returns early
 * if networking or the list is off. */
void mp_staging_request_team_change_us(void *a, s32 n) {
    StagingPlayerData4 loc;
    s16 *p;
    s16 *q;
    s32 same;
    s32 cnt;
    s32 i;
    s32 e;
    s32 k;
    s16 *list;
    if (mp_network_state_us.b168 == 0) {
        return;
    }
    if (mp_match_settings_ptr_us == 0) {
        return;
    }
    k = mp_staging_row_to_slot(a, n);
    list = (s16 *)(mp_match_settings_ptr_us + 0xE0);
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
    loc.w0 = same;
    loc.b6 = 4;
    loc.b5 = 0;
    loc.b4 = 0;
    func_0014AD08(0x50, mp_network_state_us.w4, *q, mp_slot_update_channel_us, 0x20, &loc);
}
/* localdecomp:end func_L39_006C1848 */
