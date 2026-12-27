#include "common.h"
#include "names/us/levels/shared.h"

typedef struct {
    u8 pad0[0x56C];
    s32 first;
    s32 second;
    u8 pad1[0x5C0 - 0x574];
} Entry;

/* localdecomp:start func_L39_00619C88 */
extern Entry D_L39_00225900[];
extern void net_set_player_attach_us(s32);
extern void net_set_player_detach_us(s32);
extern void net_msg_handlers_clear_mp(void);

/* Resets state: calls `net_set_player_attach_us` and `net_set_player_detach_us` with 0, runs `net_msg_handlers_clear_mp`, and clears an
 * 8-entry table of pairs. */
void mp_net_handlers_reset_us(void) {
    Entry *entry;
    Entry *end;
    net_set_player_attach_us(0);
    net_set_player_detach_us(0);
    net_msg_handlers_clear_mp();
    entry = D_L39_00225900;
    end = entry + 8;
    do {
        entry->first = 0;
        entry->second = 0;
        entry++;
    } while ((s32)entry < (s32)end);
}
/* localdecomp:end func_L39_00619C88 */
