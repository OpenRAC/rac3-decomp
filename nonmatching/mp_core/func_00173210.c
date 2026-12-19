/* PAL mp_core near miss for src/mp_core/172B58.c, flags `@ee296 @newas -O2 -G0` (the file's).
 * 4 differing words (tools/check.py), register allocation only, in the first loop (the
 * object is not held locally): retail loads field->size into $v1 and tests the loop counter
 * into $a0 (`sltu $a0`, `bnez $a0`); this C swaps the two ($a0 and $v1). The second loop
 * (copy into data and shadow) matches. Types as 172B58.c declares them. */
#include "structs/mp_dme_item.h"

typedef struct {
    u8 pad00[4];
    s32 count;
    s32 size;
} ObjectField;

typedef struct {
    u32 size;
    s32 fieldCount;
    u8 pad08[0x20];
    ObjectField *fields[64];
    s32 offsets[64];
} ObjectType;

typedef struct {
    u8 pad[0xD2D0];
    ObjectType types[16];
} ObjectTypeTable;

typedef struct {
    u8 type;
    u8 flags;
    u8 state;
    u8 mode;
    s32 owner;
    s32 creator;
    char name[16];
    u8 *data;
    u8 *shadow;
    u8 pad24[8];
    s32 field2C;
    s32 field30;
    u32 time;
    s32 *acks;
    u32 *fieldTimes;
    u8 pad40[4];
} SyncObject;

extern SessionApi *D_001A1B70;
extern DmeRuntime *D_001A1B38;
extern SyncObject *func_0016F020(u32);
extern void *func_0011D380(void *, const void *, u32);
extern void func_0016F278(s32, s32, s32);

typedef struct {
    u8 type;
    u8 count;
    u16 id;
    u8 data[1];
} UpdatePacket_173210;

s32 func_00173210(DmeConnection *connection, s32 index, u32 client, UpdatePacket_173210 *packet) {
    SessionApi *api;
    ObjectType *type;
    ObjectField *field;
    SyncObject *entry;
    u8 *src;
    u8 *shadow;
    s32 result;
    s32 size;
    u32 i;
    s32 f;

    if (client >= 0x100) {
        return -1;
    }
    if (packet->id >= 0x1000) {
        return -1;
    }
    api = D_001A1B70;
    result = 4;
    src = packet->data;
    if (api->objectState.states[packet->id] != 2) {
        type = &((ObjectTypeTable *)api)->types[packet->type];
        for (i = 0; i < packet->count; i++) {
            f = *src++;
            if (f >= type->fieldCount) {
                return -1;
            }
            field = type->fields[f];
            if (field == 0) {
                return -1;
            }
            result++;
            src += field->count * field->size;
            result += field->count * field->size;
        }
        return result;
    }
    entry = func_0016F020(packet->id);
    if (entry == 0) {
        return -1;
    }
    type = &((ObjectTypeTable *)D_001A1B70)->types[entry->type];
    if (type == 0) {
        return -1;
    }
    for (i = 0; i < packet->count; i++) {
        f = *src++;
        if (f >= type->fieldCount) {
            return -1;
        }
        field = type->fields[f];
        if (field == 0) {
            return -1;
        }
        result++;
        shadow = entry->shadow + type->offsets[f];
        func_0011D380(entry->data + type->offsets[f], src, field->count * field->size);
        func_0011D380(shadow, src, field->count * field->size);
        size = field->count * field->size;
        entry->fieldTimes[f] = D_001A1B38->time;
        src += size;
        result += size;
        func_0016F278(entry->owner, packet->id, f);
    }
    return result;
}
