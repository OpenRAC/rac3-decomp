#include "common.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L40_00434270 (src/levels/shared/L40_00434048.c) */
/* localdecomp:start func_L40_00433708 */
extern void moby_guber_event_new(int, int, int, int);
extern void guber_event_write(u8 *a0, void *a1, s32 a2);
extern void *func_0011D534(void *, s32, s32);
extern s32 mp_network_state_us[];
extern void guber_event_remove(u8 *a0);
extern s32 check_pick_request(s32 *a0, u8 *a1);

typedef struct {
    s32 f0;
    s32 f4;
    s16 f8;
    u8 fA;
} CheckRequestEntry;

typedef struct {
    u8 pad0[0x10];
    s32 f10;
    s32 f14;
    u8 pad18[0x8];
    u8 f20[0xC];
    u8 pad2C[0x4];
    u8 f30[0x20];
    u8 f50[0x8];
    CheckRequestEntry f58[8];
} CheckRequestVars;

/* Clears three byte buffers in the moby's vars, asks `check_pick_request` for a selection, and on
 * success sends it with `guber_event_write` and records a new entry in the vars table; otherwise
 * calls `guber_event_remove`. */
void check_send_request(u8 *a0) {
    u8 sel[16];
    u8 b[16];
    s32 w[2];
    CheckRequestVars *p;
    u8 *h;
    s32 r;
    s32 i;

    p = *(CheckRequestVars **)(a0 + 0x68);
    h = ((u8 * (*)(u8 *, s32, s32, s32))moby_guber_event_new)(a0, 0, 0, 0);
    func_0011D534(p->f30, 0, 0x20);
    func_0011D534(p->f20, 0, 0xC);
    func_0011D534(p->f50, 0, 8);
    p->f14 = 0;
    r = check_pick_request(&w[0], sel);
    if (r != 0) {
        w[1] = w[0];
        guber_event_write(h, &w[1], 4);
        b[0] = sel[0];
        guber_event_write(h, b, 1);
        i = mp_network_state_us[2];
        func_0011D534(&p->f58[i], 0, 0xC);
        p->f58[i].f8 = r;
        p->f58[i].f4 = 1;
        p->f58[i].f0 = 0;
        p->f58[i].fA = sel[0];
        p->f10 = 1;
        p->f14 = mp_network_state_us[0x128 / 4];
    } else {
        guber_event_remove(h);
    }
}
/* localdecomp:end func_L40_00433708 */
