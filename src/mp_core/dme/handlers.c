#include "structs/mp_dme.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 dme_add_app_handler(s32 *channel, ReceiveHandler receive);
extern s32 dme_clear_assemblies(void);
extern s32 dme_bind_handler(u32 id, u32 kind, ReceiveHandler handler);
/* --- end of declarations from other files --- */

extern u8 dme_assemblies[0x2C00];
extern void *func_0011D534(void *, s32, u32);
extern s32 dme_allocate_handler_id(s32 *, u32, ReceiveHandler);
extern s32 dme_set_handler(u32, u32, ReceiveHandler);

/* localdecomp:start dme_clear_assemblies */
/* dme_clear_assemblies: Reset all fragment slots at startup. Return zero. */
s32 dme_clear_assemblies(void) {
    func_0011D534(dme_assemblies, 0, sizeof(dme_assemblies));
    return 0;
}
/* localdecomp:end dme_clear_assemblies */
TEXT_FILL(1);

/* localdecomp:start dme_add_handler */
/* dme_add_handler: Allocate an ID in kind for handler and write it to id. Return zero or 30 on
 * registry failure. */
s32 dme_add_handler(s32 *id, u32 kind, ReceiveHandler handler) {
    return dme_allocate_handler_id(id, kind, handler) ? 30 : 0;
}
/* localdecomp:end dme_add_handler */

/* localdecomp:start dme_bind_handler */
/* dme_bind_handler: Install handler for a fixed kind and id. Return zero or 30 on registry
 * failure. */
s32 dme_bind_handler(u32 id, u32 kind, ReceiveHandler handler) {
    return dme_set_handler(id, kind, handler) ? 30 : 0;
}
/* localdecomp:end dme_bind_handler */

/* localdecomp:start dme_add_app_handler */
/* dme_add_app_handler: Register handler in class 2 and write the assigned channel to id. Return
 * registration status. */
s32 dme_add_app_handler(s32 *id, ReceiveHandler handler) {
    return dme_add_handler(id, 2, handler);
}
/* localdecomp:end dme_add_app_handler */
