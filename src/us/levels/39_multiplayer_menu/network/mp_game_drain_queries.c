#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_006D4D48 (src/levels/39_multiplayer_menu/L39_006D08E8.c) */
extern u8 mp_network_state_us[];
extern long func_0012DCB0(void);
extern long func_00130760(long, long);
extern s32 func_001962E8(void);
long func_0012DCB0(void);
long func_00130760(long, long);
s32 func_001962E8(void);
void func_00195500(void);
s32 func_001962E8(void);
extern long func_0012DCB0(void);
extern long func_00130760(long, long);
extern s32 func_001962E8(void);
extern long func_0012DCB0(void);
extern long func_00130760(long, long);
extern s32 func_001962E8(void);
extern long func_0012DCB0(void);
extern long func_00130760(long, long);
extern s32 func_001962E8(void);
extern void func_00195500(void);
extern u8 mp_network_state_us[];
extern u8 mp_network_state_us[];
extern void func_00195500(void);
extern s32 func_001962E8(void);
extern long func_0012DCB0(void);
extern long func_00130760(long, long);
extern u8 mp_network_state_us[];
extern long func_0012DCB0(void);
extern long func_00130760(long, long);
extern s32 func_001962E8(void);
extern void func_00195500(void);
extern long func_0012DCB0(void);
extern long func_00130760(long, long);
extern s32 func_001962E8(void);
extern long func_0012DCB0(void);
extern long func_00130760(long, long);
extern s32 func_001962E8(void);
extern void func_00195500(void);
typedef struct { u8 pad[0x10]; s32 f10; s32 f14; } G_006D4B98;
extern G_006D4B98 *D_001E1FD0_sda;
extern long func_0012DCB0(void);
extern long func_00130760(long, long);

/* localdecomp:start func_L39_006D25C0 */
typedef struct {
    u8 pad0[3];
    u8 f3;
    u8 pad4[8];
    s32 fC;
    u8 pad10[2];
    u8 f12;
    u8 pad13[5];
    s32 f18;
} DrainQueriesState;
typedef struct {
    u8 pad0[0x10];
    s32 f10;
    s32 f14;
    u8 pad18[4];
    u8 f1C;
} DrainQueriesLobby;
typedef struct {
    u8 pad0[0x2DC];
    s32 f2DC;
} DrainQueriesNetwork;
extern long func_0012DCB0(void);
extern long func_00130760(long, long);
extern s32 func_001962E8(void);
extern void func_00195500(void);

/* Waits in two loops (one per pending flag) for func_001962E8 to report done, giving up with error
 * code 0x2E on error or after 0x3A99 ticks; returns 1 only when both waits finished cleanly. */
s32 mp_game_drain_queries_us(DrainQueriesState *a0) {
    s32 r1 = 1;
    s32 r2;
    DrainQueriesLobby *g = (DrainQueriesLobby *)D_001E1FD0_sda;

    if (a0->f3) {
        DrainQueriesNetwork *p = (DrainQueriesNetwork *)mp_network_state_us;

        do {
        if (func_001962E8() != 0 || p->f2DC != 0) {
            g->f10 = 0x2E;
            if (g->f14 == 0) {
                g->f14 = 0x2E;
            }
            r1 = 0;
        }
        g->f1C = 1;
        func_00195500();
        g->f1C = 0;
        if ((s32) func_00130760(func_0012DCB0(), 0x24000) - a0->fC >= 0x3A99) {
            r1 = 0;
            break;
        }
        } while (a0->f3);
    }
    a0->f3 = 0;
    r2 = 1;
    if (a0->f12) {
        DrainQueriesNetwork *p = (DrainQueriesNetwork *)mp_network_state_us;

        do {
        if (func_001962E8() != 0 || p->f2DC != 0) {
            g->f10 = 0x2E;
            if (g->f14 == 0) {
                g->f14 = 0x2E;
            }
            r2 = 0;
        }
        g->f1C = 1;
        func_00195500();
        g->f1C = 0;
        if ((s32) func_00130760(func_0012DCB0(), 0x24000) - a0->f18 >= 0x3A99) {
            r2 = 0;
            break;
        }
        } while (a0->f12);
    }
    a0->f12 = 0;
    return r1 || r2;
}
/* localdecomp:end func_L39_006D25C0 */
