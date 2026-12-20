#include "structs/mp_dme_transport.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_0014D0F8(DmeConfig *config, DmeInitResult *result);
extern s32 func_0014F4C0(void);
extern s32 func_0014BF20(u32 *out, s32 client);
extern s32 func_0014C0D0(DmeConnection *connection, s32 first, s32 second);
extern s32 func_0014C848(s8 kind, u32 address, s32 port, s32 id, s32 size, void *payload);
extern s32 func_0014CB98(s8 kind, DmeConnection *connection, s32 target, s32 group, s32 id, s32 size, void *payload);
extern s32 func_0014CDD0(s8 kind, DmeConnection *connection, s32 target, s32 channel, s32 size, void *payload);
extern s32 func_0014C258(DmeAllocate allocate, DmeFree release);
extern s32 func_0014DDD8(void *info, void *result);
extern s32 func_0014E918(void *connection);
extern s32 func_0014E958(void *connection, void *options);
extern s32 func_0014C198(s32 *out, DmeConnection *connection);
extern s32 func_0014C6C0(s32 *out, DmeConnection *connection);
extern s32 func_0014F0A8(void);
extern s32 func_0014F298(void *connection);
extern s32 func_0014F2C8(void *connection);
extern s32 func_0014FB18(s32 *enabled);
extern u32 func_0014BD10(void);
extern s32 func_0014C728(s32 *count, DmeConnection *connection);
/* --- end of declarations from other files --- */

extern DmeRuntime *D_001A1B38;
extern DmeTiming *func_0014F690(s32 client);
extern Endpoint D_001CD4B0[2];
extern SessionApi *D_001A1B70;
extern s32 D_001A1BB0;
extern s32 D_001A1BB4;
extern s32 func_0011E718(const char *format, ...);
extern DmeClient *func_0014F8E8(DmeConnection *connection, s32 client);
extern s32 func_0014FEF8(s32 client);
extern s32 func_0014CE08(DmeConnection *connection, s32 target, s32 id, s32 size, void *data);
extern ServerApi *D_001A1B64;
extern PeerApi *D_001A1B74;
extern void *D_001A1BC0;
extern s32 func_0014F5D0(s32 result, s32 fallback);
extern StatusCallback D_001A1B9C;
extern void *D_001A1BA0;
extern const char D_001B6E38[];
extern const char D_001B6E58[];
extern const char D_001B6E60[];
extern s32 func_00152150(void *out, unsigned long size);
extern s32 func_001521C0(void *slot);
extern char *func_00120D28(char *dst, const char *src, u32 size);
extern u32 func_00120884(const char *text);
extern char *func_00120EE8(char *text, const char *separator);
extern s32 func_00118F88(const char *value);
extern s32 func_00120048(char *dst, const char *format, ...);
extern s32 func_00152368(DmeAllocate allocate, DmeFree release);
extern StreamApi *D_001A1B68;
extern s32 func_0014F910(DmeConnection *connection, s32 index, DmeClient **out);
extern void func_0014BDB0(DmeConnection *connection, s32 target);
extern void func_00152028(char *dst, u32 address);
extern void *func_0011D534(void *dst, s32 fill, u32 size);
extern s32 func_00151E40(s32 index, u8 *key);
extern s32 func_001532C8(DmeTime *timer);
extern DmeConnection *D_001CD4C8[4];
extern s32 func_00153250(u32 *time);
extern s32 D_001A1BBC;
extern DmeMessage D_001CCDA8;
extern DmeMessage D_001CCFA8;
extern DmeMessage D_001CD1A8;
extern void *func_0011D380(void *dst, const void *src, u32 size);
extern s32 func_0014D578(void);
extern s32 func_0014FF20(s8 kind, u8 *flags);
extern u32 func_0014F9D8(DmeConnection *connection);
extern s32 func_0014C7D8(s8 kind, DmeConnection *connection, s32 target, s32 size, void *data);
extern s32 func_00152768(void);
extern s32 D_001CF5E0[4];
extern s32 func_00152FB8(void *, s32, s32, u8 *, u32, NextClient);
extern void *func_0014C1E8(u32 size);
extern void func_0014C228(void *slot);
extern ServerAddress D_001CD8D8;
extern AddressResult D_001CD8F0;
extern AddressCallback D_001CD928;
extern u32 func_00151FA8(const char *text);
extern s32 func_00150138(u32 address, s32 port, s32 status);
extern PingSlot D_001EA598[127];
extern u32 func_0014C6B0(void);
extern s32 func_0014BFD8(u32 *out, s32 client);
extern void func_0014C1D8(u32 time);
extern s32 func_0014AC48(s8 kind, void *connection, s32 target, s32 group, s32 id, s32 size, void *payload);
extern u32 func_0014C690(void);
extern DmePoll D_001CD930;
extern void (*D_001A1B94)(DisconnectEvent *);
extern void *D_001A1B98;
extern u8 D_001A1BCC;
extern DmeTime D_001CF5D8;
extern u32 D_001A1BAC;
extern s32 func_001532B0(DmeTime *timer);
extern s32 func_001532E0(DmeTime *timer, u32 *elapsed);
extern s32 func_0014EE08(s32 mode);
extern void func_0014ECD8(s32 client);
extern s32 func_0014FA30(void);
extern s32 func_0014FBB8(s32 notify);
extern s32 func_00151438(void);
extern s32 func_0014FE60(void);
extern void func_0014F870(DmeConnection *connection);
extern s32 func_0014FD50(void);
extern void func_0014A5E8(void);
extern void func_0014A648(void);
extern s32 func_00152DA0(void);
extern DmeConnection *func_0014F738(u32 slot);
extern s32 func_0014F6E8(void);
extern DmeTiming *D_001CD4D8[256];
extern void *func_0014F768(void);
extern void func_0014F9A8(DmeConnection *connection, s32 client);
extern ClientApi *D_001A1DE0;
extern KeyStore *D_001A1DDC;
extern void (*D_001A1B8C)(ConnectEvent *);
extern void *D_001A1B90;
extern MessageCallback D_001A1BA4;
extern void *D_001A1BA8;
extern s32 D_001A1BC4;
extern s32 D_001A1BC8;
extern u8 D_001CF558[128];
extern Probe D_001CD958[256];
extern s32 D_001A1BB8;
extern const char D_001B6EA8[];
extern s32 func_0014CEA8(DmeConnection *connection, s32 client);
extern s32 func_0014A788(char *version);
extern void func_00152820(u32 seed);
extern void func_0014B4E8(LanResponder callback);
extern s32 func_00152C88(u32 capacity, u32 channels, u32 kinds, ObserveMessage observe);
extern void func_00150FF0(void);
extern void *func_0014A440(void);
extern s32 func_001514F8(void);
extern s32 func_0014B0A0(VoiceConfig *config);
extern void func_00150010(s32 status);
extern void func_001500B8(s32 status);
extern void func_00150230(s32 client, s32 connected);
extern void func_00150338(s32 client, void *data, s32 size);
extern void func_00150440(u32 address, s32 port, void *data, s32 size);
extern void func_00150498(s32 client, s32 connected);
extern void func_001504F8(void *source, u8 kind, s32 first, s32 second, s32 flags, s32 size, void *data);
extern s32 func_00150410(void);
extern void func_0014FF80(s32 client, s32 event, s32 error);
extern s32 func_0014F9F0(DmeConnection *connection, const char *address);
extern void func_0014C390(DmeConnection *connection, s32 client, u32 address, s32 port);
extern void func_0014CE48(s32 index, DmeConnection *connection, s32 client, void *data, s32 size);
extern s32 func_0014C1C0(StatusCallback first, void *second);
extern u32 func_0014BD78(void);
extern s32 func_0014BEF8(s32 value);
extern s32 func_0014E8E0(ServerAddress *address);
extern s32 func_0014EAD0(DmeConnection *connection, s32 value);
extern s32 func_0014F780(s32 slot, DmeConnection *connection);
extern s32 func_0014F7B0(u32 slot, DmeConnection **out);
extern void func_0014F850(void *connection);
extern void func_0014D098(DmeConnection *connection, s32 client, u32 address, s32 connected);
extern void func_0014D6C0(DmeConnection *connection, s32 client, void *data, s32 size);
extern s32 func_0014D750(DmeReason *reason, s32 code);
extern void func_0014DA30(DmeConnection *connection, s32 connected, s32 client, s32 count, s32 code);
extern void func_0014DCE0(DmeConnection *connection);
extern s32 func_0014DE98(ConnectInfo *info, ConnectTarget *target, ConnectResult *result);
extern s32 func_0014E418(ConnectInfo *info, const ConnectTarget *target, ConnectResult *result);


/* localdecomp:start func_0014BDB0 */
/* Target -1 sends the local status to all connected peers except the sender. */
void func_0014BDB0(DmeConnection *connection, s32 target) {
    ClientStatus message;
    s32 result = 0;
    s32 index = connection->index;
    DmeClient *client;

    if (index == 256) {
        return;
    }
    client = connection->local;
    if (!client) {
        return;
    }
    message.client = func_0014FEF8(index);
    message.state = client->state;
    message.field02 = client->field0c;
    message.field03 = client->field10;
    message.joinOrder = client->joinOrder;
    message.field0c = connection->field440;
    if (D_001A1B70) {
        result = D_001A1B70->getStatus(&message.status);
    } else {
        message.status = 0;
    }
    if (result) {
        return;
    }
    if (target == -1) {
        for (target = 0; (u32)target < 256; target++) {
            client = func_0014F8E8(connection, target);
            if (client && client->connected && target != index) {
                func_0014CE08(connection, target, 22, sizeof(message), &message);
            }
        }
    } else {
        func_0014CE08(connection, target, 22, sizeof(message), &message);
    }
}
/* localdecomp:end func_0014BDB0 */

/* localdecomp:start func_0014BEF8 */
s32 func_0014BEF8(s32 value) {
    if ((u32)value < 5) {
        value++;
    }
    return value;
}
/* localdecomp:end func_0014BEF8 */

/* localdecomp:start func_0014BF08 */
s32 func_0014BF08(s32 first, s32 second) {
    D_001A1BB0 = first;
    D_001A1BB4 = second;
    return 0;
}
/* localdecomp:end func_0014BF08 */

/* localdecomp:start func_0014BF20 */
/* The fixed-size statistic uses sample 50 of the sorted copy. */
s32 func_0014BF20(u32 *out, s32 client) {
    DmeTiming *timing;
    u32 values[100];
    s32 i, j;

    if (!out) {
        return 23;
    }
    timing = func_0014F690(client);
    if (!timing) {
        return 22;
    }
    for (i = 0; i < 100; i++) {
        values[i] = timing->samples[i];
    }
    for (i = 99; i > 0; i--) {
        for (j = 0; j < i; j++) {
            if (values[j] > values[j + 1]) {
                u32 temp = values[j];

                values[j] = values[j + 1];
                values[j + 1] = temp;
            }
        }
    }
    *out = values[50];
    return 0;
}
/* localdecomp:end func_0014BF20 */

/* localdecomp:start func_0014BFD8 */
/* Sort only the populated prefix and select a rank of at least one. */
s32 func_0014BFD8(u32 *out, s32 client) {
    DmeTiming *timing;
    u32 values[100];
    s32 i, j;
    s32 rank;

    if (!out) {
        return 23;
    }
    timing = func_0014F690(client);
    if (!timing) {
        return 22;
    }
    for (i = 0; i < 100; i++) {
        values[i] = timing->samples[i];
    }
    for (i = timing->count - 1; i > 0; i--) {
        for (j = 0; j < i; j++) {
            if (values[j] > values[j + 1]) {
                u32 temp = values[j];

                values[j] = values[j + 1];
                values[j + 1] = temp;
            }
        }
    }
    rank = timing->count / 20;
    if (rank <= 0) {
        rank = 1;
    }
    *out = values[rank];
    return 0;
}
/* localdecomp:end func_0014BFD8 */

LINKER_REMNANT("asm/mp_core/remnants", func_0014C0C8);

/* localdecomp:start func_0014C0D0 */
s32 func_0014C0D0(DmeConnection *connection, s32 first, s32 second) {
    s32 result;

    if (!connection || !connection->transport) {
        if (D_001A1B74->configure(D_001A1BC0, first)) {
            return 37;
        }
    } else {
        result = func_0014F5D0(D_001A1B64->setFirst(connection->handle, first), 24);
        if (result) {
            return result;
        }
        result = func_0014F5D0(D_001A1B64->setSecond(connection->handle, second), 24);
        if (result) {
            return result;
        }
    }
    return 0;
}
/* localdecomp:end func_0014C0D0 */

LINKER_REMNANT("asm/mp_core/remnants", func_0014C190);

/* localdecomp:start func_0014C198 */
s32 func_0014C198(s32 *out, DmeConnection *connection) {
    if (!out) {
        return 23;
    }
    *out = 256;
    if (!connection) {
        return 23;
    }
    *out = connection->index;
    return 0;
}
/* localdecomp:end func_0014C198 */

/* localdecomp:start func_0014C1C0 */
s32 func_0014C1C0(StatusCallback first, void *second) {
    D_001A1B9C = first;
    D_001A1BA0 = second;
    return 0;
}
/* localdecomp:end func_0014C1C0 */

/* localdecomp:start func_0014C1D8 */
void func_0014C1D8(u32 time) {
    D_001A1B38->time = time;
}
/* localdecomp:end func_0014C1D8 */

/* localdecomp:start func_0014C1E8 */
void *func_0014C1E8(u32 size) {
    void *block = 0;

    if (func_00152150(&block, size)) {
        func_0011E718(D_001B6E38);
    }
    return block;
}
/* localdecomp:end func_0014C1E8 */

/* localdecomp:start func_0014C228 */
void func_0014C228(void *address) {
    void **slot = address;

    if (*slot) {
        func_001521C0(slot);
    }
}
/* localdecomp:end func_0014C228 */

/* localdecomp:start func_0014C258 */
s32 func_0014C258(DmeAllocate allocate, DmeFree release) {
    if (func_00152368(allocate, release)) {
        return 22;
    }
    return 0;
}
/* localdecomp:end func_0014C258 */

/* localdecomp:start func_0014C280 */
s32 func_0014C280(u8 *address, const char *text) {
    char buffer[16];
    char *part = buffer;
    char *dot;
    s32 i;

    if (text && address) {
        func_00120D28(buffer, text, sizeof(buffer));
        if (!func_00120884(buffer)) {
            return 23;
        }
        for (i = 0; i < 3; i++) {
            dot = func_00120EE8(part, D_001B6E58);
            if (!dot) {
                return 10;
            }
            *dot = 0;
            address[i] = func_00118F88(part);
            part = dot + 1;
        }
        address[3] = func_00118F88(part);
        return 0;
    }
    return 10;
}
/* localdecomp:end func_0014C280 */

/* localdecomp:start func_0014C340 */
s32 func_0014C340(char *dst, const u8 *address) {
    if (dst && address) {
        func_00120048(dst, D_001B6E60, address[0], address[1], address[2], address[3]);
        return 0;
    }
    return 10;
}
/* localdecomp:end func_0014C340 */

LINKER_REMNANT("asm/mp_core/remnants", func_0014C388);

/* localdecomp:start func_0014C390 */
/* Process a peer notification, then send the local hello and status if active. */
void func_0014C390(DmeConnection *connection, s32 client, u32 address, s32 port) {
    PeerHello hello;
    char text[16];
    DmeClientEvent event;
    DmeClient *peer = 0;
    s32 host = 256;
    DmeTiming *timing;
    s32 result;

    if ((u32)client >= 256 || !connection) {
        return;
    }
    result = func_0014F910(connection, client, &peer);
    if (result || !peer) {
        return;
    }
    if (peer->connected) {
        if (connection->state != 4) {
            func_0014BDB0(connection, client);
        }
        return;
    }
    if (connection->pending) {
        connection->pending--;
    }
    peer->address = address;
    peer->port = port;
    peer->connected = 1;

    peer = connection->local;
    if (!peer) {
        return;
    }
    if (peer->connected) {
        if (D_001A1B68 && D_001A1B68->isActive(connection)) {
            result = D_001A1B68->openClient(connection, client);
            if (result) {
                return;
            }
        }
        if (connection->state == 4) {
            peer = func_0014F8E8(connection, client);
            if (result || !peer) {
                return;
            }
            peer->state = 2;
            peer->field0c = 0;
            peer->field10 = 0;
            peer->joinOrder = 0;
            func_00152028(text, peer->address);
            func_0011D534(&event, 0, sizeof(event));
            event.connection = connection;
            event.address = text;
            event.state = peer->state;
            event.client = client;
            event.field10 = 0;
            event.user = connection->connectUser;
            connection->onConnect(&event);
            peer->notified = 1;
        }
    }

    if (connection->active == 1 && connection->state != 4) {
        hello.index = func_0014FEF8(connection->index);
        peer = func_0014F8E8(connection, hello.index);
        if (!peer) {
            return;
        }
        /* The four address bytes start at offset two in the hello. */
        __builtin_memcpy(&hello.address, &peer->address, sizeof(hello.address));
        hello.transport = connection->transport;
        func_00151E40(0, hello.key);
        func_0014CE08(connection, client, 16, sizeof(hello), &hello);
        func_0014BDB0(connection, client);
        if (D_001A1B70) {
            D_001A1B70->getHost(&host, connection);
        }
        if (!connection->transport && connection->index == host) {
            timing = func_0014F690(client);
            if (timing) {
                func_001532C8(&timing->timer);
            }
        }
    }
}
/* localdecomp:end func_0014C390 */

/* localdecomp:start func_0014C658 */
DmeClient *func_0014C658(DmeConnection *connection, s32 client) {
    DmeClient *peer = func_0014F8E8(connection, client);

    if (peer) {
        peer = func_0011D534(peer, 0, sizeof(*peer));
    }
    return peer;
}
/* localdecomp:end func_0014C658 */

/* localdecomp:start func_0014C690 */
u32 func_0014C690(void) {
    u32 time;

    func_00153250(&time);
    return time;
}
/* localdecomp:end func_0014C690 */

/* localdecomp:start func_0014C6B0 */
u32 func_0014C6B0(void) {
    return D_001A1B38->time;
}
/* localdecomp:end func_0014C6B0 */

/* localdecomp:start func_0014C6C0 */
/* Only the four registered connections are valid here. */
s32 func_0014C6C0(s32 *out, DmeConnection *connection) {
    u32 i;

    if (!out) {
        return 23;
    }
    if (connection) {
        for (i = 0; i < 4; i++) {
            if (connection == D_001CD4C8[i]) {
                *out = connection->active;
                return 0;
            }
        }
    }
    *out = 0;
    return 23;
}
/* localdecomp:end func_0014C6C0 */

/* localdecomp:start func_0014C728 */
s32 func_0014C728(s32 *out, DmeConnection *connection) {
    u32 i = 0;

    if (!out) {
        return 23;
    }
    *out = 0;
    if (!connection) {
        return 23;
    }
    for (; i < 256; i++) {
        if (connection->clients[i] && connection->clients[i]->connected) {
            (*out)++;
        }
    }
    return 0;
}
/* localdecomp:end func_0014C728 */

LINKER_REMNANT("asm/mp_core/remnants", func_0014C780);

/* localdecomp:start func_0014C788 */
void func_0014C788(DmeRecipients *targets, s32 client) {
    if ((u32)client < 256) {
        if (client < targets->first) {
            targets->first = client;
        }
        if (client > targets->last) {
            targets->last = client;
        }
        targets->bits[client >> 3] |= 1 << (client & 7);
    }
}
/* localdecomp:end func_0014C788 */

/* localdecomp:start func_0014C7D8 */
/* FAKEMATCH: asm body: whole function (admin-approved last resort for PAL 100%). The C version
 * under #if 0 is at 25 diffs: retail copies target and data to other registers and tests
 * target against -1 held in a register (addiu -1; xor; movz); this C gives nor + movn into a
 * 0xFFFE register, a shorter sequence. Ternaries, a switch, u16/u32 forms and local copies
 * give the same.
 * Retail's instructions, with symbol names. */
#if 0 /* C version (25 diffs) */
typedef struct {
    u8 pad00[0x30];
    s32 (*send)(void *, s32, s32, void *, u16);
} ServerSendApi;
extern const char D_001B6E70[];
s32 func_0014C7D8(s8 kind, DmeConnection *connection, s32 target, s32 size, void *data) {
    s32 result;

    if (target == -1) {
        target = 0xFFFE;
    }
    result = ((ServerSendApi *)D_001A1B64)->send(connection->handle, target, kind, data, (u16)size);
    if (result) {
        func_0011E718(D_001B6E70, result);
        return 13;
    }
    return 0;
}
#endif
#if !defined(M2CTX) && !defined(PERMUTER)
__asm__(
    ".text\n"
    ".align 3\n"
    ".globl func_0014C7D8\n"
    ".ent func_0014C7D8\n"
    "func_0014C7D8:\n"
    ".set noreorder\n"
    ".set noat\n"
    "	addiu $sp, $sp, -0x10\n"
    "	lui $2, %hi(D_1A1B64)\n"
    "	sd $31, 0x0($sp)\n"
    "	daddu $9, $6, $0\n"
    "	lw $10, %lo(D_1A1B64)($2)\n"
    "	ori $2, $0, 0xFFFE\n"
    "	addiu $3, $0, -0x1\n"
    "	sll $6, $4, 24\n"
    "	xor $3, $9, $3\n"
    "	lw $4, 0x44C($5)\n"
    "	movz $9, $2, $3\n"
    "	daddu $3, $8, $0\n"
    "	lw $2, 0x30($10)\n"
    "	daddu $5, $9, $0\n"
    "	andi $8, $7, 0xFFFF\n"
    "	daddu $7, $3, $0\n"
    "	jalr $2\n"
    "	sra $6, $6, 24\n"
    "	daddu $5, $2, $0\n"
    "	beqz $5, .L0014C840\n"
    "	ld $31, 0x0($sp)\n"
    "	lui $4, %hi(D_001B6E70)\n"
    "	jal func_0011E718\n"
    "	addiu $4, $4, %lo(D_001B6E70)\n"
    "	addiu $2, $0, 0xD\n"
    "	ld $31, 0x0($sp)\n"
    ".L0014C840:\n"
    "	jr $31\n"
    "	addiu $sp, $sp, 0x10\n"
    ".set at\n"
    ".set reorder\n"
    ".end func_0014C7D8\n"
);
#endif
/* localdecomp:end func_0014C7D8 */

/* localdecomp:start func_0014C848 */
/* Send a single datagram to an explicit address. */
s32 func_0014C848(s8 kind, u32 address, s32 group, s32 id, s32 size, void *data) {
    s32 result;

    if (!D_001A1BBC) {
        result = func_0014D578();
        if (result) {
            return result;
        }
    }
    if ((u32)group >= 6) {
        return 23;
    }
    if ((u32)id >= 256) {
        return 23;
    }
    if (size <= 0) {
        return 23;
    }
    if (size >= 511) {
        return 31;
    }
    if (!data) {
        return 23;
    }
    if (!address) {
        return 23;
    }
    D_001CCDA8.group = group;
    D_001CCDA8.id = id;
    func_0011D380(D_001CCDA8.payload, data, size);
    result = D_001A1B74->sendAddress(D_001A1BC0, address, D_001A1B38->port,
                                     &D_001CCDA8, size + 2);
    if (result) {
        return 37;
    }
    return 0;
}
/* localdecomp:end func_0014C848 */

/* localdecomp:start func_0014C950 */
/* The all-ones destination selects the server address. */
s32 func_0014C950(s8 kind, DmeConnection *connection, s32 target, s32 group, s32 id, s32 size, void *data) {
    u8 flags = 0;
    s32 status;
    s32 result;

    if ((u32)group >= 6) {
        return 23;
    }
    if ((u32)id >= 256) {
        return 23;
    }
    if (size <= 0) {
        return 23;
    }
    if (size >= 511) {
        return 31;
    }
    if (!data) {
        return 23;
    }

    status = func_0014FF20(kind, &flags);
    if (status) {
        return status;
    }
    D_001CCFA8.group = group;
    D_001CCFA8.id = id;
    func_0011D380(D_001CCFA8.payload, data, size);
    if (target == 0xffff) {
        u32 address = func_0014F9D8(connection);

        result = D_001A1B74->sendAddress(D_001A1BC0, address, (u16)D_001A1B38->port,
                                         &D_001CCFA8, (u16)(size + 2));
        if (result) {
            return 37;
        }
    } else if (target != connection->index) {
        result = D_001A1B74->send(D_001A1BC0, target, flags, &D_001CCFA8, size + 2);
        if (result) {
            return 37;
        }
    }
    return status;
}
/* localdecomp:end func_0014C950 */

/* localdecomp:start func_0014CAB8 */
/* The server transport relays to a client or to the rest of the room. */
s32 func_0014CAB8(s8 kind, DmeConnection *connection, s32 target, s32 group, s32 id, s32 size, void *data) {
    if ((u32)group >= 6) {
        return 23;
    }
    if ((u32)id >= 256) {
        return 23;
    }
    if (size <= 0) {
        return 23;
    }
    if (size >= 511) {
        return 31;
    }
    if (!data) {
        return 23;
    }
    if (target == connection->index) {
        return 0;
    }

    D_001CD1A8.group = group;
    D_001CD1A8.id = id;
    func_0011D380(D_001CD1A8.payload, data, size);
    return func_0014C7D8(kind, connection, target, size + 2, &D_001CD1A8);
}
/* localdecomp:end func_0014CAB8 */

/* localdecomp:start func_0014CB98 */
/* A fragment carries a 20-byte header and at most 490 payload bytes. */
s32 func_0014CB98(s8 kind, DmeConnection *connection, s32 target, s32 group, s32 id, s32 size, void *data) {
    Fragment fragment;
    u8 buffer[512];
    s32 offset = 0;
    s32 length = 0;
    s32 sendGroup, sendId;
    s8 sendKind;
    s32 count;
    s32 i;
    s32 result;

    if ((u32)group >= 6) {
        return 23;
    }
    if ((u32)id >= 256) {
        return 23;
    }
    if (size <= 0) {
        return 23;
    }
    if (!data) {
        return 23;
    }
    if (!connection) {
        return 23;
    }
    if (connection->state == 4) {
        return 15;
    }

    if (size >= 511) {
        if (target == 0xffff) {
            return 31;
        }
        count = (size + 489u) / 490u;
        sendKind = kind | 0x50;
        sendGroup = 0;
        sendId = 2;
        fragment.tag = func_00152768();
    } else {
        length = size;
        offset = size;
        sendKind = kind;
        sendGroup = group;
        sendId = id;
        count = 1;
        func_0011D380(buffer, data, size);
    }

    for (i = 0; i < count; i++) {
        if (length != size) {
            s32 bytes = size - offset;

            if (bytes > 490) {
                bytes = 490;
            }
            fragment.group = group;
            fragment.id = id;
            fragment.total = size;
            fragment.count = count;
            fragment.index = i;
            fragment.length = bytes;
            fragment.offset = offset;
            length = sizeof(Fragment) + bytes;
            __builtin_memcpy(buffer, &fragment, sizeof(fragment));
            func_0011D380(buffer + sizeof(Fragment), (u8 *)data + offset, bytes);
            offset += bytes;
        }
        if (!connection || !connection->transport) {
            result = func_0014C950(sendKind, connection, target, sendGroup, sendId, length, buffer);
            if (result) {
                return result;
            }
        } else {
            result = func_0014CAB8(sendKind, connection, target, sendGroup, sendId, length, buffer);
            if (result) {
                return result;
            }
        }
    }
    return 0;
}
/* localdecomp:end func_0014CB98 */

/* localdecomp:start func_0014CDD0 */
s32 func_0014CDD0(s8 kind, DmeConnection *connection, s32 target, s32 id, s32 size, void *data) {
    return func_0014CB98(kind, connection, target, 2, id, size, data);
}
/* localdecomp:end func_0014CDD0 */

/* localdecomp:start func_0014CE08 */
s32 func_0014CE08(DmeConnection *connection, s32 target, s32 id, s32 size, void *data) {
    return func_0014CB98(0x50, connection, target, 0, id, size, data);
}
/* localdecomp:end func_0014CE08 */

/* localdecomp:start func_0014CE48 */
/* Record the dispatcher result for the source transport. */
void func_0014CE48(s32 index, DmeConnection *connection, s32 client, void *data, s32 size) {
    s32 result = func_00152FB8(connection, index, client, data, size, 0);

    if (!connection) {
        D_001CF5E0[0] = result;
    } else {
        D_001CF5E0[connection->transport] = result;
    }
}
/* localdecomp:end func_0014CE48 */

/* localdecomp:start func_0014CEA8 */
s32 func_0014CEA8(DmeConnection *connection, s32 client) {
    char address[16];
    DmeClientEvent event;
    DmeClient *peer;

    if ((u32)client >= 256) {
        return 23;
    }
    if (!connection) {
        return 23;
    }
    peer = func_0014F8E8(connection, client);
    if (!peer) {
        if (connection->pending) {
            connection->pending--;
        }
        peer = connection->local;
        if (!peer) {
            return 23;
        }
        if (peer->state == DME_CLIENT_STATE_3) {
            D_001A1B70->update(connection, 0, 0, 0);
        }
        return 0;
    }
    if (peer->connected) {
        if (D_001A1B70) {
            D_001A1B70->removeClient(connection, client);
        }
        peer = connection->local;
        if (!peer) {
            return 23;
        }
        if (peer->connected) {
            if (D_001A1B68 && D_001A1B68->isActive(connection)) {
                D_001A1B68->closeClient(connection, client);
            }
            if (connection->onDisconnect) {
                peer = func_0014F8E8(connection, client);
                if (!connection) {
                    return 23;
                }
                func_00152028(address, peer->address);
                func_0011D534(&event, 0, sizeof(event));
                event.connection = connection;
                event.client = client;
                event.address = address;
                event.state = peer->state;
                event.user = connection->disconnectUser;
                connection->onDisconnect(&event);
            }
        }
        func_0014C658(connection, client);
        if (peer->state == DME_CLIENT_STATE_3) {
            D_001A1B70->update(connection, 0, 0, 0);
            return 0;
        } else {
            return 0;
        }
    }
    if (connection->pending) {
        connection->pending--;
    }
    if (peer->state == DME_CLIENT_STATE_3) {
        D_001A1B70->update(connection, 0, 0, 0);
    }
    return 0;
}
/* localdecomp:end func_0014CEA8 */

/* localdecomp:start func_0014D098 */
void func_0014D098(DmeConnection *connection, s32 client, u32 address, s32 connected) {
    if (!address) {
        return;
    }
    if (connected) {
        connection->pending++;
        func_0014C390(connection, client, address,
                      D_001A1B38->peerPort ? D_001A1B38->peerPort : D_001A1B38->port);
    } else {
        func_0014CEA8(connection, client);
    }
}
/* localdecomp:end func_0014D098 */

/* localdecomp:start func_0014D0F8 */
s32 func_0014D0F8(DmeConfig *config, DmeInitResult *result) {
    DmeTime timer;
    s32 status;
    s32 i;

    if (!result) {
        return 23;
    }
    if (config->address == -1) {
        return 23;
    }
    func_001532B0(&timer);
    func_00152820(timer.seconds);
    status = INIT_FAILED;
    result->status = status;
    result->version = 1;
    func_0014A788(result->library);
    if (!config) {
        result->status = INIT_INVALID;
        return 23;
    }
    if (config->version != 1) {
        result->status = INIT_VERSION;
        return 23;
    }
    func_0011D534(D_001CD4C8, 0, sizeof(D_001CD4C8));
    func_0011D534(D_001CD4D8, 0, sizeof(D_001CD4D8));
    D_001A1B38->application = config->address;
    D_001A1B38->profile = config->profile;
    func_0014B4E8(config->responder);
    func_0014C1D8(0);
    if (func_00152C88(1536, 256, 6, 0)) {
        return 30;
    }
    for (i = 126; i >= 0; i--) {
        D_001EA598[i].callback = 0;
    }
    if (D_001A1B70) {
        D_001A1B70->fieldd0 = 0;
        D_001A1B70->fieldd4 = 1;
        D_001A1B70->fieldcc = 0;
        D_001A1B70->fieldd8 = 0;
        D_001A1B70->fielddc = 0;
        func_0011D534(D_001A1B70->objects, 0, sizeof(D_001A1B70->objects));
        D_001A1B70->objectState.field110 = 0;
        func_0011D534(D_001A1B70->first, 0, sizeof(D_001A1B70->first));
        func_0011D534(D_001A1B70->second, 0, sizeof(D_001A1B70->second));
        func_0011D534(D_001A1B70->third, 0, sizeof(D_001A1B70->third));
    }
    func_00150FF0();
    func_0014A440();
    status = func_001514F8();
    if (status) {
        return status;
    }
    func_0011D534(D_001CF558, 0, sizeof(D_001CF558));
    func_0011D534(D_001A1DDC->key, 0, sizeof(D_001A1DDC->key));
    D_001A1BC8 = 0;
    if (config->name && *(u32 *)config->name) {
        if (D_001A1DE0 && config->alias && *(u32 *)config->alias) {
            func_0011D380(D_001CF558, config->name, sizeof(D_001CF558));
            func_0011D380(D_001A1DDC->key, config->alias, sizeof(D_001A1DDC->key));
            D_001A1BC8 = 1;
        } else {
            result->status = INIT_FAILED;
            return 18;
        }
    }
    if (D_001A1B64) {
        status = D_001A1B64->initialize(config->name);
        if (status) {
            func_0011E718(D_001B6EA8, status);
            result->status = INIT_FAILED;
            return 18;
        }
    }
    func_0011D534(&D_001CD4B0, 0, sizeof(D_001CD4B0));
    D_001A1B38->port = config->port;
    D_001CD4B0[1].port = D_001A1B38->port;
    result->status = INIT_SUCCESS;
    D_001CD4B0[0].port = D_001A1B38->port;
    D_001CD4B0[1].type = ADDRESS_EXTERNAL;
    D_001CD4B0[0].type = ADDRESS_LOCAL;
    func_0011D534(&D_001CD8F0, 0, sizeof(D_001CD8F0));
    func_0011D534(D_001CD958, 0, sizeof(D_001CD958));
    D_001A1BB8 = 0;
    if (D_001A1B68) {
        status = D_001A1B68->initialize();
        if (status) {
            return status;
        }
    }
    D_001A1BA4 = config->callback;
    D_001A1BA8 = config->user;
    D_001A1B38->field60 = config->field60;
    D_001A1BC4 = config->field64;
    return 0;
}
/* localdecomp:end func_0014D0F8 */

LINKER_REMNANT("asm/mp_core/remnants", func_0014D570);

/* localdecomp:start func_0014D578 */
s32 func_0014D578(void) {
    PeerParams params;

    if (!D_001A1BBC) {
        params.port = D_001A1B38->port;
        params.channels = 8;
        params.packetSize = 512;
        params.first = D_001A1BB0;
        params.second = D_001A1BB4;
        params.timeout = 30;
        params.field18 = D_001A1B38->field60;
        params.field1c = D_001A1BC4;
        params.onClose = func_00150010;
        params.onStatus = func_001500B8;
        params.onClient = func_00150230;
        params.onMessage = func_00150338;
        params.onAddress = func_00150440;
        params.onUpdate = func_00150498;
        if (D_001A1BC8) {
            params.key = D_001CF558;
        } else {
            params.key = 0;
        }
        if (D_001A1B74->initialize(&params, &D_001A1BC0)) {
            D_001A1B74->shutdown(D_001A1BC0);
            D_001A1BC0 = 0;
            return 37;
        }
        D_001A1BBC = 1;
    }
    return 0;
}
/* localdecomp:end func_0014D578 */

/* localdecomp:start func_0014D6C0 */
void func_0014D6C0(DmeConnection *connection, s32 client, void *data, s32 size) {
    if (size) {
        D_001A1B38->address = 0;
        D_001A1B38->peerPort = 0;
        func_0014CE48(func_00150410(), connection, client, data, size);
    }
}
/* localdecomp:end func_0014D6C0 */

/* localdecomp:start func_0014D750 */
s32 func_0014D750(DmeReason *reason, s32 code) {
    if (!reason) {
        return 23;
    }
    switch (code) {
    case 0: *reason = DME_REASON_SUCCESS; break;
    case 2: *reason = 2; break;
    case 3: *reason = 3; break;
    case 4: *reason = 4; break;
    case 5: *reason = 5; break;
    case 6: *reason = 6; break;
    case 7: *reason = 7; break;
    case 8: *reason = 8; break;
    case 9: *reason = 9; break;
    case 1: *reason = DME_REASON_UNKNOWN; break;
    default: return 23;
    }
    return 0;
}
/* localdecomp:end func_0014D750 */

/* localdecomp:start func_0014D830 */
void func_0014D830(DmeConnection *connection, s32 client, s32 connected, s32 event, s32 lost) {
    ConnectEvent reply;
    DmeClient *peer = 0;
    DmeClient *local;
    s32 status;

    if (!connection || connection->active == DME_LINK_READY) {
        return;
    }
    if (connected) {
        if ((u32)client >= 256) {
            return;
        }
        status = func_0014F910(connection, client, &peer);
        if (status || !peer) {
            return;
        }
        local = peer;
        connection->pending = event - 1;
        connection->index = client;
        connection->active = DME_LINK_READY;
        connection->local = local;
        local->state = DME_CLIENT_CONNECTED;
        local->field0c = 0;
        local->field10 = 0;
        local->connected = 1;
        if (D_001A1DE0) {
            D_001A1DE0->setClient(-1, client);
        }
        if (D_001A1B68 && D_001A1B68->isActive(connection)) {
            status = D_001A1B68->connect(connection, client);
            if (status) {
                return;
            }
        }
        if (D_001A1B74->getAddress(D_001A1BC0, 1, &peer->address, &peer->port)) {
            return;
        }
    } else {
        status = 3;
        connection->index = 256;
        connection->local = 0;
        connection->active = DME_LINK_CLOSED;
        if (D_001A1B68 && D_001A1B68->isActive(connection)) {
            D_001A1B68->disconnect(connection);
        }
    }
    if (D_001A1B8C) {
        func_0011D534(&reply, 0, sizeof(reply));
        reply.connection = connection;
        reply.state = connection->active;
        reply.reason = lost;
        reply.status = status;
        reply.user = D_001A1B90;
        D_001A1B8C(&reply);
        D_001A1B8C = 0;
        D_001A1B90 = 0;
    }
}
/* localdecomp:end func_0014D830 */

/* localdecomp:start func_0014DA30 */
void func_0014DA30(DmeConnection *connection, s32 connected, s32 client, s32 count, s32 code) {
    ConnectEvent reply;
    DmeReason reason = DME_REASON_SUCCESS;
    s32 status;

    if (connected) {
        if (connection && client < connection->capacity) {
            DmeClient *peer = 0;

            func_0014F910(connection, client, &peer);
            if (!peer) {
                return;
            }
            if (D_001A1B68 && D_001A1B68->isActive(connection)) {
                if (D_001A1B68->connect(connection, client)) {
                    return;
                }
            }
            reason = DME_REASON_SUCCESS;
            connection->index = client;
            connection->pending = count - 1;
            connection->active = DME_LINK_READY;
            connection->local = peer;
            peer->state = DME_CLIENT_CONNECTED;
            peer->field0c = 0;
            peer->field10 = 0;
            status = 0;
            if (func_0014BD78() == func_0014BD10()) {
                D_001A1B64->getAddress(connection->handle, &D_001CD4B0[0].address);
            }
            peer->address = func_0014BD78();
            peer->port = D_001A1B38->port;
            peer->connected = 1;
            if (connection->state == DME_TARGET_SERVER_4) {
                func_0014EAD0(connection, 1);
            }
        } else {
            if (D_001A1B68 && D_001A1B68->isActive(connection)) {
                D_001A1B68->disconnect(connection);
            }
            if (connection) {
                connection->active = DME_LINK_CLOSED;
                connection->index = 256;
                connection->local = 0;
            }
            reason = DME_REASON_UNKNOWN;
            status = client >= connection->capacity ? 28 : 3;
        }
    } else {
        if (D_001A1B68 && D_001A1B68->isActive(connection)) {
            D_001A1B68->disconnect(connection);
        }
        if (connection) {
            connection->active = DME_LINK_CLOSED;
        }
        status = 3;
        if (func_0014D750(&reason, code)) {
            reason = DME_REASON_UNKNOWN;
        }
    }
    if (D_001A1B8C) {
        func_0011D534(&reply, 0, sizeof(reply));
        reply.connection = connection;
        if (connection) {
            reply.state = connection->active;
        } else {
            reply.state = 3;
        }
        reply.reason = reason;
        reply.status = status;
        reply.user = D_001A1B90;
        D_001A1B8C(&reply);
        D_001A1B8C = 0;
        D_001A1B90 = 0;
    }
}
/* localdecomp:end func_0014DA30 */

/* localdecomp:start func_0014DCE0 */
void func_0014DCE0(DmeConnection *connection) {
    DisconnectEvent event;
    s32 reason = 1;

    if (D_001A1B94) {
        func_0011D534(&event, 0, sizeof(event));
        event.connection = connection;
        event.field04 = connection->active;
        event.field08 = reason;
        event.field0c = 0;
        event.user = D_001A1B98;
        D_001A1B94(&event);
    }
}
/* localdecomp:end func_0014DCE0 */

/* localdecomp:start func_0014DD58 */
s32 func_0014DD58(ConnectInfo *info) {
    if (!info) {
        return 23;
    }
    func_0011D534(info, 0, sizeof(*info));
    info->capacity = 256;
    info->target.type = 0;
    info->port = D_001A1B38->port + 1;
    info->onReady = 0;
    info->onClose = 0;
    info->onConnect = 0;
    info->onDisconnect = 0;
    info->onStatus = 0;
    info->statusUser = 0;
    func_0014B0A0(&info->voice);
    info->version = 1;
    return 0;
}
/* localdecomp:end func_0014DD58 */

/* localdecomp:start func_0014DDD8 */
s32 func_0014DDD8(void *ptr, void *out) {
    ConnectInfo *info = ptr;
    ConnectResult *result = out;
    ConnectTarget *target;

    if (!result) {
        return 23;
    }
    result->status = 3;
    result->version = 1;
    if (!info) {
        result->status = 23;
        return 23;
    }
    if (!info->version) {
        result->status = 38;
        return 38;
    }
    target = &info->target;
    if (target->type == 1 || target->type == 3 || target->type == 4) {
        result->status = func_0014DE98(info, target, result);
    } else if (target->type == 2) {
        result->status = func_0014E418(info, target, result);
    } else {
        result->status = 23;
    }
    return result->status;
}
/* localdecomp:end func_0014DDD8 */

/* localdecomp:start func_0014DE98 */
s32 func_0014DE98(ConnectInfo *info, ConnectTarget *target, ConnectResult *result) {
    ServerParams params;
    DmeTime timer;
    u8 payload[256];
    void *handle;
    u32 elapsed = 0;
    u16 size = 0;
    u8 *data = 0;
    DmeConnection *connection;
    s32 slot;
    s32 saved;
    s32 openStatus = 1;

    if (!result) {
        return 23;
    }
    result->version = 1;
    result->status = 3;
    result->connection = 0;
    if (!info) {
        result->status = 23;
        return 23;
    }
    if (!target) {
        result->status = 23;
        return 23;
    }
    if (!info->version) {
        result->status = 38;
        return 38;
    }
    if (info->capacity <= 0 ||
        (target->type != DME_TARGET_SERVER && target->type != DME_TARGET_HOST && target->type != DME_TARGET_SERVER_4)) {
        result->status = 23;
        return 23;
    }
    if (target->addresses.server[1].type == 3) {
        func_0014E8E0(&target->addresses.server[1]);
    }
    D_001A1B8C = info->onReady;
    D_001A1B90 = info->readyUser;
    D_001A1B94 = info->onClose;
    D_001A1B98 = info->closeUser;
    if (target->text[0].bytes[0] && target->text[1].bytes[0]) {
        func_0011D534(payload, 0, sizeof(payload));
        data = payload;
        __builtin_memcpy(data, &target->text[0], sizeof(SessionText));
        data += sizeof(SessionText);
        __builtin_memcpy(data, &target->text[1], sizeof(SessionText));
        data += sizeof(SessionText);
        size = data - payload;
        data = payload;
    }
    D_001A1B64->defaults(&params);
    if (target->type == DME_TARGET_SERVER || target->type == DME_TARGET_SERVER_4) {
        params.mode = 0;
    } else if (target->type == DME_TARGET_HOST) {
        params.mode = 1;
        params.localPort = info->port;
    } else {
        result->status = 23;
        return 23;
    }
    params.address = func_00151FA8(target->addresses.server[0].address);
    params.port = target->addresses.server[0].port;
    params.slot = (u16)target->slot;
    params.key = &target->key;
    params.timeout = 15000;
    params.first = D_001A1BB0;
    params.second = D_001A1BB4;
    params.payload = data;
    params.size = size;
    params.onReady = func_0014DA30;
    params.onClose = func_0014DCE0;
    params.onClient = func_0014D098;
    params.onMessage = func_0014D6C0;
    params.onEvent = func_001504F8;

    connection = func_0014F768();
    if (!connection) {
        return 22;
    }
    params.connection = connection;
    openStatus = D_001A1B64->open(&handle, &params);
    if (openStatus) {
        D_001A1B64->disconnect(handle);
        if (D_001A1B8C) {
            ConnectEvent event;

            func_0011D534(&event, 0, sizeof(event));
            event.connection = 0;
            event.state = 3;
            event.reason = 1;
            event.status = 3;
            event.user = D_001A1B90;
            D_001A1B8C(&event);
        }
        result->status = func_0014F5D0(openStatus, 3);
        if (result->status) {
            return result->status;
        }
    }
    slot = func_0014BEF8((s32)(unsigned long)handle);
    result->connection = connection;
    connection->transport = slot;
    connection->handle = handle;
    result->status = func_0014F780(slot, connection);
    if (result->status) {
        func_0014F850(connection);
    } else if (info->voice.enabled) {
        result->status = D_001A1B68->open(slot, info->capacity, &info->voice);
    }
    if (result->status || !connection) {
        D_001A1B64->disconnect(handle);
        if (D_001A1B8C) {
            ConnectEvent event;

            func_0011D534(&event, 0, sizeof(event));
            event.connection = 0;
            event.state = 3;
            event.reason = 1;
            event.status = 3;
            event.user = D_001A1B90;
            D_001A1B8C(&event);
        }
        return result->status;
    }
    if (D_001A1B70) {
        D_001A1B70->setClient(connection, 256);
    }
    connection->index = 256;
    connection->slot = target->slot;
    connection->onConnect = info->onConnect;
    connection->connectUser = info->connectUser;
    connection->capacity = info->capacity;
    connection->onDisconnect = info->onDisconnect;
    connection->disconnectUser = info->disconnectUser;
    connection->field440 = info->field120;
    connection->state = target->type;
    connection->local = 0;
    connection->active = DME_LINK_PENDING;
    saved = func_0014F9F0(connection, target->addresses.server[0].address);
    result->status = saved;
    if (saved) {
        connection->active = DME_LINK_CLOSED;
        return saved;
    }
    if (!D_001A1B8C) {
        func_001532B0(&timer);
        while (connection->active == DME_LINK_PENDING) {
            s32 poll = D_001A1B64->poll(handle, 1);
            if (poll) {
                connection->active = DME_LINK_CLOSED;
                result->status = func_0014F5D0(poll, 3);
                if (result->status) {
                    return result->status;
                }
            }
            func_001532E0(&timer, &elapsed);
            if (elapsed > 30000) {
                connection->active = DME_LINK_CLOSED;
                result->status = 3;
                return 3;
            }
        }
        if (connection->active != DME_LINK_READY) {
            connection->active = DME_LINK_CLOSED;
            result->status = 3;
            return 3;
        }
    }
    result->status = 0;
    return 0;
}
/* localdecomp:end func_0014DE98 */

/* localdecomp:start func_0014E418 */
s32 func_0014E418(ConnectInfo *info, const ConnectTarget *target, ConnectResult *result) {
    PeerRequest request;
    DmeConnection *connection = 0;
    s32 status;
    u32 i;
    const PeerAddress *entry;
    u32 deadline;

    if (!result) {
        return 23;
    }
    result->status = 3;
    result->version = 1;
    if (!info || !target) {
        result->status = 23;
        return 23;
    }
    if (!info->version) {
        result->status = 38;
        return 38;
    }
    if (info->capacity <= 0 || target->type != DME_TARGET_PEER) {
        result->status = 23;
        return 23;
    }
    result->status = func_0014F7B0(0, &connection);
    if (result->status || !connection) {
        return result->status;
    }
    if (D_001A1B70) {
        D_001A1B70->setClient(connection, 256);
    }
    connection->slot = 1;
    connection->capacity = info->capacity;
    connection->index = 256;
    connection->local = 0;
    connection->field440 = info->field120;
    connection->state = target->type;
    D_001A1B8C = info->onReady;
    D_001A1B90 = info->readyUser;
    D_001A1B94 = info->onClose;
    D_001A1B98 = info->closeUser;
    result->connection = connection;
    connection->onConnect = info->onConnect;
    connection->connectUser = info->connectUser;
    connection->onDisconnect = info->onDisconnect;
    connection->disconnectUser = info->disconnectUser;

    status = func_0014C1C0(info->onStatus, info->statusUser);
    if (!status && !D_001A1BBC) {
        status = func_0014D578();
    }
    if (D_001A1B74->setCapacity(D_001A1BC0, connection->capacity)) {
        return 37;
    }
    if (!status && info->voice.enabled == 1) {
        status = D_001A1B68->open(0, info->capacity, &info->voice);
    }
    if (status) {
        if (D_001A1B68) {
            D_001A1B68->disconnect(connection);
        }
        connection->active = DME_LINK_CLOSED;
        if (D_001A1B8C) {
            ConnectEvent event;

            func_0011D534(&event, 0, sizeof(event));
            event.connection = 0;
            event.state = 3;
            event.reason = 1;
            event.status = 3;
            event.user = D_001A1B90;
            D_001A1B8C(&event);
        }
        result->status = status;
        if (status) {
            return status;
        }
    }
    connection->active = DME_LINK_PENDING;
    func_0011D534(&request, 0, sizeof(request));
    request.key = info->target.key;
    for (i = 0, entry = target->addresses.peer; i < 2; i++, entry++) {
        u32 address = func_00151FA8(entry->address);

        if (entry->type == 2) {
            request.address = address;
            request.port = entry->port;
        }
        if (entry->type == 1) {
            request.localAddress = address;
            request.localPort = entry->port;
        }
    }
    if (!request.port) {
        request.port = D_001A1B38->port;
    }
    if (!request.localPort) {
        request.localPort = D_001A1B38->port;
    }
    if (D_001A1B74->connect(D_001A1BC0, &request, func_0014FF80)) {
        return 37;
    }
    if (!info->onReady) {
        deadline = func_0014C690() + 30000;
        while (connection->active == DME_LINK_PENDING) {
            if (func_0014C690() > deadline) {
                result->status = 14;
                connection->active = DME_LINK_IDLE;
                return 14;
            }
            func_0014F0A8();
        }
        if (connection->index == 256 || connection->active == DME_LINK_CLOSED) {
            result->status = 3;
            return 3;
        }
    }
    result->status = 0;
    return 0;
}
/* localdecomp:end func_0014E418 */

LINKER_REMNANT("asm/mp_core/remnants", func_0014E8D8);

/* localdecomp:start func_0014E8E0 */
s32 func_0014E8E0(ServerAddress *address) {
    if (!address) {
        return 23;
    }
    func_0011D380(&D_001CD8D8, address, sizeof(*address));
    return 0;
}
/* localdecomp:end func_0014E8E0 */

/* localdecomp:start func_0014E918 */
s32 func_0014E918(void *ptr) {
    AddressOptions *options = ptr;

    if (!options) {
        return 23;
    }
    func_0011D534(options, 0, sizeof(*options));
    options->version = 1;
    return 0;
}
/* localdecomp:end func_0014E918 */

/* localdecomp:start func_0014E958 */
s32 func_0014E958(void *args, void *out) {
    AddressOptions *options = args;
    AddressResult *result = out;
    PeerEndpoint endpoint;
    s32 status;

    if (!result) {
        return 23;
    }
    result->status = 30;
    result->version = 1;
    if (!options) {
        result->status = 23;
        return 23;
    }
    if (!options->version) {
        result->status = 38;
        return 38;
    }
    if (!options->callback) {
        result->status = 23;
        return 23;
    }
    if (D_001A1BBC && D_001CD8F0.version && !D_001CD8F0.status) {
        options->callback(&D_001CD8F0);
        goto done;
    }
    if (!D_001A1BBC) {
        status = func_0014D578();
        result->status = status;
        if (status) {
            return status;
        }
    }
    if (options->address.type == 3) {
        func_0014E8E0(&options->address);
    }
    if (D_001CD8D8.type != 3) {
        result->status = 23;
        return 23;
    }
    D_001CD928 = options->callback;
    endpoint.address = func_00151FA8(D_001CD8D8.address);
    endpoint.port = D_001CD8D8.port;
    if (D_001A1B74->resolve(D_001A1BC0, &endpoint, func_00150138)) {
        result->status = 37;
        return 37;
    }
done:
    result->status = 0;
    return 0;
}
/* localdecomp:end func_0014E958 */

LINKER_REMNANT("asm/mp_core/remnants", func_0014EAC8);

/* localdecomp:start func_0014EAD0 */
s32 func_0014EAD0(DmeConnection *connection, s32 value) {
    s32 status;

    if (connection && connection->transport) {
        status = func_0014F5D0(D_001A1B64->configure(connection->handle, value), 24);
        if (status) {
            return status;
        }
    } else {
        if (D_001A1B74->setValue(D_001A1BC0, value)) {
            return 37;
        }
    }
    return 0;
}
/* localdecomp:end func_0014EAD0 */

/* localdecomp:start func_0014EB50 */
s32 func_0014EB50(void) {
    s32 i;

    for (i = 0; i < 127; i++) {
        if (!D_001EA598[i].callback) {
            return i;
        }
    }
    return 127;
}
/* localdecomp:end func_0014EB50 */

/* localdecomp:start func_0014EB98 */
void func_0014EB98(s32 status, char *address, u32 sample, u32 time,
                   DmeConnection *connection, s32 client) {
    u32 elapsed;
    s32 index;
    DmeTiming *timing;
    s32 host;
    u32 threshold;

    if (!D_001A1B70 || connection != D_001A1B70->connection ||
        client >= connection->capacity || status != 0) {
        return;
    }

    host = 256;
    timing = func_0014F690(client);
    if (!timing) {
        return;
    }
    elapsed = sample / 2;
    index = timing->next;
    timing->samples[index++] = elapsed;
    if (timing->count < 100) {
        timing->count++;
    }
    D_001A1B70->getHost(&host, connection);
    if (client == host && time) {
        /* The original samples the clock even though it discards the value. */
        func_0014C6B0();
        func_0014BFD8(&threshold, client);
        if ((s32)elapsed <= (s32)threshold) {
            func_0014C1D8(time + elapsed);
        }
    }
    if (index >= 100) {
        index = 0;
    }
    timing->next = index;
    func_001532C8(&timing->timer);
}
/* localdecomp:end func_0014EB98 */

/* localdecomp:start func_0014ECD8 */
void func_0014ECD8(s32 client) {
    PingMessage ping;
    DmeConnection *connection;
    DmeClient *peer;
    PingSlot *slot;

    if ((u32)client >= 256) {
        return;
    }
    ping.request = 1;
    ping.id = func_0014EB50();
    if (ping.id == 127 || !D_001A1B70) {
        return;
    }
    connection = D_001A1B70->connection;
    slot = &D_001EA598[(u8)ping.id];
    if (!connection) {
        return;
    }
    ping.time = D_001A1B38->time;
    func_0014AC48(-128, connection, client, 0, 1, sizeof(ping), &ping);
    peer = func_0014F8E8(connection, client);
    if (!peer) {
        return;
    }
    slot->sent = func_0014C690();
    slot->callback = func_0014EB98;
    slot->address = peer->address;
    slot->port = peer->port;
    slot->internal = 1;
    slot->connection = D_001A1B70->connection;
    slot->client = client;
}
/* localdecomp:end func_0014ECD8 */

LINKER_REMNANT("asm/mp_core/remnants", func_0014EDF8);

/* localdecomp:start func_0014EE08 */
/* FAKEMATCH: asm body: whole function (admin-approved last resort for PAL 100%). The C version
 * under #if 0 is at 28 diffs: D_001A1BBC is tested with beqz from $a0 (retail: beql from
 * $v0, the return of result in the annulled slot), and retail sets `move $v0, $s4` plus
 * `movz $v0, $s4, $s4` before the null test of func_0014F738(0)'s result, a word this C does
 * not give, which shifts the tail.
 * Retail's instructions, with symbol names. */
#if 0 /* C version (28 diffs) */
/* SocketApi (structs/mp_socket.h) as far as its update slot at 0x5C (see 166FD8.c). */
typedef struct {
    u8 pad00[0x5C];
    s32 (*update)(void);
} SocketApi_14EE08;

extern SocketApi_14EE08 *D_001A1B6C;
extern ServerApi *D_001A1B64;
extern StreamApi *D_001A1B68;
extern PeerApi *D_001A1B74;
extern void *D_001A1BC0;
extern s32 D_001A1BBC;
extern s32 D_001CF5E0[4];
extern DmePoll D_001CD930;
extern void *func_0011D534(void *dst, s32 fill, u32 size);
extern s32 func_0014F5D0(s32 result, s32 fallback);
extern DmeConnection *func_0014F738(u32 slot);

/* Polls every transport layer; returns 0 or the last failure. */
s32 func_0014EE08(s32 mode) {
    DmeConnection *connection;
    s32 result = 0;
    s32 status;
    u8 slot;
    s32 size = sizeof(D_001CD930);

    func_0011D534(D_001CF5E0, 0, sizeof(D_001CF5E0));
    func_0011D534(&D_001CD930, 0, size);
    D_001CD930.size = size;
    for (slot = 0; slot < 4; slot++) {
        connection = func_0014F738(slot);
        D_001CD930.slots[slot].connection = connection;
        D_001CD930.slots[slot].status = 0;
        if (connection == 0) {
            continue;
        }
        if (slot != 0 && connection->active - 1 < 2U) {
            status = func_0014F5D0(D_001A1B64->poll(connection->handle, mode), 24);
            if (status != 0) {
                D_001CD930.slots[slot].status = status;
                result = status;
                continue;
            }
            if (D_001CF5E0[slot] != 0) {
                D_001CD930.slots[slot].status = 12;
                result = 12;
                continue;
            }
        }
        if (D_001A1B68 != 0 && D_001A1B68->isActive(connection) != 0) {
            status = D_001A1B68->poll(connection, mode);
            if (status != 0) {
                D_001CD930.slots[slot].status = status;
                result = status;
            }
        }
    }
    D_001A1B6C->update();
    if (D_001A1BBC == 0) {
        return result;
    }
    if (mode != 0) {
        status = D_001A1B74->update(D_001A1BC0) != 0 ? 37 : 0;
    } else {
        status = D_001A1B74->poll(D_001A1BC0) != 0 ? 37 : 0;
    }
    if (status != 0) {
        D_001CD930.peerStatus = status;
        return status;
    }
    if (D_001CF5E0[0] != 0) {
        D_001CD930.slots[0].status = 12;
        D_001CD930.peerStatus = 12;
        return 12;
    }
    connection = func_0014F738(0);
    if (connection == 0) {
        if (result == 0) {
            result = status;
        }
        return result;
    }
    if (connection->active - 1 < 2U) {
        D_001CD930.slots[0].status = D_001CD930.peerStatus;
    }
    return result;
}
#endif
#if !defined(M2CTX) && !defined(PERMUTER)
__asm__(
    ".text\n"
    ".align 3\n"
    ".globl func_0014EE08\n"
    ".ent func_0014EE08\n"
    "func_0014EE08:\n"
    ".set noreorder\n"
    ".set noat\n"
    "	addiu $sp, $sp, -0x50\n"
    "	lui $2, %hi(D_1CF5E0)\n"
    "	sd $16, 0x0($sp)\n"
    "	addiu $16, $2, %lo(D_1CF5E0)\n"
    "	sd $23, 0x38($sp)\n"
    "	lui $23, %hi(D_1CD930)\n"
    "	sd $17, 0x8($sp)\n"
    "	addiu $17, $23, %lo(D_1CD930)\n"
    "	sd $21, 0x28($sp)\n"
    "	daddu $21, $4, $0\n"
    "	daddu $5, $0, $0\n"
    "	addiu $6, $0, 0x10\n"
    "	daddu $4, $16, $0\n"
    "	sd $18, 0x10($sp)\n"
    "	sd $19, 0x18($sp)\n"
    "	daddu $19, $0, $0\n"
    "	sd $20, 0x20($sp)\n"
    "	daddu $20, $0, $0\n"
    "	sd $22, 0x30($sp)\n"
    "	addiu $22, $17, 0x8\n"
    "	sd $fp, 0x40($sp)\n"
    "	sd $31, 0x48($sp)\n"
    "	jal func_0011D534\n"
    "	lui $fp, %hi(D_1A1B64)\n"
    "	addiu $18, $0, 0x28\n"
    "	daddu $4, $17, $0\n"
    "	daddu $5, $0, $0\n"
    "	jal func_0011D534\n"
    "	addiu $6, $0, 0x28\n"
    "	sw $18, 0x0($17)\n"
    "	daddu $4, $19, $0\n"
    "	nop\n"
    ".L0014EE88:\n"
    "	jal func_0014F738\n"
    "	sll $17, $19, 3\n"
    "	lui $3, %hi(D_1CD934)\n"
    "	addiu $3, $3, %lo(D_1CD934)\n"
    "	daddu $18, $2, $0\n"
    "	addu $16, $17, $22\n"
    "	addu $2, $17, $3\n"
    "	sw $18, 0x0($2)\n"
    "	beqz $18, .L0014EF7C\n"
    "	sw $0, 0x0($16)\n"
    "	beqz $19, .L0014EF34\n"
    "	lui $2, %hi(D_1A1B68)\n"
    "	lw $2, 0x430($18)\n"
    "	addiu $2, $2, -0x1\n"
    "	sltiu $2, $2, 0x2\n"
    "	beqz $2, .L0014EF34\n"
    "	lui $2, %hi(D_1A1B68)\n"
    "	lw $3, %lo(D_1A1B64)($fp)\n"
    "	daddu $5, $21, $0\n"
    "	lw $2, 0x24($3)\n"
    "	jalr $2\n"
    "	lw $4, 0x44C($18)\n"
    "	addiu $5, $0, 0x18\n"
    "	jal func_0014F5D0\n"
    "	daddu $4, $2, $0\n"
    "	daddu $5, $2, $0\n"
    "	beqz $5, .L0014EF08\n"
    "	lui $3, %hi(D_1CF5E0)\n"
    "	sw $5, 0x0($16)\n"
    "	b .L0014EF7C\n"
    "	daddu $20, $5, $0\n"
    "	nop\n"
    ".L0014EF08:\n"
    "	sll $2, $19, 2\n"
    "	addiu $3, $3, %lo(D_1CF5E0)\n"
    "	addu $2, $2, $3\n"
    "	lw $3, 0x0($2)\n"
    "	beqz $3, .L0014EF30\n"
    "	addiu $2, $0, 0xC\n"
    "	addiu $20, $0, 0xC\n"
    "	b .L0014EF7C\n"
    "	sw $2, 0x0($16)\n"
    "	nop\n"
    ".L0014EF30:\n"
    "	lui $2, %hi(D_1A1B68)\n"
    ".L0014EF34:\n"
    "	addiu $16, $2, %lo(D_1A1B68)\n"
    "	lw $2, 0x0($16)\n"
    "	beql $2, $0, .L0014EF80\n"
    "	addiu $2, $19, 0x1\n"
    "	lw $2, 0x18($2)\n"
    "	jalr $2\n"
    "	daddu $4, $18, $0\n"
    "	beqz $2, .L0014EF7C\n"
    "	daddu $5, $21, $0\n"
    "	lw $3, 0x0($16)\n"
    "	lw $2, 0x8($3)\n"
    "	jalr $2\n"
    "	daddu $4, $18, $0\n"
    "	daddu $5, $2, $0\n"
    "	beqz $5, .L0014EF7C\n"
    "	addu $2, $17, $22\n"
    "	daddu $20, $5, $0\n"
    "	sw $5, 0x0($2)\n"
    ".L0014EF7C:\n"
    "	addiu $2, $19, 0x1\n"
    ".L0014EF80:\n"
    "	andi $19, $2, 0xFF\n"
    "	sltiu $3, $19, 0x4\n"
    "	bnel $3, $0, .L0014EE88\n"
    "	daddu $4, $19, $0\n"
    "	lui $2, %hi(D_1A1B6C)\n"
    "	lw $3, %lo(D_1A1B6C)($2)\n"
    "	lw $2, 0x5C($3)\n"
    "	jalr $2\n"
    "	nop\n"
    "	lui $3, %hi(D_1A1BBC)\n"
    "	lw $2, %lo(D_1A1BBC)($3)\n"
    "	beql $2, $0, .L0014F06C\n"
    "	daddu $2, $20, $0\n"
    "	beqz $21, .L0014EFD0\n"
    "	lui $2, %hi(D_1A1B74)\n"
    "	lui $3, %hi(D_1A1BC0)\n"
    "	lw $5, %lo(D_1A1B74)($2)\n"
    "	lw $4, %lo(D_1A1BC0)($3)\n"
    "	b .L0014EFE0\n"
    "	lw $2, 0x3C($5)\n"
    ".L0014EFD0:\n"
    "	lui $3, %hi(D_1A1BC0)\n"
    "	lw $5, %lo(D_1A1B74)($2)\n"
    "	lw $4, %lo(D_1A1BC0)($3)\n"
    "	lw $2, 0x38($5)\n"
    ".L0014EFE0:\n"
    "	jalr $2\n"
    "	nop\n"
    "	addiu $3, $0, 0x25\n"
    "	daddu $5, $0, $0\n"
    "	movn $5, $3, $2\n"
    "	beqz $5, .L0014F008\n"
    "	addiu $3, $23, %lo(D_1CD930)\n"
    "	daddu $2, $5, $0\n"
    "	b .L0014F06C\n"
    "	sw $5, 0x24($3)\n"
    ".L0014F008:\n"
    "	lui $3, %hi(D_1CF5E0)\n"
    "	lw $2, %lo(D_1CF5E0)($3)\n"
    "	beqz $2, .L0014F030\n"
    "	addiu $3, $0, 0xC\n"
    "	addiu $4, $23, %lo(D_1CD930)\n"
    "	sw $3, 0x24($4)\n"
    "	addiu $2, $0, 0xC\n"
    "	b .L0014F06C\n"
    "	sw $3, 0x8($4)\n"
    "	nop\n"
    ".L0014F030:\n"
    "	jal func_0014F738\n"
    "	daddu $4, $0, $0\n"
    "	daddu $18, $2, $0\n"
    "	daddu $2, $20, $0\n"
    "	beqz $18, .L0014F06C\n"
    "	movz $2, $20, $20\n"
    "	lw $2, 0x430($18)\n"
    "	addiu $2, $2, -0x1\n"
    "	sltiu $2, $2, 0x2\n"
    "	beqz $2, .L0014F06C\n"
    "	daddu $2, $20, $0\n"
    "	addiu $3, $23, %lo(D_1CD930)\n"
    "	lw $2, 0x24($3)\n"
    "	sw $2, 0x8($3)\n"
    "	daddu $2, $20, $0\n"
    ".L0014F06C:\n"
    "	ld $16, 0x0($sp)\n"
    "	ld $17, 0x8($sp)\n"
    "	ld $18, 0x10($sp)\n"
    "	ld $19, 0x18($sp)\n"
    "	ld $20, 0x20($sp)\n"
    "	ld $21, 0x28($sp)\n"
    "	ld $22, 0x30($sp)\n"
    "	ld $23, 0x38($sp)\n"
    "	ld $fp, 0x40($sp)\n"
    "	ld $31, 0x48($sp)\n"
    "	jr $31\n"
    "	addiu $sp, $sp, 0x50\n"
    "	nop\n"
    ".set at\n"
    ".set reorder\n"
    ".end func_0014EE08\n"
);
#endif
/* localdecomp:end func_0014EE08 */

LINKER_REMNANT("asm/mp_core/remnants", func_0014F0A0);

/* localdecomp:start func_0014F0A8 */
s32 func_0014F0A8(void) {
    u32 start;
    u32 now;
    s32 result;
    s32 poll;
    u32 previous;
    DmeConnection *connection;
    s32 i;

    func_00153250(&start);
    poll = func_0014EE08(1);
    if (poll) {
        return poll;
    }
    func_00153250(&now);
    previous = D_001A1BAC;
    D_001A1BAC = now;
    D_001A1B38->time += now - previous;

    if (D_001A1B70 && D_001A1B70->connection) {
        connection = D_001A1B70->connection;
        if (D_001A1B38->time > D_001A1B70->lastPing + 3000 &&
            connection->active == 1 && connection->index < connection->capacity) {
            for (i = 0; i < connection->capacity; i++) {
                DmeClient *peer = func_0014F8E8(connection, i);

                if (peer && i != connection->index && peer->connected) {
                    func_0014ECD8(i);
                }
            }
            if (D_001A1B70) {
                D_001A1B70->lastPing = D_001A1B38->time;
            }
        }
        if (D_001A1B70 && connection->active == 1 &&
            connection->index < connection->capacity && D_001A1B70->running) {
            D_001A1B70->updateObjects();
            D_001A1B70->updateStreams();
        }
    }
    result = func_0014FA30();
    if (result) {
        return result;
    }
    result = func_0014FBB8(1);
    if (result) {
        return result;
    }
    if (D_001A1B70) {
        result = D_001A1B70->updateSession();
        if (result) {
            return result;
        }
    }
    result = func_00151438();
    if (result) {
        return result;
    }
    result = func_0014FE60();
    if (result) {
        return result;
    }
    return 0;
}
/* localdecomp:end func_0014F0A8 */

/* localdecomp:start func_0014F298 */
s32 func_0014F298(void *out) {
    if (!out) {
        return 10;
    }
    func_0011D380(out, &D_001CD930, sizeof(D_001CD930));
    return 0;
}
/* localdecomp:end func_0014F298 */

/* localdecomp:start func_0014F2C8 */
s32 func_0014F2C8(void *ptr) {
    DmeConnection *connection = ptr;
    DisconnectEvent event;
    u32 elapsed;
    u32 i;

    if (!connection) {
        return 23;
    }
    func_0011D534(&event, 0, sizeof(event));
    event.connection = connection;
    event.field04 = 0;
    event.field08 = 0;
    event.field0c = 0;
    event.user = D_001A1B98;

    if (D_001A1B68 && D_001A1B68->isActive(connection)) {
        D_001A1B68->disconnect(connection);
    }
    if (connection->active >= 1 && connection->active <= 3) {
        if (D_001A1BBC && !connection->transport) {
            D_001A1B74->disconnect(D_001A1BC0);
            if (!D_001A1B94) {
                func_001532B0(&D_001CF5D8);
                do {
                    D_001A1B74->poll(D_001A1BC0);
                    func_001532E0(&D_001CF5D8, &elapsed);
                } while (elapsed < 500);
            } else {
                func_001532B0(&D_001CF5D8);
                D_001A1BCC = 1;
            }
        }
        if (connection->transport) {
            D_001A1B64->disconnect(connection->handle);
            if (D_001A1B94) {
                D_001A1B94(&event);
            }
        }
    }

    for (i = 0; i < 256; i++) {
        DmeClient *peer = func_0014F8E8(connection, i);

        if (peer) {
            func_0011D534(peer, 0, sizeof(*peer));
        }
    }
    connection->active = 0;
    connection->slot = -1;
    connection->index = 256;
    connection->host = 256;
    connection->local = 0;
    connection->onConnect = 0;
    connection->connectUser = 0;
    connection->onDisconnect = 0;
    connection->disconnectUser = 0;
    connection->pending = 0;
    func_0014F870(connection);
    return 0;
}
/* localdecomp:end func_0014F2C8 */

/* localdecomp:start func_0014F4C0 */
s32 func_0014F4C0(void) {
    s32 i;

    func_0014FD50();
    if (D_001A1B70) {
        D_001A1B70->shutdown();
    }
    func_0014A5E8();
    func_0014A648();
    func_00152DA0();
    if (D_001A1B70 && D_001A1B70->sessionData) {
        func_0014C228(&D_001A1B70->sessionData);
    }
    for (i = 0; i < 4; i++) {
        func_0014F2C8(func_0014F738(i));
    }
    func_0014F6E8();
    if (D_001A1BBC) {
        D_001A1B74->shutdown(D_001A1BC0);
        D_001A1BBC = 0;
    }
    if (D_001A1B64) {
        D_001A1B64->shutdown();
    }
    if (D_001A1B68) {
        D_001A1B68->shutdown();
    }
    return 0;
}
/* localdecomp:end func_0014F4C0 */

/* localdecomp:start func_0014F5D0 */
s32 func_0014F5D0(s32 result, s32 fallback) {
    switch (result) {
    case 0: fallback = 0; break;
    case 2: fallback = 23; break;
    case 8: fallback = 22; break;
    case 25: fallback = 2; break;
    case 3: fallback = 33; break;
    case 5: fallback = 18; break;
    case 6: fallback = 35; break;
    case 9: fallback = 10; break;
    case 11: fallback = 15; break;
    case 12: fallback = 3; break;
    case 13: fallback = 14; break;
    case 14:
    case 15:
    case 19: fallback = 13; break;
    case 16: fallback = 34; break;
    case 17: fallback = 26; break;
    case 20:
    case 21: fallback = 36; break;
    case 18:
    case 22: fallback = 37; break;
    case 23: fallback = 16; break;
    case 27:
    case 28: fallback = 32; break;
    }
    return fallback;
}
/* localdecomp:end func_0014F5D0 */

/* localdecomp:start func_0014F690 */
DmeTiming *func_0014F690(s32 client) {
    if ((u32)client < 256) {
        if (!D_001CD4D8[client]) {
            D_001CD4D8[client] = func_0014C1E8(sizeof(DmeTiming));
        }
        return D_001CD4D8[client];
    }
    return 0;
}
/* localdecomp:end func_0014F690 */

/* localdecomp:start func_0014F6E8 */
s32 func_0014F6E8(void) {
    s32 i;

    for (i = 0; i < 256; i++) {
        func_0014C228(&D_001CD4D8[i]);
    }
    return 0;
}
/* localdecomp:end func_0014F6E8 */

/* localdecomp:start func_0014F738 */
DmeConnection *func_0014F738(u32 slot) {
    if (slot < 4) {
        return D_001CD4C8[slot];
    }
    return 0;
}
/* localdecomp:end func_0014F738 */

/* localdecomp:start func_0014F768 */
void * func_0014F768(void) {
    return func_0014C1E8(0x460);
}
/* localdecomp:end func_0014F768 */

/* localdecomp:start func_0014F780 */
s32 func_0014F780(s32 slot, DmeConnection *connection) {
    if (!D_001CD4C8[slot]) {
        D_001CD4C8[slot] = connection;
        return 0;
    }
    return 23;
}
/* localdecomp:end func_0014F780 */

/* localdecomp:start func_0014F7B0 */
s32 func_0014F7B0(u32 slot, DmeConnection **out) {
    if (!out) {
        return 23;
    }
    *out = 0;
    if (slot >= 4) {
        return 23;
    }
    if (!D_001CD4C8[slot]) {
        D_001CD4C8[slot] = func_0014F768();
        if (!D_001CD4C8[slot]) {
            return 22;
        }
        D_001CD4C8[slot]->transport = slot;
    }
    *out = D_001CD4C8[slot];
    return 0;
}
/* localdecomp:end func_0014F7B0 */

/* localdecomp:start func_0014F850 */
void func_0014F850(void *connection) {
    func_0014C228(&connection);
}
/* localdecomp:end func_0014F850 */

/* localdecomp:start func_0014F870 */
void func_0014F870(DmeConnection *connection) {
    s32 i;

    if (connection) {
        for (i = 0; i < 256; i++) {
            func_0014F9A8(connection, i);
        }
        func_0014C228(&D_001CD4C8[connection->transport]);
    }
}
/* localdecomp:end func_0014F870 */

/* localdecomp:start func_0014F8E8 */
DmeClient *func_0014F8E8(DmeConnection *connection, s32 client) {
    if (connection && (u32)client < 256) {
        return connection->clients[client];
    }
    return 0;
}
/* localdecomp:end func_0014F8E8 */

/* localdecomp:start func_0014F910 */
s32 func_0014F910(DmeConnection *connection, s32 client, DmeClient **out) {
    if (!out) {
        return 23;
    }
    *out = 0;
    if ((u32)client >= 256) {
        return 23;
    }
    if (!connection) {
        return 10;
    }
    if (!connection->clients[client]) {
        connection->clients[client] = func_0014C1E8(sizeof(DmeClient));
        if (!connection->clients[client]) {
            return 22;
        }
    }
    *out = connection->clients[client];
    return 0;
}
/* localdecomp:end func_0014F910 */

/* localdecomp:start func_0014F9A8 */
void func_0014F9A8(DmeConnection *connection, s32 client) {
    if (connection) {
        func_0014C228(&connection->clients[client]);
    }
}
/* localdecomp:end func_0014F9A8 */

/* localdecomp:start func_0014F9D8 */
u32 func_0014F9D8(DmeConnection *record) {
    return record ? record->field40c : 0;
}
/* localdecomp:end func_0014F9D8 */

/* localdecomp:start func_0014F9F0 */
s32 func_0014F9F0(DmeConnection *connection, const char *address) {
    if (!address) {
        return 23;
    }
    if (!connection) {
        return 23;
    }
    connection->field40c = func_00151FA8(address);
    return 0;
}
/* localdecomp:end func_0014F9F0 */

/* localdecomp:start func_0014FA30 */
s32 func_0014FA30(void) {
    char text[16];
    u32 now;
    u32 i;

    func_00153250(&now);
    for (i = 0; i < 127; i++) {
        PingSlot *slot = &D_001EA598[i];

        if (slot->callback && (s32)(now - slot->sent - 30000) > 0) {
            func_0014C340(text, (u8 *)&slot->address);
            D_001A1B38->address = slot->address;
            D_001A1B38->peerPort = slot->port;
            if (slot->internal == 1) {
                slot->callback(14, text, 0, 0, slot->connection, slot->client);
            } else {
                ((ExternalPingCallback)slot->callback)(14, text, 0, 0);
            }
            slot->callback = 0;
        }
    }
    return 0;
}
/* localdecomp:end func_0014FA30 */

/* localdecomp:start func_0014FB18 */
s32 func_0014FB18(s32 *enabled) {
    s32 client = -2;
    DmeConnection *connection;

    if (!enabled) {
        return 23;
    }
    *enabled = 0;
    connection = func_0014F738(0);
    if (!connection) {
        return 0;
    }
    if (D_001A1B74->getClient(D_001A1BC0, &client)) {
        return 37;
    }
    if (connection->index != 256 && client == connection->index) {
        *enabled = 1;
    }
    return 0;
}
/* localdecomp:end func_0014FB18 */

/* localdecomp:start func_0014FBB8 */
s32 func_0014FBB8(s32 notify) {
    char address[16];
    s32 accepted;
    u32 elapsed;
    u32 i;
    Probe *probe;
    s32 status;

    if (!D_001A1BB8) {
        return 0;
    }
    status = func_0014F5D0(D_001A1B64->pollDiscovery(), 24);
    if (status) {
        return status;
    }
    for (i = 0, probe = D_001CD958; i < 256; i++, probe++) {
        s32 complete = 0;
        s32 error = 0;

        func_00152028(address, probe->address);
        switch (probe->state) {
        case 0:
            break;
        case 1:
            accepted = 0;
            if (!D_001A1B64->probe(&accepted, probe->address, probe->port) && accepted == 1) {
                func_001532C8(&probe->timer);
                probe->state = 2;
            }
            break;
        case 2:
            func_001532E0(&probe->timer, &elapsed);
            if (elapsed <= 10000) {
                break;
            }
            probe->state = 4;
            /* Fall through to report the timeout. */
        case 4:
            if (notify) {
                error = 14;
                complete = 1;
            }
            break;
        case 3:
            if (notify) {
                error = 0;
                complete = 1;
            }
            break;
        default:
            probe->state = 0;
            break;
        }
        if (complete) {
            if (probe->callback) {
                probe->callback(error, address, 0);
                probe->callback = 0;
            }
            probe->state = 0;
        }
    }
    return 0;
}
/* localdecomp:end func_0014FBB8 */

/* localdecomp:start func_0014FD50 */
s32 func_0014FD50(void) {
    char address[16];
    u32 i;
    s32 result;

    for (i = 0; i < 256; i++) {
        Probe *probe = &D_001CD958[i];

        if (probe->state == 1 || probe->state == 2) {
            probe->state = 4;
        }
        if (probe->state == 4) {
            func_00152028(address, probe->address);
            if (probe->callback) {
                probe->callback(14, address, 0);
                probe->callback = 0;
            }
            probe->state = 0;
        }
    }
    if (D_001A1BB8) {
        result = func_0014F5D0(D_001A1B64->stopDiscovery(), 24);
        if (result) {
            return result;
        }
        D_001A1BB8 = 0;
    }
    func_0011D534(D_001CD958, 0, sizeof(D_001CD958));
    return 0;
}
/* localdecomp:end func_0014FD50 */

/* localdecomp:start func_0014FE60 */
s32 func_0014FE60(void) {
    DisconnectEvent event;
    u32 elapsed;

    if (D_001A1BCC) {
        func_001532E0(&D_001CF5D8, &elapsed);
        if (elapsed > 500) {
            func_0011D534(&event, 0, sizeof(event));
            event.connection = func_0014F738(0);
            event.field04 = 0;
            event.field08 = 0;
            event.field0c = 0;
            event.user = D_001A1B98;
            D_001A1B94(&event);
            D_001A1BCC = 0;
        }
    }
    return 0;
}
/* localdecomp:end func_0014FE60 */

/* localdecomp:start func_0014FEF8 */
s32 func_0014FEF8(s32 client) {
    return client & 0xFF;
}
/* localdecomp:end func_0014FEF8 */

/* localdecomp:start func_0014FF00 */
s32 func_0014FF00(void **out) {
    if (!out) {
        return 23;
    }
    *out = &D_001CD8D8;
    return 0;
}
/* localdecomp:end func_0014FF00 */

/* localdecomp:start func_0014FF20 */
s32 func_0014FF20(s8 kind, u8 *flags) {
    if (!flags) {
        return 23;
    }
    *flags = 0;
    if (kind & 0x10) {
        *flags |= 2;
    }
    if (kind & 0x40) {
        *flags |= 4;
    }
    if (kind & 0x80) {
        *flags |= 1;
    }
    return 0;
}
/* localdecomp:end func_0014FF20 */

/* localdecomp:start func_0014FF80 */
void func_0014FF80(s32 client, s32 event, s32 error) {
    DmeConnection *connection = func_0014F738(0);

    if (!connection) {
        return;
    }
    if (!error && client != -2) {
        func_0014D830(connection, client, 1, event, 0);
    } else {
        func_0014D830(connection, 256, 0, 0, 1);
    }
}
/* localdecomp:end func_0014FF80 */

/* localdecomp:start func_00150010 */
void func_00150010(s32 status) {
    DmeConnection *connection = func_0014F738(0);
    DisconnectEvent event;

    if (connection && D_001A1B94) {
        func_0011D534(&event, 0, sizeof(event));
        event.connection = connection;
        event.field04 = connection->active;
        event.field08 = 1;
        if (status == 11) {
            event.field0c = 14;
        } else {
            event.field0c = 37;
        }
        event.user = D_001A1B98;
        D_001A1B94(&event);
    }
}
/* localdecomp:end func_00150010 */

/* localdecomp:start func_001500B8 */
void func_001500B8(s32 status) {
    DmeConnection *connection = func_0014F738(0);
    StatusEvent event;

    if (connection && D_001A1B9C) {
        func_0011D534(&event, 0, sizeof(event));
        event.connection = connection;
        event.status = status;
        event.user = D_001A1BA0;
        D_001A1B9C(&event);
    }
}
/* localdecomp:end func_001500B8 */

/* localdecomp:start func_00150138 */
s32 func_00150138(u32 address, s32 port, s32 status) {
    DmeConnection *connection;
    u32 i;
    Endpoint *src;
    TextEndpoint *dst;

    if (!status) {
        D_001CD4B0[0].port = port;
        D_001CD4B0[0].address = address;
        connection = func_0014F738(0);
        if (connection && connection->local) {
            connection->local->address = address;
            connection->local->port = port;
        }
    }
    D_001CD8F0.status = status ? 37 : 0;
    D_001CD8F0.version = 1;
    dst = D_001CD8F0.addresses;
    src = D_001CD4B0;
    for (i = 0; i < 2; i++, dst++, src++) {
        dst->type = src->type;
        dst->port = src->port;
        func_00152028(dst->address, src->address);
    }
    return D_001CD928(&D_001CD8F0);
}
/* localdecomp:end func_00150138 */

/* localdecomp:start func_00150230 */
void func_00150230(s32 client, s32 state) {
    DmeConnection *connection = func_0014F738(0);
    s32 route;

    if (!connection) {
        return;
    }
    switch ((u32)state) {
    case 0:
        route = -1;
        if (D_001A1B74->getRoute(D_001A1BC0, client, &route)) {
            return;
        }
        if (D_001A1B74->getEndpoint(D_001A1BC0, client, route,
                                    &D_001A1B38->address, &D_001A1B38->peerPort)) {
            return;
        }
        connection->pending++;
        func_0014C390(connection, client, D_001A1B38->address, D_001A1B38->peerPort);
        break;
    case 1:
    case 2:
        func_0014CEA8(connection, client);
        break;
    }
}
/* localdecomp:end func_00150230 */

/* localdecomp:start func_00150338 */
void func_00150338(s32 client, void *data, s32 size) {
    DmeConnection *connection;
    s32 route = -1;

    if (D_001A1B74->getRoute(D_001A1BC0, client, &route)) {
        return;
    }
    if (D_001A1B74->getEndpoint(D_001A1BC0, client, route,
                                &D_001A1B38->address, &D_001A1B38->peerPort)) {
        return;
    }
    connection = func_0014F738(0);
    func_0014CE48(func_00150410(), connection, client, data, size);
}
/* localdecomp:end func_00150338 */
