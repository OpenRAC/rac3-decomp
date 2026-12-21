#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start dme_stream_at */
extern ObjectSlot *dme_get_stream_slot(u32 index);
/* dme_stream_at: Return the stream slot for this ID or null if its table cannot be allocated or
 * the ID is out of range. */
ObjectSlot *dme_stream_at(u32 streamId) {
    return dme_get_stream_slot(streamId);
}
/* localdecomp:end dme_stream_at */
