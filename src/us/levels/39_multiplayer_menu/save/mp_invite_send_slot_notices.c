#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_006A5F30 (src/levels/39_multiplayer_menu/L39_006A5F30.c) */
/* localdecomp:start func_L39_006A3720 */
typedef struct InviteSlotNoticeUs {
    s32 f0;
    u8 f4;
    u8 f5;
    u8 f6;
    u8 f7[0x11];
} InviteSlotNoticeUs;

typedef struct InviteSessionRecordUs {
    s32 f0;
    s32 f4;
    u8 pad8[0x160];
    u8 f168;
    u8 pad169[0x4DB];
    s32 f644[8];
    struct { u8 b; u8 pad[3]; } f664[8];
} InviteSessionRecordUs;

extern InviteSessionRecordUs mp_network_state_us;
extern s32 mp_match_settings_ptr_us;
extern s32 mp_slot_update_channel_us;
extern void func_0014AD08(s32, s32, s32, s32, s32, void *);

/* If a flag is set, sends a message with func_0014AD08 for each of up to 7 used slots in the
 * session record and clears the slots to -1. */
void mp_invite_send_slot_notices_us(void) {
    InviteSlotNoticeUs s;
    s32 i;

    if (mp_match_settings_ptr_us != 0) {
        if (mp_network_state_us.f168 != 0) {
            for (i = 0; i < 7; i++) {
                s32 *p = &mp_network_state_us.f644[i];

                if (*p != -1) {
                    s.f6 = *(u8 *)(p + 8);
                    s.f0 = 0;
                    s.f5 = 0;
                    s.f4 = 0;
                    func_0014AD08(0x50, mp_network_state_us.f4, *p, mp_slot_update_channel_us, 0x20, &s);
                    *p = -1;
                }
            }
        }
    }
}
/* localdecomp:end func_L39_006A3720 */
