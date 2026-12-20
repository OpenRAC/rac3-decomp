#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

typedef struct {
    u32 head;
    u32 reserved[3];
    u32 tail;
} RingControl_1481C8;

typedef struct {
    s32 semaphore_id;
    s32 count;
    s32 dma_ids[5];
    u8 *read_cursor;
    u8 *write_cursor;
    u32 length;
    u8 *start;
    u8 *limit;
    RingControl_1481C8 *control;
    u8 pad34[4];
    u8 *iop_data;
    u8 pad3C[4];
    u8 *iop_control;
} Ring_1481C8;

/* localdecomp:start func_001481C8 */
/* FAKEMATCH: asm body: whole function (admin-approved last resort for PAL 100%). The C version
 * under #if 0 is at 59 diffs: gcse's PRE hoists `wr - start` into the first and last
 * branches (retail computes it only in the wrap branch and the tail), which shifts registers
 * and the stores after it.
 * Retail's instructions, with symbol names. */
#if 0 /* C version (59 diffs) */
typedef struct {
    void *data;
    void *addr;
    u32 size;
    u32 mode;
} DmaData_1481C8;

extern void *func_0011D534(void *, s32, u32);
extern s32 func_00126600(s32);
extern s32 func_00126620(DmaData_1481C8 *, s32);

s32 func_001481C8(Ring_1481C8 *ring) {
    DmaData_1481C8 dma[3];
    s32 *ids;
    s32 i;
    s32 free_slot;
    s32 n;
    u32 saved;
    s32 id;
    u8 *wr;
    u8 *rd;
    u8 *start;
    RingControl_1481C8 *control;

    ids = ring->dma_ids;
    n = 0;
    free_slot = -1;
    for (i = 0; i < 5; i++) {
        if (ids[i] != 0) {
            if (func_00126600(ids[i]) >= 0)
                continue;
            ids[i] = 0;
        }
        free_slot = i;
    }
    if (free_slot == -1)
        return 0;
    if (ring->count == 0)
        return 0;
    func_0011D534(dma, 0, sizeof(dma));
    wr = ring->write_cursor;
    rd = ring->read_cursor;
    if (rd < wr) {
        start = ring->start;
        dma[n].data = rd;
        dma[n].size = wr - rd;
        dma[n].addr = ring->iop_data + (rd - start);
    } else if (wr < rd) {
        start = ring->start;
        dma[n].data = rd;
        dma[n].size = ring->limit - rd;
        dma[n].addr = ring->iop_data + (rd - start);
        n++;
        dma[n].data = start;
        dma[n].addr = ring->iop_data;
        dma[n].size = wr - start;
    } else {
        start = ring->start;
        dma[n].data = start;
        dma[n].size = ring->length;
        dma[n].addr = ring->iop_data;
    }
    control = ring->control;
    n++;
    saved = control->tail;
    control->tail = wr - start;
    dma[n].data = &control->tail;
    dma[n].size = 0x10;
    dma[n].addr = ring->iop_control + 0x10;
    id = func_00126620(dma, n + 1);
    ids[free_slot] = id;
    if (id != 0) {
        ring->read_cursor = ring->write_cursor;
        ring->count = 0;
    } else {
        ring->control->tail = saved;
    }
    return 0;
}
#endif
#if !defined(M2CTX) && !defined(PERMUTER)
__asm__(
    ".text\n"
    ".align 3\n"
    ".globl func_001481C8\n"
    ".ent func_001481C8\n"
    "func_001481C8:\n"
    ".set noreorder\n"
    ".set noat\n"
    "	addiu $sp, $sp, -0x70\n"
    "	sd $18, 0x40($sp)\n"
    "	daddu $18, $4, $0\n"
    "	sd $21, 0x58($sp)\n"
    "	addiu $21, $18, 0x8\n"
    "	sd $31, 0x60($sp)\n"
    "	sd $16, 0x30($sp)\n"
    "	daddu $16, $21, $0\n"
    "	sd $17, 0x38($sp)\n"
    "	daddu $17, $0, $0\n"
    "	sd $19, 0x48($sp)\n"
    "	daddu $19, $0, $0\n"
    "	sd $20, 0x50($sp)\n"
    "	addiu $20, $0, -0x1\n"
    ".L00148200:\n"
    "	lw $2, 0x0($16)\n"
    "	beqz $2, .L00148220\n"
    "	daddu $4, $2, $0\n"
    "	jal func_00126600\n"
    "	nop\n"
    "	bgezl $2, .L00148228\n"
    "	addiu $17, $17, 0x1\n"
    "	sw $0, 0x0($16)\n"
    ".L00148220:\n"
    "	daddu $20, $17, $0\n"
    "	addiu $17, $17, 0x1\n"
    ".L00148228:\n"
    "	slti $2, $17, 0x5\n"
    "	.word 0x1440FFF4\n" /* bnez $2, .L00148200 -- raw so ee-as can't pad the short loop */
    "	addiu $16, $16, 0x4\n"
    "	addiu $3, $0, -0x1\n"
    "	beq $20, $3, .L0014837C\n"
    "	daddu $2, $0, $0\n"
    "	lw $2, 0x4($18)\n"
    "	beqz $2, .L00148378\n"
    "	addiu $6, $0, 0x30\n"
    "	daddu $4, $sp, $0\n"
    "	jal func_0011D534\n"
    "	daddu $5, $0, $0\n"
    "	lw $8, 0x20($18)\n"
    "	lw $6, 0x1C($18)\n"
    "	sltu $2, $6, $8\n"
    "	beql $2, $0, .L00148298\n"
    "	sltu $2, $8, $6\n"
    "	lw $7, 0x28($18)\n"
    "	addiu $9, $sp, 0x8\n"
    "	lw $2, 0x38($18)\n"
    "	subu $4, $8, $6\n"
    "	subu $3, $6, $7\n"
    "	addiu $10, $sp, 0x4\n"
    "	addu $2, $2, $3\n"
    "	sw $6, 0x0($sp)\n"
    "	b .L00148300\n"
    "	sw $4, 0x0($9)\n"
    "	nop\n"
    ".L00148298:\n"
    "	beql $2, $0, .L001482E8\n"
    "	lw $3, 0x24($18)\n"
    "	lw $7, 0x28($18)\n"
    "	addiu $9, $sp, 0x8\n"
    "	lw $5, 0x38($18)\n"
    "	addiu $10, $sp, 0x4\n"
    "	lw $2, 0x2C($18)\n"
    "	subu $3, $6, $7\n"
    "	addu $3, $5, $3\n"
    "	subu $4, $8, $7\n"
    "	subu $2, $2, $6\n"
    "	sw $6, 0x0($sp)\n"
    "	addiu $19, $0, 0x1\n"
    "	sw $2, 0x0($9)\n"
    "	sw $3, 0x0($10)\n"
    "	sw $4, 0x18($sp)\n"
    "	sw $5, 0x14($sp)\n"
    "	b .L00148304\n"
    "	sw $7, 0x10($sp)\n"
    "	nop\n"
    ".L001482E8:\n"
    "	addiu $9, $sp, 0x8\n"
    "	lw $7, 0x28($18)\n"
    "	addiu $10, $sp, 0x4\n"
    "	lw $2, 0x38($18)\n"
    "	sw $7, 0x0($sp)\n"
    "	sw $3, 0x0($9)\n"
    ".L00148300:\n"
    "	sw $2, 0x0($10)\n"
    ".L00148304:\n"
    "	lw $3, 0x30($18)\n"
    "	addiu $19, $19, 0x1\n"
    "	lw $6, 0x40($18)\n"
    "	sll $2, $19, 4\n"
    "	subu $5, $8, $7\n"
    "	addiu $8, $3, 0x10\n"
    "	addu $4, $sp, $2\n"
    "	addu $10, $10, $2\n"
    "	addu $9, $9, $2\n"
    "	addiu $6, $6, 0x10\n"
    "	addiu $7, $0, 0x10\n"
    "	lw $16, 0x10($3)\n"
    "	sw $5, 0x10($3)\n"
    "	addiu $5, $19, 0x1\n"
    "	sw $8, 0x0($4)\n"
    "	daddu $4, $sp, $0\n"
    "	sw $7, 0x0($9)\n"
    "	jal func_00126620\n"
    "	sw $6, 0x0($10)\n"
    "	sll $3, $20, 2\n"
    "	addu $3, $21, $3\n"
    "	beqz $2, .L00148370\n"
    "	sw $2, 0x0($3)\n"
    "	lw $2, 0x20($18)\n"
    "	sw $0, 0x4($18)\n"
    "	b .L00148378\n"
    "	sw $2, 0x1C($18)\n"
    ".L00148370:\n"
    "	lw $2, 0x30($18)\n"
    "	sw $16, 0x10($2)\n"
    ".L00148378:\n"
    "	daddu $2, $0, $0\n"
    ".L0014837C:\n"
    "	ld $16, 0x30($sp)\n"
    "	ld $17, 0x38($sp)\n"
    "	ld $18, 0x40($sp)\n"
    "	ld $19, 0x48($sp)\n"
    "	ld $20, 0x50($sp)\n"
    "	ld $21, 0x58($sp)\n"
    "	ld $31, 0x60($sp)\n"
    "	jr $31\n"
    "	addiu $sp, $sp, 0x70\n"
    ".set at\n"
    ".set reorder\n"
    ".end func_001481C8\n"
);
#endif
/* localdecomp:end func_001481C8 */
/* localdecomp:start func_001483A0 */
s32 func_001483A0(Ring_1481C8 *ring, u8 **out1, u32 *len1, u8 **out2, u32 *len2) {
    u32 *hdr;
    u8 *data;
    u8 *end;
    u32 size;
    u32 first;
    u32 rest;

    *out1 = 0;
    *len1 = 0;
    *out2 = 0;
    *len2 = 0;
    hdr = (u32 *)ring->read_cursor;
    if ((u8 *)hdr == ring->start + ring->control->tail)
        return 0;
    data = (u8 *)(hdr + 2);
    *out1 = data;
    size = hdr[1] << 6;
    end = (u8 *)hdr + size;
    if (ring->limit < end) {
        first = ring->limit - data;
        rest = size - (ring->limit - (u8 *)hdr);
        *len1 = first;
        *out2 = ring->start;
        *len2 = hdr[0] - first;
        ring->read_cursor = ring->start + rest;
    } else {
        *len1 = hdr[0];
        ring->read_cursor += size;
        if (ring->limit == end)
            ring->read_cursor = ring->start;
    }
    ring->count++;
    return 0;
}
/* localdecomp:end func_001483A0 */
