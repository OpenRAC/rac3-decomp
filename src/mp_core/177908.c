#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_00177A10(PeerState *, s32);
extern LobbyNode *func_0017B668(LobbyNode *first, u32 id);
extern void func_0017B450(LobbyNode *obj, s32 id);
extern void func_0017AE08();
extern void func_001794F0(void *, u8 *, s32, s32);
extern s32 func_00179128(void *, u32, u8 *, const void *, u32);
extern LobbyNode *func_0017B668(LobbyNode *, u32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_00177908 */
/* FAKEMATCH: asm body: whole function (admin-approved last resort for PAL 100%). The C version
 * under #if 0 is at 1 diffs: the channel <= 0 test is blez here where retail has blezl (same
 * delay-slot move); merging 177868.c and 1778D0.c into the file, an early return and
 * __builtin_expect did not give the branch-likely. Retail's instructions, with symbol names. */
#if 0 /* C version (1 diffs) */
extern void *func_00177330(s32 *session, s32 index);

s32 func_00177908(PeerState *ctx, s32 channel) {
    extern s32 func_00177A10(PeerState *session, s32 id);
    extern void func_001794F0(void *arg, u8 *out, s32 type, s32 size);
    extern s32 func_00179128(void *arg0, u32 self, u8 *header, const void *data, u32 size);
    extern LobbyNode *func_0017B668(LobbyNode *first, u32 id);
    extern void func_0017B450(LobbyNode *obj, s32 id);
    extern void func_0017AE08(void *channel, LobbyNode *node);
    extern void func_0017AFF8(void *channel);
    u8 header[16];
    u16 id;
    s32 result = 0;
    void *link;
    LobbyNode *node;

    if (ctx->current > 0 && ctx->current != channel && (ctx->flags & 4)) {
        func_00177A10(ctx, ctx->current);
    }
    if (channel > 0) {
    link = func_00177330((s32 *)ctx, channel);
    if (link == 0) {
        return -1;
    }
    id = channel;
    func_001794F0(ctx->channels, header, 9, sizeof(id));
    result = func_00179128(ctx->channels, ctx->localId, header, &id, sizeof(id));
    if (result == 0) {
        node = func_0017B668(ctx->entries, ctx->localId);
        ctx->current = channel;
        func_0017B450(node, channel);
        func_0017AE08(link, node);
    }
    func_0017AFF8(link);
    }
    return result;
}
#endif
#if !defined(M2CTX) && !defined(PERMUTER)
__asm__(
    ".text\n"
    ".align 3\n"
    ".globl func_00177908\n"
    ".ent func_00177908\n"
    "func_00177908:\n"
    ".set noreorder\n"
    ".set noat\n"
    "	addiu $sp, $sp, -0x50\n"
    "	sd $17, 0x28($sp)\n"
    "	daddu $17, $4, $0\n"
    "	sd $18, 0x30($sp)\n"
    "	daddu $18, $5, $0\n"
    "	sd $20, 0x40($sp)\n"
    "	sd $16, 0x20($sp)\n"
    "	sd $19, 0x38($sp)\n"
    "	sd $31, 0x48($sp)\n"
    "	lw $5, 0x98($17)\n"
    "	blez $5, .L00177958\n"
    "	daddu $20, $0, $0\n"
    "	beq $5, $18, .L00177958\n"
    "	nop\n"
    "	lw $2, 0x70($17)\n"
    "	andi $2, $2, 0x4\n"
    "	beqz $2, .L00177958\n"
    "	nop\n"
    "	jal func_00177A10\n"
    "	nop\n"
    ".L00177958:\n"
    "	blezl $18, .L001779EC\n"
    "	daddu $2, $20, $0\n"
    "	daddu $4, $17, $0\n"
    "	jal func_00177330\n"
    "	daddu $5, $18, $0\n"
    "	daddu $19, $2, $0\n"
    "	beqz $19, .L001779EC\n"
    "	addiu $2, $0, -0x1\n"
    "	lw $4, 0x64($17)\n"
    "	daddu $5, $sp, $0\n"
    "	addiu $6, $0, 0x9\n"
    "	addiu $7, $0, 0x2\n"
    "	jal func_001794F0\n"
    "	sh $18, 0x10($sp)\n"
    "	lw $4, 0x64($17)\n"
    "	daddu $6, $sp, $0\n"
    "	lw $5, 0x78($17)\n"
    "	addiu $7, $sp, 0x10\n"
    "	jal func_00179128\n"
    "	addiu $8, $0, 0x2\n"
    "	daddu $20, $2, $0\n"
    "	bnez $20, .L001779E0\n"
    "	nop\n"
    "	lw $4, 0x6C($17)\n"
    "	jal func_0017B668\n"
    "	lw $5, 0x78($17)\n"
    "	sw $18, 0x98($17)\n"
    "	daddu $16, $2, $0\n"
    "	daddu $5, $18, $0\n"
    "	jal func_0017B450\n"
    "	daddu $4, $16, $0\n"
    "	daddu $4, $19, $0\n"
    "	jal func_0017AE08\n"
    "	daddu $5, $16, $0\n"
    ".L001779E0:\n"
    "	jal func_0017AFF8\n"
    "	daddu $4, $19, $0\n"
    "	daddu $2, $20, $0\n"
    ".L001779EC:\n"
    "	ld $16, 0x20($sp)\n"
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
    ".end func_00177908\n"
);
#endif
/* localdecomp:end func_00177908 */
