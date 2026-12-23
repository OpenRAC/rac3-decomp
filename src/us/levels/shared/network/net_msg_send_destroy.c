#include "common.h"
#include "names/us/levels/shared.h"

/* localdecomp:start func_L39_00669B68 */
typedef struct {
    s32 value0;
} NetDestroyMsg;

extern NetDestroyMsg *net_msg_alloc(void);
extern s32 net_msg_header_us(s32, void *, s32, void *, NetDestroyMsg *);
extern s32 net_time_us[];

/* Allocates an entry with `net_msg_alloc` and, if it succeeds, stores in it the result of
 * `net_msg_header_us` called with 2, the object and the global `net_time_us`[0]. */
void net_msg_send_destroy_us(void *object) {
    NetDestroyMsg *entry = net_msg_alloc();
    if (entry != 0) {
        entry->value0 = net_msg_header_us(2, object, net_time_us[0], object, entry);
    }
}
/* localdecomp:end func_L39_00669B68 */
