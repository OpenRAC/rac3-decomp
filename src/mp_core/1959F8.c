#include "structs/mp_net.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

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

extern Session D_001A5CD0;
extern s32 D_00241644;
extern s32 D_00241508;
extern u8 D_00241510;
extern s32 D_00241514;
extern s32 D_00241128;
extern s32 D_002405BC;
extern u8 D_0010F1A0[];
extern void func_00199BE8(void);
extern void func_0014B008(void *);
extern long func_0012DCB0(void);
extern long func_00130760(long, long);
extern s32 func_0017E208(void);
extern s32 func_0017E2D0(void);
extern s32 func_0017E1A0(void);
extern s32 func_0019B7A8(void);
extern s32 func_0019B710(void);
extern s32 func_0019B5C8(void);
extern s32 func_0019B788(void);
extern s32 func_00196218(s32, MpPlayerStats *);
extern s32 func_00196478(s32);
extern s32 func_00196700(u8 *, s32);
extern void func_00197508(void);
extern void func_0019C9E8(void);
extern s32 func_0019B728(void);
extern void func_0014B160(NetworkStatus *);
extern void func_0019CA08(void);
extern s32 func_0017DF20(char *);
extern void func_00197638(void *, void *);
extern s32 func_0017F360(u8 *, void (*)(void *, void *), void *);
extern void func_0014AD08(s32, void *, s32, s32, s32, void *);
extern void func_0019C2C0(void);
extern void func_00195438(void *);
extern void func_001961E8(s32);
extern s32 func_001961F8(void);

/* Ps2EeAs needs the compiler-declared object sizes before the first access. */
__asm__(".extern D_00241508, 4");
__asm__(".extern D_00241514, 4");

/* localdecomp:start func_001959F8 */
s32 func_001959F8(void)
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

    if (D_001A5CD0.state < 5) {
        return 0;
    }
    if (D_00241644) {
        func_00199BE8();
    }
    if (D_00241508) {
        D_00241508 = 0;
    }

    previous = D_001A5CD0.time;
    if (D_001A5CD0.active) {
        func_0014B008(&D_001A5CD0.time);
        D_001A5CD0.realTime = (s32)func_00130760(func_0012DCB0(), 0x24000);
        if (D_001A5CD0.updateLobby) {
            func_001961E8(func_0017E208());
            func_001961F8();
        } else {
            if (func_0019B7A8()) {
                func_001961E8(func_0017E2D0());
            } else {
                func_001961E8(func_0017E1A0());
            }
            func_001961F8();
        }
        if (func_0019B710() && func_0019B5C8() != -1) {
            if (D_001A5CD0.time >= D_001A5CD0.playerTime + 15000 || D_001A5CD0.reportPlayer) {
                func_00196218(D_001A5CD0.time, &D_001A5CD0.stats);
            }
            if (func_0019B788() &&
                (D_001A5CD0.time >= D_001A5CD0.worldTime + 15000 || D_001A5CD0.reportWorld)) {
                func_00196478(D_001A5CD0.time);
            }
        } else {
            if (D_001A5CD0.reportPlayer) {
                func_00196700((u8 *)&D_001A5CD0.stats, 0);
                D_001A5CD0.reportPlayer = 0;
            }
            func_00197508();
        }
        if (func_0019B7A8()) {
            s32 i;

            func_0019C9E8();
            func_0019B728();
            D_001A5CD0.error = 0;
            msg.monitor.status.size = sizeof(msg.monitor.status);
            func_0014B160(&msg.monitor.status);
            for (i = 0; i < 4; i++) {
                if (msg.monitor.status.event[i].error) {
                    D_001A5CD0.error = msg.monitor.status.event[i].error;
                    D_001A5CD0.errors++;
                }
            }
            if (msg.monitor.status.event[3].detail) {
                D_001A5CD0.error = msg.monitor.status.event[3].detail;
            }
            if (!D_001A5CD0.error) {
                D_001A5CD0.errors = 0;
            }
            func_0019CA08();
        }
    }

    if (!D_001A5CD0.offline && previous >= D_001A5CD0.time) {
        if (D_001A5CD0.stalled < 240) {
            D_001A5CD0.stalled++;
        }
    } else if (--D_001A5CD0.stalled < 0) {
        D_001A5CD0.stalled = 0;
    }
    if (D_001A5CD0.offline || D_001A5CD0.stalled > 120) {
        D_001A5CD0.time = previous + 20;
    }

    if (D_001A5CD0.connection && D_001A5CD0.state >= 10) {
        if (!D_001A5CD0.offline && D_001A5CD0.clientCount >= 2 && !D_001A5CD0.host &&
            D_001A5CD0.time - D_001A5CD0.lastReceive[D_001A5CD0.slot[D_001A5CD0.hostClient]] > 1200) {
            D_001A5CD0.hostSilent = 1;
        } else {
            D_001A5CD0.hostSilent = 0;
        }

        if (!D_001A5CD0.offline && D_001A5CD0.clientCount >= 2 &&
            D_001A5CD0.lastStream < D_001A5CD0.time - 1500 && !D_00241510) {
            msg.keepAlive.id[0] = 0;
            func_0017DF20(msg.keepAlive.key);
            if (!func_0017F360((u8 *)&msg.keepAlive, func_00197638, 0)) {
                D_00241510 = 1;
            }
        } else if (D_001A5CD0.time - 1500 < D_001A5CD0.lastStream) {
            D_00241510 = 0;
        }

        if (!D_00241128 && !D_001A5CD0.reliable && D_001A5CD0.time - 200 < previous &&
            D_001A5CD0.clientCount >= 2) {
            s32 useReliable = 1;
            s32 probeNeeded = 0;
            s32 i;

            for (i = 0; i < D_001A5CD0.clientCount; i++) {
                if (D_001A5CD0.clients[i] == D_001A5CD0.client) {
                    continue;
                }
                if (D_001A5CD0.lastState[i] > D_001A5CD0.time) {
                    D_001A5CD0.lastState[i] = D_001A5CD0.time;
                }
                if (D_001A5CD0.lastReceive[i] > D_001A5CD0.time) {
                    D_001A5CD0.lastReceive[i] = D_001A5CD0.time;
                }
                if (D_001A5CD0.lastStream > D_001A5CD0.time) {
                    D_001A5CD0.lastStream = D_001A5CD0.time;
                }
                if (D_001A5CD0.time - D_001A5CD0.lastState[i] > 3000) {
                    probeNeeded = 1;
                }
                if (D_001A5CD0.lastState[i] >= D_001A5CD0.lastReceive[i] - 10000 ||
                    D_001A5CD0.lastState[i] == 0) {
                    useReliable = 0;
                    break;
                }
            }
            if (probeNeeded) {
                if (D_00241514 < D_001A5CD0.time - 3000) {
                    msg.monitor.probe.command = 0x81;
                    if (!D_001A5CD0.offline) {
                        func_0014AD08(D_001A5CD0.reliable | 0x40, D_001A5CD0.connection,
                                      -1, D_002405BC, sizeof(msg.monitor.probe), &msg.monitor.probe);
                    }
                    D_00241514 = D_001A5CD0.time;
                } else if (D_001A5CD0.time < D_00241514) {
                    D_00241514 = D_001A5CD0.time;
                }
            } else {
                D_00241514 = 0;
            }
            if (useReliable) {
                msg.reliable.command = 0x80;
                D_001A5CD0.reliable = 0x40;
                if (!D_001A5CD0.offline) {
                    func_0014AD08(D_001A5CD0.reliable, D_001A5CD0.connection, -1,
                                  D_002405BC, sizeof(msg.reliable), &msg.reliable);
                }
            }
        }
        func_0019C2C0();
    }
    if (D_001A5CD0.reset) {
        func_00195438(D_0010F1A0);
        D_001A5CD0.reset = 0;
    }
    return 0;
}
/* localdecomp:end func_001959F8 */
