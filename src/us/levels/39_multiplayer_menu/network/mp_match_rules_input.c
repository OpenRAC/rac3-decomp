#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_006A03B0 (src/levels/39_multiplayer_menu/L39_006A03B0.c) */
/* localdecomp:start func_L39_0069DBA0 */
typedef struct {
    char _p0[0xE0];
    s16 hE0[8];
    s16 hF0[8];
} S_006A03B0_p;
typedef struct {
    char _p0[0x8];
    s32 w8;
    char _p1[0x169 - 0xC];
    u8 b169;
    char _p2[0x2EC - 0x16A];
    s32 w2EC;
} S_006A03B0_g;
typedef struct {
    char _p0[0x284];
    s32 f284;
} S_006A03B0_s;

extern S_006A03B0_p *D_001D5F30_sda_0069DBA0;
extern S_006A03B0_s *D_001DC1E4_sda;
extern S_006A03B0_g mp_network_state_us;
extern void mp_match_rules_send_slot_notices_us(void *);
extern s32 mp_menu_input(void *, s32);

/* Returns 1 when the entry is accepted: checks D_001D5F30 against `mp_network_state_us`.w8 and sets D_001DC1E4
 * field 0x284 to 0x2C in some cases, or else returns whether `mp_menu_input` succeeds. */
s32 mp_match_rules_input_us(void *a0, s32 a1) {
    s32 i;
    s32 idx;

    mp_match_rules_send_slot_notices_us(a0);
    if (D_001D5F30_sda_0069DBA0 != 0) {
        idx = -1;
        for (i = 0; i < 8; i++) {
            if (D_001D5F30_sda_0069DBA0->hE0[i] == mp_network_state_us.w8) {
                idx = i;
                break;
            }
        }
        if (idx < 0) {
            return 0;
        }
        if ((D_001D5F30_sda_0069DBA0 != 0 && D_001D5F30_sda_0069DBA0->hF0[idx] == 5) || mp_network_state_us.b169 != 0
            || mp_network_state_us.w2EC != 0 || (D_001D5F30_sda_0069DBA0 != 0 && D_001D5F30_sda_0069DBA0->hF0[0] >= 7)) {
            D_001DC1E4_sda->f284 = 0x2C;
            return 1;
        }
    }
    if (a1 == 7) {
        D_001DC1E4_sda->f284 = 0x2C;
        return 1;
    }
    return mp_menu_input(a0, a1) != 0;
}
/* localdecomp:end func_L39_0069DBA0 */
