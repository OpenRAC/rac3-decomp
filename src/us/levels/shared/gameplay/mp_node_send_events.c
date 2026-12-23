#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_0053DB28 (src/levels/shared/L39_0053DA40.c) */
/* localdecomp:start func_L39_0053D388 */
typedef struct {
    u8 pad0[0x20];
    u8 f20;
    u8 pad21[0x47];
    u8 *f68;
} MpNodeSendMoby;
typedef struct {
    u8 pad0[0x40];
    s32 f40;
    u8 pad44[0x68];
    s32 fAC;
    s32 fB0;
    s32 fB4;
    s32 fB8;
    s32 fBC;
} MpNodeSendVars;
typedef struct {
    u8 pad0[0x180];
    s32 f180;
} MpMatchSettingsModeView;
typedef struct {
    u8 pad0[0x20];
    u8 f20;
    u8 pad21[0x89];
    s16 fAA;
    u8 padAC[0x54];
} MpNodeCoreMoby;
extern MpMatchSettingsModeView *mp_match_settings_ptr_us;
extern MpNodeCoreMoby *mp_moby_instances_us;
extern s32 moby_group_count(s32, s32, s32);
extern s32 func_L39_0053D148_0053D388(s32);
extern void moby_send_event_0(s32);
extern s32 func_L39_0053D198_0053D388(s32);
extern void func_L39_0053D1C0_0053D388(u8 *);
extern s32 moby_has_event_2(s32);
extern void moby_send_event_2(s32);

/* When a1 is 0 and the object is in state 2, checks its vars and picks one of several helper
 * actions (`moby_send_event_0`, `mp_node_send_event_1`, `moby_send_event_2`) depending on moby_group_count
 * results and a timer; always returns 0. */
s32 mp_node_send_events(MpNodeSendMoby *a0, s32 a1) {
    MpNodeSendVars *p;
    if (a1 == 0 && a0->f20 == 2) {
        p = (MpNodeSendVars *)a0->f68;
        if (p->f40 == 0) {
            if (!moby_group_count(p->fB0, 5, 0)) {
                if (!func_L39_0053D148_0053D388((s32)a0)) {
                    moby_send_event_0((s32)a0);
                }
            }
        } else {
            if (mp_match_settings_ptr_us->f180 == 0 && p->fB4 >= 0) {
                MpNodeCoreMoby *e = (MpNodeCoreMoby *)((p->fB4 << 8) + (s32)mp_moby_instances_us);
                if (e->fAA == 0x1C57 && e->f20 == a0->f20) {
                    if (!func_L39_0053D198_0053D388((s32)a0)) func_L39_0053D1C0_0053D388((u8 *)a0);
                }
            }
            if (!moby_group_count(p->fAC, 7, 0)) {
                if (p->fBC >= (s32)((f32)(p->fB8 * 10 + 30) * 60.0f)) {
                    if (!moby_has_event_2((s32)a0)) {
                        moby_send_event_2((s32)a0);
                    }
                }
            }
        }
    }
    return 0;
}
/* localdecomp:end func_L39_0053D388 */
