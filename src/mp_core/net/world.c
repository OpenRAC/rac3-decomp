#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 net_get_world_id(void);
extern void net_set_world_id(s32);
extern s32 (*net_app_handlers[16])(void *, s32, s32, void *);
/* --- end of declarations from other files --- */

/* localdecomp:start net_set_world_id */
extern s32 net_world_id[];

/* net_set_world_id: Store worldId for game reports. A negative value means there is no current
 * world. */
void net_set_world_id(s32 worldId) {
    net_world_id[0] = worldId;
}
/* localdecomp:end net_set_world_id */

/* localdecomp:start net_get_world_id */

/* net_get_world_id: Return the current Medius world ID or a negative value when outside a world. */
s32 net_get_world_id(void) {
    return net_world_id[0];
}
/* localdecomp:end net_get_world_id */
