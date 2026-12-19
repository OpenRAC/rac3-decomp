#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);
/* --- end of declarations from other files --- */

typedef struct {
    s32 uid;
    void *connection;
    s32 client;
    u8 pad0C[12];
    s32 team;
} Session;

extern Session D_001A5CD0;

typedef struct {
    u8 pad0[0xD0];
    s16 team[8];
    s16 client[8];
} VoiceSettings;

typedef struct {
    s32 state;
    s32 received;
    s32 codec;
    s32 client;
    s32 duration;
    s32 channel;
} VoiceRoute;

extern VoiceSettings *D_00241640[] __attribute__((section(".sdata")));
extern VoiceRoute D_00240580[] __attribute__((section(".sdata")));
extern s32 func_0014B270(void *, s32);

extern s32 D_00240680[8];
extern s32 D_00240660[8];
extern s32 D_0024174C;

/* localdecomp:start func_0019CA28 */
void func_0019CA28(s32 allTeams)
{
    s32 slot;

    if (D_00241640[0]) {
        for (slot = 0; slot < 8; slot++) {
            if (D_00241640[0]->client[slot] == D_001A5CD0.client) {
                D_001A5CD0.team = D_00241640[0]->team[slot];
                break;
            }
        }
        if (allTeams) {
            if (D_00240580[0].channel) {
                D_00240580[0].channel = 0;
                func_0014B270(D_001A5CD0.connection, 0);
            }
        } else if (!D_00240580[0].channel) {
            D_00240580[0].channel = D_001A5CD0.team + 1;
            func_0014B270(D_001A5CD0.connection, D_00240580[0].channel);
        }
    }
}
/* localdecomp:end func_0019CA28 */

/* localdecomp:start func_0019CB10 */
void func_0019CB10(s32 client, s32 muted)
{
    if ((u32)client < 8) {
        D_00240680[client] = muted != 0;
    }
}
/* localdecomp:end func_0019CB10 */

/* localdecomp:start func_0019CB38 */
s32 func_0019CB38(s32 client)
{
    s32 active = 0;

    if ((u32)client < 8) {
        if (client == D_001A5CD0.client) {
            active = D_0024174C;
        } else {
            active = D_00240660[client] != -1;
        }
    }
    return active;
}
/* localdecomp:end func_0019CB38 */
