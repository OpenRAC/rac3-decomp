#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "structs/globals_ui.h"
#include "structs/gameplay_types.h"
#include "structs/mp_match.h"

/* localdecomp:start func_L39_0053D388 */
extern struct MpMatchSettings *mp_match_settings_ptr_us;
extern struct Moby *mp_moby_instances_us;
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
s32 mp_node_send_events_us(struct Moby *a0, s32 a1) {
    MpNodeSendVars *p;
    if (a1 == 0 && a0->state == 2) {
        p = a0->pvar;
        if (p->unk_40 == 0) {
            if (!moby_group_count(p->group2, 5, 0)) {
                if (!func_L39_0053D148_0053D388((s32)a0)) {
                    moby_send_event_0((s32)a0);
                }
            }
        } else {
            if (mp_match_settings_ptr_us->mode == 0 && p->unk_B4 >= 0) {
                struct Moby *e = (struct Moby *)((p->unk_B4 << 8) + (s32)mp_moby_instances_us);
                if (e->oclass == 0x1C57 && e->state == a0->state) {
                    if (!func_L39_0053D198_0053D388((s32)a0)) func_L39_0053D1C0_0053D388((u8 *)a0);
                }
            }
            if (!moby_group_count(p->group, 7, 0)) {
                if (p->unk_BC >= (s32)((f32)(p->unk_B8 * 10 + 30) * 60.0f)) {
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
