#include "common.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "structs/gameplay_types.h"

/* localdecomp:start func_L40_00433708 */
extern void moby_guber_event_new(int, int, int, int);
extern void guber_event_write(u8 *a0, void *a1, s32 a2);
extern void *mp_memset_us(void *, s32, s32);
extern s32 mp_network_state_us[];
extern void guber_event_remove(u8 *a0);
extern s32 check_pick_request_us(s32 *a0, u8 *a1);


/* Clears three byte buffers in the moby's vars, asks `check_pick_request_us` for a selection, and on
 * success sends it with `guber_event_write` and records a new entry in the vars table; otherwise
 * calls `guber_event_remove`. */
void check_send_request_us(struct Moby *a0) {
    u8 sel[16];
    u8 b[16];
    s32 w[2];
    CheckRequestVars *p;
    u8 *h;
    s32 r;
    s32 i;

    p = a0->pvar;
    h = ((u8 * (*)(u8 *, s32, s32, s32))moby_guber_event_new)(a0, 0, 0, 0);
    mp_memset_us(p->unk_30, 0, 0x20);
    mp_memset_us(p->unk_20, 0, 0xC);
    mp_memset_us(p->unk_50, 0, 8);
    p->unk_14 = 0;
    r = check_pick_request_us(&w[0], sel);
    if (r != 0) {
        w[1] = w[0];
        guber_event_write(h, &w[1], 4);
        b[0] = sel[0];
        guber_event_write(h, b, 1);
        i = mp_network_state_us[2];
        mp_memset_us(&p->unk_58[i], 0, 0xC);
        p->unk_58[i].request_id = r;
        p->unk_58[i].unk_04 = 1;
        p->unk_58[i].unk_00 = 0;
        p->unk_58[i].unk_0A = sel[0];
        p->unk_10 = 1;
        p->unk_14 = mp_network_state_us[0x128 / 4];
    } else {
        guber_event_remove(h);
    }
}
/* localdecomp:end func_L40_00433708 */
