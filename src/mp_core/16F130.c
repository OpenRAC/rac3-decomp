#include "common.h"
#include "structs/mp_dme_item.h"
#include "structs/mp_dme.h"
#include "structs/mp_dme_transport.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_00125F40();
extern s32 func_00125F40(s32 cause, s32 (*handler)(void), s32 next);
extern ObjectSlot *func_0016F130(u32 index);
/* --- end of declarations from other files --- */

extern SessionApi D_001D86A0;
extern void *func_0014C1E8(u32 size);

/* localdecomp:start func_0016F130 */
ObjectSlot *func_0016F130(u32 index)
{
    u32 i;

    if (index < 0x800) {
        if (D_001D86A0.sessionData == 0) {
            D_001D86A0.sessionData = func_0014C1E8(0x800 * sizeof(ObjectSlot));
            if (D_001D86A0.sessionData == 0) {
                return 0;
            }
            for (i = 0; i < 0x800; i++) {
                ((ObjectSlot *)D_001D86A0.sessionData)[i].state = 0;
            }
        }
        return &((ObjectSlot *)D_001D86A0.sessionData)[index];
    }
    return 0;
}
/* localdecomp:end func_0016F130 */

/* localdecomp:start func_0016F1E0 */
s32 func_0016F1E0(s32 *out, DmeConnection *connection) {
    if (!out) {
        return 23;
    }
    *out = 256;
    if (!connection) {
        return 23;
    }
    *out = connection->host;
    return 0;
}
/* localdecomp:end func_0016F1E0 */

extern NetObject *func_0016F020(u32);
extern ObjectEvent D_001DD7B0[16];

extern ObjectUpdate D_001DD7F0[16];

extern ObjectEvent D_001DD830[16];

/* localdecomp:start func_0016F208 */
void func_0016F208(u32 creator, s32 id) {
    NetObject *entry;
    ObjectEvent handler;

    if (creator >= 256) {
        return;
    }
    entry = func_0016F020(id);
    if (entry == 0) {
        return;
    }
    handler = D_001DD7B0[entry->type];
    if (handler != 0)
        handler(creator, id);
}
/* localdecomp:end func_0016F208 */

/* localdecomp:start func_0016F278 */
void func_0016F278(s32 creator, s32 id, s32 index) {
    NetObject *entry;
    ObjectUpdate handler;

    if ((u32)index >= 64 && index != -2 && index != -1) {
        return;
    }

    entry = func_0016F020(id);
    if (!entry) {
        return;
    }

    handler = D_001DD7F0[entry->type];
    if (handler)
        handler(creator, id, index);
}
/* localdecomp:end func_0016F278 */

/* localdecomp:start func_0016F308 */
void func_0016F308(u32 creator, s32 id) {
    NetObject *entry;
    ObjectEvent handler;

    if (creator >= 256) {
        return;
    }
    entry = func_0016F020(id);
    if (entry == 0) {
        return;
    }
    handler = D_001DD830[entry->type];
    if (handler != 0)
        handler(creator, id);
}
/* localdecomp:end func_0016F308 */

extern void func_0016F308(u32, s32);
extern ClientInfo *func_0014A490(DmeConnection *, s32);
extern void func_0014C228(void *);
extern s32 func_0016F378(s32);
extern s32 func_0014CE08(DmeConnection *, s32, s32, s32, void *);

/* localdecomp:start func_0016F378 */
s32 func_0016F378(s32 index) {
    DmeConnection *manager;
    NetObject *entry;
    ClientInfo *range;

    manager = D_001D86A0.connection;
    if (!manager) {
        return 8;
    }
    entry = func_0016F020(index);
    if (!entry) {
        return 8;
    }
    func_0016F308(entry->creator, index);
    entry = func_0016F020(index);
    if (entry) {
        D_001D86A0.objectState.states[index] = 1;
        range = func_0014A490(manager, entry->creator);
        if (range) {
            if (index < (s32)range->objectBase || index >= (s32)((u32)range->objectBase + (u32)range->objectCount))
                D_001D86A0.objectState.states[index] = 0;
        }
        func_0014C228(&entry->resource20);
        func_0014C228(&entry->data);
        func_0014C228(&entry->resource38);
        func_0014C228(&entry->resource3C);
        D_001D86A0.objects[index] = 0;
        func_0014C228(&entry);
    }
    return 0;
}
/* localdecomp:end func_0016F378 */

/* localdecomp:start func_0016F4A0 */
s32 func_0016F4A0(u32 id) {
    u16 message;

    if (id >= 0x1000) {
        return 23;
    }
    if (!D_001D86A0.connection) {
        return 8;
    }

    func_0016F378(id);
    message = (u16)id;
    func_0014CE08(D_001D86A0.connection, -1, 10, sizeof(message), &message);
    return 0;
}
/* localdecomp:end func_0016F4A0 */

extern DmeConnection *D_001D8788;

/* localdecomp:start func_0016F510 */
s32 func_0016F510(s32 arg) {
    DmeConnection *ctx = D_001D8788;
    NetObject *entry;

    if (ctx == 0) {
        return 8;
    }
    entry = func_0016F020(arg);
    if (entry == 0) {
        return 8;
    }
    if (entry->creator == ctx->index) {
        func_0016F4A0(arg);
        return 0;
    }
    func_0016F378(arg);
    return 0;
}
/* localdecomp:end func_0016F510 */

extern s32 func_001205B0(const char *, const char *);

/* localdecomp:start func_0016F588 */
s32 func_0016F588(const char *name, DmeConnection *group, s32 category) {
    ClientInfo *range;
    s32 index;
    s32 i;
    NetObject *entry;

    if (name) {
        range = func_0014A490(group, category);
        if (range) {
            i = 0;
            while (i < (s32)range->objectCount) {
                index = i++ + (s32)range->objectBase;
                if (D_001D86A0.objectState.states[index] != 2)
                    continue;
                entry = func_0016F020(index);
                if (!entry)
                    continue;
                if (!func_001205B0(entry->name, name)) {
                    return index;
                }
            }
        }
    }
    return -1;
}
/* localdecomp:end func_0016F588 */

/* localdecomp:start func_0016F668 */
s32 func_0016F668(void) {
    SessionApi *state = &D_001D86A0;
    DmeConnection *context = state->connection;
    ClientInfo *range;
    s32 i;
    if (!context) {
        return -1;
    }
    range = func_0014A490(context, context->index);
    if (!range) {
        return -1;
    }
    for (i = 0; i < (s32)range->objectCount; i++) {
        if (state->objectState.states[i + (s32)range->objectBase] != 2) {
            return i + (s32)range->objectBase;
        }
    }
    return -1;
}
/* localdecomp:end func_0016F668 */

extern s32 func_0016F7D8(ObjectRequest *request);

/* localdecomp:start func_0016F700 */
s32 func_0016F700(void) {
    s32 i;

    for (i = 0; i < 0x1000; i++) {
        if (D_001D86A0.objectState.states[i] == 2) {
            func_0016F378(i);
        }
        D_001D86A0.objectState.states[i] = 0;
    }
    return 0;
}
/* localdecomp:end func_0016F700 */

/* localdecomp:start func_0016F770 */
s32 func_0016F770(ObjectRequest *request, ObjectResponse *response) {
    if (response == 0) {
        return 23;
    }
    response->status = 30;
    response->state = 1;
    if (request == 0) {
        response->status = 23;
        return 23;
    }
    if (request->data == 0) {
        return 38;
    }
    response->status = func_0016F7D8(request);
    return response->status;
}
/* localdecomp:end func_0016F770 */

typedef struct ObjectTime {
    u8 pad00[0x50];
    u32 now;
} ObjectTime;
extern ObjectTime *D_001A1B38;
extern void *func_0011D380(void *, const void *, u32);

/* localdecomp:start func_0016F7D8 */
/* FAKEMATCH: asm body: whole function (admin-approved last resort for PAL 100%). The C version
 * under #if 0 is at 16 diffs: only the block that copies the request's callbacks into D_001A1B70
 * and the connection's words at 0x450 to 0x45C differs: retail loads field40 second and holds
 * leaving's store to the end, this C stores leaving right after its load, and &D_001D86A0 lands in
 * $t1 for retail's $t2. Other orders of those assignments are no closer; the request field types
 * were already tuned (17 to 96). Retail's instructions, with symbol names. */
#if 0 /* C version (16 diffs) */
typedef struct HostEvent_16F7D8 HostEvent_16F7D8;
typedef void (*SessionFn_16F7D8)(s32);
typedef void (*SessionDataFn_16F7D8)(void *, s32);

/* What func_0016F770 passes to func_0016F7D8: the session to join and its callbacks. */
typedef struct {
    void *data;
    DmeConnection *connection;
    char name[12];
    u32 objectCount;
    u32 streamCount;
    s32 leaving;
    void (*onLeave)(SessionEvent *);
    void *leaveUser;
    void (*onClientLeave)(void *event);
    void *clientLeaveUser;
    void (*onHostChange)(HostEvent_16F7D8 *event);
    void *hostUser;
    SessionDataFn_16F7D8 field38;
    void *field3C;
    SessionFn_16F7D8 field40;
    void *field44;
} SessionJoinRequest;

/* A DmeConnection with the four session words that follow it. */
typedef struct {
    DmeConnection base;
    SessionDataFn_16F7D8 field450;
    void *field454;
    SessionFn_16F7D8 field458;
    void *field45C;
} SessionConnection;

extern SessionApi *D_001A1B70;
extern ClientInfo *func_0014A4F0(DmeConnection *connection, s32 client);
extern DmeClient *func_0014F8E8(DmeConnection *connection, s32 client);
extern s32 func_0014EAD0(DmeConnection *connection, s32 value);
extern u32 func_0014C690(void);
extern s32 func_0014F0A8(void);
extern void func_0014BDB0(DmeConnection *connection, s32 target);

extern char *func_00120D28(char *dst, const char *src, u32 n);
extern s32 func_0014FEF8(s32 client);

s32 func_0016F7D8(ObjectRequest *request) {
    extern s32 func_00171D18(DmeConnection *connection, u32 client);
    extern void func_00172020(DmeConnection *context, s32 key);
    extern s32 func_00171EE8(DmeConnection *connection);
    SessionJoinRequest *req = (SessionJoinRequest *)request;
    SessionConnection *conn;
    ClientInfo *info;
    DmeClient *client;
    s32 self;
    s32 i;
    s32 sent;
    s32 result;
    u32 deadline;
    u8 message[4];

    if (req == 0) {
        return 0x17;
    }
    if (req->data == 0) {
        return 0x26;
    }
    conn = (SessionConnection *)req->connection;
    if (conn == 0) {
        return 0x17;
    }
    if (req->objectCount > 0x1000) {
        return 0x17;
    }
    if (req->streamCount > 0x800) {
        return 0x17;
    }
    if (D_001D86A0.connection != 0) {
        return 0x10;
    }
    if (conn->base.state == 4) {
        return 0xF;
    }
    if (conn->base.active != 1) {
        return 0x17;
    }
    D_001D86A0.leaveUser = req->leaveUser;
    D_001A1B70->lastPing = 0;
    D_001A1B70->clientLeaveUser = req->clientLeaveUser;
    D_001A1B70->fielddc = 0;
    D_001A1B70->hostUser = req->hostUser;
    conn->field454 = req->field3C;
    conn->field458 = req->field40;
    conn->field45C = req->field44;
    D_001A1B70->onClientLeave = req->onClientLeave;
    D_001A1B70->onHostChange = (void (*)(void *))req->onHostChange;
    conn->field450 = req->field38;
    D_001A1B70->leaving = req->leaving;
    D_001A1B70->connection = &conn->base;
    D_001D86A0.onLeave = req->onLeave;
    info = func_0014A4F0(&conn->base, conn->base.index);
    if (info == 0) {
        return 0x16;
    }
    self = conn->base.index;
    if (self == 0x100) {
        return 8;
    }
    client = conn->base.local;
    if (client == 0) {
        return 0x17;
    }
    client->state = 3;
    for (i = 0; i < conn->base.capacity; i++) {
        client = func_0014F8E8(&conn->base, i);
        if (client != 0 && client->connected != 0 && i != self) {
            client->state = 0;
        }
    }
    info->objectBase = 0x1000;
    info->objectCount = (u16)req->objectCount;
    info->streamBase = 0x800;
    info->streamCount = (u16)req->streamCount;
    func_00120D28(info->name, req->name, 11);
    info->name[11] = 0;
    client = conn->base.local;
    if (client == 0) {
        return 0x17;
    }
    client->field0c = req->objectCount;
    client->field10 = req->streamCount;
    message[0] = 3;
    message[1] = func_0014FEF8(conn->base.index);
    message[2] = req->objectCount;
    message[3] = req->streamCount;
    sent = 0;
    for (i = 0; i < conn->base.capacity; i++) {
        client = func_0014F8E8(&conn->base, i);
        if (client != 0 && client->connected != 0 && i != self) {
            func_0014CE08(&conn->base, i, 0x15, 4, message);
            sent++;
        }
    }
    client = conn->base.local;
    if (client == 0) {
        return 0x17;
    }
    if ((sent | conn->base.pending) == 0) {
        client->state = 5;
        client->joinOrder = 1;
        result = func_00171D18(&conn->base, self);
        if (result != 0) {
            return result;
        }
        info->objectBase = 0;
        info->streamBase = 0;
        D_001A1B70->running = 1;
        func_00172020(&conn->base, self);
        func_0014EAD0(&conn->base, 1);
    }
    if (D_001D86A0.onLeave == 0) {
        deadline = func_0014C690() + 30000;
        while (D_001A1B70->count == 0) {
            func_0014F0A8();
            if (func_0014C690() > deadline) {
                goto timeout;
            }
        }
        return D_001A1B70->count != 0 ? 0 : 7;
    }
    return 0;
timeout:
    client->state = 2;
    func_0014BDB0(&conn->base, -1);
    func_00171EE8(&conn->base);
    return 0xE;
}
#endif
#if !defined(M2CTX) && !defined(PERMUTER)
__asm__(
    ".text\n"
    ".align 3\n"
    ".globl func_0016F7D8\n"
    ".ent func_0016F7D8\n"
    "func_0016F7D8:\n"
    ".set noreorder\n"
    ".set noat\n"
    "	addiu $sp, $sp, -0x60\n"
    "	addiu $2, $0, 0x17\n"
    "	sd $19, 0x28($sp)\n"
    "	daddu $19, $4, $0\n"
    "	sd $16, 0x10($sp)\n"
    "	sd $17, 0x18($sp)\n"
    "	sd $18, 0x20($sp)\n"
    "	sd $20, 0x30($sp)\n"
    "	sd $21, 0x38($sp)\n"
    "	sd $22, 0x40($sp)\n"
    "	sd $23, 0x48($sp)\n"
    "	sd $fp, 0x50($sp)\n"
    "	beqz $19, .L0016FB44\n"
    "	sd $31, 0x58($sp)\n"
    "	lw $3, 0x0($19)\n"
    "	beqz $3, .L0016FB44\n"
    "	addiu $2, $0, 0x26\n"
    "	lw $17, 0x4($19)\n"
    "	beqz $17, .L0016FB44\n"
    "	addiu $2, $0, 0x17\n"
    "	lw $3, 0x14($19)\n"
    "	sltiu $3, $3, 0x1001\n"
    "	beql $3, $0, .L0016FB48\n"
    "	ld $16, 0x10($sp)\n"
    "	lw $3, 0x18($19)\n"
    "	sltiu $3, $3, 0x801\n"
    "	beql $3, $0, .L0016FB48\n"
    "	ld $16, 0x10($sp)\n"
    "	lui $fp, %hi(D_1D86A0)\n"
    "	addiu $10, $fp, %lo(D_1D86A0)\n"
    "	lw $3, 0xE8($10)\n"
    "	bnez $3, .L0016FB44\n"
    "	addiu $2, $0, 0x10\n"
    "	lw $4, 0x444($17)\n"
    "	addiu $3, $0, 0x4\n"
    "	beq $4, $3, .L0016FB44\n"
    "	addiu $2, $0, 0xF\n"
    "	lw $4, 0x430($17)\n"
    "	addiu $3, $0, 0x1\n"
    "	bne $4, $3, .L0016FB44\n"
    "	addiu $2, $0, 0x17\n"
    "	lw $3, 0x24($19)\n"
    "	lui $23, %hi(D_1A1B70)\n"
    "	lw $2, %lo(D_1A1B70)($23)\n"
    "	daddu $4, $17, $0\n"
    "	sw $3, 0xF4($10)\n"
    "	lw $5, 0x40($19)\n"
    "	lw $3, 0x2C($19)\n"
    "	sw $0, 0xE4($2)\n"
    "	sw $3, 0xFC($2)\n"
    "	sw $0, 0xDC($2)\n"
    "	lw $3, 0x34($19)\n"
    "	lw $9, 0x28($19)\n"
    "	sw $3, 0x104($2)\n"
    "	lw $8, 0x30($19)\n"
    "	lw $3, 0x3C($19)\n"
    "	lw $7, 0x38($19)\n"
    "	sw $3, 0x454($17)\n"
    "	lw $6, 0x1C($19)\n"
    "	lw $3, 0x44($19)\n"
    "	sw $5, 0x458($17)\n"
    "	sw $3, 0x45C($17)\n"
    "	lw $3, 0x20($19)\n"
    "	sw $9, 0xF8($2)\n"
    "	sw $8, 0x100($2)\n"
    "	sw $7, 0x450($17)\n"
    "	sw $6, 0xEC($2)\n"
    "	sw $17, 0xE8($2)\n"
    "	lw $5, 0x404($17)\n"
    "	jal func_0014A4F0\n"
    "	sw $3, 0xF0($10)\n"
    "	daddu $20, $2, $0\n"
    "	beqz $20, .L0016FB44\n"
    "	addiu $2, $0, 0x16\n"
    "	lw $21, 0x404($17)\n"
    "	addiu $3, $0, 0x100\n"
    "	beq $21, $3, .L0016FB44\n"
    "	addiu $2, $0, 0x8\n"
    "	lw $16, 0x400($17)\n"
    "	beqz $16, .L0016FB44\n"
    "	addiu $2, $0, 0x17\n"
    "	lw $3, 0x43C($17)\n"
    "	addiu $2, $0, 0x3\n"
    "	sw $2, 0x8($16)\n"
    "	blez $3, .L0016F974\n"
    "	daddu $18, $0, $0\n"
    "	daddu $5, $18, $0\n"
    "	nop\n"
    ".L0016F938:\n"
    "	jal func_0014F8E8\n"
    "	daddu $4, $17, $0\n"
    "	daddu $16, $2, $0\n"
    "	beql $16, $0, .L0016F964\n"
    "	lw $2, 0x43C($17)\n"
    "	lw $2, 0x1C($16)\n"
    "	beql $2, $0, .L0016F964\n"
    "	lw $2, 0x43C($17)\n"
    "	bnel $18, $21, .L0016F960\n"
    "	sw $0, 0x8($16)\n"
    ".L0016F960:\n"
    "	lw $2, 0x43C($17)\n"
    ".L0016F964:\n"
    "	addiu $18, $18, 0x1\n"
    "	slt $2, $18, $2\n"
    "	.word 0x1440FFF2\n" /* bnez $2, .L0016F938 -- raw so ee-as can't pad the short loop */
    "	daddu $5, $18, $0\n"
    ".L0016F974:\n"
    "	addiu $2, $0, 0x1000\n"
    "	addiu $7, $0, 0x800\n"
    "	sw $2, 0x8($20)\n"
    "	addiu $4, $20, 0x18\n"
    "	addiu $5, $19, 0x8\n"
    "	addiu $6, $0, 0xB\n"
    "	lhu $3, 0x14($19)\n"
    "	sw $7, 0x10($20)\n"
    "	sw $3, 0xC($20)\n"
    "	lhu $2, 0x18($19)\n"
    "	jal func_00120D28\n"
    "	sw $2, 0x14($20)\n"
    "	sb $0, 0x23($20)\n"
    "	lw $16, 0x400($17)\n"
    "	beqz $16, .L0016FB44\n"
    "	addiu $2, $0, 0x17\n"
    "	lw $3, 0x14($19)\n"
    "	addiu $4, $0, 0x3\n"
    "	daddu $18, $0, $0\n"
    "	daddu $22, $0, $0\n"
    "	sw $3, 0xC($16)\n"
    "	lw $2, 0x18($19)\n"
    "	sw $2, 0x10($16)\n"
    "	sb $4, 0x0($sp)\n"
    "	jal func_0014FEF8\n"
    "	lw $4, 0x404($17)\n"
    "	lbu $3, 0x14($19)\n"
    "	lbu $4, 0x18($19)\n"
    "	sb $2, 0x1($sp)\n"
    "	sb $3, 0x2($sp)\n"
    "	sb $4, 0x3($sp)\n"
    "	lw $2, 0x43C($17)\n"
    "	blezl $2, .L0016FA58\n"
    "	lw $16, 0x400($17)\n"
    "	daddu $5, $18, $0\n"
    ".L0016FA00:\n"
    "	jal func_0014F8E8\n"
    "	daddu $4, $17, $0\n"
    "	daddu $16, $2, $0\n"
    "	beql $16, $0, .L0016FA44\n"
    "	lw $2, 0x43C($17)\n"
    "	lw $2, 0x1C($16)\n"
    "	beql $2, $0, .L0016FA44\n"
    "	lw $2, 0x43C($17)\n"
    "	beq $18, $21, .L0016FA40\n"
    "	daddu $5, $18, $0\n"
    "	daddu $4, $17, $0\n"
    "	addiu $6, $0, 0x15\n"
    "	addiu $7, $0, 0x4\n"
    "	daddu $8, $sp, $0\n"
    "	jal func_0014CE08\n"
    "	addiu $22, $22, 0x1\n"
    ".L0016FA40:\n"
    "	lw $2, 0x43C($17)\n"
    ".L0016FA44:\n"
    "	addiu $18, $18, 0x1\n"
    "	slt $2, $18, $2\n"
    "	bnez $2, .L0016FA00\n"
    "	daddu $5, $18, $0\n"
    "	lw $16, 0x400($17)\n"
    ".L0016FA58:\n"
    "	beqz $16, .L0016FB44\n"
    "	addiu $2, $0, 0x17\n"
    "	lw $2, 0x438($17)\n"
    "	or $2, $22, $2\n"
    "	bnez $2, .L0016FAC0\n"
    "	addiu $2, $fp, %lo(D_1D86A0)\n"
    "	addiu $2, $0, 0x5\n"
    "	addiu $18, $0, 0x1\n"
    "	sw $2, 0x8($16)\n"
    "	daddu $4, $17, $0\n"
    "	sw $18, 0x18($16)\n"
    "	jal func_00171D18\n"
    "	daddu $5, $21, $0\n"
    "	bnel $2, $0, .L0016FB48\n"
    "	ld $16, 0x10($sp)\n"
    "	sw $0, 0x10($20)\n"
    "	daddu $5, $21, $0\n"
    "	sw $0, 0x8($20)\n"
    "	daddu $4, $17, $0\n"
    "	lw $2, %lo(D_1A1B70)($23)\n"
    "	jal func_00172020\n"
    "	sw $18, 0x108($2)\n"
    "	daddu $4, $17, $0\n"
    "	jal func_0014EAD0\n"
    "	addiu $5, $0, 0x1\n"
    "	addiu $2, $fp, %lo(D_1D86A0)\n"
    ".L0016FAC0:\n"
    "	lw $3, 0xF0($2)\n"
    "	bnel $3, $0, .L0016FB44\n"
    "	daddu $2, $0, $0\n"
    "	jal func_0014C690\n"
    "	nop\n"
    "	lw $3, %lo(D_1A1B70)($23)\n"
    "	addiu $18, $2, 0x7530\n"
    "	lw $2, 0x10C($3)\n"
    "	bnez $2, .L0016FB18\n"
    "	addiu $2, $0, 0x7\n"
    ".L0016FAE8:\n"
    "	jal func_0014F0A8\n"
    "	nop\n"
    "	jal func_0014C690\n"
    "	nop\n"
    "	sltu $2, $18, $2\n"
    "	bnez $2, .L0016FB28\n"
    "	addiu $2, $0, 0x2\n"
    "	lw $2, %lo(D_1A1B70)($23)\n"
    "	lw $3, 0x10C($2)\n"
    "	.word 0x1060FFF6\n" /* beqz $3, .L0016FAE8 -- raw so ee-as can't pad the short loop */
    "	addiu $2, $0, 0x7\n"
    "	lw $3, %lo(D_1A1B70)($23)\n"
    ".L0016FB18:\n"
    "	lw $4, 0x10C($3)\n"
    "	b .L0016FB44\n"
    "	movn $2, $0, $4\n"
    "	nop\n"
    ".L0016FB28:\n"
    "	addiu $5, $0, -0x1\n"
    "	sw $2, 0x8($16)\n"
    "	jal func_0014BDB0\n"
    "	daddu $4, $17, $0\n"
    "	jal func_00171EE8\n"
    "	daddu $4, $17, $0\n"
    "	addiu $2, $0, 0xE\n"
    ".L0016FB44:\n"
    "	ld $16, 0x10($sp)\n"
    ".L0016FB48:\n"
    "	ld $17, 0x18($sp)\n"
    "	ld $18, 0x20($sp)\n"
    "	ld $19, 0x28($sp)\n"
    "	ld $20, 0x30($sp)\n"
    "	ld $21, 0x38($sp)\n"
    "	ld $22, 0x40($sp)\n"
    "	ld $23, 0x48($sp)\n"
    "	ld $fp, 0x50($sp)\n"
    "	ld $31, 0x58($sp)\n"
    "	jr $31\n"
    "	addiu $sp, $sp, 0x60\n"
    "	nop\n"
    ".set at\n"
    ".set reorder\n"
    ".end func_0016F7D8\n"
);
#endif
/* localdecomp:end func_0016F7D8 */
/* localdecomp:start func_0016FB78 */
/* The object types inside D_001D86A0 (at 0xD2D0, which is D_001E5970). */
typedef struct {
    u8 pad00[4];
    u32 size;
    u32 count;
} ObjectField_16FB78;

typedef struct {
    u32 size;
    s32 fieldCount;
    u8 pad08[0x20];
    ObjectField_16FB78 *fields[64];
    s32 offsets[64];
} ObjectType_16FB78;

typedef struct {
    u8 pad[0xD2D0];
    ObjectType_16FB78 types[16];
} ObjectTypeTable_16FB78;

/* The create message: this header, then every field of the object. */
typedef struct {
    u8 client;
    u8 type;
    u8 field02;
    u8 field03;
    u8 field04;
    u8 pad05;
    s16 id;
    s16 field08;
    u8 pad0A[2];
    u32 time;
    u32 field10;
    char name[16];
    u8 pad24[0x20C];
} ObjectCreateHeader;

extern u8 D_001D7EA0[];
extern char *func_001206F4(char *dst, const char *src);
extern s32 func_0014FEF8(s32 client);

s32 func_0016FB78(s32 *outId, s32 unused, s32 field04, s32 delay, s32 field02, u32 field10, s32 field03,
                  u8 *data, const char *name, u32 type, u32 client) {
    ObjectCreateHeader header;
    ObjectType_16FB78 *def;
    s32 id;
    u32 offset;
    s32 i;
    u32 size;

    if (outId == 0) {
        return 0x17;
    }
    if (data == 0) {
        return 0x17;
    }
    if (name == 0) {
        return 0x17;
    }
    if (type >= 16) {
        return 0x17;
    }
    if (client >= 0x100) {
        return 0x17;
    }
    if (D_001D86A0.connection == 0) {
        return 0x17;
    }
    id = func_0016F588(name, D_001D86A0.connection, client);
    *outId = id;
    if (id != -1) {
        return 0;
    }
    def = &((ObjectTypeTable_16FB78 *)&D_001D86A0)->types[type];
    func_001206F4(header.name, name);
    header.id = id;
    header.client = func_0014FEF8(client);
    header.type = type;
    header.field02 = field02;
    header.field04 = field04;
    header.field03 = field03;
    header.field08 = 0;
    header.time = D_001A1B38->now + delay;
    header.field10 = field10;
    func_0011D380(D_001D7EA0, &header, 0x24);
    offset = 0x24;
    for (i = 0; i < def->fieldCount; i++) {
        size = def->fields[i]->size * def->fields[i]->count;
        func_0011D380(D_001D7EA0 + offset, data + def->offsets[i], size);
        offset += size;
    }
    func_0014CE08(D_001D86A0.connection, client, 4, offset, D_001D7EA0);
    return 0;
}
/* localdecomp:end func_0016FB78 */
/* localdecomp:start func_0016FD68 */
/* The object 0016FD68 allocates (0x44 bytes). */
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
    u32 time;
    s32 field30;
    u32 sent;
    s32 *acks;
    u32 *fieldTimes;
    u8 pad40[4];
} NetObject_16FD68;

extern char *func_00120D28(char *dst, const char *src, u32 n);
extern void *func_0011D534(void *, s32, u32);

s32 func_0016FD68(s32 *out, s32 owner, s32 state, s32 delay, s32 flags, s32 field30, s32 mode, void *data,
                  const char *name, u32 type) {
    NetObject_16FD68 *obj;
    DmeConnection *conn;
    ClientInfo *range;
    ObjectType_16FB78 *def;
    s32 count;
    s32 i;
    u32 index;
    s8 prev;
    u32 size;
    s32 last;

    obj = 0;
    if (out == 0) {
        return 0x17;
    }
    *out = -1;
    if (name == 0) {
        return 0x17;
    }
    if (type >= 16) {
        return 0x17;
    }
    conn = D_001D86A0.connection;
    if (conn == 0) {
        return 0x17;
    }
    if (conn->index == 0x100) {
        return 0x15;
    }
    range = func_0014A490(conn, conn->index);
    if (range == 0) {
        return 0x15;
    }
    count = range->objectCount;
    if (count <= 0) {
        return 0x13;
    }
    def = &((ObjectTypeTable_16FB78 *)&D_001D86A0)->types[type];
    for (i = 0; i < count; i++) {
        index = i + range->objectBase;
        if (index >= 0x1000) {
            continue;
        }
        prev = D_001D86A0.objectState.states[index];
        if (prev == 2) {
            continue;
        }
        size = ((ObjectTypeTable_16FB78 *)&D_001D86A0)->types[type].size;
        last = D_001D86A0.fielddc;
        obj = func_0014C1E8(sizeof(NetObject_16FD68));
        if (obj == 0) {
            return 0x16;
        }
        D_001D86A0.objects[index] = (NetObject *)obj;
        D_001D86A0.objectState.states[index] = 2;
        if (D_001D86A0.fielddc < (s32)(index + 1)) {
            D_001D86A0.fielddc = index + 1;
        }
        if (owner == 2) {
            obj->owner = -1;
        } else {
            obj->owner = conn->index;
        }
        obj->creator = conn->index;
        obj->state = state;
        obj->mode = mode;
        obj->flags = flags;
        obj->time = D_001A1B38->now + delay;
        obj->data = func_0014C1E8(size);
        obj->shadow = func_0014C1E8(size);
        obj->acks = func_0014C1E8(conn->capacity * 4);
        obj->fieldTimes = func_0014C1E8(def->fieldCount * 4);
        if (obj->data == 0 || obj->shadow == 0 || obj->acks == 0 || obj->fieldTimes == 0) {
            func_0014C228(&obj->data);
            func_0014C228(&obj->shadow);
            func_0014C228(&obj->acks);
            func_0014C228(&obj->fieldTimes);
            func_0014C228(&obj);
            D_001D86A0.fielddc = last;
            D_001D86A0.objects[index] = 0;
            D_001D86A0.objectState.states[index] = prev;
            return 0x16;
        }
        func_0011D534(obj->acks, 0, conn->capacity * 4);
        func_0011D534(obj->fieldTimes, 0, def->fieldCount * 4);
        func_00120D28(obj->name, name, 15);
        obj->name[15] = 0;
        obj->type = type;
        obj->sent = 0;
        obj->field30 = field30;
        if (data != 0) {
            func_0011D380(obj->data, data, size);
        }
        *out = index;
        return 0;
    }
    return 0x13;
}
/* localdecomp:end func_0016FD68 */

/* localdecomp:start func_00170118 */
/* ObjectSlot (structs/mp_dme_item.h) as the stream opener fills it. */
typedef struct {
    u8 state;
    u8 flags;
    u8 mode;
    u8 type;
    u8 active;
    u8 broadcast;
    u8 pad06[2];
    s32 target;
    s32 ownerId;
    u8 *data;
    u8 *end;
    u8 *read;
    s32 pending;
    s32 owner;
    u16 channel;
    u16 priority;
    s32 sent;
    DmeRing buffer;
} Stream_00170118;

extern s32 func_00151598(DmeRing *ring, u32 capacity, u8 *scratch);

s32 func_00170118(s32 *out, s32 size, s32 owner, u32 type, u32 mode, s32 target, u32 flags,
                  u32 channel, u32 priority) {
    DmeConnection *conn;
    ClientInfo *range;
    Stream_00170118 *stream;
    u8 *data;
    u32 i;
    s32 index;

    if (!out) {
        return 23;
    }
    *out = -1;
    if (size < 0) {
        return 23;
    }
    if (owner < 0) {
        return 23;
    }
    conn = D_001D86A0.connection;
    if (!conn) {
        return 15;
    }
    if (type >= D_001D86A0.fieldd8) {
        return 23;
    }
    if (conn->index == 0x100) {
        return 21;
    }
    range = func_0014A490(conn, conn->index);
    if (!range) {
        return 21;
    }
    if (!range->streamCount) {
        return 20;
    }
    i = 0;
    if (i < range->streamCount) do {
        index = i + range->streamBase;
        stream = (Stream_00170118 *)func_0016F130(index);
        if (!stream) {
            break;
        }
        if (stream->state != 2) {
            data = func_0014C1E8(size);
            stream->data = data;
            if (!data) {
                stream->state = 0;
                return 22;
            }
            if (func_00151598(&stream->buffer, size, data) != 0) {
                func_0014C228(&stream->data);
                return 20;
            }
            stream->state = 2;
            stream->channel = channel;
            stream->ownerId = conn->index;
            stream->owner = owner;
            stream->type = type;
            stream->mode = mode;
            stream->priority = priority;
            stream->end = stream->data + size;
            stream->read = stream->data;
            stream->flags = flags;
            stream->target = target;
            stream->active = 0;
            stream->sent = 0;
            stream->pending = 0;
            if (target == -1) {
                stream->broadcast = 1;
            } else {
                stream->broadcast = 0;
            }
            *out = index;
            return 0;
        }
        i++;
    } while (i < range->streamCount);
    return 20;
}
/* localdecomp:end func_00170118 */

extern ObjectSlot *func_0016F110(u32);

/* localdecomp:start func_00170320 */
s32 func_00170320(u32 index) {
    DmeConnection *ctx;
    ObjectSlot *entry;

    if (index >= 0x800) {
        return 23;
    }
    ctx = D_001D8788;
    if (ctx == 0) {
        return 9;
    }
    entry = func_0016F110(index);
    if (entry == 0) {
        return 9;
    }
    if (entry->ownerId != ctx->index) {
        return 9;
    }
    entry->active = 1;
    return 0;
}
/* localdecomp:end func_00170320 */

/* localdecomp:start func_00170388 */
extern void func_0016F278(s32, s32, s32);
extern void *func_0011D534(void *, s32, u32);
extern s32 func_0014FEF8(s32 client);

/* The owner announcement sent to every client: the new owner's client number and the object. */
typedef struct {
    u8 owner;
    u8 pad01;
    u16 id;
    u8 pad04[2];
} OwnerMessage_170388;

s32 func_00170388(s32 id) {
    OwnerSession *session = (OwnerSession *)D_001D86A0.connection;
    NetObject *entry;
    OwnerMessage_170388 message;
    ObjectOwnerEvent event;
    u16 request;
    s32 result;

    if (session == 0) {
        return 8;
    }
    entry = func_0016F020(id);
    if (entry == 0) {
        return 8;
    }
    if (entry->creator != session->connection.index) {
        if (entry->owner != -1) {
            goto busy;
        }
        request = (u16)id;
        func_0014CE08(D_001D86A0.connection, entry->creator, 11, sizeof(request), &request);
        result = 0;
    } else {
        if (entry->owner != -1) {
            goto busy;
        }
        entry->owner = entry->creator;
        if (session->onOwnerChange == 0) {
            func_0016F278(entry->creator, id, -2);
        } else {
            func_0011D534(&event, 0, sizeof(event));
            event.session = D_001D86A0.connection;
            event.owner = entry->owner;
            event.id = id;
            event.type = 1;
            event.context = session->ownerContext;
            (*session->onOwnerChange)(&event);
        }
        message.id = (u16)id;
        message.owner = func_0014FEF8(entry->owner);
        func_0014CE08(D_001D86A0.connection, -1, 12, sizeof(message), &message);
        result = 0;
    }
    return result;
busy:
    return 11;
}
/* localdecomp:end func_00170388 */

extern s32 func_001709A0(s32, s32, s32);

/* localdecomp:start func_001704D8 */
s32 func_001704D8(s32 id) {
    OwnerSession *session = (OwnerSession *)D_001D86A0.connection;
    NetObject *entry;
    ObjectOwnerEvent event;
    u16 message;
    s32 result;

    if (session == 0) {
        return 8;
    }
    entry = func_0016F020(id);
    if (entry == 0) {
        return 8;
    }

    if (entry->owner == session->connection.index) {
        entry->owner = -1;
        if (session->onOwnerChange == 0) {
            func_0016F278(-1, id, -2);
        } else {
            func_0011D534(&event, 0, sizeof(event));
            event.session = D_001D86A0.connection;
            event.owner = entry->owner;
            event.id = id;
            event.type = 4;
            event.context = session->ownerContext;
            (*session->onOwnerChange)(&event);
        }
        message = (u16)id;
        func_001709A0(id, 0x50, 1);
        func_0014CE08(D_001D86A0.connection, -1, 13, sizeof(message), &message);
        result = 0;
    } else {
        result = 8;
    }
    return result;
}
/* localdecomp:end func_001704D8 */

/* localdecomp:start func_001705F0 */
typedef s32 (*Filter_001705F0)(s32 client, s32 id);
typedef struct {
    SessionApi api;
    Filter_001705F0 filters[16];
} Session_001705F0;
typedef struct {
    u8 pad000[0x404];
    s32 self;
    u8 pad408[0x34];
    s32 clientCount;
} Connection_001705F0;
extern void func_0014C788(DmeRecipients *, s32);

void func_001705F0(DmeRecipients *msg, s32 id) {
    Session_001705F0 *session = (Session_001705F0 *)&D_001D86A0;
    Connection_001705F0 *connection = (Connection_001705F0 *)session->api.connection;
    NetObject *object;
    Filter_001705F0 filter;
    s32 i;
    s32 j;

    if (connection == 0) {
        return;
    }
    object = func_0016F020(id);
    if (object == 0) {
        return;
    }
    filter = session->filters[object->pad01];
    msg->first = connection->clientCount;
    msg->last = -1;
    for (j = 0; j < 32; j++) {
        msg->bits[j] = 0;
    }
    for (i = 0; i < connection->clientCount; i++) {
        if (func_0014A490((DmeConnection *)connection, i) == 0) {
            continue;
        }
        if (i == connection->self) {
            continue;
        }
        if (filter(i, id)) {
            func_0014C788(msg, i);
        }
    }
}
/* localdecomp:end func_001705F0 */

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
typedef struct SerializedObject {
    u8 type;
    u8 pad01[0x1B];
    u8 *data;
    u8 *shadow;
    s32 highBits;
    s32 lowBits;
    u8 pad2C[0x10];
    u32 *lastUpdate;
} SerializedObject;
extern ObjectTypeLayout D_001E5970[16];
extern s32 func_001714A8(SerializedObject *, s32, u8);
extern void *func_0011D380(void *, const void *, u32);

/* localdecomp:start func_001706F8 */
u8 func_001706F8(SerializedObject *obj, s32 context, u8 force, u8 *flags, u8 *dst, u32 *used) {
    ObjectTypeLayout *def;
    ObjectField *field;
    u8 *src;
    u8 *shadow;
    u8 index;
    u8 result = 0;
    s32 *bits;
    u32 shift;
    u32 size;

    if (dst == 0) {
        return 0;
    }
    if (used == 0) {
        return 0;
    }
    if (obj == 0) {
        return 0;
    }
    if (obj->type >= 16) {
        return 0;
    }
    def = &D_001E5970[obj->type];
    if (def == 0) {
        return 0;
    }

    for (index = 0; index < def->fieldCount; ++index) {
        if (*used < 511U) {
            field = def->layout.fields[index];
            if (!field)
                continue;
            if (index < 32) {
                bits = &obj->lowBits;
                shift = index;
            } else {
                bits = &obj->highBits;
                shift = index >> 1;
            }
            if ((*bits >> shift) & 1) {
                src = obj->data + def->layout.offsets[index];
                shadow = obj->shadow + def->layout.offsets[index];
            } else {
                if (!field->active)
                    continue;
                if (!force && obj->lastUpdate[index] + field->delay >= D_001A1B38->now)
                    continue;
                src = obj->data + def->layout.offsets[index];
                shadow = obj->shadow + def->layout.offsets[index];
                if (!func_001714A8(obj, context, index))
                    continue;
            }
            if (field->size * field->count + 1U <= 510U - *used) {
                *dst++ = index;
                ++*used;
                func_0011D380(dst, src, field->size * field->count);
                size = field->size * field->count;
                ++result;
                *used += size;
                dst += size;
                *flags |= field->flags;
                func_0011D380(shadow, src, field->size * field->count);
                obj->lastUpdate[index] = D_001A1B38->now;
            }
        }
    }
    return result;
}
/* localdecomp:end func_001706F8 */

/* The four-byte header in front of an object update: the object type,
 * whether anything changed, and the object id. */
typedef struct {
    u8 type;
    u8 changed;
    u16 id;
} ObjectUpdateHeader;

/* A network object (NetObject) seen from the update path: whether only
 * some peers see it, and the two change masks it clears. */
typedef struct {
    u8 type;
    u8 restricted;
    u8 pad02[0x22];
    s32 highBits;
    s32 lowBits;
} NetObjectUpdate;

/* The update being built: the header and the serialized fields. */
typedef struct {
    ObjectUpdateHeader header;
    u8 data[1];
} ObjectUpdateBuffer;

extern ObjectUpdateBuffer D_001D80A0;
extern u8 func_001706F8();
extern s32 func_001729D8(s8 channel, DmeConnection *session, u32 type, u32 code, s32 size, void *data, DmeRecipients *recipients);
extern s32 func_0014CB98(s8 kind, DmeConnection *connection, s32 target, s32 group, s32 id, s32 size, void *data);

/* localdecomp:start func_001709A0 */
s32 func_001709A0(s32 id, s32 extra, s32 force)
{
    ObjectUpdateHeader header;
    DmeRecipients recipients;
    u32 used = 0;
    u8 flags = 0;
    NetObjectUpdate *obj;
    ObjectUpdateBuffer *update;
    u8 extraFlags = extra;
    u8 forced = force;

    obj = (NetObjectUpdate *)func_0016F020(id);
    if (obj == 0) {
        return 0x17;
    }
    if (obj->restricted) {
        func_001705F0(&recipients, id);
    }
    *(u32 *)&header = 0;
    update = &D_001D80A0;
    header.id = id;
    header.type = obj->type;
    used = 4;
    header.changed = func_001706F8(obj, id, forced, &flags, update->data, &used);
    *(u32 *)&update->header = *(u32 *)&header;
    obj->lowBits = 0;
    obj->highBits = 0;
    flags |= extraFlags;
    if (header.changed == 0) {
        return 0;
    }
    if (obj->restricted) {
        func_001729D8(flags, D_001D8788, 0, 3, used, update, &recipients);
    } else {
        func_0014CB98(flags, D_001D8788, -1, 0, 3, used, update);
    }
    return 0;
}
/* localdecomp:end func_001709A0 */
/* localdecomp:start func_00170AE0 */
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
} ObjectCreateHeader_170AE0;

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
s32 func_00170AE0(s32 client, s32 id)
{
    Session_001705F0 *session;
    NetObjectCreate *obj;
    DmeConnection *connection;
    ObjectTypeLayout *def;
    /* FAKEMATCH: register pin: retail keeps the field in $a1 and &def->layout in $t0; plain C
     * swaps them into $a0/$v1 and $a1 (13 diffs). */
    register ObjectField *field __asm__("$5");
    ObjectCreateHeader_170AE0 header;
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
/* localdecomp:end func_00170AE0 */

extern s32 func_001717F0(s32 *, s32);
extern ObjectSlot *func_0016F130(u32);
extern s32 func_001517F8(DmeRing *, u8 *, u32);
extern s32 func_001519E8(DmeRing *, s32);

/* localdecomp:start func_00170DF8 */
s32 func_00170DF8(s32 id, u8 *data, s32 length) {
    s32 result = 0x17;
    s32 available = 0;
    ObjectSlot *entry;
    DmeRing *buffer;

    if ((u32)id >= 0x800) {
        return result;
    }
    if (data == 0) {
        return result;
    }
    if (length < 1) {
        return result;
    }

    result = func_001717F0(&available, id);
    if (result == 0) {
        if (available < length) {
            return 0x1F;
        }
        entry = func_0016F130(id);
        if (!entry) {
            return 0x17;
        }
        if (!D_001D8788) {
            return 8;
        }
        if (D_001D8788->index != entry->ownerId) {
            return 9;
        }
        buffer = &entry->buffer;
        if (func_001517F8(buffer, data, length)) {
            return 0x1F;
        }
        func_001519E8(buffer, 1);
        func_0011D380(entry->destination, entry->buffer.data, entry->buffer.capacity);
        return 0;
    }
    return result;
}
/* localdecomp:end func_00170DF8 */

/* The arguments 001714A8 hands to a custom field's callback. */
typedef struct {
    s32 context;
    s32 index;
    u32 size;
    u32 count;
    u8 *data;
    u8 *shadow;
} ObjectFieldCall;

s32 func_00170EE8(ObjectField *field, u8 *data, u8 *shadow);

/* localdecomp:start func_00170EE8 */
/* What 00170EE8 reads of a field: its type, its compare mode (1: any change)
 * and the tolerance a change has to exceed. */
typedef struct {
    u32 unknown00;
    u32 size;
    u32 count;
    u32 type;
    u32 delay;
    s32 mode;
    f32 tolerance;
} ObjectFieldCompare;

s32 func_00170EE8(ObjectField *field, u8 *data, u8 *shadow)
{
    ObjectFieldCompare *f = (ObjectFieldCompare *)field;

    if (field == 0) {
        return 0;
    }
    if (data == 0) {
        return 0;
    }
    if (shadow == 0) {
        return 0;
    }
    switch (f->type) {
    case 0: {
        s8 diff;
        s8 a = *(s8 *)data;
        s8 b = *(s8 *)shadow;
        diff = a - b < 0 ? b - a : a - b;

        if (f->mode == 1) {
            return diff != 0;
        }
        return (s8)f->tolerance < diff;
    }
    case 1: {
        u8 a = *(u8 *)data;
        u8 b = *(u8 *)shadow;
        u8 diff = a - b < 0 ? b - a : a - b;

        if (f->mode == 1) {
            return diff != 0;
        }
        return (u8)f->tolerance < diff;
    }
    case 2: {
        s16 a = *(s16 *)data;
        s16 b = *(s16 *)shadow;
        s16 diff = a - b < 0 ? b - a : a - b;

        if (f->mode == 1) {
            return diff != 0;
        }
        return (s16)f->tolerance < diff;
    }
    case 3: {
        u16 a = *(u16 *)data;
        u16 b = *(u16 *)shadow;
        s16 d = a - b;
        u16 diff = d < 0 ? -d : d;

        if (f->mode == 1) {
            return diff != 0;
        }
        return (u16)f->tolerance < diff;
    }
    case 4: {
        s32 diff = *(s32 *)data - *(s32 *)shadow;

        if (diff < 0) {
            diff = *(s32 *)shadow - *(s32 *)data;
        }

        if (f->mode == 1) {
            return diff != 0;
        }
        return (s32)f->tolerance < diff;
    }
    case 5: {
        u32 a = *(u32 *)data;
        u32 b = *(u32 *)shadow;
        u32 diff = (s32)(a - b) < 0 ? b - a : a - b;

        if (f->mode == 1) {
            return diff != 0;
        }
        return (u32)f->tolerance < diff;
    }
    case 6: {
        f32 diff = *(f32 *)data - *(f32 *)shadow;

        if (diff < 0.0f) {
            diff = -diff;
        }
        if (f->mode == 1) {
            return diff != 0.0f;
        }
        return f->tolerance < diff;
    }
    case 7: {
        double diff = *(double *)data - *(double *)shadow;

        if (diff < 0.0) {
            diff = -diff;
        }
        if (f->mode == 1) {
            return diff != 0.0;
        }
        return diff > f->tolerance;
    }
    case 8: {
        s32 dx = ((s16 *)data)[0] - ((s16 *)shadow)[0];
        s32 dy = ((s16 *)data)[1] - ((s16 *)shadow)[1];

        return !((f32)(dx * dx + dy * dy) <= f->tolerance * f->tolerance);
    }
    case 9: {
        s32 dx = ((s16 *)data)[0] - ((s16 *)shadow)[0];
        s32 dy = ((s16 *)data)[1] - ((s16 *)shadow)[1];
        s32 dz = ((s16 *)data)[2] - ((s16 *)shadow)[2];

        return !((f32)(dx * dx + dy * dy + dz * dz) <= f->tolerance * f->tolerance);
    }
    case 10: {
        s32 dx = ((s32 *)data)[0] - ((s32 *)shadow)[0];
        s32 dy = ((s32 *)data)[1] - ((s32 *)shadow)[1];

        return !((f32)(dx * dx + dy * dy) <= f->tolerance * f->tolerance);
    }
    case 11: {
        s32 dx = ((s32 *)data)[0] - ((s32 *)shadow)[0];
        s32 dy = ((s32 *)data)[1] - ((s32 *)shadow)[1];
        s32 dz = ((s32 *)data)[2] - ((s32 *)shadow)[2];

        return !((f32)(dx * dx + dy * dy + dz * dz) <= f->tolerance * f->tolerance);
    }
    case 12: {
        f32 dx = ((f32 *)data)[0] - ((f32 *)shadow)[0];
        f32 dy = ((f32 *)data)[1] - ((f32 *)shadow)[1];

        return !(dx * dx + dy * dy <= f->tolerance * f->tolerance);
    }
    case 13: {
        f32 dx = ((f32 *)data)[0] - ((f32 *)shadow)[0];
        f32 dy = ((f32 *)data)[1] - ((f32 *)shadow)[1];
        f32 dz = ((f32 *)data)[2] - ((f32 *)shadow)[2];

        return !(dx * dx + dy * dy + dz * dz <= f->tolerance * f->tolerance);
    }
    case 14:
        return !((((double *)data)[0] - ((double *)shadow)[0]) * (((double *)data)[0] - ((double *)shadow)[0]) +
                     (((double *)data)[1] - ((double *)shadow)[1]) * (((double *)data)[1] - ((double *)shadow)[1]) <=
                 f->tolerance * f->tolerance);
    case 15:
        return !((((double *)data)[0] - ((double *)shadow)[0]) * (((double *)data)[0] - ((double *)shadow)[0]) +
                     (((double *)data)[1] - ((double *)shadow)[1]) * (((double *)data)[1] - ((double *)shadow)[1]) +
                     (((double *)data)[2] - ((double *)shadow)[2]) * (((double *)data)[2] - ((double *)shadow)[2]) <=
                 f->tolerance * f->tolerance);
    }
    return 0;
}
/* localdecomp:end func_00170EE8 */
/* localdecomp:start func_001714A8 */
s32 func_001714A8(SerializedObject *obj, s32 context, u8 index)
{
    ObjectTypeLayout *def;
    ObjectFieldLayout *layout;
    ObjectField *field;
    ObjectFieldCall call;
    u8 *data;
    u8 *shadow;
    s32 (*callback)(ObjectFieldCall *);
    s32 i;

    if (obj == 0) {
        return 0;
    }
    def = &D_001E5970[obj->type];
    if (def == 0) {
        return 0;
    }
    layout = &def->layout;
    field = layout->fields[index];
    if (field == 0) {
        return 0;
    }
    data = obj->data + layout->offsets[index];
    if (data == 0) {
        return 0;
    }
    shadow = obj->shadow + layout->offsets[index];
    if (shadow == 0) {
        return 0;
    }
    if (field->active == 5) {
        call.context = context;
        call.index = index;
        call.data = data;
        call.shadow = shadow;
        call.size = field->size;
        call.count = field->count;
        callback = (s32 (*)(ObjectFieldCall *))field->unknown18;
        if (callback != 0) {
            return callback(&call);
        }
        return 0;
    }
    for (i = 0; i < (s32)field->count; i++) {
        if (func_00170EE8(field, data, shadow) != 0) {
            return 1;
        }
        data += field->size;
        shadow += field->size;
    }
    return 0;
}
/* localdecomp:end func_001714A8 */
/* localdecomp:start func_001715E8 */
/* What 001715E8 reads of the slot 0016F130 returns: the object's base address,
 * two positions inside it, and its incoming ring. */
typedef struct {
    u8 state;
    u8 kind;
    u8 allocated;
    u8 type;
    u8 active;
    u8 enabled;
    u8 pad06[10];
    u8 *base;
    u8 *cursor;
    u8 *limit;
    u8 pad1C[0x10];
    DmeRing buffer;
} StreamSlot_001715E8;

/* The 12-byte header written before the object's bytes. */
typedef struct {
    u8 id;
    u8 enabled;
    u8 type;
    u8 kind;
    u8 allocated;
    u8 pad05;
    u16 cursor;
    u16 limit;
    u16 size;
} StreamHeader_001715E8;

extern ObjectSlot *func_0016F130(u32 index);
extern void *func_0011D380(void *, const void *, u32);
extern s32 func_00151CE0(DmeRing *, s32 *);
extern s32 func_001519E8(DmeRing *, s32);
extern s32 func_00151C00(DmeRing *, u8 **);

s32 func_001715E8(u8 *dst, s32 id, s32 size) {
    StreamHeader_001715E8 header;
    s32 wrapped;
    u8 *data;
    StreamSlot_001715E8 *slot;
    s32 cursor;
    s32 limit;

    data = 0;
    wrapped = 0;

    if (dst == 0) {
        return 0;
    }
    if (size <= 0) {
        return 0;
    }
    slot = (StreamSlot_001715E8 *)func_0016F130(id);
    if (slot == 0) {
        return 0;
    }
    header.id = id;
    header.enabled = slot->enabled;
    header.type = slot->type;
    header.kind = slot->kind;
    header.allocated = slot->allocated;
    header.size = size;
    cursor = slot->cursor - slot->base;
    limit = slot->limit - slot->base;
    header.cursor = cursor;
    header.limit = limit;
    func_0011D380(dst, &header, sizeof(header));
    if (func_00151CE0(&slot->buffer, &wrapped) != 0) {
        return 0;
    }
    if (wrapped != 0) {
        if (func_001519E8(&slot->buffer, 1) != 0) {
            return 0;
        }
        func_0011D380(slot->base, slot->buffer.data, slot->buffer.capacity);
    }
    if (func_00151C00(&slot->buffer, &data) != 0) {
        return 0;
    }
    func_0011D380(dst + sizeof(header), data, size);
    return size + sizeof(header);
}
/* localdecomp:end func_001715E8 */
