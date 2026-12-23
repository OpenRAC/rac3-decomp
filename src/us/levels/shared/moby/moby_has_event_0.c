#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_0053D838 (src/levels/shared/L39_0053D7E0.c). */
/* localdecomp:start func_L39_0053D098 */
typedef struct {
    u8 pad0[0x40];
    s32 f40[2];
    u8 pad48[0x88 - 0x48];
    s32 f88[2];
} MpNodeTeamNodesView;

typedef struct {
    u8 pad[0x20C];
    MpNodeTeamNodesView *f20C;
} MpScoreTableNodesView;

extern MpScoreTableNodesView D_L39_00352A40;
extern s32 mp_node_event_0_received(s32 a0);
extern s32 mp_node_rebuilt_three_times(u8 *a0);
__asm__(".extern D_L39_0024C05C, 16");
extern u8 *mp_moby_instances_us;

s32 func_L39_0053D098(u8 *a0) {
    s32 r = 90;
    u8 *p = 0;
    s32 a;
    s32 b;

    if (D_L39_00352A40.f20C->f88[0] == *(s32 *)(a0 + 0x2548)) {
        p = mp_moby_instances_us + (D_L39_00352A40.f20C->f40[0] << 8);
    } else if (D_L39_00352A40.f20C->f88[1] == *(s32 *)(a0 + 0x2548)) {
        p = mp_moby_instances_us + (D_L39_00352A40.f20C->f40[1] << 8);
    }
    if (p != 0) {
        a = mp_node_rebuilt_three_times(p);
        b = mp_node_event_0_received((s32)p);
        if (b) {
            r = 210;
        }
        if (a) {
            r += 120;
        }
        if (a && b) {
            r += 120;
        }
    }
    return r;
}
/* localdecomp:end func_L39_0053D098 */
