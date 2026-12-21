#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 rt_open_platform_socket(s32 *, u32, u32 *, SocketOptions *, s32 *);
/* --- end of declarations from other files --- */

/* localdecomp:start rt_open_platform_socket */
/* FAKEMATCH: asm body: whole function (admin-approved last resort for PAL 100%). The C version
 * under #if 0 is at 27 diffs: measured with @ee296 @newas -O2 -G0 on 161130.c's line (retail is
 * ee-gcc 2.96 code; the committed -G8 flags give 204). timeout and the high half of D_001A2A68
 * swap $s3/$s4, the mode 0 block's temporaries and store order differ, and the retry loop's
 * `return 1` fills another delay slot. Retail's instructions, with symbol names. */
#if 0 /* C version (27 diffs) */

typedef struct {
    s64 capacity;
    s32 mode;
    s32 port;
    AddressRecord address;
    s32 remotePort;
    u8 pad24[0x24];
} SocketOpenParams;

typedef struct {
    u8 pad00[0x20];
    u32 assignedPort;
    u8 pad24[0x28];
} SocketOpenInfo;

extern s32 rt_network_started;
extern u32 rt_local_port_seed;
extern u8 rt_network_rpc_client[];
extern u8 rt_network_rpc_packet[];
extern void *func_0011D534(void *, s32, u32);
extern s32 dme_random_word(void);
extern void rt_pack_ipv4(AddressRecord *, u32);
extern s32 net_queue_socket_create(s32, s32, void **, void *);
extern s32 net_queue_socket_open(s32, s32, void *, s32);
extern s32 net_queue_socket_close(s32, s32, void *, u32);
extern s32 net_socket_control(void *, void *, void *, s32, void *, s32);

/* rt_open_platform_socket: Create a platform handle for the address, port and mode settings.
 * Write the assigned port for an automatic UDP bind and the initial ready flag. Return a
 * status. */
s32 rt_open_platform_socket(s32 *handle, u32 address, u32 *socketPort, SocketOptions *settings, s32 *ready) {
    s32 timeout;
    SocketOpenParams params;
    SocketOpenInfo info;
    void *node;
    s32 enabled;
    s32 openStatus;
    s32 retry;
    s32 port;
    s32 mode;
    s32 kind;

    *handle = 0;
    node = 0;
    if (!rt_network_started) {
        return 5;
    }
    kind = settings->flags;
    *ready = 0;
    if (kind == 0) {
        if (address == 0) {
            return 2;
        }
        if (*socketPort == 0) {
            return 2;
        }
    }
    func_0011D534(&params, 0, sizeof(params));
    /* Socket modes are outgoing stream (0), datagram (1), listening stream (2) and endpoint query (3). */
    if (settings->flags == 0) {
        rt_local_port_seed = dme_random_word();
        params.mode = 1;
        params.remotePort = *socketPort;
        params.port = rt_local_port_seed % 60535 + 5000;
        rt_pack_ipv4(&params.address, address);
        timeout = settings->field08 == 1 ? 0 : 10000;
    } else if (settings->flags == 1) {
        if (settings->capacity <= 0) {
            return 2;
        }
        if (*socketPort == 0) {
            params.port = -1;
        } else {
            params.port = *socketPort;
        }
        timeout = 10000;
        params.remotePort = 0;
        params.capacity = settings->capacity;
        params.mode = 0;
    } else if (settings->flags == 3) {
        params.port = 1;
        timeout = 10000;
        params.mode = 3;
        params.remotePort = 0;
        rt_pack_ipv4(&params.address, address);
    } else if (settings->flags == 2) {
        params.mode = 2;
        params.port = *socketPort;
        timeout = 0;
        params.remotePort = 0;
        rt_pack_ipv4(&params.address, address);
    } else {
        return 3;
    }
    if (net_queue_socket_create((s32)rt_network_rpc_client, (s32)rt_network_rpc_packet, &node, &params)) {
        if (settings->flags) {
            return 1;
        }
        /* Only an outgoing stream retries with a different local port. */
        retry = 0;
        do {
            rt_local_port_seed = dme_random_word();
            retry++;
            params.port = rt_local_port_seed % 60535 + 5000;
            if (!net_queue_socket_create((s32)rt_network_rpc_client, (s32)rt_network_rpc_packet, &node, &params)) {
                goto created;
            }
        } while (retry < 5);
        return 1;
    }
created:
    openStatus = net_queue_socket_open((s32)rt_network_rpc_client, (s32)rt_network_rpc_packet, node, timeout);
    /* A listener may still be waiting for its first connection. */
    if (openStatus != 0 && (openStatus != -500 || settings->flags != 2)) {
        net_queue_socket_close((s32)rt_network_rpc_client, (s32)rt_network_rpc_packet, node, 500);
        return 1;
    }
    mode = settings->flags;
    if (mode == 0 || mode == 2) {
        enabled = 1;
        if (net_socket_control(rt_network_rpc_client, rt_network_rpc_packet, node, 3, &enabled, 4)) {
            return 1;
        }
        mode = settings->flags;
    }
    if (mode == 1 && *socketPort == 0) {
        func_0011D534(&info, 0, sizeof(info));
        if (net_socket_control(rt_network_rpc_client, rt_network_rpc_packet, node, 1, &info, sizeof(info))) {
            return 1;
        }
        mode = settings->flags;
        *socketPort = info.assignedPort;
    }
    if (mode == 0 && settings->field08 == 1) {
        *ready = 0;
    } else {
        *ready = 1;
    }
    *handle = (s32)node;
    return 0;
}
#endif
#if !defined(M2CTX) && !defined(PERMUTER)
__asm__(
    ".text\n"
    ".align 3\n"
    ".globl rt_open_platform_socket\n"
    ".ent rt_open_platform_socket\n"
    "rt_open_platform_socket:\n"
    ".set noreorder\n"
    ".set noat\n"
    "	addiu $sp, $sp, -0x100\n"
    "	lui $2, %hi(rt_network_started_short)\n"
    "	sd $16, 0xB0($sp)\n"
    "	daddu $16, $5, $0\n"
    "	sd $18, 0xC0($sp)\n"
    "	daddu $18, $7, $0\n"
    "	sd $23, 0xE8($sp)\n"
    "	daddu $23, $6, $0\n"
    "	sd $fp, 0xF0($sp)\n"
    "	daddu $fp, $8, $0\n"
    "	sd $17, 0xB8($sp)\n"
    "	sd $19, 0xC8($sp)\n"
    "	sd $20, 0xD0($sp)\n"
    "	sd $21, 0xD8($sp)\n"
    "	sd $22, 0xE0($sp)\n"
    "	sd $31, 0xF8($sp)\n"
    "	sw $4, 0xA8($sp)\n"
    "	sw $0, 0x0($4)\n"
    "	sw $0, 0xA0($sp)\n"
    "	lw $3, %lo(rt_network_started_short)($2)\n"
    "	beqz $3, .L0016146C\n"
    "	addiu $2, $0, 0x5\n"
    "	lw $2, 0x0($18)\n"
    "	bnez $2, .L001611A8\n"
    "	sw $0, 0x0($fp)\n"
    "	beqz $16, .L0016146C\n"
    "	addiu $2, $0, 0x2\n"
    "	lw $3, 0x0($23)\n"
    "	beql $3, $0, .L00161470\n"
    "	ld $16, 0xB0($sp)\n"
    ".L001611A8:\n"
    "	daddu $4, $sp, $0\n"
    "	daddu $5, $0, $0\n"
    "	jal func_0011D534\n"
    "	addiu $6, $0, 0x48\n"
    "	lw $3, 0x0($18)\n"
    "	bnel $3, $0, .L00161220\n"
    "	addiu $6, $0, 0x1\n"
    "	jal dme_random_word\n"
    "	lui $20, %hi(rt_local_port_seed_short)\n"
    "	ori $3, $0, 0xEC77\n"
    "	divu $0, $2, $3\n"
    "	addiu $4, $20, %lo(rt_local_port_seed_short)\n"
    "	daddu $5, $16, $0\n"
    "	sw $2, 0x0($4)\n"
    "	beql $3, $0, .L001611E8\n"
    "	break 0, 7\n"
    ".L001611E8:\n"
    "	lw $2, 0x0($23)\n"
    "	addiu $16, $0, 0x1\n"
    "	addiu $4, $sp, 0x10\n"
    "	sw $16, 0x8($sp)\n"
    "	sw $2, 0x20($sp)\n"
    "	addiu $19, $0, 0x2710\n"
    "	mfhi $6\n"
    "	addiu $6, $6, 0x1388\n"
    "	jal rt_pack_ipv4\n"
    "	sw $6, 0xC($sp)\n"
    "	lw $2, 0x8($18)\n"
    "	xor $2, $2, $16\n"
    "	b .L001612B0\n"
    "	movz $19, $0, $2\n"
    ".L00161220:\n"
    "	bne $3, $6, .L00161260\n"
    "	addiu $2, $0, 0x3\n"
    "	lw $3, 0x4($18)\n"
    "	blez $3, .L0016146C\n"
    "	addiu $2, $0, 0x2\n"
    "	lw $2, 0x0($23)\n"
    "	beql $2, $0, .L00161240\n"
    "	addiu $2, $0, -0x1\n"
    ".L00161240:\n"
    "	sw $2, 0xC($sp)\n"
    "	lw $2, 0x4($18)\n"
    "	addiu $19, $0, 0x2710\n"
    "	sw $0, 0x20($sp)\n"
    "	sd $2, 0x0($sp)\n"
    "	b .L001612B0\n"
    "	sw $0, 0x8($sp)\n"
    "	nop\n"
    ".L00161260:\n"
    "	bne $3, $2, .L00161280\n"
    "	addiu $2, $0, 0x2\n"
    "	daddu $5, $16, $0\n"
    "	addiu $4, $sp, 0x10\n"
    "	sw $6, 0xC($sp)\n"
    "	addiu $19, $0, 0x2710\n"
    "	b .L001612A0\n"
    "	sw $3, 0x8($sp)\n"
    ".L00161280:\n"
    "	bne $3, $2, .L0016146C\n"
    "	addiu $2, $0, 0x3\n"
    "	lw $2, 0x0($23)\n"
    "	daddu $5, $16, $0\n"
    "	addiu $4, $sp, 0x10\n"
    "	sw $3, 0x8($sp)\n"
    "	sw $2, 0xC($sp)\n"
    "	daddu $19, $0, $0\n"
    ".L001612A0:\n"
    "	jal rt_pack_ipv4\n"
    "	sw $0, 0x20($sp)\n"
    "	b .L001612B4\n"
    "	lui $21, %hi(rt_network_rpc_client_short)\n"
    ".L001612B0:\n"
    "	lui $21, %hi(rt_network_rpc_client_short)\n"
    ".L001612B4:\n"
    "	lui $22, %hi(rt_network_rpc_packet_short)\n"
    "	addiu $4, $21, %lo(rt_network_rpc_client_short)\n"
    "	addiu $5, $22, %lo(rt_network_rpc_packet_short)\n"
    "	addiu $6, $sp, 0xA0\n"
    "	jal net_queue_socket_create\n"
    "	daddu $7, $sp, $0\n"
    "	beqz $2, .L0016134C\n"
    "	addiu $16, $21, %lo(rt_network_rpc_client_short)\n"
    "	lw $2, 0x0($18)\n"
    "	bnez $2, .L0016146C\n"
    "	addiu $2, $0, 0x1\n"
    "	daddu $17, $0, $0\n"
    "	lui $20, %hi(rt_local_port_seed_short)\n"
    "	ori $16, $0, 0xEC77\n"
    "	nop\n"
    ".L001612F0:\n"
    "	jal dme_random_word\n"
    "	nop\n"
    "	addiu $4, $21, %lo(rt_network_rpc_client_short)\n"
    "	divu $0, $2, $16\n"
    "	addiu $5, $22, %lo(rt_network_rpc_packet_short)\n"
    "	addiu $6, $sp, 0xA0\n"
    "	daddu $7, $sp, $0\n"
    "	sw $2, %lo(rt_local_port_seed_short)($20)\n"
    "	beql $16, $0, .L00161318\n"
    "	break 0, 7\n"
    ".L00161318:\n"
    "	addiu $17, $17, 0x1\n"
    "	mfhi $3\n"
    "	addiu $3, $3, 0x1388\n"
    "	jal net_queue_socket_create\n"
    "	sw $3, 0xC($sp)\n"
    "	beqz $2, .L00161348\n"
    "	slti $3, $17, 0x5\n"
    "	bnez $3, .L001612F0\n"
    "	addiu $2, $0, 0x1\n"
    "	b .L0016146C\n"
    "	nop\n"
    "	nop\n"
    ".L00161348:\n"
    "	addiu $16, $21, %lo(rt_network_rpc_client_short)\n"
    ".L0016134C:\n"
    "	addiu $17, $22, %lo(rt_network_rpc_packet_short)\n"
    "	lw $6, 0xA0($sp)\n"
    "	daddu $7, $19, $0\n"
    "	daddu $4, $16, $0\n"
    "	jal net_queue_socket_open\n"
    "	daddu $5, $17, $0\n"
    "	daddu $3, $2, $0\n"
    "	beqz $3, .L001613A0\n"
    "	addiu $2, $0, -0x1F4\n"
    "	bne $3, $2, .L00161388\n"
    "	lw $6, 0xA0($sp)\n"
    "	lw $3, 0x0($18)\n"
    "	addiu $2, $0, 0x2\n"
    "	beq $3, $2, .L001613A4\n"
    "	nop\n"
    ".L00161388:\n"
    "	daddu $4, $16, $0\n"
    "	daddu $5, $17, $0\n"
    "	jal net_queue_socket_close\n"
    "	addiu $7, $0, 0x1F4\n"
    "	b .L0016146C\n"
    "	addiu $2, $0, 0x1\n"
    ".L001613A0:\n"
    "	lw $3, 0x0($18)\n"
    ".L001613A4:\n"
    "	beqz $3, .L001613B4\n"
    "	addiu $2, $0, 0x2\n"
    "	bne $3, $2, .L001613E4\n"
    "	addiu $2, $0, 0x1\n"
    ".L001613B4:\n"
    "	lw $6, 0xA0($sp)\n"
    "	addiu $2, $0, 0x1\n"
    "	addiu $4, $21, %lo(rt_network_rpc_client_short)\n"
    "	addiu $5, $22, %lo(rt_network_rpc_packet_short)\n"
    "	addiu $7, $0, 0x3\n"
    "	addiu $8, $sp, 0xA4\n"
    "	addiu $9, $0, 0x4\n"
    "	jal net_socket_control\n"
    "	sw $2, 0xA4($sp)\n"
    "	bnez $2, .L0016146C\n"
    "	addiu $2, $0, 0x1\n"
    "	lw $3, 0x0($18)\n"
    ".L001613E4:\n"
    "	bne $3, $2, .L00161438\n"
    "	nop\n"
    "	lw $2, 0x0($23)\n"
    "	bnez $2, .L00161438\n"
    "	addiu $16, $sp, 0x50\n"
    "	daddu $5, $0, $0\n"
    "	daddu $4, $16, $0\n"
    "	jal func_0011D534\n"
    "	addiu $6, $0, 0x4C\n"
    "	addiu $4, $21, %lo(rt_network_rpc_client_short)\n"
    "	lw $6, 0xA0($sp)\n"
    "	addiu $5, $22, %lo(rt_network_rpc_packet_short)\n"
    "	daddu $8, $16, $0\n"
    "	addiu $7, $0, 0x1\n"
    "	jal net_socket_control\n"
    "	addiu $9, $0, 0x4C\n"
    "	bnez $2, .L0016146C\n"
    "	addiu $2, $0, 0x1\n"
    "	lw $2, 0x70($sp)\n"
    "	lw $3, 0x0($18)\n"
    "	sw $2, 0x0($23)\n"
    ".L00161438:\n"
    "	bnez $3, .L00161458\n"
    "	addiu $2, $0, 0x1\n"
    "	lw $3, 0x8($18)\n"
    "	bnel $3, $2, .L0016145C\n"
    "	sw $2, 0x0($fp)\n"
    "	b .L0016145C\n"
    "	sw $0, 0x0($fp)\n"
    "	nop\n"
    ".L00161458:\n"
    "	sw $2, 0x0($fp)\n"
    ".L0016145C:\n"
    "	lw $3, 0xA0($sp)\n"
    "	daddu $2, $0, $0\n"
    "	lw $4, 0xA8($sp)\n"
    "	sw $3, 0x0($4)\n"
    ".L0016146C:\n"
    "	ld $16, 0xB0($sp)\n"
    ".L00161470:\n"
    "	ld $17, 0xB8($sp)\n"
    "	ld $18, 0xC0($sp)\n"
    "	ld $19, 0xC8($sp)\n"
    "	ld $20, 0xD0($sp)\n"
    "	ld $21, 0xD8($sp)\n"
    "	ld $22, 0xE0($sp)\n"
    "	ld $23, 0xE8($sp)\n"
    "	ld $fp, 0xF0($sp)\n"
    "	ld $31, 0xF8($sp)\n"
    "	jr $31\n"
    "	addiu $sp, $sp, 0x100\n"
    "	nop\n"
    ".set at\n"
    ".set reorder\n"
    ".end rt_open_platform_socket\n"
);
#endif
/* localdecomp:end rt_open_platform_socket */
