#include "common.h"
#include "version.h"
#include "names/us/levels/shared.h"
#include "structs/shared_gameplay_records.h"
#include "structs/shared_hero_records.h"
#include "structs/globals_network.h"

/* localdecomp:start func_L39_00625720 */
typedef struct {
    f32 first;
    f32 second;
    f32 third;
    u8 flagC;
    u8 flagD;
    u8 flagE;
} Payload;

extern u8 mp_network_state_us[];
extern void dme_send_app_us(s32, s32, s32, s32, s32, void *);

/*
 * Sends a message with `dme_send_app_us` (type 16) carrying a 3-float vector, bytes from the
 * object and its inner block, and an enabled flag (0x40) unless the global block's flag is set.
 */
void hero_push_send_mp_us(struct HeroPushSendObject *object, f32 *vector, s32 enabled) {
    Payload payload;
    u8 *inner;
    struct MpNetworkState *global;
    payload.flagD = object->unk_2544;
    inner = object->net_data;
    payload.flagC = inner[0xC34];
    payload.flagE = inner[0xC31];
    if (enabled != 0) {
        payload.flagE |= 0x40;
    }
    global = mp_network_state_us;
    payload.first = vector[0];
    payload.second = vector[1];
    payload.third = vector[2];
    if (global->offline == 0) {
        s32 value = global->connection;
        u8 identifier = global->reliable;
        dme_send_app_us(identifier | 0x80, value, -1, *(s32 *)BY_VERSION(0x00240764, 0x246CA4, 0x286F64), 16, &payload);
    }
}
/* localdecomp:end func_L39_00625720 */
