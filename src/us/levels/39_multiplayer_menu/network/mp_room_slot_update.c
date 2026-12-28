#include "common.h"
#include "version.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/mp_match.h"
#include "structs/globals_network.h"

/* localdecomp:start func_L39_006D2750 */
typedef struct RoomSlotUpdateMessage {
    s32 unk_00;
    u8 unk_04;
    u8 unk_05;
    u8 unk_06;
    char name[16];
    char tag[5];
} RoomSlotUpdateMessage;

typedef struct RoomSlotUpdateLobby {
    u8 pad0[0x10];
    s32 error;
    s32 first_error;
} RoomSlotUpdateLobby;

extern struct MpNetworkState mp_network_state_us[];
__asm__(".extern D_L39_0024D860, 16");
extern void *mp_lobby_context_us;
__asm__(".extern D_L39_002417C0, 16");
extern struct MpMatchSettings *mp_match_settings_ptr_us;
__asm__(".extern D_L39_002407C0, 16");
extern s32 mp_slot_update_channel_us;
s32 net_world_reporting_enabled_us(void);
void *mp_strncpy_us(void *, void *, s32);
void dme_send_app_us(s32, s32, s32, s32, s32, void *);

/* Finds the n-th player slot in a table of eight that matches the session id and stores its name,
 * tag and three fields; if a flag says it is remote, sends them in a 0x20-byte message instead.
 * Returns 0 with error 0x30 when no slot is found. */
s32 mp_room_slot_update_us(void *game, s32 n, char *name, s32 a3, s32 a4, s32 a5, char *tag)
{
    RoomSlotUpdateMessage m;
    RoomSlotUpdateLobby *e;
    s32 idx;
    s32 k;
    s32 i;

    idx = -1;
    k = 0;
    e = mp_lobby_context_us;
    for (i = 0; i < 8; i++) {
        if (mp_match_settings_ptr_us->clients[i] == mp_network_state_us->client) {
            if (k++ == n) {
                idx = i;
                break;
            }
        }
    }
    if (idx < 0) {
        e->error = 0x30;
        if (e->first_error == 0) {
            e->first_error = 0x30;
        }
        return 0;
    }
    if (net_world_reporting_enabled_us() != 0) {
        mp_strncpy_us(mp_match_settings_ptr_us->names[idx], name, 0x10);
        mp_match_settings_ptr_us->names[idx][15] = 0;
#ifndef VERSION_ASIA
        mp_match_settings_ptr_us->clan_tags[idx][0] = 0;
#endif
        if (tag != 0) {
            mp_strncpy_us(mp_match_settings_ptr_us->clan_tags[idx], tag, 4);
            mp_match_settings_ptr_us->clan_tags[idx][4] = 0;
        }
#ifdef VERSION_ASIA
        else {
            mp_match_settings_ptr_us->clan_tags[idx][0] = 0;
        }
#endif
        mp_match_settings_ptr_us->teams[idx] = a4;
        mp_match_settings_ptr_us->skins[idx] = a3;
        mp_match_settings_ptr_us->slot_states[idx] = a5;
    } else {
        m.unk_06 = a5;
        m.unk_00 = n;
        m.unk_05 = a3;
        m.unk_04 = a4;
        mp_strncpy_us(m.name, name, 0x10);
        m.name[15] = 0;
        mp_strncpy_us(m.tag, tag, 4);
        m.tag[4] = 0;
        dme_send_app_us(0x50, mp_network_state_us->connection, mp_network_state_us->host_client, mp_slot_update_channel_us, 0x20, &m);
    }
    return 1;
}
/* localdecomp:end func_L39_006D2750 */
