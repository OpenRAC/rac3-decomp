#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void net_pump_rings(void *);
/* --- end of declarations from other files --- */

/* localdecomp:start net_pump_rings */
/* FAKEMATCH: asm body: whole function (admin-approved last resort for PAL 100%). The C version
 * under #if 0 is at 49 diffs: (with @ee296 @newas -O2 -G0, the profile of the code; the
 * file's row is the SN default). Retail keeps the record pointer in $a1 through each iteration;
 * here gcse copies it into $a0 at the null test and the stores reload it, and the out-of-range
 * branch becomes a beql. The function returns the ring call's result, so this C also needs the
 * callers' externs (149F88.c, 149840.c, 161108.c) changed from void to s32.
 * Retail's instructions, with symbol names. */
#if 0 /* C version (49 diffs) */
typedef struct {
    u32 type;
} NetRecordHeader;

typedef struct {
    u32 type;
    u8 pad04[0x14];
    void *record;
    void *wrap;
    s32 length;
    s32 wrapLength;
} PendingSocketRecord;

typedef struct {
    u32 type;
    u8 pad04[0x10];
    void *record;
    void *wrap;
    s32 length;
    s32 wrapLength;
} SocketControlRecord;

extern void *net_receive_ring;
extern void *net_send_ring;
extern void net_ring_flush(void *);
extern s32 net_ring_read(void *, void *, void *, void *, void *);
extern s32 net_ring_release(void *, void *, s32);
extern s32 net_apply_create_reply();
extern s32 net_apply_open_reply();
extern s32 net_enqueue_receive();
extern s32 net_apply_control_reply();

/* net_pump_rings: Flush sends and drain incoming records by command. Return the final ring read
 * result. */
s32 net_pump_rings(void *unusedClient) {
    NetRecordHeader *data;
    s32 length;
    void *wrap;
    s32 wrapLength;
    s32 result;

    data = 0;
    wrap = 0;
    length = 0;
    wrapLength = 0;
    net_ring_flush(net_send_ring);
    for (;;) {
        result = net_ring_read(net_receive_ring, &data, &length, &wrap, &wrapLength);
        if (data == 0 || length <= 0) {
            return result;
        }
        switch (data->type) {
        case 0:
            break;
        case 1:
            net_apply_create_reply(data);
            break;
        case 3:
            net_apply_open_reply(data);
            break;
        /* Keep packet storage until the socket consumer releases the record. */
        case 6:
        case 7:
        case 8:
            ((PendingSocketRecord *)data)->record = data;
            ((PendingSocketRecord *)data)->wrap = wrap;
            ((PendingSocketRecord *)data)->length = length;
            ((PendingSocketRecord *)data)->wrapLength = wrapLength;
            net_enqueue_receive(data);
            continue;
        case 13:
            ((SocketControlRecord *)data)->record = data;
            ((SocketControlRecord *)data)->wrap = wrap;
            ((SocketControlRecord *)data)->length = length;
            ((SocketControlRecord *)data)->wrapLength = wrapLength;
            net_apply_control_reply(data);
            continue;
        }
        net_ring_release(net_receive_ring, data, (s32)wrap);
    }
}
#endif
#if !defined(M2CTX) && !defined(PERMUTER)
__asm__(
    ".text\n"
    ".align 3\n"
    ".globl net_pump_rings\n"
    ".ent net_pump_rings\n"
    "net_pump_rings:\n"
    ".set noreorder\n"
    ".set noat\n"
    "	lui $2, %hi(net_send_ring_short)\n"
    "	addiu $sp, $sp, -0x20\n"
    "	lw $4, %lo(net_send_ring_short)($2)\n"
    "	sd $16, 0x10($sp)\n"
    "	lui $16, %hi(net_receive_ring_short)\n"
    "	sd $31, 0x18($sp)\n"
    "	sw $0, 0x0($sp)\n"
    "	sw $0, 0x8($sp)\n"
    "	sw $0, 0x4($sp)\n"
    "	jal net_ring_flush\n"
    "	sw $0, 0xC($sp)\n"
    "	lw $4, %lo(net_receive_ring_short)($16)\n"
    ".L00149CC0:\n"
    "	daddu $5, $sp, $0\n"
    "	addiu $6, $sp, 0x4\n"
    "	addiu $7, $sp, 0x8\n"
    "	jal net_ring_read\n"
    "	addiu $8, $sp, 0xC\n"
    "	lw $5, 0x0($sp)\n"
    "	beqz $5, .L00149DC0\n"
    "	daddu $3, $2, $0\n"
    "	lw $2, 0x4($sp)\n"
    "	blezl $2, .L00149DC4\n"
    "	ld $16, 0x10($sp)\n"
    "	lw $3, 0x0($5)\n"
    "	sltiu $2, $3, 0xE\n"
    "	beqz $2, .L00149DAC\n"
    "	lw $4, %lo(net_receive_ring_short)($16)\n"
    "	sll $2, $3, 2\n"
    "	lui $3, %hi(jtbl_001B6B50)\n"
    "	addu $3, $3, $2\n"
    "	lw $3, %lo(jtbl_001B6B50)($3)\n"
    "	jr $3\n"
    "	nop\n"
    "	nop\n"
    "	jal net_apply_create_reply\n"
    "	daddu $4, $5, $0\n"
    "	lw $4, %lo(net_receive_ring_short)($16)\n"
    "	b .L00149DAC\n"
    "	lw $5, 0x0($sp)\n"
    "	nop\n"
    "	jal net_apply_open_reply\n"
    "	daddu $4, $5, $0\n"
    "	lw $4, %lo(net_receive_ring_short)($16)\n"
    "	b .L00149DAC\n"
    "	lw $5, 0x0($sp)\n"
    "	nop\n"
    "	sw $5, 0x18($5)\n"
    "	lw $2, 0x8($sp)\n"
    "	sw $2, 0x1C($5)\n"
    "	lw $3, 0x4($sp)\n"
    "	sw $3, 0x20($5)\n"
    "	lw $2, 0xC($sp)\n"
    "	sw $2, 0x24($5)\n"
    "	jal net_enqueue_receive\n"
    "	lw $4, 0x0($sp)\n"
    "	b .L00149CC0\n"
    "	lw $4, %lo(net_receive_ring_short)($16)\n"
    "	nop\n"
    "	sw $5, 0x14($5)\n"
    "	lw $2, 0x8($sp)\n"
    "	sw $2, 0x18($5)\n"
    "	lw $3, 0x4($sp)\n"
    "	sw $3, 0x1C($5)\n"
    "	lw $2, 0xC($sp)\n"
    "	sw $2, 0x20($5)\n"
    "	jal net_apply_control_reply\n"
    "	lw $4, 0x0($sp)\n"
    "	b .L00149CC0\n"
    "	lw $4, %lo(net_receive_ring_short)($16)\n"
    "	nop\n"
    "	lw $4, %lo(net_receive_ring_short)($16)\n"
    ".L00149DAC:\n"
    "	jal net_ring_release\n"
    "	lw $6, 0x8($sp)\n"
    "	b .L00149CC0\n"
    "	lw $4, %lo(net_receive_ring_short)($16)\n"
    "	nop\n"
    ".L00149DC0:\n"
    "	ld $16, 0x10($sp)\n"
    ".L00149DC4:\n"
    "	daddu $2, $3, $0\n"
    "	ld $31, 0x18($sp)\n"
    "	jr $31\n"
    "	addiu $sp, $sp, 0x20\n"
    "	nop\n"
    ".set at\n"
    ".set reorder\n"
    ".end net_pump_rings\n"
);
#endif
/* localdecomp:end net_pump_rings */

/* localdecomp:start net_connect_rings */
/* FAKEMATCH: asm body: whole function (admin-approved last resort for PAL 100%). The C version
 * under #if 0 is at 98 diffs: (94 with @ee296 @newas -O2 -G0, its neighbours' line).
 * Retail keeps exchange in $s4 and computes exchange + 4 and exchange + 0x14 into one register
 * before each record read, copying it to another after the call (one register more than this C,
 * which computes both pointers at entry).
 * Retail's instructions, with symbol names. */
#if 0 /* C version (98 diffs) */
typedef struct {
    u8 bytes[16];
} RingDescriptor;

typedef struct {
    s32 status;
    RingDescriptor send;
    RingDescriptor recv;
} RingExchange;

typedef struct {
    u32 length;
    void *control;
} NetRingSetup;

extern u8 net_receive_cursors[];
extern u8 net_send_cursors[];
extern void *net_receive_ring;
extern void *net_send_ring;
extern void *func_0011D534(void *, s32, u32);
extern s32 net_ring_create(NetRingSetup *, void **);
extern s32 net_ring_get_descriptor(void *, RingDescriptor *);
extern s32 net_ring_set_descriptor(void *, RingDescriptor *);
extern s32 net_rpc_call(void *, s32, void *, s32, s32);

/* net_connect_rings: Create two 8 KiB rings and exchange their DMA descriptors with handle
 * using RPC 0x37. Return zero or a negative error. */
s32 net_connect_rings(void *handle, RingExchange *exchange) {
    RingDescriptor descriptor;
    NetRingSetup config;
    RingDescriptor *send;
    RingDescriptor *recv;

    send = &exchange->send;
    recv = &exchange->recv;
    func_0011D534(net_receive_cursors, 0, 0x20);
    func_0011D534(net_send_cursors, 0, 0x20);
    config.length = 0x2000;
    config.control = net_receive_cursors;
    if (net_ring_create(&config, &net_receive_ring) != 0)
        return -0x21F;
    config.length = 0x2000;
    config.control = net_send_cursors;
    if (net_ring_create(&config, &net_send_ring) != 0)
        return -0x21F;
    if (net_ring_get_descriptor(net_receive_ring, &descriptor) != 0)
        return -0x21C;
    *send = descriptor;
    if (net_ring_get_descriptor(net_send_ring, &descriptor) != 0)
        return -0x21C;
    *recv = descriptor;
    if (net_rpc_call(handle, 0x37, exchange, 0x24, 0x24) < 0)
        return -0x21E;
    if (net_ring_set_descriptor(net_receive_ring, send) != 0)
        return -0x21C;
    if (net_ring_set_descriptor(net_send_ring, recv) != 0)
        return -0x21C;
    return 0;
}
#endif
#if !defined(M2CTX) && !defined(PERMUTER)
__asm__(
    ".text\n"
    ".align 3\n"
    ".globl net_connect_rings\n"
    ".ent net_connect_rings\n"
    "net_connect_rings:\n"
    ".set noreorder\n"
    ".set noat\n"
    "	addiu $sp, $sp, -0x70\n"
    "	addiu $6, $0, 0x20\n"
    "	sd $16, 0x20($sp)\n"
    "	lui $16, %hi(net_receive_cursors_short)\n"
    "	addiu $16, $16, %lo(net_receive_cursors_short)\n"
    "	sd $17, 0x28($sp)\n"
    "	sd $fp, 0x60($sp)\n"
    "	daddu $fp, $4, $0\n"
    "	daddu $17, $5, $0\n"
    "	daddu $5, $0, $0\n"
    "	daddu $4, $16, $0\n"
    "	sd $18, 0x30($sp)\n"
    "	sd $20, 0x40($sp)\n"
    "	daddu $20, $17, $0\n"
    "	sd $21, 0x48($sp)\n"
    "	sd $22, 0x50($sp)\n"
    "	sd $23, 0x58($sp)\n"
    "	sd $19, 0x38($sp)\n"
    "	sd $31, 0x68($sp)\n"
    "	jal func_0011D534\n"
    "	addiu $23, $0, 0x2000\n"
    "	lui $3, %hi(net_send_cursors_short)\n"
    "	daddu $5, $0, $0\n"
    "	addiu $22, $3, %lo(net_send_cursors_short)\n"
    "	addiu $6, $0, 0x20\n"
    "	jal func_0011D534\n"
    "	daddu $4, $22, $0\n"
    "	lui $3, %hi(net_receive_ring_short)\n"
    "	addiu $21, $3, %lo(net_receive_ring_short)\n"
    "	addiu $18, $sp, 0x10\n"
    "	daddu $4, $18, $0\n"
    "	daddu $5, $21, $0\n"
    "	sw $16, 0x14($sp)\n"
    "	jal net_ring_create\n"
    "	sw $23, 0x10($sp)\n"
    "	bnez $2, .L00149F58\n"
    "	addiu $2, $0, -0x21F\n"
    "	lui $2, %hi(net_send_ring_short)\n"
    "	daddu $4, $18, $0\n"
    "	addiu $19, $2, %lo(net_send_ring_short)\n"
    "	sw $23, 0x10($sp)\n"
    "	daddu $5, $19, $0\n"
    "	jal net_ring_create\n"
    "	sw $22, 0x14($sp)\n"
    "	bnez $2, .L00149F58\n"
    "	addiu $2, $0, -0x21F\n"
    "	lw $4, 0x0($21)\n"
    "	daddu $5, $sp, $0\n"
    "	jal net_ring_get_descriptor\n"
    "	addiu $17, $17, 0x4\n"
    "	bnez $2, .L00149F58\n"
    "	addiu $2, $0, -0x21C\n"
    "	daddu $18, $17, $0\n"
    "	addiu $17, $20, 0x14\n"
    "	ldl $2, 0x7($sp)\n"
    "	ldr $2, 0x0($sp)\n"
    "	ldl $3, 0xF($sp)\n"
    "	ldr $3, 0x8($sp)\n"
    "	sdl $2, 0x7($18)\n"
    "	sdr $2, 0x0($18)\n"
    "	sdl $3, 0xF($18)\n"
    "	sdr $3, 0x8($18)\n"
    "	daddu $5, $sp, $0\n"
    "	jal net_ring_get_descriptor\n"
    "	lw $4, 0x0($19)\n"
    "	bnez $2, .L00149F58\n"
    "	addiu $2, $0, -0x21C\n"
    "	daddu $16, $17, $0\n"
    "	daddu $4, $fp, $0\n"
    "	ldl $6, 0x7($sp)\n"
    "	ldr $6, 0x0($sp)\n"
    "	ldl $2, 0xF($sp)\n"
    "	ldr $2, 0x8($sp)\n"
    "	sdl $6, 0x7($16)\n"
    "	sdr $6, 0x0($16)\n"
    "	sdl $2, 0xF($16)\n"
    "	addiu $7, $0, 0x24\n"
    "	addiu $8, $0, 0x24\n"
    "	sdr $2, 0x8($16)\n"
    "	daddu $6, $20, $0\n"
    "	jal net_rpc_call\n"
    "	addiu $5, $0, 0x37\n"
    "	bgezl $2, .L00149F30\n"
    "	lw $4, 0x0($21)\n"
    "	b .L00149F58\n"
    "	addiu $2, $0, -0x21E\n"
    ".L00149F30:\n"
    "	jal net_ring_set_descriptor\n"
    "	daddu $5, $18, $0\n"
    "	bnez $2, .L00149F58\n"
    "	addiu $2, $0, -0x21C\n"
    "	lw $4, 0x0($19)\n"
    "	jal net_ring_set_descriptor\n"
    "	daddu $5, $16, $0\n"
    "	addiu $3, $0, -0x21C\n"
    "	movz $3, $0, $2\n"
    "	daddu $2, $3, $0\n"
    ".L00149F58:\n"
    "	ld $16, 0x20($sp)\n"
    "	ld $17, 0x28($sp)\n"
    "	ld $18, 0x30($sp)\n"
    "	ld $19, 0x38($sp)\n"
    "	ld $20, 0x40($sp)\n"
    "	ld $21, 0x48($sp)\n"
    "	ld $22, 0x50($sp)\n"
    "	ld $23, 0x58($sp)\n"
    "	ld $fp, 0x60($sp)\n"
    "	ld $31, 0x68($sp)\n"
    "	jr $31\n"
    "	addiu $sp, $sp, 0x70\n"
    ".set at\n"
    ".set reorder\n"
    ".end net_connect_rings\n"
);
#endif
/* localdecomp:end net_connect_rings */
