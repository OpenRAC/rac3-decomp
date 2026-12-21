#include "structs/mp_dme.h"
#include "common.h"
#include "structs/mp_dme_item.h"
#include "structs/mp_dme_object_type.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern SessionApi *dme_session_api;
extern s32 dme_lock(void);
extern s32 dme_unlock(void);

/* localdecomp:start dme_begin_object_type */
/* dme_begin_object_type: Reset the pending field list before registering a network object type.
 * Session slot 20 clears the field count. Return its status or 43 on lock failure. */
s32 dme_begin_object_type(void) {
    s32 status;

    if (dme_lock()) {
        return 43;
    }
    status = dme_session_api->poll();
    if (dme_unlock()) {
        return 43;
    }
    return status;
}
/* localdecomp:end dme_begin_object_type */

/* localdecomp:start dme_register_session_api */
extern s32 dme_init_session_api(void);
/* dme_register_session_api: Initialize the session, object and stream dispatch table at startup
 * and return its address. The registration context is unused. */
s32 dme_register_session_api(void *unusedContext)
{
    return dme_init_session_api();
}
/* localdecomp:end dme_register_session_api */

extern ObjectRegistrationApi *dme_session_api_0016EB60;
extern s32 dme_lock(void);
extern s32 dme_unlock(void);

/* localdecomp:start dme_add_object_field */
/* dme_add_object_field: Register count elements of the given size and field type at the byte
 * offset, with optional field settings. Write the field index and return the registration
 * status or 43 on lock failure. */
s32 dme_add_object_field(s32 fieldIdOut, s32 offset, s32 elementSize, s32 fieldType, s32 count, s32 options) {
    s32 result;

    if (dme_lock() != 0) {
        return 43;
    }

    result = dme_session_api_0016EB60->addField(fieldIdOut, offset, elementSize, fieldType, count, options);
    if (dme_unlock() != 0) {
        return 43;
    }

    return result;
}
/* localdecomp:end dme_add_object_field */

LINKER_REMNANT("asm/mp_core/remnants", func_0016EC10);

extern ObjectRegistrationApi *dme_session_api_0016EB60;
extern s32 dme_lock(void);
extern s32 dme_unlock(void);

/* localdecomp:start dme_net_object_create */
/* dme_net_object_create: Create a named local object of the supplied type with initial data,
 * ownership policy, state, delay, filter, lifetime and mode. Write its ID and return the
 * creation status or 43 on lock failure. */
s32 dme_net_object_create(s32 idOut, s32 ownership, s32 state, s32 delay, s32 filterIndex, s32 lifetime, s32 mode, s32 initialData, s32 name, s32 type) {
    s32 result;

    if (dme_lock() != 0) {
        return 43;
    }

    result = dme_session_api_0016EB60->createObject(idOut, ownership, state, delay, filterIndex, lifetime, mode, initialData, name, type);
    if (dme_unlock() != 0) {
        return 43;
    }

    return result;
}
/* localdecomp:end dme_net_object_create */

LINKER_REMNANT("asm/mp_core/remnants", func_0016ECF8);

extern SessionApi *dme_session_api;
extern s32 dme_lock(void);
extern s32 dme_unlock(void);

/* localdecomp:start dme_net_object_get */
/* dme_net_object_get: Write the record pointer for the object ID, possibly null. Return zero,
 * 23 for a missing output or 43 on lock failure. */
s32 dme_net_object_get(NetObject **out, s32 objectId) {
    if (dme_lock() != 0) {
        return 43;
    }
    /* The original null-output path returns before the unlock. */
    if (out == 0) {
        return 23;
    }
    *out = dme_session_api->getObject(objectId);
    if (dme_unlock() != 0) {
        return 43;
    }
    return 0;
}
/* localdecomp:end dme_net_object_get */

extern SessionApi *dme_session_api;
extern s32 dme_lock(void);
extern s32 dme_unlock(void);

/* localdecomp:start dme_set_player_object */
/* dme_set_player_object: Assign the locally owned object ID to the player and announce the
 * association. Session slot 28 calls func_00172528. Return its status or 43 on lock failure. */
s32 dme_set_player_object(s32 objectId) {
    s32 status;

    if (dme_lock()) {
        return 43;
    }
    status = dme_session_api->setFirst(objectId);
    if (dme_unlock()) {
        return 43;
    }
    return status;
}
/* localdecomp:end dme_set_player_object */

LINKER_REMNANT("asm/mp_core/remnants", func_0016EDC8);

extern SessionApi *dme_session_api;
extern s32 dme_lock(void);
extern s32 dme_unlock(void);

/* localdecomp:start dme_net_object_release */
/* dme_net_object_release: Give up ownership of the object ID and notify the session. Return the
 * release status or 43 on lock failure. */
s32 dme_net_object_release(s32 objectId) {
    s32 status;

    if (dme_lock()) {
        return 43;
    }
    status = dme_session_api->setLast(objectId);
    if (dme_unlock()) {
        return 43;
    }
    return status;
}
/* localdecomp:end dme_net_object_release */

extern SessionApi *dme_session_api;
extern s32 dme_lock(void);
extern s32 dme_unlock(void);

/* localdecomp:start dme_finish_object_type */
/* dme_finish_object_type: Finish the object type with its name, record size and accumulated
 * fields. Write the type ID and return the registration status or 43 on lock failure. */
s32 dme_finish_object_type(s32 *typeId, const char *name, s32 size) {
    s32 result;

    if (dme_lock() != 0) {
        return 0x2B;
    }

    result = dme_session_api->registerType(typeId, name, size);
    return dme_unlock() != 0 ? 0x2B : result;
}
/* localdecomp:end dme_finish_object_type */

/* localdecomp:start dme_set_object_callbacks */
/* dme_set_object_callbacks: Install the create, update and destroy callbacks for the object
 * type. Return the registration status or 43 on lock failure. */
s32 dme_set_object_callbacks(s32 type, ObjectEvent create, ObjectUpdate update, ObjectEvent destroy) {
    s32 result;

    if (dme_lock() != 0) {
        return 43;
    }

    result = dme_session_api->registerCallbacks(type, create, update, destroy);
    if (dme_unlock() != 0) {
        return 43;
    }

    return result;
}
/* localdecomp:end dme_set_object_callbacks */

/* localdecomp:start dme_send_object_to */
/* dme_send_object_to: Send the full object identified by id to the specified client or to all
 * eligible clients for -1. Return the send status or 43 on lock failure. */
s32 dme_send_object_to(s32 clientId, s32 id) {
    s32 result;

    if (dme_lock() != 0) {
        return 0x2B;
    }

    result = dme_session_api->sendObject(clientId, id);
    if (dme_unlock() != 0) {
        return 0x2B;
    }

    return result;
}
/* localdecomp:end dme_send_object_to */

/* localdecomp:start dme_get_host_index */
/* dme_get_host_index: Write the connection's host client index. Return the lookup status or 43
 * on lock failure. */
s32 dme_get_host_index(s32 *host, void *connection) {
    s32 result;

    if (dme_lock()) {
        return 0x2B;
    }

    result = dme_session_api->getHost(host, connection);
    if (dme_unlock()) {
        return 0x2B;
    }

    return result;
}
/* localdecomp:end dme_get_host_index */
TEXT_FILL(1);
