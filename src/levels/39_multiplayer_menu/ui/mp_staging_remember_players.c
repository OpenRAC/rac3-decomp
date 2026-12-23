#include "common.h"

/* localdecomp:start func_L39_006C4148 */
typedef struct {
    s32 accountId;
    s32 age;
    char name[0x20];
} StagingRecentPlayer;

extern u8 *D_L39_00241640;
extern StagingRecentPlayer D_001FD630[11];
typedef struct {
    u8 pad0[8];
    s32 clientId;
    u8 pad[0x7C9];
    u8 slotFlags[8];
} StagingClientIdData;
extern StagingClientIdData D_001A5CD0_006C4148;
extern char *func_001206F4(char *, char *);

/* mp_staging_remember_players: (screen) Record other participants in the eleven recent slots
 * and reuse the oldest entry when necessary. */
void func_L39_006C4148(void *screen) {
    s32 i;
    s32 recentIndex;
    s32 j;

    if (D_L39_00241640 == 0) {
        return;
    }
    for (j = 0; j < 11; j++) {
        D_001FD630[j].age++;
    }
    for (i = 0; i < 8; i++) {
        s16 clientId;
        if (*(s16 *)(D_L39_00241640 + (i << 1) + 0xE0) == -1) {
            D_001A5CD0_006C4148.slotFlags[i] = 2;
        } else {
            D_001A5CD0_006C4148.slotFlags[i] = 0;
        }
        clientId = *(s16 *)(D_L39_00241640 + (i << 1) + 0xE0);
        if (clientId != -1 && clientId != D_001A5CD0_006C4148.clientId) {
            s32 *ids = (s32 *)(D_L39_00241640 + 0x150);
            s32 found = 0;
            s32 oldest = 0;
            s32 replaceIndex = -1;
            for (recentIndex = 0; recentIndex < 11; recentIndex++) {
                if (D_001FD630[recentIndex].accountId == *(s32 *)((u8 *)ids + (i << 2))) {
                    D_001FD630[recentIndex].age = 1;
                    found = 1;
                }
                if (oldest < D_001FD630[recentIndex].age) {
                    oldest = D_001FD630[recentIndex].age;
                    replaceIndex = recentIndex;
                }
                /* Use an empty record before evicting the oldest player. */
                if (D_001FD630[recentIndex].accountId < 0) {
                    replaceIndex = recentIndex;
                    break;
                }
            }
            if (!found && replaceIndex >= 0) {
                D_001FD630[replaceIndex].accountId = *(s32 *)(D_L39_00241640 + (i << 2) + 0x150);
                D_001FD630[replaceIndex].age = 1;
                func_001206F4(D_001FD630[replaceIndex].name, (char *)(D_L39_00241640 + i * 16));
            }
        }
    }
}
/* localdecomp:end func_L39_006C4148 */
