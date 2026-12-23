#include "common.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_00672400 (src/levels/shared/L39_00672400.c) */
/* localdecomp:start func_L39_0066FAB0 */
typedef struct {
    u8 pad0[0x88];
    f32 f88[4];
    u8 pad98[0xBC - 0x98];
    u8 bBC;
    u8 bBD;
} MpRefundNetState;

typedef struct {
    u8 pad0[0x180];
    s32 f180;
} MpRefundGameRules;

extern MpRefundNetState mp_network_state_us;
extern f32 mp_rating_penalty_us[];
extern MpRefundGameRules *D_001D5F30_sda_0066FAB0;
extern s32 func_00197640(s32);
extern void func_001962F8(void);

/* When both flags are set, clears the pending one, adds the amount in `mp_rating_penalty_us` to the slot chosen
 * by func_00197640, and calls func_001962F8. */
void mp_rating_penalty_refund(void) {
    MpRefundNetState *p = &mp_network_state_us;
    if (p->bBD != 0) {
        if (p->bBC != 0) {
            s32 i = func_00197640(D_001D5F30_sda_0066FAB0->f180);
            p->bBC = 0;
            p->f88[i] += mp_rating_penalty_us[0];
            func_001962F8();
        }
    }
}
/* localdecomp:end func_L39_0066FAB0 */
