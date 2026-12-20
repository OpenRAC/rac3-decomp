#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void func_0017AE08();
extern void func_0017AE08(PeerRoom *, LobbyNode *);
/* --- end of declarations from other files --- */

/* localdecomp:start func_0017AE08 */
/* FAKEMATCH: asm body: whole function (admin-approved last resort for PAL 100%). The C version
 * under #if 0 is at 4 diffs: the free-entry test (request->flags == 0) branches to the loop's
 * count test with the slt stolen from it into its delay slot, where retail branches onto the slt
 * and fills the slot with the count copy (move $a0, $v1); for, while, split tests and goto forms
 * all give the same bytes. Retail's instructions, with symbol names. */
#if 0 /* C version (4 diffs) */
extern s32 func_00177CA0(const u32 *session, u32 *out);
extern u32 func_00177CB0(const u32 *session);
extern s32 func_00179570(PeerRoom *room);
extern void func_00178E30(PeerState *session, LobbyRequest *request, u32 flags, u32 id);

void func_0017AE08(PeerRoom *room, LobbyNode *node) {
    extern void func_0017B6B0(ChannelChain *list, LobbyNode *item);
    u32 host = 0xFFFF;
    s32 i;
    u32 id;
    LobbyRequest *request;

    if (room == 0) {
        return;
    }
    func_00177CA0((u32 *)room->transport, &host);
    func_0017B6B0(&room->chain, node);
    if (room->id <= 0) {
        return;
    }
    if (node->payload.params.id == host) {
        return;
    }
    if (room->id != func_00177CB0((u32 *)room->transport)) {
        return;
    }
    if (room->enabled != 0) {
        return;
    }
    i = 0;
    id = node->payload.params.id;
    request = room->entries;
    while (i < room->count) {
        if (request->id == id || request->flags == 0) {
            break;
        }
        i++;
        request++;
    }
    if (i >= room->count) {
        func_00179570(room);
        request = &room->entries[i];
    }
    func_00178E30(room->transport, request, 2, id);
}
#endif
#if !defined(M2CTX) && !defined(PERMUTER)
__asm__(
    ".text\n"
    ".align 3\n"
    ".globl func_0017AE08\n"
    ".ent func_0017AE08\n"
    "func_0017AE08:\n"
    ".set noreorder\n"
    ".set noat\n"
    "	addiu $sp, $sp, -0x30\n"
    "	ori $2, $0, 0xFFFF\n"
    "	sd $16, 0x10($sp)\n"
    "	daddu $16, $4, $0\n"
    "	sd $18, 0x20($sp)\n"
    "	daddu $18, $5, $0\n"
    "	sd $17, 0x18($sp)\n"
    "	sd $31, 0x28($sp)\n"
    "	beqz $16, .L0017AF1C\n"
    "	sw $2, 0x0($sp)\n"
    "	lw $4, 0x8($16)\n"
    "	jal func_00177CA0\n"
    "	daddu $5, $sp, $0\n"
    "	addiu $4, $16, 0x50\n"
    "	jal func_0017B6B0\n"
    "	daddu $5, $18, $0\n"
    "	lw $2, 0xC($16)\n"
    "	blezl $2, .L0017AF20\n"
    "	ld $16, 0x10($sp)\n"
    "	lw $3, 0x34($18)\n"
    "	lw $2, 0x0($sp)\n"
    "	beql $3, $2, .L0017AF20\n"
    "	ld $16, 0x10($sp)\n"
    "	jal func_00177CB0\n"
    "	lw $4, 0x8($16)\n"
    "	lw $3, 0xC($16)\n"
    "	bnel $3, $2, .L0017AF20\n"
    "	ld $16, 0x10($sp)\n"
    "	lw $2, 0x58($16)\n"
    "	bnel $2, $0, .L0017AF20\n"
    "	ld $16, 0x10($sp)\n"
    "	lw $3, 0x5C($16)\n"
    "	daddu $17, $0, $0\n"
    "	lw $18, 0x34($18)\n"
    "	blez $3, .L0017AEF0\n"
    "	lw $5, 0x60($16)\n"
    "	lw $2, 0x0($5)\n"
    "	beq $2, $18, .L0017AEE8\n"
    "	slt $2, $17, $3\n"
    "	lw $2, 0x8($5)\n"
    "	beqz $2, .L0017AEE4\n"
    "	daddu $4, $3, $0\n"
    "	addiu $17, $17, 0x1\n"
    "	nop\n"
    ".L0017AEB8:\n"
    "	slt $2, $17, $4\n"
    "	beqz $2, .L0017AEF0\n"
    "	addiu $5, $5, 0x14\n"
    "	lw $2, 0x0($5)\n"
    "	beq $2, $18, .L0017AEE8\n"
    "	slt $2, $17, $3\n"
    "	lw $2, 0x8($5)\n"
    "	nop\n"
    "	nop\n"
    "	.word 0x5440FFF6\n" /* bnel $2, $0, .L0017AEB8 -- raw so ee-as can't pad the short loop */
    "	addiu $17, $17, 0x1\n"
    ".L0017AEE4:\n"
    "	slt $2, $17, $3\n"
    ".L0017AEE8:\n"
    "	bnel $2, $0, .L0017AF10\n"
    "	lw $4, 0x8($16)\n"
    ".L0017AEF0:\n"
    "	jal func_00179570\n"
    "	daddu $4, $16, $0\n"
    "	sll $3, $17, 2\n"
    "	addu $3, $3, $17\n"
    "	lw $2, 0x60($16)\n"
    "	sll $3, $3, 2\n"
    "	addu $5, $2, $3\n"
    "	lw $4, 0x8($16)\n"
    ".L0017AF10:\n"
    "	daddu $7, $18, $0\n"
    "	jal func_00178E30\n"
    "	addiu $6, $0, 0x2\n"
    ".L0017AF1C:\n"
    "	ld $16, 0x10($sp)\n"
    ".L0017AF20:\n"
    "	ld $17, 0x18($sp)\n"
    "	ld $18, 0x20($sp)\n"
    "	ld $31, 0x28($sp)\n"
    "	jr $31\n"
    "	addiu $sp, $sp, 0x30\n"
    "	nop\n"
    ".set at\n"
    ".set reorder\n"
    ".end func_0017AE08\n"
);
#endif
/* localdecomp:end func_0017AE08 */
