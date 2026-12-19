#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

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

typedef struct {
    u8 pad[0x1110];
    SyncObject *objects[4096];
} SyncSession;

typedef struct {
    u8 creator;
    u8 type;
    u8 flags;
    u8 mode;
    u8 state;
    u8 pad05;
    s16 owner;
    u16 id;
    u8 pad0a[2];
    s32 field0c;
    s32 field10;
    char name[16];
    u8 data[1];
} CreatePacket;

extern SessionApi *D_001A1B70;
extern DmeRuntime *D_001A1B38;
extern s32 func_0016F588(const char *name, DmeConnection *group, s32 category);
extern s32 func_0016F668(void);
extern SyncObject *func_0016F020(u32);
extern void *func_0014C1E8(u32 size);
extern void func_0014C228(void *address);
extern void *func_0011D534(void *, s32, u32);
extern void *func_0011D380(void *, const void *, u32);
extern char *func_001206F4(char *, const char *);
extern void func_0016F208(u32 creator, s32 id);
extern void func_0016F278(s32, s32, s32);

INCLUDE_ASM("asm/mp_core/nonmatchings/core", func_00172B58);
/* localdecomp:start func_00172DC0 */
s32 func_00172DC0(DmeConnection *connection, s32 index, u32 client, CreatePacket *packet) {
    SyncObject *entry = 0;
    s32 created = 0;
    s32 count;
    SessionApi *api = D_001A1B70;
    ObjectType *type;
    ObjectField *field;
    s32 id;
    s32 previous;
    s32 result;
    s32 size;
    s32 i;
    u8 *src;

    if (connection != api->connection) {
        return -1;
    }
    if (client >= 0x100) {
        return -1;
    }
    if (connection == 0) {
        return -1;
    }
    type = &((ObjectTypeTable *)api)->types[packet->type];
    id = packet->id;
    if (packet->creator == connection->index) {
        if (api->objectState.states[id] == 2) {
            goto existing;
        }
        entry = 0;
        if (func_0016F588(packet->name, connection, packet->creator) < 0) {
            id = func_0016F668();
            if (id >= 0) {
                entry = func_0016F020(id);
            }
        } else {
            result = 0x24;
            for (i = 0; i < type->fieldCount; i++) {
                field = type->fields[i];
                result += field->count * field->size;
            }
            return result;
        }
    }
    previous = D_001A1B70->objectState.states[id];
    if (previous == 2) {
        goto existing;
    }
    count = D_001A1B70->fielddc;
    entry = func_0014C1E8(sizeof(SyncObject));
    if (entry == 0) {
        return 0x24;
    }
    D_001A1B70->objectState.states[id] = 2;
    ((SyncSession *)D_001A1B70)->objects[id] = entry;
    if (D_001A1B70->fielddc < id + 1) {
        D_001A1B70->fielddc = id + 1;
    }
    entry->creator = packet->creator;
    entry->field2C = packet->field0c;
    entry->field30 = packet->field10;
    entry->time = 0;
    entry->data = func_0014C1E8(type->size);
    entry->shadow = func_0014C1E8(type->size);
    entry->acks = func_0014C1E8(connection->capacity * 4);
    entry->fieldTimes = func_0014C1E8(type->fieldCount * 4);
    if (entry->data == 0 || entry->shadow == 0 || entry->acks == 0 || entry->fieldTimes == 0) {
        func_0014C228(&entry->data);
        func_0014C228(&entry->shadow);
        func_0014C228(&entry->acks);
        func_0014C228(&entry->fieldTimes);
        func_0014C228(&entry);
        D_001A1B70->fielddc = count;
        ((SyncSession *)D_001A1B70)->objects[id] = 0;
        D_001A1B70->objectState.states[id] = previous;
        return 0x24;
    }
    created = 1;
    func_0011D534(entry->acks, 0, connection->capacity * 4);
    func_0011D534(entry->fieldTimes, 0, type->fieldCount * 4);
    goto update;
existing:
    entry = func_0016F020(id);
update:
    if (entry == 0) {
        return 0x24;
    }
    entry->owner = packet->owner;
    entry->type = packet->type;
    func_001206F4(entry->name, packet->name);
    entry->flags = packet->flags;
    entry->state = packet->state;
    entry->mode = packet->mode;
    result = 0x24;
    src = (u8 *)packet + result;
    for (i = 0; i < type->fieldCount; i++) {
        field = type->fields[i];
        size = field->count * field->size;
        if (entry != 0) {
            func_0011D380(entry->data + type->offsets[i], src, size);
        }
        src += size;
        result += size;
        entry->fieldTimes[i] = D_001A1B38->time;
    }
    func_0011D380(entry->shadow, entry->data, type->size);
    entry->time = D_001A1B38->time;
    if (created) {
        func_0016F208(entry->creator, id);
    } else {
        func_0016F278(entry->creator, id, -1);
    }
    return result;
}
/* localdecomp:end func_00172DC0 */
INCLUDE_ASM("asm/mp_core/nonmatchings/core", func_00173210);
