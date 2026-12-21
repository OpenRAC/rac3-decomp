#include "common.h"

/* NTSC-U version of func_001959F8 (src/mp_core/net/update.c): 20 -> 16 */
#include "structs/mp_net.h"

typedef struct {
    s32 uid;
    void *connection;
    s32 client;
    u8 pad0C[0x88 - 0xC];
    MpPlayerStats stats;
    u8 padBC[0x120 - 0xBC];
    s32 state;
    s32 field124;
    s32 time;
    s32 clientCount;
    u8 pad130[0x148 - 0x130];
    s32 clients[8];
    u8 host;
    u8 pad169[3];
    s32 hostClient;
    s32 offline;
    u8 pad174[4];
    u8 reset;
    u8 pad179[0x2DC - 0x179];
    s32 error;
    s32 errors;
    u8 active;
    u8 pad2E5;
    u8 updateLobby;
    u8 pad2E7;
    s32 realTime;
    u8 pad2EC[0x47C - 0x2EC];
    u8 reportPlayer;
    u8 pad47D[3];
    s32 playerTime;
    u8 reportWorld;
    u8 pad485[3];
    s32 worldTime;
    u8 pad48C[0x63C - 0x48C];
    s32 stalled;
    u8 pad640[0x68C - 0x640];
    s32 lastReceive[8];
    u8 hostSilent;
    u8 slot[8];
    u8 pad6B5[0x7B0 - 0x6B5];
    s32 lastState[8];
    s32 lastStream;
    u8 reliable;
} Session;
typedef struct {
    s32 size;
    s32 field04;
    struct {
        s32 error;
        s32 detail;
    } event[4];
} NetworkStatus;
typedef struct {
    char id[21];
    char key[17];
} KeepAlive;
typedef struct {
    u8 pad0[12];
    u8 command;
    u8 rest[0x68 - 13];
} MatchMessage;
extern Session D_U_001A5E50;
extern s32 D_U_002417C4;
extern s32 D_U_00241688;
extern u8 D_U_00241690;
extern s32 D_U_00241694;
extern s32 D_U_002412A8;
extern s32 D_U_0024073C;
extern u8 D_U_0010F1A0[];
extern void func_U_00199D28(void);
extern void func_U_0014B008(void *);
extern long func_U_0012DCB0(void);
extern long func_U_00130760(long, long);
extern s32 func_U_0017E208(void);
extern s32 func_U_0017E2D0(void);
extern s32 func_U_0017E1A0(void);
extern s32 func_U_0019B8E8(void);
extern s32 func_U_0019B850(void);
extern s32 func_U_0019B708(void);
extern s32 func_U_0019B8C8(void);
extern s32 func_U_00196308(s32, MpPlayerStats *);
extern s32 func_U_00196568(s32);
extern s32 func_U_001967F0(u8 *, s32);
extern void func_U_001975F8(void);
extern void func_U_0019CB28(void);
extern s32 func_U_0019B868(void);
extern void func_U_0014B160(NetworkStatus *);
extern void func_U_0019CB48(void);
extern s32 func_U_0017DF20(char *);
extern void func_U_00197728(void *, void *);
extern s32 func_U_0017F450(u8 *, void (*)(void *, void *), void *);
extern void func_U_0014AD08(s32, void *, s32, s32, s32, void *);
extern void func_U_0019C400(void);
extern void func_U_00195528(void *);
extern void func_U_001962D8(s32);
extern s32 func_U_001962E8(void);
__asm__(".extern D_U_00241688, 4");
__asm__(".extern D_U_00241694, 4");
/* localdecomp:start func_U_00195AE8 */
s32 func_U_00195AE8(void)
{
    union {
        struct {
            NetworkStatus status;
            MatchMessage probe __attribute__((aligned(16)));
        } monitor;
        KeepAlive keepAlive;
        MatchMessage reliable;
    } msg;
    s32 previous;

    if (D_U_001A5E50.state < 5) {
        return 0;
    }
    if (D_U_002417C4) {
        func_U_00199D28();
    }
    if (D_U_00241688) {
        D_U_00241688 = 0;
    }

    previous = D_U_001A5E50.time;
    if (D_U_001A5E50.active) {
        func_U_0014B008(&D_U_001A5E50.time);
        D_U_001A5E50.realTime = (s32)func_U_00130760(func_U_0012DCB0(), 0x24000);
        if (D_U_001A5E50.updateLobby) {
            func_U_001962D8(func_U_0017E208());
            func_U_001962E8();
        } else {
            if (func_U_0019B8E8()) {
                func_U_001962D8(func_U_0017E2D0());
            } else {
                func_U_001962D8(func_U_0017E1A0());
            }
            func_U_001962E8();
        }
        if (func_U_0019B850() && func_U_0019B708() != -1) {
            if (D_U_001A5E50.time >= D_U_001A5E50.playerTime + 15000 || D_U_001A5E50.reportPlayer) {
                func_U_00196308(D_U_001A5E50.time, &D_U_001A5E50.stats);
            }
            if (func_U_0019B8C8() &&
                (D_U_001A5E50.time >= D_U_001A5E50.worldTime + 15000 || D_U_001A5E50.reportWorld)) {
                func_U_00196568(D_U_001A5E50.time);
            }
        } else {
            if (D_U_001A5E50.reportPlayer) {
                func_U_001967F0((u8 *)&D_U_001A5E50.stats, 0);
                D_U_001A5E50.reportPlayer = 0;
            }
            func_U_001975F8();
        }
        if (func_U_0019B8E8()) {
            s32 i;

            func_U_0019CB28();
            func_U_0019B868();
            D_U_001A5E50.error = 0;
            msg.monitor.status.size = sizeof(msg.monitor.status);
            func_U_0014B160(&msg.monitor.status);
            for (i = 0; i < 4; i++) {
                if (msg.monitor.status.event[i].error) {
                    D_U_001A5E50.error = msg.monitor.status.event[i].error;
                    D_U_001A5E50.errors++;
                }
            }
            if (msg.monitor.status.event[3].detail) {
                D_U_001A5E50.error = msg.monitor.status.event[3].detail;
            }
            if (!D_U_001A5E50.error) {
                D_U_001A5E50.errors = 0;
            }
            func_U_0019CB48();
        }
    }

    if (!D_U_001A5E50.offline && previous >= D_U_001A5E50.time) {
        if (D_U_001A5E50.stalled < 240) {
            D_U_001A5E50.stalled++;
        }
    } else if (--D_U_001A5E50.stalled < 0) {
        D_U_001A5E50.stalled = 0;
    }
    if (D_U_001A5E50.offline || D_U_001A5E50.stalled > 120) {
        D_U_001A5E50.time = previous + 16;
    }

    if (D_U_001A5E50.connection && D_U_001A5E50.state >= 10) {
        if (!D_U_001A5E50.offline && D_U_001A5E50.clientCount >= 2 && !D_U_001A5E50.host &&
            D_U_001A5E50.time - D_U_001A5E50.lastReceive[D_U_001A5E50.slot[D_U_001A5E50.hostClient]] > 1200) {
            D_U_001A5E50.hostSilent = 1;
        } else {
            D_U_001A5E50.hostSilent = 0;
        }

        if (!D_U_001A5E50.offline && D_U_001A5E50.clientCount >= 2 &&
            D_U_001A5E50.lastStream < D_U_001A5E50.time - 1500 && !D_U_00241690) {
            msg.keepAlive.id[0] = 0;
            func_U_0017DF20(msg.keepAlive.key);
            if (!func_U_0017F450((u8 *)&msg.keepAlive, func_U_00197728, 0)) {
                D_U_00241690 = 1;
            }
        } else if (D_U_001A5E50.time - 1500 < D_U_001A5E50.lastStream) {
            D_U_00241690 = 0;
        }

        if (!D_U_002412A8 && !D_U_001A5E50.reliable && D_U_001A5E50.time - 200 < previous &&
            D_U_001A5E50.clientCount >= 2) {
            s32 useReliable = 1;
            s32 probeNeeded = 0;
            s32 i;

            for (i = 0; i < D_U_001A5E50.clientCount; i++) {
                if (D_U_001A5E50.clients[i] == D_U_001A5E50.client) {
                    continue;
                }
                if (D_U_001A5E50.lastState[i] > D_U_001A5E50.time) {
                    D_U_001A5E50.lastState[i] = D_U_001A5E50.time;
                }
                if (D_U_001A5E50.lastReceive[i] > D_U_001A5E50.time) {
                    D_U_001A5E50.lastReceive[i] = D_U_001A5E50.time;
                }
                if (D_U_001A5E50.lastStream > D_U_001A5E50.time) {
                    D_U_001A5E50.lastStream = D_U_001A5E50.time;
                }
                if (D_U_001A5E50.time - D_U_001A5E50.lastState[i] > 3000) {
                    probeNeeded = 1;
                }
                if (D_U_001A5E50.lastState[i] >= D_U_001A5E50.lastReceive[i] - 10000 ||
                    D_U_001A5E50.lastState[i] == 0) {
                    useReliable = 0;
                    break;
                }
            }
            if (probeNeeded) {
                if (D_U_00241694 < D_U_001A5E50.time - 3000) {
                    msg.monitor.probe.command = 0x81;
                    if (!D_U_001A5E50.offline) {
                        func_U_0014AD08(D_U_001A5E50.reliable | 0x40, D_U_001A5E50.connection,
                                      -1, D_U_0024073C, sizeof(msg.monitor.probe), &msg.monitor.probe);
                    }
                    D_U_00241694 = D_U_001A5E50.time;
                } else if (D_U_001A5E50.time < D_U_00241694) {
                    D_U_00241694 = D_U_001A5E50.time;
                }
            } else {
                D_U_00241694 = 0;
            }
            if (useReliable) {
                msg.reliable.command = 0x80;
                D_U_001A5E50.reliable = 0x40;
                if (!D_U_001A5E50.offline) {
                    func_U_0014AD08(D_U_001A5E50.reliable, D_U_001A5E50.connection, -1,
                                  D_U_0024073C, sizeof(msg.reliable), &msg.reliable);
                }
            }
        }
        func_U_0019C400();
    }
    if (D_U_001A5E50.reset) {
        func_U_00195528(D_U_0010F1A0);
        D_U_001A5E50.reset = 0;
    }
    return 0;
}
/* localdecomp:end func_U_00195AE8 */
