#include "common.h"

/* localdecomp:start func_L39_006A03B0 */
typedef struct {
    char _p0[0xE0];
    s16 clientIds[8];
    s16 slotStates[8];
} MatchRulesClientIdsData;
typedef struct {
    char _p0[0x8];
    s32 clientId;
    char _p1[0x169 - 0xC];
    u8 hostChanged;
    char _p2[0x2EC - 0x16A];
    s32 leaveFlag;
} MatchRulesClientIdData;
typedef struct {
    char _p0[0x284];
    s32 nextScreen;
} MatchRulesMenuStack;

extern MatchRulesClientIdsData *D_001D5F30_sda;
extern MatchRulesMenuStack *D_001DC204_sda;
extern MatchRulesClientIdData D_001A5CD0;
extern void func_L39_006A0540(void *);
extern s32 func_L39_0068AEF8(void *, s32);

/* mp_match_rules_input: (screen, event) Service slot notices and dismiss on confirmation,
 * removal, a room change or match start. Return 1 for a handled event, 0 otherwise. */
s32 func_L39_006A03B0(void *screen, s32 event) {
    s32 i;
    s32 localSlot;

    func_L39_006A0540(screen);
    if (D_001D5F30_sda != 0) {
        localSlot = -1;
        for (i = 0; i < 8; i++) {
            if (D_001D5F30_sda->clientIds[i] == D_001A5CD0.clientId) {
                localSlot = i;
                break;
            }
        }
        if (localSlot < 0) {
            return 0;
        }
        if ((D_001D5F30_sda != 0 && D_001D5F30_sda->slotStates[localSlot] == 5) || D_001A5CD0.hostChanged != 0
            || D_001A5CD0.leaveFlag != 0 || (D_001D5F30_sda != 0 && D_001D5F30_sda->slotStates[0] >= 7)) {
            D_001DC204_sda->nextScreen = 0x2C;
            return 1;
        }
    }
    if (event == 7) {
        D_001DC204_sda->nextScreen = 0x2C;
        return 1;
    }
    return func_L39_0068AEF8(screen, event) != 0;
}
/* localdecomp:end func_L39_006A03B0 */
