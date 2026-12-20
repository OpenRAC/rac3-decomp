/* PAL mp_core near miss for src/mp_core/16F130.c (send a whole network object: the
 * create header, then as many fields as fit in 0x1FE bytes), flags `@ee296 @newas -O2 -G0`
 * (the file's), callees as their definitions declare them. 13 differing words: the field
 * pointer and the address of def->layout swap registers in the field loop (ours $a0/$v1
 * and $a1, retail $a1 and $t0). Without header declared before recipients the frame
 * swaps them (117 words); a layout pointer variable (135), field declared in the loop,
 * a while loop and size compared the other way round all stay at 13 or get worse. */
#include "common.h"
#include "structs/mp_dme_item.h"
#include "structs/mp_dme.h"
#include "structs/mp_dme_transport.h"

extern SessionApi D_001D86A0;

typedef s32 (*Filter_001705F0)(s32 client, s32 id);
typedef struct {
    SessionApi api;
    Filter_001705F0 filters[16];
} Session_001705F0;

typedef struct ObjectField {
    u32 unknown00;
    u32 size;
    u32 count;
    u32 unknown0C;
    u32 delay;
    s32 active;
    u32 unknown18;
    u8 flags;
} ObjectField;
typedef struct ObjectFieldLayout {
    u8 pad00[0x20];
    ObjectField *fields[64];
    u32 offsets[64];
} ObjectFieldLayout;
typedef struct ObjectTypeLayout {
    u32 unknown00;
    s32 fieldCount;
    ObjectFieldLayout layout;
} ObjectTypeLayout;

typedef struct ObjectTime {
    u8 pad00[0x50];
    u32 now;
} ObjectTime;

extern ObjectTypeLayout D_001E5970[16];
extern ObjectTime *D_001A1B38;
extern void *func_0011D380(void *, const void *, u32);
extern NetObject *func_0016F020(u32 index);
extern void func_001705F0(DmeRecipients *msg, s32 id);
extern s32 func_001729D8(s8 channel, DmeConnection *session, u32 type, u32 code, s32 size, void *data, DmeRecipients *recipients);

/* The header in front of a full object (00170AE0): who created it, its
 * type, filter and state, its owner and id, and its name. */
typedef struct {
    u8 creator;
    u8 type;
    u8 filter;
    u8 flags;
    u8 state;
    u8 pad05;
    u16 owner;
    u16 id;
    u16 pad0A;
    s32 field0C;
    s32 field10;
    char name[16];
} ObjectCreateHeader;

typedef struct {
    u8 type;
    u8 filter;
    u8 state;
    u8 flags;
    s32 owner;
    s32 creator;
    char name[16];
    u8 *data;
    u8 *shadow;
    u8 pad24[8];
    s32 field2C;
    s32 field30;
    u32 sent;
    u32 *clientSent;
    u32 *lastUpdate;
} NetObjectCreate;

extern u8 D_1D82A0[];
extern s32 func_0014FEF8(s32 client);
extern char *func_001206F4(char *, const char *);
extern s32 func_0014CE08(DmeConnection *connection, s32 target, s32 id, s32 size, void *data);

s32 func_00170AE0(s32 client, s32 id)
{
    Session_001705F0 *session;
    NetObjectCreate *obj;
    DmeConnection *connection;
    ObjectTypeLayout *def;
    ObjectField *field;
    ObjectCreateHeader header;
    DmeRecipients recipients;
    s32 used;
    s32 size;
    s32 i;
    s32 result;

    obj = (NetObjectCreate *)func_0016F020(id);
    if (obj == 0) {
        return 10;
    }
    session = (Session_001705F0 *)&D_001D86A0;
    connection = session->api.connection;
    if (connection == 0) {
        return 8;
    }
    if (obj->filter) {
        if (client == -1) {
            func_001705F0(&recipients, id);
        } else if (!session->filters[obj->filter](client, id)) {
            return 0;
        }
    }
    def = &D_001E5970[obj->type];
    if (def == 0) {
        return 10;
    }
    if (obj->owner != -1 && obj->owner != connection->index) {
        return 8;
    }
    used = sizeof(header);
    header.creator = func_0014FEF8(obj->creator);
    header.id = id;
    header.owner = obj->owner;
    header.type = obj->type;
    header.filter = obj->filter;
    header.state = obj->state;
    header.flags = obj->flags;
    header.field0C = obj->field2C;
    header.field10 = obj->field30;
    func_001206F4(header.name, obj->name);
    func_0011D380(D_1D82A0, &header, sizeof(header));
    for (i = 0; i < def->fieldCount; i++) {
        field = def->layout.fields[i];
        if (field == 0) {
            return 10;
        }
        size = field->size * field->count;
        if (0x1FE - used < size) {
            break;
        }
        func_0011D380(D_1D82A0 + used, obj->data + def->layout.offsets[i], size);
        used += size;
        obj->lastUpdate[i] = D_001A1B38->now;
    }
    if (obj->filter && client == -1) {
        result = func_001729D8(0x50, connection, 0, 4, used, D_1D82A0, &recipients);
    } else {
        result = func_0014CE08(connection, client, 4, used, D_1D82A0);
    }
    if (client == -1) {
        obj->sent = D_001A1B38->now;
        func_0011D380(obj->shadow, obj->data, def->unknown00);
        return 0;
    }
    if (result == 0) {
        obj->clientSent[client] = D_001A1B38->now;
    }
    return 0;
}
