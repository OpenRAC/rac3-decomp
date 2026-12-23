#include "common.h"
#include "structs/mp_dme.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern u32 dme_layout_field_count;

/* localdecomp:start dme_begin_object_layout */
/* dme_begin_object_layout: Clear the field list for the next object type. Return 0. */
s32 dme_begin_object_layout(void) {
    dme_layout_field_count = 0;
    return 0;
}
/* localdecomp:end dme_begin_object_layout */

typedef struct {
    s32 offset;
    s32 size;
    s32 count;
    s32 group;
    u8 name[16];
} DmeObjectFieldDef;

typedef struct {
    s32 size;
    s32 count;
    u8 name[32];
    DmeObjectFieldDef *fields[64];
    s32 offsets[64];
} DmeObjectTypeLayout;

typedef struct {
    SessionApi base;
    void *ids[64];
    DmeObjectFieldDef fields[0x400];
    DmeObjectTypeLayout groups[16];
} DmeSessionLayouts;

typedef struct {
    u8 bytes[16];
} DmeFieldName;

extern DmeSessionLayouts *dme_session_api;
extern s32 dme_layout_field_count_001741A8;
extern s32 dme_layout_field_indices[];
extern char *func_00120D28(char *, const char *, u32);

/* localdecomp:start dme_register_object_field */
/* dme_register_object_field: Register count elements of size bytes at offset with group and an
 * optional 16-byte name. Write the field index to out. Return 0 or a parameter, capacity or size
 * error. */
s32 dme_register_object_field(s32 *out, s32 offset, s32 size, s32 group, s32 count, DmeFieldName *name) {
    u32 packedBytes = 0;
    s32 fieldIndex;
    s32 pendingFields;
    s32 registeredFields;
    DmeObjectFieldDef *field;

    if (out == 0) {
        return 0x17;
    }
    if (size <= 0) {
        return 0x17;
    }
    if (count <= 0) {
        return 0x17;
    }
    pendingFields = dme_layout_field_count_001741A8;
    if (pendingFields >= 0x40) {
        return 8;
    }
    registeredFields = dme_session_api->base.fieldd0;
    if ((u32)registeredFields >= 0x400) {
        return 8;
    }
    for (fieldIndex = 0; fieldIndex < pendingFields; fieldIndex++) {
        packedBytes += dme_session_api->fields[registeredFields - pendingFields + fieldIndex].size * dme_session_api->fields[registeredFields - pendingFields + fieldIndex].count;
    }
    packedBytes += size * count;
    /* A packed layout can occupy at most 474 bytes. */
    if (packedBytes >= 0x1DB) {
        return 0x1F;
    }
    field = &dme_session_api->fields[dme_session_api->base.fieldd0];
    if (field == 0) {
        return 10;
    }
    field->offset = offset;
    field->size = size;
    field->group = group;
    field->count = count;
    if (name != 0) {
        *(DmeFieldName *)field->name = *name;
    }
    dme_layout_field_indices[dme_layout_field_count_001741A8] = dme_session_api->base.fieldd0;
    *out = dme_layout_field_count_001741A8;
    dme_layout_field_count_001741A8++;
    dme_session_api->base.fieldd0++;
    return 0;
}
/* localdecomp:end dme_register_object_field */
/* localdecomp:start dme_expand_object_fields */
/* dme_expand_object_fields: Append the fields of source to dest with offsets relative to base.
 * Recursively flatten nested object types. */
void dme_expand_object_fields(DmeObjectTypeLayout *dest, DmeObjectTypeLayout *source, s32 base) {
    s32 fieldIndex;
    DmeObjectFieldDef *field;

    if (dest == 0) {
        return;
    }
    if (source == 0) {
        return;
    }
    for (fieldIndex = 0; fieldIndex < source->count; fieldIndex++) {
        field = source->fields[fieldIndex];
        /* Group values starting at 16 refer to registered layouts. */
        if (field->group >= 0x10) {
            if (dest->count >= 0x40) {
                return;
            }
            dme_expand_object_fields(dest, &dme_session_api->groups[field->group - 0x10], base + field->offset);
        } else {
            dest->offsets[dest->count] = base + field->offset;
            dest->fields[dest->count] = field;
            dest->count++;
        }
    }
}
/* localdecomp:end dme_expand_object_fields */
/* localdecomp:start dme_register_object_type */
/* dme_register_object_type: Register the pending fields under name with objectSize bytes of
 * storage. Return 0 and the type index in out or an argument or table error. */
s32 dme_register_object_type(s32 *out, u8 *name, s32 objectSize) {
    s32 fieldIndex = 0;
    DmeObjectTypeLayout *group;
    DmeObjectFieldDef *field;

    if (out == 0) {
        return 0x17;
    }
    if (name == 0) {
        return 0x17;
    }
    if (objectSize <= 0) {
        return 0x17;
    }
    if ((u32)dme_session_api->base.fieldcc >= 0x10) {
        return 8;
    }
    group = &dme_session_api->groups[dme_session_api->base.fieldcc];
    if (group == 0) {
        return 10;
    }
    group->size = objectSize;
    group->count = 0;
    func_00120D28((char *)group->name, (char *)name, 0x20);
    for (fieldIndex = 0; fieldIndex < dme_layout_field_count_001741A8; fieldIndex++) {
        if (group->count >= 0x40) {
            return 8;
        }
        field = &dme_session_api->fields[dme_layout_field_indices[fieldIndex]];
        if (field == 0) {
            continue;
        }
        if (field->group >= 0x10) {
            dme_expand_object_fields(group, &dme_session_api->groups[field->group - 0x10], field->offset);
        } else {
            group->offsets[group->count] = field->offset;
            group->fields[group->count] = field;
            group->count++;
        }
    }
    *out = dme_session_api->base.fieldcc;
    dme_session_api->base.fieldcc++;
    return 0;
}
/* localdecomp:end dme_register_object_type */
/* localdecomp:start dme_register_session_value */
/* dme_register_session_value: Append value to the session table and write its index to out.
 * Return 23 without out or 0 on success. */
s32 dme_register_session_value(s32 *out, void *value) {
    DmeSessionLayouts *session;
    s32 index;

    if (out == 0) {
        return 0x17;
    }
    session = dme_session_api;
    index = session->base.fieldd4;
    *out = index;
    session->ids[index] = value;
    dme_session_api->base.fieldd4++;
    return 0;
}
/* localdecomp:end dme_register_session_value */

extern SessionApi *dme_session_api_00174610;

/* localdecomp:start dme_set_object_callbacks_impl */
/* dme_set_object_callbacks_impl: Install the create, update and destroy callbacks for object type
 * index. Return 0 or 23 for an invalid type. */
s32 dme_set_object_callbacks_impl(u32 index, u32 onCreate, u32 onUpdate, u32 onDestroy) {
    if (index >= 16) {
        return 23;
    }
    dme_session_api_00174610->first[index] = onCreate;
    dme_session_api_00174610->second[index] = onUpdate;
    dme_session_api_00174610->third[index] = onDestroy;
    return 0;
}
/* localdecomp:end dme_set_object_callbacks_impl */

typedef void (*StreamHandler_174650)(s32 client, s32 index, u8 *data, s32 length);

typedef struct {
    u8 pad00[0xD8];
    u32 count;
    u8 padDC[0xF550 - 0xDC];
    StreamHandler_174650 onData[16];
    StreamHandler_174650 onClose[16];
    StreamHandler_174650 onComplete[16];
} DmeStreamHandlerTable;

extern DmeStreamHandlerTable *dme_session_api_00174650;

/* localdecomp:start dme_register_stream_type */
/* dme_register_stream_type: Save the data, close and completion handlers and write the new type
 * to out. Return 0, 22 for a full table or 23 without out. */
s32 dme_register_stream_type(s32 *out, StreamHandler_174650 onData, StreamHandler_174650 onClose, StreamHandler_174650 onComplete) {
    DmeStreamHandlerTable *session;
    s32 index;

    if (dme_session_api_00174650->count >= 0x10) {
        return 0x16;
    }
    if (out == 0) {
        return 0x17;
    }
    *out = -1;
    session = dme_session_api_00174650;
    index = session->count;
    *out = index;
    session->onData[index] = onData;
    session->onClose[index] = onClose;
    session->onComplete[index] = onComplete;
    dme_session_api_00174650->count++;
    return 0;
}
/* localdecomp:end dme_register_stream_type */
