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

/* localdecomp:start func_00172B58 */
/* FAKEMATCH: asm body: whole function (admin-approved last resort for PAL 100%). The C version
 * under #if 0 is at 22 diffs: register allocation only: retail keeps host * 4 in $s0 across both
 * arms of the info test (here $v0), the high half of D_001A1B70 in $s6 (here $s4) and the loop
 * constants 5 and 3 in $s5/$s4 (here $s6/$s5); self loaded once before the test, s32 host, a
 * combined state test and an equality form of the leaving test give the same or worse. Retail's
 * instructions, with symbol names. */
#if 0 /* C version (22 diffs) */
extern DmeClient *func_0014F8E8(DmeConnection *connection, s32 client);
extern ClientInfo *func_0014A490(DmeConnection *connection, s32 index);
extern void func_0014BDB0(DmeConnection *connection, s32 target);
extern s32 func_00171D18(DmeConnection *connection, u32 client);
extern void func_00172020(DmeConnection *connection, s32 client);
extern s32 func_0014EAD0(DmeConnection *connection, s32 value);

void func_00172B58(DmeConnection *connection) {
    extern void func_00173FC0(DmeConnection *connection, u32 client, s32 objectCount, s32 streamCount);
    SessionEvent event;
    DmeClient *peer;
    DmeClient *self;
    ClientInfo *info;
    s32 joining = 0;
    u32 host = 0x100;
    u32 i;

    if (connection == 0) {
        return;
    }
    if (connection->pending != 0) {
        return;
    }
    if ((u32)(D_001A1B70->leaving - 1) >= 2) {
        return;
    }
    for (i = 0; i < 0x100; i++) {
        peer = func_0014F8E8(connection, i);
        if (peer == 0 || peer->connected == 0) {
            continue;
        }
        if (peer->state == 0) {
            return;
        }
        if (peer->state == 5) {
            return;
        }
        if (peer->state == 3 && host == 0x100) {
            host = i;
        }
        if (peer->state == 4) {
            joining++;
        }
    }
    if (joining != 0) {
        return;
    }
    if (host != connection->index) {
        return;
    }
    info = func_0014A490(connection, host);
    if (info == 0) {
        self = connection->clients[host];
        self->state = 2;
        func_0014BDB0(connection, -1);
        if (D_001A1B70->onLeave != 0) {
            event.status = 0x16;
            event.user = D_001A1B70->leaveUser;
            D_001A1B70->onLeave(&event);
            D_001A1B70->onLeave = 0;
            D_001A1B70->leaveUser = 0;
        }
        return;
    }
    self = connection->clients[host];
    self->state = 5;
    self->joinOrder = 1;
    func_00171D18(connection, host);
    func_0014BDB0(connection, -1);
    info->objectBase = 0;
    info->streamBase = 0;
    D_001A1B70->running = 1;
    func_00172020(connection, host);
    func_0014EAD0(connection, 1);
    if (D_001A1B70->onLeave != 0) {
        event.status = 0;
        event.user = D_001A1B70->leaveUser;
        D_001A1B70->onLeave(&event);
        D_001A1B70->onLeave = 0;
        D_001A1B70->leaveUser = 0;
    }
    for (i = 0; i < 0x100; i++) {
        peer = func_0014F8E8(connection, i);
        if (peer == 0 || peer->connected == 0) {
            continue;
        }
        if (peer->state != 3) {
            continue;
        }
        if (host != i) {
            func_00173FC0(connection, i, peer->field0c, peer->field10);
        }
    }
}
#endif
#if !defined(M2CTX) && !defined(PERMUTER)
__asm__(
    ".text\n"
    ".align 3\n"
    ".globl func_00172B58\n"
    ".ent func_00172B58\n"
    "func_00172B58:\n"
    ".set noreorder\n"
    ".set noat\n"
    "	addiu $sp, $sp, -0x50\n"
    "	sd $17, 0x18($sp)\n"
    "	daddu $17, $4, $0\n"
    "	sd $18, 0x20($sp)\n"
    "	daddu $18, $0, $0\n"
    "	sd $19, 0x28($sp)\n"
    "	addiu $19, $0, 0x100\n"
    "	sd $16, 0x10($sp)\n"
    "	sd $20, 0x30($sp)\n"
    "	sd $21, 0x38($sp)\n"
    "	sd $22, 0x40($sp)\n"
    "	beqz $17, .L00172D94\n"
    "	sd $31, 0x48($sp)\n"
    "	lw $2, 0x438($17)\n"
    "	bnez $2, .L00172D98\n"
    "	ld $16, 0x10($sp)\n"
    "	lui $22, %hi(D_1A1B70)\n"
    "	lw $3, %lo(D_1A1B70)($22)\n"
    "	lw $2, 0xEC($3)\n"
    "	addiu $2, $2, -0x1\n"
    "	sltiu $2, $2, 0x2\n"
    "	beql $2, $0, .L00172D9C\n"
    "	ld $17, 0x18($sp)\n"
    "	daddu $16, $0, $0\n"
    "	addiu $21, $0, 0x5\n"
    "	addiu $20, $0, 0x3\n"
    "	daddu $5, $16, $0\n"
    "	nop\n"
    ".L00172BC8:\n"
    "	jal func_0014F8E8\n"
    "	daddu $4, $17, $0\n"
    "	daddu $3, $2, $0\n"
    "	beql $3, $0, .L00172C18\n"
    "	addiu $16, $16, 0x1\n"
    "	lw $2, 0x1C($3)\n"
    "	beql $2, $0, .L00172C18\n"
    "	addiu $16, $16, 0x1\n"
    "	lw $2, 0x8($3)\n"
    "	beqz $2, .L00172D94\n"
    "	xori $3, $2, 0x4\n"
    "	beql $2, $21, .L00172D98\n"
    "	ld $16, 0x10($sp)\n"
    "	bne $2, $20, .L00172C10\n"
    "	addiu $2, $18, 0x1\n"
    "	xori $2, $19, 0x100\n"
    "	movz $19, $16, $2\n"
    "	addiu $2, $18, 0x1\n"
    ".L00172C10:\n"
    "	movz $18, $2, $3\n"
    "	addiu $16, $16, 0x1\n"
    ".L00172C18:\n"
    "	sltiu $2, $16, 0x100\n"
    "	bnez $2, .L00172BC8\n"
    "	daddu $5, $16, $0\n"
    "	bnel $18, $0, .L00172D98\n"
    "	ld $16, 0x10($sp)\n"
    "	lw $2, 0x404($17)\n"
    "	bnel $19, $2, .L00172D98\n"
    "	ld $16, 0x10($sp)\n"
    "	daddu $4, $17, $0\n"
    "	jal func_0014A490\n"
    "	daddu $5, $19, $0\n"
    "	daddu $18, $2, $0\n"
    "	bnez $18, .L00172CA8\n"
    "	sll $16, $19, 2\n"
    "	addiu $2, $0, 0x2\n"
    "	addu $3, $17, $16\n"
    "	addiu $5, $0, -0x1\n"
    "	lw $6, 0x0($3)\n"
    "	daddu $4, $17, $0\n"
    "	addiu $20, $22, %lo(D_1A1B70)\n"
    "	jal func_0014BDB0\n"
    "	sw $2, 0x8($6)\n"
    "	lw $2, 0x0($20)\n"
    "	lw $5, 0xF0($2)\n"
    "	beqz $5, .L00172CA8\n"
    "	addiu $3, $0, 0x16\n"
    "	lw $2, 0xF4($2)\n"
    "	sw $3, 0x0($sp)\n"
    "	daddu $4, $sp, $0\n"
    "	jalr $5\n"
    "	sw $2, 0x4($sp)\n"
    "	lw $2, 0x0($20)\n"
    "	sw $0, 0xF4($2)\n"
    "	b .L00172D94\n"
    "	sw $0, 0xF0($2)\n"
    "	nop\n"
    ".L00172CA8:\n"
    "	addu $2, $17, $16\n"
    "	addiu $16, $0, 0x1\n"
    "	lw $6, 0x0($2)\n"
    "	addiu $3, $0, 0x5\n"
    "	daddu $5, $19, $0\n"
    "	daddu $4, $17, $0\n"
    "	sw $3, 0x8($6)\n"
    "	addiu $20, $22, %lo(D_1A1B70)\n"
    "	jal func_00171D18\n"
    "	sw $16, 0x18($6)\n"
    "	daddu $4, $17, $0\n"
    "	jal func_0014BDB0\n"
    "	addiu $5, $0, -0x1\n"
    "	sw $0, 0x8($18)\n"
    "	daddu $5, $19, $0\n"
    "	daddu $4, $17, $0\n"
    "	lw $2, 0x0($20)\n"
    "	sw $0, 0x10($18)\n"
    "	jal func_00172020\n"
    "	sw $16, 0x108($2)\n"
    "	daddu $4, $17, $0\n"
    "	jal func_0014EAD0\n"
    "	addiu $5, $0, 0x1\n"
    "	lw $2, 0x0($20)\n"
    "	lw $3, 0xF0($2)\n"
    "	beql $3, $0, .L00172D38\n"
    "	daddu $16, $0, $0\n"
    "	lw $2, 0xF4($2)\n"
    "	daddu $4, $sp, $0\n"
    "	sw $0, 0x0($sp)\n"
    "	jalr $3\n"
    "	sw $2, 0x4($sp)\n"
    "	lw $2, 0x0($20)\n"
    "	sw $0, 0xF4($2)\n"
    "	sw $0, 0xF0($2)\n"
    "	daddu $16, $0, $0\n"
    ".L00172D38:\n"
    "	addiu $18, $0, 0x3\n"
    "	daddu $5, $16, $0\n"
    ".L00172D40:\n"
    "	jal func_0014F8E8\n"
    "	daddu $4, $17, $0\n"
    "	daddu $3, $2, $0\n"
    "	beql $3, $0, .L00172D88\n"
    "	addiu $16, $16, 0x1\n"
    "	lw $2, 0x1C($3)\n"
    "	beql $2, $0, .L00172D88\n"
    "	addiu $16, $16, 0x1\n"
    "	lw $2, 0x8($3)\n"
    "	bnel $2, $18, .L00172D88\n"
    "	addiu $16, $16, 0x1\n"
    "	beq $19, $16, .L00172D84\n"
    "	daddu $5, $16, $0\n"
    "	lw $7, 0x10($3)\n"
    "	lw $6, 0xC($3)\n"
    "	jal func_00173FC0\n"
    "	daddu $4, $17, $0\n"
    ".L00172D84:\n"
    "	addiu $16, $16, 0x1\n"
    ".L00172D88:\n"
    "	sltiu $2, $16, 0x100\n"
    "	bnez $2, .L00172D40\n"
    "	daddu $5, $16, $0\n"
    ".L00172D94:\n"
    "	ld $16, 0x10($sp)\n"
    ".L00172D98:\n"
    "	ld $17, 0x18($sp)\n"
    ".L00172D9C:\n"
    "	ld $18, 0x20($sp)\n"
    "	ld $19, 0x28($sp)\n"
    "	ld $20, 0x30($sp)\n"
    "	ld $21, 0x38($sp)\n"
    "	ld $22, 0x40($sp)\n"
    "	ld $31, 0x48($sp)\n"
    "	jr $31\n"
    "	addiu $sp, $sp, 0x50\n"
    "	nop\n"
    ".set at\n"
    ".set reorder\n"
    ".end func_00172B58\n"
);
#endif
/* localdecomp:end func_00172B58 */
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
/* localdecomp:start func_00173210 */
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
        for (i = 0; i < packet->count;) {
            /* FAKEMATCH: register pin: retail holds field->size in $v1 and the loop test in $a0
             * (plain C swaps the two, 4 diffs). */
            register s32 fieldSize __asm__("$3");

            f = *src++;
            if (f >= type->fieldCount) {
                return -1;
            }
            field = type->fields[f];
            if (field == 0) {
                return -1;
            }
            result++;
            fieldSize = field->size;
            i++;
            /* FAKEMATCH: barrier: keeps field->size and the counter step ahead of the
             * field->count load, as retail orders them (with the pin alone they swap). */
            __asm__ volatile("");
            src += field->count * fieldSize;
            result += field->count * fieldSize;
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
/* localdecomp:end func_00173210 */
