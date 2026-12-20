#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_00157000 */
/* FAKEMATCH: asm body: whole function (admin-approved last resort for PAL 100%). The C version
 * under #if 0 is at 1 diffs: with @ee296 @newas -O2 -G0 (the code's profile; 144 with the
 * file's SN line): the last test, session->transfer before func_00155D00, is beql here and beqz
 * in retail. Compiling 155D00.c through this function as one file fixes the branch but packs
 * the two switch tables together, where retail has other data between them.
 * Retail's instructions, with symbol names. */
#if 0 /* C version (1 diffs) */
#include "structs/mp_dme_item.h"

extern SocketApi *D_001A1B6C;
extern s32 D_001A27E4;
extern s32 D_001A27E8;
extern s32 D_001A27EC;
extern s32 D_001A27F0;
extern s32 D_001A27F4;
extern s32 D_001A27F8;
extern s32 D_001A27FC;
extern s32 D_001A2800;
extern s32 func_00154288(DmeRequest *, s32 *);
extern s32 func_00154898(DmeRequest *);
extern s32 func_001549D8(DmeRequest *);
extern s32 func_00154B88(DmeRequest *);
extern s32 func_00154EA8(DmeRequest *);
extern s32 func_00155120(DmeRequest *);
extern s32 func_00155608(DmeRequest *);
extern s32 func_001556E8(DmeRequest *);
extern s32 func_00155960(DmeRequest *);
extern s32 func_00155A60(DmeRequest *);
extern s32 func_00155C70(DmeRequest *);
extern s32 func_00155D00(DmeRequest *);

/* Advance the pending UPnP operation; when it has finished, start the next step. */
s32 func_00157000(DmeRequest *session) {
    s32 status = 0;
    s32 done;

    if (!session) {
        return 2;
    }
    switch (session->pending) {
    case 0:
        status = func_00155C70(session);
        break;
    case 1:
        if (!D_001A27E4) {
            done = 0;
            status = func_00154288(session, &done);
            if (status || done) {
                D_001A27F4 = status;
                D_001A27E4 = 1;
                D_001A1B6C->close(session->transfer->socket);
                session->transfer->socket = 0;
                session->transfer->onDiscovery(session, status, session->transfer->id);
                session->transfer->onDiscovery = 0;
                session->pending = 0;
            }
        } else {
            session->transfer->onDiscovery(session, D_001A27F4, session->transfer->id);
            session->transfer->onDiscovery = 0;
            session->pending = 0;
        }
        break;
    case 2:
        if (!D_001A27E8) {
            status = func_00154898(session);
        } else {
            session->transfer->onDevice(session, D_001A27F8, session->transfer->id);
            session->transfer->onDevice = 0;
            session->pending = 0;
        }
        break;
    case 3:
        if ((session->transfer->id & UPNP_WAN_IP) && !D_001A27EC) {
            status = func_001549D8(session);
        } else if ((session->transfer->id & UPNP_WAN_PPP) && !D_001A27F0) {
            status = func_001549D8(session);
        } else {
            if (session->transfer->id & UPNP_WAN_IP) {
                session->transfer->onService(session, D_001A27FC, session->transfer->id);
            } else {
                session->transfer->onService(session, D_001A2800, session->transfer->id);
            }
            session->transfer->onService = 0;
            session->pending = 0;
        }
        break;
    case 4:
        status = func_00154B88(session);
        break;
    case 5:
        status = func_00154EA8(session);
        break;
    case 6:
        status = func_00155120(session);
        break;
    case 7:
        status = func_00155608(session);
        break;
    case 8:
        status = func_001556E8(session);
        break;
    case 9:
        status = func_00155960(session);
        break;
    case 10:
        status = func_00155A60(session);
        break;
    }
    if (!status && session->transfer) {
        status = func_00155D00(session);
    }
    return status;
}
#endif
#if !defined(M2CTX) && !defined(PERMUTER)
__asm__(
    ".text\n"
    ".align 3\n"
    ".globl func_00157000\n"
    ".ent func_00157000\n"
    "func_00157000:\n"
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
    "	jal func_00155C70\n"
    "	daddu $4, $16, $0\n"
    "	b .L0015725C\n"
    "	daddu $17, $2, $0\n"
    "	lui $2, %hi(D_1A27E4)\n"
    "	addiu $18, $2, %lo(D_1A27E4)\n"
    "	lw $3, 0x0($18)\n"
    "	bnel $3, $0, .L001570D0\n"
    "	lw $3, 0x38($16)\n"
    "	daddu $4, $16, $0\n"
    "	daddu $5, $sp, $0\n"
    "	jal func_00154288\n"
    "	sw $0, 0x0($sp)\n"
    "	daddu $17, $2, $0\n"
    "	bnez $17, .L00157094\n"
    "	lui $2, %hi(D_1A27F4)\n"
    "	lw $2, 0x0($sp)\n"
    "	beqz $2, .L0015725C\n"
    "	lui $2, %hi(D_1A27F4)\n"
    ".L00157094:\n"
    "	addiu $5, $0, 0x1\n"
    "	sw $17, %lo(D_1A27F4)($2)\n"
    "	lui $4, %hi(D_1A1B6C)\n"
    "	lw $6, %lo(D_1A1B6C)($4)\n"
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
    "	lui $2, %hi(D_1A27F4)\n"
    "	lw $5, %lo(D_1A27F4)($2)\n"
    "	daddu $4, $16, $0\n"
    ".L001570DC:\n"
    "	lw $2, 0x2050($3)\n"
    "	jalr $2\n"
    "	lw $6, 0x8($3)\n"
    "	lw $3, 0x38($16)\n"
    "	sw $0, 0x30($16)\n"
    "	b .L0015725C\n"
    "	sw $0, 0x2050($3)\n"
    "	lui $2, %hi(D_1A27E8)\n"
    "	lw $3, %lo(D_1A27E8)($2)\n"
    "	bnel $3, $0, .L00157118\n"
    "	lw $3, 0x38($16)\n"
    "	jal func_00154898\n"
    "	daddu $4, $16, $0\n"
    "	b .L0015725C\n"
    "	daddu $17, $2, $0\n"
    ".L00157118:\n"
    "	lui $2, %hi(D_1A27F8)\n"
    "	lw $5, %lo(D_1A27F8)($2)\n"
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
    "	lui $2, %hi(D_1A27EC)\n"
    "	lw $3, %lo(D_1A27EC)($2)\n"
    "	bnel $3, $0, .L00157174\n"
    "	lw $2, 0x8($4)\n"
    "	jal func_001549D8\n"
    "	daddu $4, $16, $0\n"
    "	b .L0015725C\n"
    "	daddu $17, $2, $0\n"
    ".L00157170:\n"
    "	lw $2, 0x8($4)\n"
    ".L00157174:\n"
    "	andi $2, $2, 0x800\n"
    "	beqz $2, .L001571A0\n"
    "	lui $2, %hi(D_1A27F0)\n"
    "	lw $3, %lo(D_1A27F0)($2)\n"
    "	bnel $3, $0, .L001571A4\n"
    "	lw $6, 0x8($4)\n"
    "	jal func_001549D8\n"
    "	daddu $4, $16, $0\n"
    "	b .L0015725C\n"
    "	daddu $17, $2, $0\n"
    "	nop\n"
    ".L001571A0:\n"
    "	lw $6, 0x8($4)\n"
    ".L001571A4:\n"
    "	andi $2, $6, 0x1000\n"
    "	beqz $2, .L001571C8\n"
    "	lui $2, %hi(D_1A27FC)\n"
    "	lw $3, 0x2058($4)\n"
    "	lw $5, %lo(D_1A27FC)($2)\n"
    "	jalr $3\n"
    "	daddu $4, $16, $0\n"
    "	b .L001571E0\n"
    "	lw $2, 0x38($16)\n"
    ".L001571C8:\n"
    "	lui $2, %hi(D_1A2800)\n"
    "	lw $3, 0x2058($4)\n"
    "	lw $5, %lo(D_1A2800)($2)\n"
    "	jalr $3\n"
    "	daddu $4, $16, $0\n"
    "	lw $2, 0x38($16)\n"
    ".L001571E0:\n"
    "	sw $0, 0x30($16)\n"
    "	b .L0015725C\n"
    "	sw $0, 0x2058($2)\n"
    "	nop\n"
    "	jal func_00154B88\n"
    "	daddu $4, $16, $0\n"
    "	b .L0015725C\n"
    "	daddu $17, $2, $0\n"
    "	jal func_00154EA8\n"
    "	daddu $4, $16, $0\n"
    "	b .L0015725C\n"
    "	daddu $17, $2, $0\n"
    "	jal func_00155120\n"
    "	daddu $4, $16, $0\n"
    "	b .L0015725C\n"
    "	daddu $17, $2, $0\n"
    "	jal func_00155608\n"
    "	daddu $4, $16, $0\n"
    "	b .L0015725C\n"
    "	daddu $17, $2, $0\n"
    "	jal func_001556E8\n"
    "	daddu $4, $16, $0\n"
    "	b .L0015725C\n"
    "	daddu $17, $2, $0\n"
    "	jal func_00155960\n"
    "	daddu $4, $16, $0\n"
    "	b .L0015725C\n"
    "	daddu $17, $2, $0\n"
    "	jal func_00155A60\n"
    "	daddu $4, $16, $0\n"
    "	daddu $17, $2, $0\n"
    ".L0015725C:\n"
    "	bnez $17, .L00157280\n"
    "	daddu $2, $17, $0\n"
    "	lw $2, 0x38($16)\n"
    "	beqz $2, .L00157280\n"
    "	daddu $2, $17, $0\n"
    "	jal func_00155D00\n"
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
    ".end func_00157000\n"
);
#endif
/* localdecomp:end func_00157000 */
