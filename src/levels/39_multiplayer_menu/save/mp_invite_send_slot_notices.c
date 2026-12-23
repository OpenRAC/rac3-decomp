#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"

typedef struct MpInviteBuddyView {
    u8 pad0[0x2B1];
    u8 f2B1;
    u8 pad1[6];
    s32 f2B8;
    s32 f2BC[576];
    s32 fBBC[1];
} MpInviteBuddyView;

typedef struct MpInviteClanView {
    u8 pad0[0xCBC];
    u8 f_CBC;
    u8 pad1[7];
    s32 f_CC4;
    s32 f_CC8[1];
    u8 pad2[0x8FC];
    s32 f_15C8[1];
} MpInviteClanView;

typedef struct MpInviteRecentView {
    u8 pad0[0x16CC];
    s32 f16CC;
    s32 f16D0[11];
    s32 f16FC[1];
} MpInviteRecentView;

/* localdecomp:start func_L39_006A5F30 */
typedef struct InviteHeaderData {
    s32 header;
    u8 localIndex;
    u8 flags;
    u8 state;
    u8 payload[0x11];
} InviteHeaderData;

typedef struct InviteHeaderData5 {
    s32 header;
    s32 localIndex;
    u8 pad8[0x160];
    u8 isHost;
    u8 pad169[0x4DB];
    s32 destinations[8];
    struct { u8 payload; u8 pad[3]; } states[8];
} InviteHeaderData5;

extern InviteHeaderData5 mp_network_state;
extern s32 mp_match_settings_ptr;
extern s32 mp_slot_update_channel;
extern void dme_send_app(s32, s32, s32, s32, s32, void *);

/* mp_invite_send_slot_notices: Keep sending queued host slot updates while the invite popup
 * covers staging. */
void mp_invite_send_slot_notices(void) {
    InviteHeaderData update;
    s32 i;

    if (mp_match_settings_ptr != 0) {
        if (mp_network_state.isHost != 0) {
            for (i = 0; i < 7; i++) {
                s32 *destination = &mp_network_state.destinations[i];

                if (*destination != -1) {
                    update.state = *(u8 *)(destination + 8);
                    update.header = 0;
                    update.flags = 0;
                    update.localIndex = 0;
                    dme_send_app(0x50, mp_network_state.localIndex, *destination, mp_slot_update_channel, 0x20, &update);
                    *destination = -1;
                }
            }
        }
    }
}
/* localdecomp:end func_L39_006A5F30 */
