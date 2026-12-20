#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_0016B620(void *, s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_0016B620 */
/* FAKEMATCH: asm body: whole function (admin-approved last resort for PAL 100%). The C version
 * under #if 0 is at 2 diffs: with $a1 pinned for the 0x248 capacity of the mode 1 connect, the
 * mode 0 connect still stores options.flags = 0 before loading the connect pointer (retail:
 * after). Under #if 0 the function takes (s32 *, TransportOpenParams *), where the file's
 * declaration says (void *, s32). Retail's instructions, with symbol names. */
#if 0 /* C version (2 diffs) */
/* What func_0016B620 opens a connection with: copied whole into the connection at 0x0C. */
typedef struct {
    u32 mode;
    u32 address;
    s32 port;
    u32 field0C;
    s32 localPort;
    u32 channel;
    u32 resendDelay;
    u32 timeout;
    u32 incomingSize;
    u32 outgoingSize;
    u8 *data;
    u32 length;
    void *context;
    void *callback;
    void *onState;
    void *onData;
    void *onStatus;
    void *onAddress;
} TransportOpenParams;

/* A TransportConnection with the copy of its open parameters (0x0C to 0x54) and its handlers. */
typedef struct {
    s32 id;
    s32 mode;
    s32 state;
    u8 pad0c[0x34 - 0x0C];
    u8 *data;
    u32 length;
    u8 pad3c[0x60 - 0x3C];
    s32 field60;
    u8 pad64[0x70 - 0x64];
    TransportPeer *peers[2];
    TransportPeer *session;
    void *context;
    EntryCallback callback;
    void (*onData)(void *, u32, u8 *, u32);
    void (*onState)(void *);
    void (*onStatus)(void *, s32);
    void (*onAddress)(void *, s32, s32, s32, s32, u32, u8 *);
} TransportOpenConnection;

/* The TransportPeer fields reset when a connection opens. */
typedef struct {
    u8 pad00[4];
    s32 active;
    s32 id;
    u8 pad0c[4];
    u32 address;
    s32 port;
    DmeItem *handle;
    DmeTime first;
    DmeTime second;
    u32 resendDelay;
    DmeTime third;
    u32 field38;
    u32 timeout;
    u32 field40;
    u8 pad44[0x50 - 0x44];
    DmeRing incoming;
    DmeRing outgoing;
    u8 pad80[8];
    u32 field88;
    u32 field8C;
} TransportOpenPeer;

/* The client table at D_001A1DE0 (the two entries used here). */
typedef struct {
    u8 pad00[0x14];
    s32 (*setChannel)(u32 id, u32 first, u32 channel);
    u8 pad18[0x5C - 0x18];
    s32 (*open)(u32 id);
} ClientOpenApi;

extern ClientOpenApi *D_001A1DE0;
extern SocketApi *D_001A1B6C;
extern u32 D_001A2AAC;
extern void *func_0011D380(void *, const void *, u32);
extern void *func_0011D534(void *, s32, u32);
extern s32 func_00151688(DmeRing *);
extern s32 func_00152150(void *, unsigned long);
extern s32 func_001532B0(DmeTime *);
extern s32 func_0016BD10(TransportConnection *);
extern s32 func_0016C1F8(s32 *outId, u32 mode, u32 incomingSize, u32 outgoingSize);
extern void *func_0016C630(u32);
extern s32 func_0016E578(s32);

s32 func_0016B620(s32 *out, TransportOpenParams *params) {
    s32 id;
    TransportOpenConnection *conn;
    TransportOpenPeer *peer;
    SocketOptions options;
    s32 result;
    u32 i;
    s32 mode;
    u32 kind;

    id = 0;
    if (params->port == 0) {
        return 2;
    }
    if (params->callback == 0) {
        return 2;
    }
    kind = params->mode;
    if (kind >= 2) {
        return 2;
    }
    *out = D_001A2AAC + 1;
    result = func_0016C1F8(&id, kind, params->incomingSize, params->outgoingSize);
    if (result != 0) {
        return result;
    }
    *out = id;
    if (D_001A1DE0 != 0) {
        D_001A1DE0->open(id & 0x7FFFFFFF);
        D_001A1DE0->setChannel(id & 0x7FFFFFFF, 0, params->channel);
    }
    conn = func_0016C630(id);
    conn->state = 0;
    func_0011D380(&conn->pad0c, params, sizeof(*params));
    if (params->data != 0 && params->length != 0) {
        if (func_00152150(&conn->data, params->length) != 0) {
            return 8;
        }
        func_0011D380(conn->data, params->data, params->length);
        conn->length = params->length;
    } else {
        conn->data = 0;
        conn->length = 0;
    }
    conn->callback = params->callback;
    conn->onData = params->onData;
    conn->onState = params->onState;
    conn->onStatus = params->onStatus;
    conn->onAddress = params->onAddress;
    conn->context = params->context;
    conn->field60 = 0;
    for (i = 0; i < 2; i++) {
        peer = (TransportOpenPeer *)conn->peers[i];
        if (peer != 0) {
            peer->field88 = 0;
            peer->field8C = 0;
            func_001532B0(&peer->first);
            func_001532B0(&peer->second);
            peer->resendDelay = params->resendDelay;
            peer->field38 = 0;
            func_001532B0(&peer->third);
            peer->timeout = params->timeout;
            peer->field40 = 0;
            func_00151688(&peer->incoming);
            func_00151688(&peer->outgoing);
        }
    }
    conn->state = 2;
    mode = conn->mode;
    if (mode == 1) {
        peer = (TransportOpenPeer *)conn->peers[1];
        if (peer == 0) {
            return 9;
        }
        func_0011D534(&options, 0, sizeof(options));
        {
            /* FAKEMATCH: register pin: retail keeps the capacity in $a1 */
            register u32 capacity __asm__("$5") = 0x248;
            options.capacity = capacity;
        }
        options.flags = mode;
        result = func_0016E578(D_001A1B6C->connect(&peer->handle, 0, params->localPort, &options));
        if (result != 0) {
            return result;
        }
        peer->active = 0;
        mode = conn->mode;
    }
    if (mode < 2U) {
        peer = (TransportOpenPeer *)conn->peers[0];
        if (peer == 0) {
            return 9;
        }
        peer->address = params->address;
        peer->port = params->port;
        func_0011D534(&options, 0, sizeof(options));
        options.field08 = 1;
        options.flags = 0;
        result = func_0016E578(D_001A1B6C->connect(&peer->handle, params->address, params->port, &options));
        if (result != 0) {
            return result;
        }
        peer->active = 1;
        conn->session = (TransportPeer *)peer;
    }
    if (conn->session == 0) {
        return 9;
    }
    if (conn->id != conn->session->id) {
        return 1;
    }
    return func_0016BD10((TransportConnection *)conn);
}
#endif
#if !defined(M2CTX) && !defined(PERMUTER)
__asm__(
    ".text\n"
    ".align 3\n"
    ".globl func_0016B620\n"
    ".ent func_0016B620\n"
    "func_0016B620:\n"
    ".set noreorder\n"
    ".set noat\n"
    "	addiu $sp, $sp, -0x50\n"
    "	addiu $2, $0, 0x2\n"
    "	sd $16, 0x20($sp)\n"
    "	daddu $16, $4, $0\n"
    "	sd $18, 0x30($sp)\n"
    "	daddu $18, $5, $0\n"
    "	sd $17, 0x28($sp)\n"
    "	sd $19, 0x38($sp)\n"
    "	sd $20, 0x40($sp)\n"
    "	sd $31, 0x48($sp)\n"
    "	lw $3, 0x8($18)\n"
    "	beqz $3, .L0016B914\n"
    "	sw $0, 0x10($sp)\n"
    "	lw $3, 0x34($18)\n"
    "	beql $3, $0, .L0016B918\n"
    "	ld $16, 0x20($sp)\n"
    "	lw $5, 0x0($18)\n"
    "	sltiu $3, $5, 0x2\n"
    "	beql $3, $0, .L0016B918\n"
    "	ld $16, 0x20($sp)\n"
    "	lui $3, %hi(D_1A2AAC)\n"
    "	addiu $4, $sp, 0x10\n"
    "	lw $2, %lo(D_1A2AAC)($3)\n"
    "	addiu $2, $2, 0x1\n"
    "	sw $2, 0x0($16)\n"
    "	lw $6, 0x20($18)\n"
    "	jal func_0016C1F8\n"
    "	lw $7, 0x24($18)\n"
    "	bnel $2, $0, .L0016B918\n"
    "	ld $16, 0x20($sp)\n"
    "	lw $4, 0x10($sp)\n"
    "	lui $2, %hi(D_1A1DE0)\n"
    "	addiu $17, $2, %lo(D_1A1DE0)\n"
    "	sw $4, 0x0($16)\n"
    "	lw $2, 0x0($17)\n"
    "	beqz $2, .L0016B6E8\n"
    "	nop\n"
    "	lui $16, (0x7FFFFFFF >> 16)\n"
    "	lw $2, 0x5C($2)\n"
    "	ori $16, $16, (0x7FFFFFFF & 0xFFFF)\n"
    "	jalr $2\n"
    "	and $4, $4, $16\n"
    "	lw $3, 0x0($17)\n"
    "	lw $4, 0x10($sp)\n"
    "	daddu $5, $0, $0\n"
    "	lw $2, 0x14($3)\n"
    "	lw $6, 0x14($18)\n"
    "	jalr $2\n"
    "	and $4, $4, $16\n"
    "	lw $4, 0x10($sp)\n"
    ".L0016B6E8:\n"
    "	jal func_0016C630\n"
    "	nop\n"
    "	daddu $5, $18, $0\n"
    "	daddu $17, $2, $0\n"
    "	addiu $6, $0, 0x48\n"
    "	sw $0, 0x8($17)\n"
    "	jal func_0011D380\n"
    "	addiu $4, $17, 0xC\n"
    "	lw $3, 0x28($18)\n"
    "	beql $3, $0, .L0016B75C\n"
    "	sw $0, 0x34($17)\n"
    "	lw $5, 0x2C($18)\n"
    "	beqz $5, .L0016B758\n"
    "	dsll32 $5, $5, 0\n"
    "	addiu $16, $17, 0x34\n"
    "	dsrl32 $5, $5, 0\n"
    "	jal func_00152150\n"
    "	daddu $4, $16, $0\n"
    "	bnez $2, .L0016B914\n"
    "	addiu $2, $0, 0x8\n"
    "	lw $4, 0x0($16)\n"
    "	lw $5, 0x28($18)\n"
    "	jal func_0011D380\n"
    "	lw $6, 0x2C($18)\n"
    "	lw $3, 0x2C($18)\n"
    "	b .L0016B760\n"
    "	sw $3, 0x38($17)\n"
    "	nop\n"
    ".L0016B758:\n"
    "	sw $0, 0x34($17)\n"
    ".L0016B75C:\n"
    "	sw $0, 0x38($17)\n"
    ".L0016B760:\n"
    "	lw $7, 0x34($18)\n"
    "	daddu $20, $0, $0\n"
    "	lw $6, 0x3C($18)\n"
    "	addiu $19, $17, 0x70\n"
    "	lw $2, 0x38($18)\n"
    "	lw $3, 0x40($18)\n"
    "	lw $4, 0x44($18)\n"
    "	lw $5, 0x30($18)\n"
    "	sw $7, 0x80($17)\n"
    "	sw $6, 0x84($17)\n"
    "	sw $2, 0x88($17)\n"
    "	sw $3, 0x8C($17)\n"
    "	sw $4, 0x90($17)\n"
    "	sw $5, 0x7C($17)\n"
    "	sw $0, 0x60($17)\n"
    "	lw $16, 0x0($19)\n"
    ".L0016B7A0:\n"
    "	addiu $19, $19, 0x4\n"
    "	beqz $16, .L0016B7F0\n"
    "	addiu $4, $16, 0x1C\n"
    "	sw $0, 0x88($16)\n"
    "	jal func_001532B0\n"
    "	sw $0, 0x8C($16)\n"
    "	jal func_001532B0\n"
    "	addiu $4, $16, 0x24\n"
    "	lw $3, 0x18($18)\n"
    "	sw $0, 0x38($16)\n"
    "	addiu $4, $16, 0x30\n"
    "	jal func_001532B0\n"
    "	sw $3, 0x2C($16)\n"
    "	lw $3, 0x1C($18)\n"
    "	sw $0, 0x40($16)\n"
    "	addiu $4, $16, 0x50\n"
    "	jal func_00151688\n"
    "	sw $3, 0x3C($16)\n"
    "	jal func_00151688\n"
    "	addiu $4, $16, 0x68\n"
    ".L0016B7F0:\n"
    "	addiu $20, $20, 0x1\n"
    "	sltiu $2, $20, 0x2\n"
    "	bnel $2, $0, .L0016B7A0\n"
    "	lw $16, 0x0($19)\n"
    "	lw $19, 0x4($17)\n"
    "	addiu $2, $0, 0x2\n"
    "	addiu $3, $0, 0x1\n"
    "	bne $19, $3, .L0016B874\n"
    "	sw $2, 0x8($17)\n"
    "	lw $16, 0x74($17)\n"
    "	beqz $16, .L0016B914\n"
    "	addiu $2, $0, 0x9\n"
    "	daddu $4, $sp, $0\n"
    "	daddu $5, $0, $0\n"
    "	jal func_0011D534\n"
    "	addiu $6, $0, 0xC\n"
    "	addiu $5, $0, 0x248\n"
    "	lui $2, %hi(D_1A1B6C)\n"
    "	sw $5, 0x4($sp)\n"
    "	lw $3, %lo(D_1A1B6C)($2)\n"
    "	addiu $4, $16, 0x18\n"
    "	sw $19, 0x0($sp)\n"
    "	daddu $5, $0, $0\n"
    "	lw $2, 0x14($3)\n"
    "	daddu $7, $sp, $0\n"
    "	jalr $2\n"
    "	lw $6, 0x10($18)\n"
    "	jal func_0016E578\n"
    "	daddu $4, $2, $0\n"
    "	bnel $2, $0, .L0016B918\n"
    "	ld $16, 0x20($sp)\n"
    "	sw $0, 0x4($16)\n"
    "	lw $19, 0x4($17)\n"
    ".L0016B874:\n"
    "	sltiu $2, $19, 0x2\n"
    "	beql $2, $0, .L0016B8F4\n"
    "	lw $3, 0x78($17)\n"
    "	lw $16, 0x70($17)\n"
    "	beqz $16, .L0016B914\n"
    "	addiu $2, $0, 0x9\n"
    "	lw $2, 0x4($18)\n"
    "	daddu $4, $sp, $0\n"
    "	daddu $5, $0, $0\n"
    "	addiu $6, $0, 0xC\n"
    "	sw $2, 0x10($16)\n"
    "	addiu $19, $0, 0x1\n"
    "	lw $2, 0x8($18)\n"
    "	jal func_0011D534\n"
    "	sw $2, 0x14($16)\n"
    "	lui $3, %hi(D_1A1B6C)\n"
    "	lw $5, %lo(D_1A1B6C)($3)\n"
    "	addiu $4, $16, 0x18\n"
    "	sw $19, 0x8($sp)\n"
    "	daddu $7, $sp, $0\n"
    "	lw $2, 0x14($5)\n"
    "	sw $0, 0x0($sp)\n"
    "	lw $6, 0x8($18)\n"
    "	jalr $2\n"
    "	lw $5, 0x4($18)\n"
    "	jal func_0016E578\n"
    "	daddu $4, $2, $0\n"
    "	bnel $2, $0, .L0016B918\n"
    "	ld $16, 0x20($sp)\n"
    "	sw $19, 0x4($16)\n"
    "	sw $16, 0x78($17)\n"
    "	lw $3, 0x78($17)\n"
    ".L0016B8F4:\n"
    "	beqz $3, .L0016B914\n"
    "	addiu $2, $0, 0x9\n"
    "	lw $4, 0x8($3)\n"
    "	lw $3, 0x0($17)\n"
    "	bne $3, $4, .L0016B914\n"
    "	addiu $2, $0, 0x1\n"
    "	jal func_0016BD10\n"
    "	daddu $4, $17, $0\n"
    ".L0016B914:\n"
    "	ld $16, 0x20($sp)\n"
    ".L0016B918:\n"
    "	ld $17, 0x28($sp)\n"
    "	ld $18, 0x30($sp)\n"
    "	ld $19, 0x38($sp)\n"
    "	ld $20, 0x40($sp)\n"
    "	ld $31, 0x48($sp)\n"
    "	jr $31\n"
    "	addiu $sp, $sp, 0x50\n"
    "	nop\n"
    ".set at\n"
    ".set reorder\n"
    ".end func_0016B620\n"
);
#endif
/* localdecomp:end func_0016B620 */
/* localdecomp:start func_0016B938 */
/* A TransportConnection (structs/mp_dme_item.h) seen from its links: the peers and the session
   share one layout, the socket at 0x18 and the outgoing ring at 0x68 (0016C1B8 frees both rings). */
typedef struct {
    u8 pad00[0x18];
    DmeItem *handle;
    u8 pad1c[0x68 - 0x1C];
    DmeRing outgoing;
} TransportLink_16B938;

typedef struct {
    s32 id;
    s32 mode;
    s32 state;
    u8 pad0c[0x64];
    TransportLink_16B938 *peers[2];
    TransportLink_16B938 *session;
} TransportConnection_16B938;

extern SocketApi *D_001A1B6C;
extern u8 *D_001A2AB4;
extern void *func_0016C630(u32);
extern s32 func_00151B00(DmeRing *, u32 *);
extern s32 func_00151908(u8 *, DmeRing *, u32);
extern s32 func_0016E588(u32 size);
extern s32 func_0016E1E0(void *context, u8 *buffer, u32 remaining, u32 timeout);

/* Closes connection `slot`: in state 8 its session sends what is left in its ring (twice at
   most) and a 3-byte close message; then every peer's socket is closed. */
void func_0016B938(u32 slot) {
    struct {
        u8 type;
        u8 pad[3];
    } message;
    u32 length;
    TransportConnection_16B938 *conn;
    TransportLink_16B938 *link;
    u32 i;

    conn = func_0016C630(slot);
    if (conn == 0)
        return;
    if (conn->state == 1)
        return;
    if (conn->state == 8) {
        link = conn->session;
        if (link != 0) {
            length = 0;
            func_00151B00(&link->outgoing, &length);
            if (length != 0) {
                func_0016E588(length);
                if (func_00151908(D_001A2AB4, &link->outgoing, length) == 0) {
                    func_0016E1E0(link, D_001A2AB4, length, 10000);
                    if (func_00151B00(&link->outgoing, &length) == 0 && length != 0) {
                        func_0016E588(length);
                        if (func_00151908(D_001A2AB4, &link->outgoing, length) == 0)
                            func_0016E1E0(link, D_001A2AB4, length, 10000);
                    }
                }
            }
            conn->state = 9;
            *(u32 *)&message = 0;
            message.type = 1;
            func_0016E1E0(link, (u8 *)&message, 3, 10000);
        }
    }
    conn->state = 10;
    for (i = 0; i < 2; i++) {
        link = conn->peers[i];
        if (link != 0)
            D_001A1B6C->close(link->handle);
    }
    conn->state = 1;
}
/* localdecomp:end func_0016B938 */
