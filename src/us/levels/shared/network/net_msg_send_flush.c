#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* localdecomp:start func_L39_00669478 */
extern u8 mp_network_state_us[];
extern s32 *net_out_pending_list_us;
extern s32 *D_L39_0024D06C_b;
extern void func_0014AD08(s32, s32, s32, s32, s32, void *);
extern void net_msg_receive(s32, s32, s32, s32 *);
extern s32 *net_msg_free(s32 *);

/* Walks a linked list from `net_out_pending_list_us`, sending each node through func_0014AD08 when the
 * global's field 0x170 is 0 and through `net_msg_receive`, stopping after n nodes and recording
 * where it stopped. */
void net_msg_send_flush_us(s32 n) {
    u8 *global;
    s32 *q;
    s32 i;

    q = net_out_pending_list_us;
    i = 0;
    if (q != 0) {
        global = mp_network_state_us;
        do {
            if (*(s32 *)(global + 0x170) == 0) {
                func_0014AD08(global[0x7D4] | 0x50, *(s32 *)(global + 4), -1,
                              *(s32 *)0x00240744, q[0], q);
            }
            net_msg_receive(0, 0, 0, q);
            i++;
            q = net_msg_free(q);
            if (i >= n) {
                D_L39_0024D06C_b = q;
                break;
            }
        } while (q != 0);
    }
}
/* localdecomp:end func_L39_00669478 */
