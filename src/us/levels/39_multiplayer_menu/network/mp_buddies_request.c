#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/multiplayer_menu_records.h"

typedef struct {
    u8 enabled;
    u8 pad1[7];
    u8 active;
    u8 pad9[3];
    s32 value;
} BuddyListFetch;

/* localdecomp:start func_L39_006CAFE0 */
extern u16 mp_buddy_message_id_us[];
extern u8 D_00197830[];
extern long timer_ticks_us(void);
extern long divide_u64_us(long, long);
extern s32 medius_send_buddy_list_us(u16 *, u8 *, s32);
extern void net_set_request_status_us(s32);
extern s32 net_get_request_status_us(void);

/* If the object is enabled, marks it active, stores a value from `divide_u64_us`(`timer_ticks_us`(),
 * 0x24000), starts a `medius_send_buddy_list_us` request and clears active and returns 0 if `net_get_request_status_us` reports
 * a failure; returns 1 otherwise. */
s32 mp_buddies_request_us(struct MpBuddiesRequestRecord *object) {
    BuddyListFetch *state = (BuddyListFetch *)object;
    s32 result = 1;
    u16 buffer[16];

    if (state->enabled != 0) {
        buffer[0] = mp_buddy_message_id_us[0];
        state->active = 1;
        state->value = divide_u64_us(timer_ticks_us(), 0x24000);
        net_set_request_status_us(medius_send_buddy_list_us(buffer, D_00197830, 0));
        if (net_get_request_status_us() != 0) {
            state->active = 0;
            result = 0;
        }
    }
    return result;
}
/* localdecomp:end func_L39_006CAFE0 */
