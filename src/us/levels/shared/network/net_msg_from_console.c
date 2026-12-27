#include "common.h"
#include "names/us/levels/shared.h"
#include "structs/shared_gameplay_records.h"

/* localdecomp:start func_L40_0053CA28 */
extern s32 net_client_index_us[];

/* Returns 1 when the word at offset 4 of the object equals the first entry of `net_client_index_us`, else 0. */
s32 net_msg_from_console_us(struct MsgRecord3 *object) {
    return object->unk_04 == net_client_index_us[0];
}
/* localdecomp:end func_L40_0053CA28 */
