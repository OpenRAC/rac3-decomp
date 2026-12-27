#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/multiplayer_menu_records.h"

extern u16 mp_browser_message_id_us[];
s32 timer_ticks_us(void);
long divide_u64_us(s32, long);
void net_set_request_status_us(s32);
s32 net_get_request_status_us(void);
s32 timer_ticks_us(void);
long divide_u64_us(s32, long);
void net_set_request_status_us(s32);
s32 net_get_request_status_us(void);
s32 timer_ticks_us(void);
long divide_u64_us(s32, long);
s32 mp_game_list_refresh_us(struct MpGameListRecord *);

/* localdecomp:start func_L39_006D3328 */
typedef struct {
    u16 unk_00;
    u8 pad2[0x16 - 2];
    u16 unk_16;
    u16 limit;
} RefreshRequest;
extern u8 net_forward_game_list_callback_us[];
s32 timer_ticks_us(void);
long divide_u64_us(s32, long);
s32 medius_send_game_list_us(void *, void *, s32);
void net_set_request_status_us(s32);
s32 net_get_request_status_us(void);

/* Starts a request through `medius_send_game_list_us` with a record holding a value from the object, sets its
 * busy flag and a timeout from `divide_u64_us`, and returns 1 when `net_get_request_status_us` then reports no
 * error. */
s32 mp_game_list_refresh_us(struct MpGameListRecord *game_list) {
    RefreshRequest buf;
    s32 ret;

    buf.unk_00 = mp_browser_message_id_us[0];
    buf.limit = game_list->limit;
    buf.unk_16 = 1;
    game_list->unk_1C = 1;
    game_list->started_at = divide_u64_us(timer_ticks_us(), 0x24000);
    ret = medius_send_game_list_us(&buf, net_forward_game_list_callback_us, 0);
    net_set_request_status_us(ret);
    return net_get_request_status_us() == 0;
}
/* localdecomp:end func_L39_006D3328 */
