#include "structs/mp_dme.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern NetObject *dme_object_table[4096];

/* localdecomp:start dme_object_at */
/* dme_object_at: Return the record indexed by object ID or null outside the 4096-entry table. */
NetObject *dme_object_at(u32 objectId) {
    return objectId < 4096 ? dme_object_table[objectId] : 0;
}
/* localdecomp:end dme_object_at */

extern DmeConnection *dme_session_connection;
extern NetObject *dme_object_at(u32);

/* localdecomp:start dme_count_local_objects */
/* dme_count_local_objects: Write the number of state 3 or 4 objects created by this client.
 * Return zero or an output or session error. */
s32 dme_count_local_objects(u16 *count) {
    u32 index = 0;
    DmeConnection *session;
    NetObject *object;
    DmeConnection **connectionSlot;

    if (!count) {
        return 0x17;
    }
    connectionSlot = &dme_session_connection;
    *count = 0;
    session = *connectionSlot;
    if (!session) {
        return 0;
    }
    if (session->index == 0x100) {
        return 8;
    }

    do {
        object = dme_object_at(index++);
        if (!object)
            continue;
        if (object->state != 3 && object->state != 4)
            continue;
        if (session->index == object->creator)
            ++*count;
    } while (index < 0x1000);
    return 0;
}
/* localdecomp:end dme_count_local_objects */
