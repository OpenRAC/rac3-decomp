#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_0066BBB8 (src/levels/shared/L39_0066BB58.c) */
typedef struct N_0066BB58 N_0066BB58;
struct N_0066BB58 {
    s32 pad0[2];
    s32 f8;
    s32 fC;
    u8 pad10[0x74];
    N_0066BB58 *f84;
};
extern N_0066BB58 *net_in_pending_list_us;
extern void net_msg_recv_free(N_0066BB58 *, N_0066BB58 **);

/* localdecomp:start func_L39_006692B0 */
typedef struct NetMessage {
    s32 w0;
    s32 w4;
    s32 type;
    s32 wC;
    s32 time;
    s32 n;
    s32 data[(0x84 - 0x18) / 4];
    struct NetMessage *next;
} NetMessage;
typedef struct { s32 id; s32 a; s32 data[10]; } NetUnitGroup;
typedef struct { s32 id; s32 w4; s32 w8; s32 (*fn)(s32, s32, NetMessage *); } NetUnitClassRow;
typedef struct { u8 pad[0x128]; s32 w128; } NetStateClock;
extern NetUnitGroup unit_groups_us[];
extern NetUnitClassRow net_unit_class_rows_us[];
extern NetStateClock mp_network_state_us;
extern struct N_0066BB58 *net_in_pending_list_us;
extern void net_msg_recv_free(struct N_0066BB58 *, struct N_0066BB58 **);
extern s32 net_class_find(s32);
extern s32 unit_group_alloc(void);

/* Walks the linked list at `net_in_pending_list_us` and dispatches each queued entry by its type: type 0
 * calls a handler from `net_unit_class_rows_us` once its time has come, type 3 copies it into a free slot of
 * `unit_groups_us`. */
void net_msg_process_pending(void) {
    NetMessage *p;
    s32 *q;
    s32 *src;
    s32 i;
    s32 j;
    s32 idx;
    for (p = (NetMessage *)net_in_pending_list_us; p != 0; ) {
        q = &p->type;
        switch (p->type) {
        default:
            p = p->next;
            continue;
        case 0:
            if (q[2] > mp_network_state_us.w128) {
                p = p->next;
                continue;
            }
            idx = net_class_find(q[3]);
            if (idx < 0) {
                continue;
            }
            (*net_unit_class_rows_us[idx].fn)(q[1], q[3], p);
            break;
        case 3:
            if (q[2] > mp_network_state_us.w128) {
                p = p->next;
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
            unit_groups_us[i].a = q[3];
            for (j = 0; j < q[3]; j++) {
                unit_groups_us[i].data[j] = *src++;
            }
            break;
        }
        p = ((NetMessage *(*)(NetMessage *, void *))net_msg_recv_free)(p, &net_in_pending_list_us);
    }
}
/* localdecomp:end func_L39_006692B0 */
