#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/globals_network.h"
#include "structs/network_types.h"

extern struct NetInPendingList *net_in_pending_list_us;
extern void net_msg_recv_free(struct NetInPendingList *, struct NetInPendingList **);

/* localdecomp:start func_L39_006692B0 */
extern struct UnitGroups unit_groups_us[];
extern NetUnitClassRow net_unit_class_rows_us[];
extern struct MpNetworkState mp_network_state_us;
extern s32 net_class_find(s32);
extern s32 unit_group_alloc(void);

/* Walks the linked list at `net_in_pending_list_us` and dispatches each queued entry by its type: type 0
 * calls a handler from `net_unit_class_rows_us` once its time has come, type 3 copies it into a free slot of
 * `unit_groups_us`. */
void net_msg_process_pending_us(void) {
    struct NetInPendingList *p;
    s32 *q;
    s32 *src;
    s32 i;
    s32 j;
    s32 idx;
    for (p = (struct NetInPendingList *)net_in_pending_list_us; p != 0; ) {
        q = &p->unk_08;
        switch (p->unk_08) {
        default:
            p = p->msg;
            continue;
        case 0:
            if (q[2] > mp_network_state_us.time) {
                p = p->msg;
                continue;
            }
            idx = net_class_find(q[3]);
            if (idx < 0) {
                continue;
            }
            (*net_unit_class_rows_us[idx].fn)(q[1], q[3], p);
            break;
        case 3:
            if (q[2] > mp_network_state_us.time) {
                p = p->msg;
                continue;
            }
            for (i = 0; i < 40; i++) {
                if (unit_groups_us[i].id == 0) {
                    break;
                }
            }
            if (i == 40) {
                i = unit_group_alloc();
                if (i == -1) {
                    return;
                }
            }
            src = &q[4];
            unit_groups_us[i].id = q[1];
            unit_groups_us[i].unk_04 = q[3];
            for (j = 0; j < q[3]; j++) {
                unit_groups_us[i].data[j] = *src++;
            }
            break;
        }
        p = ((struct NetInPendingList *(*)(struct NetInPendingList *, void *))net_msg_recv_free)(p, &net_in_pending_list_us);
    }
}
/* localdecomp:end func_L39_006692B0 */
