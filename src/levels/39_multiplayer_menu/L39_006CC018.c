#include "common.h"

/* localdecomp:start func_L39_006CC018 */
extern s32 D_L39_00241640;
extern s32 D_L39_00240640;
extern void func_0014AD08(s32, s32, s32, s32, s32, void *);

struct TeamSkinPlayerData {
    s32 player;
    u8 localIndex;
    u8 flags;
    u8 state;
    u8 pad[0x19];
};

typedef struct TeamSkinConnectionData {
    u8 pad0[4];
    s32 connection;
    u8 pad8[0x168 - 8];
    u8 isHost;
    u8 pad169[0x644 - 0x169];
    s32 destinations[8];
    u8 pad664[8];
} TeamSkinConnectionData;
extern TeamSkinConnectionData D_001A5CD0;

/* mp_team_skin_flush_updates: (screen) While the picker is open, let the host send queued slot
 * notices to up to seven peers. Clear each destination after sending. */
void func_L39_006CC018(void *screen)
{
    s32 i;
    struct TeamSkinPlayerData update;

    if (D_L39_00241640 != 0) {
        if (D_001A5CD0.isHost != 0) {
            for (i = 0; i < 7; i++) {
                if (D_001A5CD0.destinations[i] != -1) {
                    update.state = *(u8 *)(&D_001A5CD0.destinations[i] + 8);
                    update.player = 0;
                    update.flags = 0;
                    update.localIndex = 0;
                    func_0014AD08(0x50, D_001A5CD0.connection, D_001A5CD0.destinations[i], D_L39_00240640, 0x20, &update);
                    D_001A5CD0.destinations[i] = -1;
                }
            }
        }
    }
}
/* localdecomp:end func_L39_006CC018 */
