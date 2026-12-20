#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_00160740(void *);
/* --- end of declarations from other files --- */

typedef struct { u8 bytes[4]; } QueryAddress;
typedef struct { QueryAddress addresses[16]; u32 count; s32 status; } QueryResponse;

/* The pending name query at D_001D3A18 (0x220 bytes, see 00160668). */
typedef struct {
    DmeItem *handle;
    DmeTime timer;
    u32 destination;
    u8 payload[0x200];
    u32 length;
    u16 id;
    u8 pad216[2];
    u32 attempts;
    void (*callback)(QueryResponse *);
} PendingQuery;

extern u8 D_001D3728[0x200];
extern QueryResponse D_001D3928;
s32 func_001608E0(PendingQuery *, u8 *, u32, u32 *, u32 *);
s32 func_00160A48(PendingQuery *, u8 *, u32, u32 *);
s32 func_00160AE0(PendingQuery *, u8 *, u32, u32 *, QueryAddress *, u32 *);
extern void *func_0011D534(void *, s32, u32);
extern s32 func_001523F0(u8 *, u8 *);
extern s32 func_00152540(u8 *, u16 *);
extern void func_0015FC18(DmeItem *);
extern s32 func_0015FFA8(DmeItem *, u32 *, s32 *, void *, u32, u32 *);

/* localdecomp:start func_00160740 */
/* FAKEMATCH: asm body: whole function (admin-approved last resort for PAL 100%). The C version
 * under #if 0 is at 63 diffs: query and response sit in $s0/$s1 where retail has $s1/$s0 (the
 * other saved registers shift with them) and the answer loop is not rotated as retail's is (for,
 * goto and do-while forms give 63-105). Retail's instructions, with symbol names. */
#if 0 /* C version (63 diffs) */
s32 func_00160740(void *state)
{
    PendingQuery *query = state;
    u32 address;
    s32 port;
    u32 received = 0;
    u32 pos = 0;
    u32 answers = 0;
    QueryResponse *response;
    s32 result;
    u32 i;

    if (query->callback != 0) {
        address = 0;
        port = 0;
        func_0015FFA8(query->handle, &address, &port, D_001D3728, sizeof(D_001D3728), &received);
        if (received != 0) {
            response = &D_001D3928;
            func_0011D534(response, 0, sizeof(*response));
            if (address != query->destination) {
                return 0;
            }
            if (port != 0x35) {
                return 0;
            }
            if (received < 12) {
                return 0;
            }
            result = func_001608E0(query, D_001D3728, received, &pos, &answers);
            if (result != 0) {
            fail:
                response->status = result;
                query->callback(response);
                func_0015FC18(query->handle);
                func_0011D534(query, 0, sizeof(*query));
                return 0;
            }
            i = 0;
        next:
            if (i < answers) {
                result = func_00160AE0(query, D_001D3728, received, &pos,
                                       &response->addresses[response->count], &response->count);
                if (result != 0) {
                    goto fail;
                }
                i++;
                goto next;
            }
            D_001D3928.status = result;
            query->callback(&D_001D3928);
            func_0015FC18(query->handle);
            func_0011D534(query, 0, sizeof(*query));
        }
    }
    return 0;
}
#endif
#if !defined(M2CTX) && !defined(PERMUTER)
__asm__(
    ".text\n"
    ".align 3\n"
    ".globl func_00160740\n"
    ".ent func_00160740\n"
    "func_00160740:\n"
    ".set noreorder\n"
    ".set noat\n"
    "	addiu $sp, $sp, -0x50\n"
    "	sd $17, 0x28($sp)\n"
    "	daddu $17, $4, $0\n"
    "	sd $16, 0x20($sp)\n"
    "	sd $18, 0x30($sp)\n"
    "	sd $19, 0x38($sp)\n"
    "	sd $20, 0x40($sp)\n"
    "	sd $31, 0x48($sp)\n"
    "	sw $0, 0x8($sp)\n"
    "	lw $2, 0x21C($17)\n"
    "	sw $0, 0xC($sp)\n"
    "	beqz $2, .L001608B8\n"
    "	sw $0, 0x10($sp)\n"
    "	lui $19, %hi(D_1D3728)\n"
    "	lw $4, 0x0($17)\n"
    "	addiu $18, $19, %lo(D_1D3728)\n"
    "	daddu $5, $sp, $0\n"
    "	addiu $6, $sp, 0x4\n"
    "	daddu $7, $18, $0\n"
    "	addiu $8, $0, 0x200\n"
    "	addiu $9, $sp, 0x8\n"
    "	sw $0, 0x0($sp)\n"
    "	jal func_0015FFA8\n"
    "	sw $0, 0x4($sp)\n"
    "	lw $3, 0x8($sp)\n"
    "	beqz $3, .L001608B8\n"
    "	lui $20, %hi(D_1D3928)\n"
    "	daddu $5, $0, $0\n"
    "	addiu $16, $20, %lo(D_1D3928)\n"
    "	addiu $6, $0, 0x48\n"
    "	jal func_0011D534\n"
    "	daddu $4, $16, $0\n"
    "	lw $4, 0xC($17)\n"
    "	lw $3, 0x0($sp)\n"
    "	bne $3, $4, .L001608BC\n"
    "	daddu $2, $0, $0\n"
    "	lw $4, 0x4($sp)\n"
    "	addiu $3, $0, 0x35\n"
    "	bnel $4, $3, .L001608C0\n"
    "	ld $16, 0x20($sp)\n"
    "	lw $6, 0x8($sp)\n"
    "	sltiu $3, $6, 0xC\n"
    "	bnel $3, $0, .L001608C0\n"
    "	ld $16, 0x20($sp)\n"
    "	daddu $5, $18, $0\n"
    "	daddu $4, $17, $0\n"
    "	addiu $7, $sp, 0xC\n"
    "	jal func_001608E0\n"
    "	addiu $8, $sp, 0x10\n"
    "	daddu $3, $2, $0\n"
    "	beqz $3, .L00160840\n"
    "	lw $2, 0x10($sp)\n"
    "	sw $3, 0x44($16)\n"
    ".L00160814:\n"
    "	lw $2, 0x21C($17)\n"
    "	jalr $2\n"
    "	daddu $4, $16, $0\n"
    "	jal func_0015FC18\n"
    "	lw $4, 0x0($17)\n"
    "	daddu $4, $17, $0\n"
    "	daddu $5, $0, $0\n"
    "	jal func_0011D534\n"
    "	addiu $6, $0, 0x220\n"
    "	b .L001608BC\n"
    "	daddu $2, $0, $0\n"
    ".L00160840:\n"
    "	sltu $2, $3, $2\n"
    "	beqz $2, .L00160890\n"
    "	daddu $18, $0, $0\n"
    "	lw $8, 0x40($16)\n"
    ".L00160850:\n"
    "	daddu $4, $17, $0\n"
    "	lw $6, 0x8($sp)\n"
    "	addiu $5, $19, %lo(D_1D3728)\n"
    "	sll $8, $8, 2\n"
    "	addiu $7, $sp, 0xC\n"
    "	addu $8, $8, $16\n"
    "	jal func_00160AE0\n"
    "	addiu $9, $16, 0x40\n"
    "	daddu $3, $2, $0\n"
    "	bnel $3, $0, .L00160814\n"
    "	sw $3, 0x44($16)\n"
    "	lw $2, 0x10($sp)\n"
    "	addiu $18, $18, 0x1\n"
    "	sltu $2, $18, $2\n"
    "	.word 0x5440FFF1\n" /* bnel $2, $0, .L00160850 -- raw so ee-as can't pad the short loop */
    "	lw $8, 0x40($16)\n"
    ".L00160890:\n"
    "	addiu $4, $20, %lo(D_1D3928)\n"
    "	lw $2, 0x21C($17)\n"
    "	jalr $2\n"
    "	sw $3, 0x44($4)\n"
    "	jal func_0015FC18\n"
    "	lw $4, 0x0($17)\n"
    "	daddu $4, $17, $0\n"
    "	daddu $5, $0, $0\n"
    "	jal func_0011D534\n"
    "	addiu $6, $0, 0x220\n"
    ".L001608B8:\n"
    "	daddu $2, $0, $0\n"
    ".L001608BC:\n"
    "	ld $16, 0x20($sp)\n"
    ".L001608C0:\n"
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
    ".end func_00160740\n"
);
#endif
/* localdecomp:end func_00160740 */
/* localdecomp:start func_001608E0 */
s32 func_001608E0(PendingQuery *query, u8 *buf, u32 length, u32 *pos, u32 *answers)
{
    u16 count = 0;
    u16 total = 0;
    u32 i;
    s32 result;

    func_00152540(buf + *pos, &count);
    *pos += 2;
    if (count != query->id) {
        return 0x10;
    }
    func_00152540(buf + *pos, &count);
    *pos += 2;
    if (count & 0xF) {
        if ((count & 0xF) == 3) {
            return 0x13;
        }
        return 0x12;
    }
    if (!(count & 0x8000)) {
        return 0x12;
    }
    func_00152540(buf + *pos, &count);
    *pos += 2;
    func_00152540(buf + *pos, &total);
    *pos += 2;
    *answers = total;
    *pos += 4;
    if (length < *pos) {
        return 0x10;
    }
    for (i = 0; i < count; i++) {
        result = func_00160A48(query, buf, length, pos);
        if (result != 0) {
            return result;
        }
    }
    return (length < *pos) << 4;
}
/* localdecomp:end func_001608E0 */
/* localdecomp:start func_00160A48 */
/* FAKEMATCH: asm body: whole function (admin-approved last resort for PAL 100%). The C version
 * under #if 0 is at 2 diffs: in the tail retail schedules `addiu $v1, $v1, 5` (*pos += 5) before
 * `addiu $v0, $zero, 0x11`; this C gives the reverse order (ternary, result variable, local
 * position and asm barriers do not change it). Retail's instructions, with symbol names. */
#if 0 /* C version (2 diffs) */
s32 func_00160A48(PendingQuery *query, u8 *buf, u32 length, u32 *pos)
{
    u8 size = 0;

    do {
        func_001523F0(buf + *pos, &size);
        if (size == 0) {
            goto end;
        }
        *pos += size + 1;
    } while (length >= *pos);
    return 0x11;
end:
    *pos += 5;
    if (length < *pos) {
        return 0x11;
    }
    return 0;
}
#endif
#if !defined(M2CTX) && !defined(PERMUTER)
__asm__(
    ".text\n"
    ".align 3\n"
    ".globl func_00160A48\n"
    ".ent func_00160A48\n"
    "func_00160A48:\n"
    ".set noreorder\n"
    ".set noat\n"
    "	addiu $sp, $sp, -0x30\n"
    "	sd $31, 0x28($sp)\n"
    "	sb $0, 0x0($sp)\n"
    "	sd $16, 0x10($sp)\n"
    "	daddu $16, $7, $0\n"
    "	sd $17, 0x18($sp)\n"
    "	daddu $17, $6, $0\n"
    "	sd $18, 0x20($sp)\n"
    "	daddu $18, $5, $0\n"
    "	nop\n"
    ".L00160A70:\n"
    "	lw $4, 0x0($16)\n"
    "	daddu $5, $sp, $0\n"
    "	jal func_001523F0\n"
    "	addu $4, $18, $4\n"
    "	lbu $3, 0x0($sp)\n"
    "	beqz $3, .L00160AB0\n"
    "	daddu $2, $3, $0\n"
    "	lw $3, 0x0($16)\n"
    "	addiu $2, $2, 0x1\n"
    "	addu $3, $3, $2\n"
    "	sltu $4, $17, $3\n"
    "	.word 0x1080FFF4\n" /* beqz $4, .L00160A70 -- raw so ee-as can't pad the short loop */
    "	sw $3, 0x0($16)\n"
    "	b .L00160AC8\n"
    "	addiu $2, $0, 0x11\n"
    "	nop\n"
    ".L00160AB0:\n"
    "	lw $3, 0x0($16)\n"
    "	addiu $3, $3, 0x5\n"
    "	addiu $2, $0, 0x11\n"
    "	sltu $4, $17, $3\n"
    "	sw $3, 0x0($16)\n"
    "	movz $2, $0, $4\n"
    ".L00160AC8:\n"
    "	ld $16, 0x10($sp)\n"
    "	ld $17, 0x18($sp)\n"
    "	ld $18, 0x20($sp)\n"
    "	ld $31, 0x28($sp)\n"
    "	jr $31\n"
    "	addiu $sp, $sp, 0x30\n"
    ".set at\n"
    ".set reorder\n"
    ".end func_00160A48\n"
);
#endif
/* localdecomp:end func_00160A48 */
/* localdecomp:start func_00160AE0 */
s32 func_00160AE0(PendingQuery *query, u8 *buf, u32 length, u32 *pos, QueryAddress *out, u32 *count)
{
    u16 type = 0;
    u16 class = 0;
    u16 size = 0;
    u8 label = 0;

    if (*count >= 16) {
        return 0;
    }
    for (;;) {
        func_001523F0(buf + *pos, &label);
        *pos += 1;
        if (label & 0xC0) {
            *pos += 1;
            break;
        }
        if (label == 0) {
            break;
        }
        *pos += label;
    }
    if (length < *pos) {
        return 0x11;
    }
    func_00152540(buf + *pos, &type);
    *pos += 2;
    func_00152540(buf + *pos, &class);
    *pos += 6;
    func_00152540(buf + *pos, &size);
    *pos += 2;
    if (type == 1 && class == 1 && size == 4) {
        __builtin_memcpy(out, buf + *pos, 4);
        *count += 1;
    }
    *pos += size;
    if (length < *pos) {
        return 0x11;
    }
    return 0;
}
/* localdecomp:end func_00160AE0 */
