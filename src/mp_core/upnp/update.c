#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start net_update_discovery */
/* FAKEMATCH: asm body: whole function (admin-approved last resort for PAL 100%). The C version
 * under #if 0 is at 1 diffs: with @ee296 @newas -O2 -G0 (the code's profile; 144 with the
 * file's SN line): the last test, session->transfer before func_00155D00, is beql here and beqz
 * in retail. Compiling 155D00.c through this function as one file fixes the branch but packs
 * the two switch tables together, where retail has other data between them.
 * Retail's instructions, with symbol names. */
#if 0 /* C version (1 diffs) */
#include "structs/mp_dme_item.h"

extern SocketApi *dme_socket_api;
extern s32 upnp_discovery_cached;
extern s32 upnp_device_cached;
extern s32 upnp_ip_cached;
extern s32 upnp_ppp_cached;
extern s32 upnp_discovery_status;
extern s32 upnp_device_status;
extern s32 upnp_ip_status;
extern s32 upnp_ppp_status;
extern s32 upnp_poll_discovery(DmeRequest *, s32 *);
extern s32 upnp_poll_device(DmeRequest *);
extern s32 upnp_poll_service(DmeRequest *);
extern s32 upnp_poll_status(DmeRequest *);
extern s32 upnp_poll_external_address(DmeRequest *);
extern s32 upnp_poll_port_list(DmeRequest *);
extern s32 upnp_poll_add_mapping(DmeRequest *);
extern s32 upnp_poll_verify_mapping(DmeRequest *);
extern s32 upnp_poll_delete_mapping(DmeRequest *);
extern s32 net_poll_external_endpoint(DmeRequest *);
extern s32 net_keep_endpoint_alive(DmeRequest *);
extern s32 upnp_advance(DmeRequest *);

/* net_update_discovery: Poll the session's pending operation or deliver cached discovery
 * results. Advance the next step on success. Return status or 2 for null. */
s32 net_update_discovery(DmeRequest *session) {
    s32 status = 0;
    s32 done;

    if (!session) {
        return 2;
    }
    switch (session->pending) {
    case 0:
        status = net_keep_endpoint_alive(session);
        break;
    case 1:
        if (!upnp_discovery_cached) {
            done = 0;
            status = upnp_poll_discovery(session, &done);
            if (status || done) {
                upnp_discovery_status = status;
                upnp_discovery_cached = 1;
                dme_socket_api->close(session->transfer->socket);
                session->transfer->socket = 0;
                session->transfer->onDiscovery(session, status, session->transfer->id);
                session->transfer->onDiscovery = 0;
                session->pending = 0;
            }
        } else {
            session->transfer->onDiscovery(session, upnp_discovery_status, session->transfer->id);
            session->transfer->onDiscovery = 0;
            session->pending = 0;
        }
        break;
    case 2:
        if (!upnp_device_cached) {
            status = upnp_poll_device(session);
        } else {
            session->transfer->onDevice(session, upnp_device_status, session->transfer->id);
            session->transfer->onDevice = 0;
            session->pending = 0;
        }
        break;
    case 3:
        if ((session->transfer->id & UPNP_WAN_IP) && !upnp_ip_cached) {
            status = upnp_poll_service(session);
        } else if ((session->transfer->id & UPNP_WAN_PPP) && !upnp_ppp_cached) {
            status = upnp_poll_service(session);
        } else {
            if (session->transfer->id & UPNP_WAN_IP) {
                session->transfer->onService(session, upnp_ip_status, session->transfer->id);
            } else {
                session->transfer->onService(session, upnp_ppp_status, session->transfer->id);
            }
            session->transfer->onService = 0;
            session->pending = 0;
        }
        break;
    case 4:
        status = upnp_poll_status(session);
        break;
    case 5:
        status = upnp_poll_external_address(session);
        break;
    case 6:
        status = upnp_poll_port_list(session);
        break;
    case 7:
        status = upnp_poll_add_mapping(session);
        break;
    case 8:
        status = upnp_poll_verify_mapping(session);
        break;
    case 9:
        status = upnp_poll_delete_mapping(session);
        break;
    /* The final UDP probe can free the transfer block from its callback. */
    case 10:
        status = net_poll_external_endpoint(session);
        break;
    }
    if (!status && session->transfer) {
        status = upnp_advance(session);
    }
    return status;
}
#endif
#if !defined(M2CTX) && !defined(PERMUTER)
__asm__(
    ".text\n"
    ".align 3\n"
    ".globl net_update_discovery\n"
    ".ent net_update_discovery\n"
    "net_update_discovery:\n"
    ".set noreorder\n"
    ".set noat\n"
    "	addiu $sp, $sp, -0x30\n"
    "	addiu $2, $0, 0x2\n"
    "	sd $16, 0x10($sp)\n"
    "	daddu $16, $4, $0\n"
    "	sd $17, 0x18($sp)\n"
    "	daddu $17, $0, $0\n"
    "	sd $18, 0x20($sp)\n"
    "	beqz $16, .L00157280\n"
    "	sd $31, 0x28($sp)\n"
    "	lw $3, 0x30($16)\n"
    "	sltiu $2, $3, 0xB\n"
    "	beqz $2, .L0015725C\n"
    "	sll $2, $3, 2\n"
    "	lui $3, %hi(jtbl_001B7C40)\n"
    "	addu $3, $3, $2\n"
    "	lw $3, %lo(jtbl_001B7C40)($3)\n"
    "	jr $3\n"
    "	nop\n"
    "	jal net_keep_endpoint_alive\n"
    "	daddu $4, $16, $0\n"
    "	b .L0015725C\n"
    "	daddu $17, $2, $0\n"
    "	lui $2, %hi(upnp_discovery_cached_short)\n"
    "	addiu $18, $2, %lo(upnp_discovery_cached_short)\n"
    "	lw $3, 0x0($18)\n"
    "	bnel $3, $0, .L001570D0\n"
    "	lw $3, 0x38($16)\n"
    "	daddu $4, $16, $0\n"
    "	daddu $5, $sp, $0\n"
    "	jal upnp_poll_discovery\n"
    "	sw $0, 0x0($sp)\n"
    "	daddu $17, $2, $0\n"
    "	bnez $17, .L00157094\n"
    "	lui $2, %hi(upnp_discovery_status_short)\n"
    "	lw $2, 0x0($sp)\n"
    "	beqz $2, .L0015725C\n"
    "	lui $2, %hi(upnp_discovery_status_short)\n"
    ".L00157094:\n"
    "	addiu $5, $0, 0x1\n"
    "	sw $17, %lo(upnp_discovery_status_short)($2)\n"
    "	lui $4, %hi(dme_socket_api_short)\n"
    "	lw $6, %lo(dme_socket_api_short)($4)\n"
    "	lw $3, 0x38($16)\n"
    "	sw $5, 0x0($18)\n"
    "	lw $2, 0x18($6)\n"
    "	jalr $2\n"
    "	lw $4, 0x0($3)\n"
    "	lw $3, 0x38($16)\n"
    "	daddu $4, $16, $0\n"
    "	daddu $5, $17, $0\n"
    "	b .L001570DC\n"
    "	sw $0, 0x0($3)\n"
    "	nop\n"
    ".L001570D0:\n"
    "	lui $2, %hi(upnp_discovery_status_short)\n"
    "	lw $5, %lo(upnp_discovery_status_short)($2)\n"
    "	daddu $4, $16, $0\n"
    ".L001570DC:\n"
    "	lw $2, 0x2050($3)\n"
    "	jalr $2\n"
    "	lw $6, 0x8($3)\n"
    "	lw $3, 0x38($16)\n"
    "	sw $0, 0x30($16)\n"
    "	b .L0015725C\n"
    "	sw $0, 0x2050($3)\n"
    "	lui $2, %hi(upnp_device_cached_short)\n"
    "	lw $3, %lo(upnp_device_cached_short)($2)\n"
    "	bnel $3, $0, .L00157118\n"
    "	lw $3, 0x38($16)\n"
    "	jal upnp_poll_device\n"
    "	daddu $4, $16, $0\n"
    "	b .L0015725C\n"
    "	daddu $17, $2, $0\n"
    ".L00157118:\n"
    "	lui $2, %hi(upnp_device_status_short)\n"
    "	lw $5, %lo(upnp_device_status_short)($2)\n"
    "	daddu $4, $16, $0\n"
    "	lw $2, 0x2054($3)\n"
    "	jalr $2\n"
    "	lw $6, 0x8($3)\n"
    "	lw $3, 0x38($16)\n"
    "	sw $0, 0x30($16)\n"
    "	b .L0015725C\n"
    "	sw $0, 0x2054($3)\n"
    "	lw $4, 0x38($16)\n"
    "	lw $2, 0x8($4)\n"
    "	andi $2, $2, 0x1000\n"
    "	beqz $2, .L00157170\n"
    "	lui $2, %hi(upnp_ip_cached_short)\n"
    "	lw $3, %lo(upnp_ip_cached_short)($2)\n"
    "	bnel $3, $0, .L00157174\n"
    "	lw $2, 0x8($4)\n"
    "	jal upnp_poll_service\n"
    "	daddu $4, $16, $0\n"
    "	b .L0015725C\n"
    "	daddu $17, $2, $0\n"
    ".L00157170:\n"
    "	lw $2, 0x8($4)\n"
    ".L00157174:\n"
    "	andi $2, $2, 0x800\n"
    "	beqz $2, .L001571A0\n"
    "	lui $2, %hi(upnp_ppp_cached_short)\n"
    "	lw $3, %lo(upnp_ppp_cached_short)($2)\n"
    "	bnel $3, $0, .L001571A4\n"
    "	lw $6, 0x8($4)\n"
    "	jal upnp_poll_service\n"
    "	daddu $4, $16, $0\n"
    "	b .L0015725C\n"
    "	daddu $17, $2, $0\n"
    "	nop\n"
    ".L001571A0:\n"
    "	lw $6, 0x8($4)\n"
    ".L001571A4:\n"
    "	andi $2, $6, 0x1000\n"
    "	beqz $2, .L001571C8\n"
    "	lui $2, %hi(upnp_ip_status_short)\n"
    "	lw $3, 0x2058($4)\n"
    "	lw $5, %lo(upnp_ip_status_short)($2)\n"
    "	jalr $3\n"
    "	daddu $4, $16, $0\n"
    "	b .L001571E0\n"
    "	lw $2, 0x38($16)\n"
    ".L001571C8:\n"
    "	lui $2, %hi(upnp_ppp_status_short)\n"
    "	lw $3, 0x2058($4)\n"
    "	lw $5, %lo(upnp_ppp_status_short)($2)\n"
    "	jalr $3\n"
    "	daddu $4, $16, $0\n"
    "	lw $2, 0x38($16)\n"
    ".L001571E0:\n"
    "	sw $0, 0x30($16)\n"
    "	b .L0015725C\n"
    "	sw $0, 0x2058($2)\n"
    "	nop\n"
    "	jal upnp_poll_status\n"
    "	daddu $4, $16, $0\n"
    "	b .L0015725C\n"
    "	daddu $17, $2, $0\n"
    "	jal upnp_poll_external_address\n"
    "	daddu $4, $16, $0\n"
    "	b .L0015725C\n"
    "	daddu $17, $2, $0\n"
    "	jal upnp_poll_port_list\n"
    "	daddu $4, $16, $0\n"
    "	b .L0015725C\n"
    "	daddu $17, $2, $0\n"
    "	jal upnp_poll_add_mapping\n"
    "	daddu $4, $16, $0\n"
    "	b .L0015725C\n"
    "	daddu $17, $2, $0\n"
    "	jal upnp_poll_verify_mapping\n"
    "	daddu $4, $16, $0\n"
    "	b .L0015725C\n"
    "	daddu $17, $2, $0\n"
    "	jal upnp_poll_delete_mapping\n"
    "	daddu $4, $16, $0\n"
    "	b .L0015725C\n"
    "	daddu $17, $2, $0\n"
    "	jal net_poll_external_endpoint\n"
    "	daddu $4, $16, $0\n"
    "	daddu $17, $2, $0\n"
    ".L0015725C:\n"
    "	bnez $17, .L00157280\n"
    "	daddu $2, $17, $0\n"
    "	lw $2, 0x38($16)\n"
    "	beqz $2, .L00157280\n"
    "	daddu $2, $17, $0\n"
    "	jal upnp_advance\n"
    "	daddu $4, $16, $0\n"
    "	daddu $17, $2, $0\n"
    "	daddu $2, $17, $0\n"
    ".L00157280:\n"
    "	ld $16, 0x10($sp)\n"
    "	ld $17, 0x18($sp)\n"
    "	ld $18, 0x20($sp)\n"
    "	ld $31, 0x28($sp)\n"
    "	jr $31\n"
    "	addiu $sp, $sp, 0x30\n"
    ".set at\n"
    ".set reorder\n"
    ".end net_update_discovery\n"
);
#endif
/* localdecomp:end net_update_discovery */
