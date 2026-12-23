#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_006A0540 (src/levels/39_multiplayer_menu/L39_006A04F8.c) */
/* localdecomp:start func_L39_0069DD30 */
typedef struct MatchRulesHeaderData {
    s32 f0;
    u8 f4;
    u8 f5;
    u8 f6;
    u8 f7[0x11];
} MatchRulesHeaderData;

typedef struct MatchRulesNetworkData {
    s32 f0;
    s32 f4;
    u8 pad8[0x160];
    u8 f168;
    u8 pad169[0x4DB];
    s32 f644[8];
} MatchRulesNetworkData;

extern MatchRulesNetworkData mp_network_state_us;
extern s32 mp_match_settings_ptr_us;
__asm__(".extern D_L39_002417C0, 16");
extern s32 mp_slot_update_channel_us;
__asm__(".extern D_L39_002407C0, 16");
extern void func_0014AD08(s32, s32, s32, s32, s32, void *);

/* When the global state and its flag are set, sends a 0x20-byte message with func_0014AD08 for each
 * of 7 queued entries that is not -1, then marks each entry as -1 (empty). */
void mp_match_rules_send_slot_notices_us(void) {
    MatchRulesHeaderData s;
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
/* localdecomp:end func_L39_0069DD30 */
