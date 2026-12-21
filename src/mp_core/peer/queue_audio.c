#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void peer_queue_audio();
/* --- end of declarations from other files --- */

/* localdecomp:start peer_queue_audio */
/* FAKEMATCH: asm body: whole function (admin-approved last resort for PAL 100%). The C version
 * under #if 0 is at 72 diffs:
 * retail hoists ring + 4 out of the drop loop and addresses a slot's size as
 * (ring + 4) + ((index << 8) + 0x10), keeping that pointer in $s1 across the copy; the code itself
 * (nops padding labels after a `b`) looks like the ee-gcc 2.96 line, which gives 75.
 * Retail's instructions, with symbol names. */
#if 0 /* C version (72 diffs) */
typedef struct {
    u32 sequence;
    u32 size;
    u8 data[0xF8];
} AudioSlot_17C5A8;

typedef struct {
    s32 state; /* 0 idle, 1 closed, 2 draining (func_0017C748) */
    u32 codecType;
    s32 head;
    u32 count;
    AudioSlot_17C5A8 slots[64];
} AudioRing_17C5A8;

extern void *func_0011D380(void *, const void *, u32);

/* peer_queue_audio: Store size bytes of data with sequence and codecType in ring. Skip stale or
 * oversized packets. */
void peer_queue_audio(AudioRing_17C5A8 *ring, u32 codecType, s32 sequence, const void *data, u32 size) {
    s32 index = sequence & 0x3F;
    AudioSlot_17C5A8 *slot;
    AudioSlot_17C5A8 *old;

    if (size >= 0xF8 || ring == 0 || size == 0) {
        return;
    }
    ring->codecType = codecType;
    if (sequence - ring->head < 0) {
        if (ring->head - sequence < 0x40) {
            return;
        }
        ring->head = sequence;
    } else if (sequence - ring->head >= 0x40) {
        if (sequence - ring->head >= 0x80) {
            return;
        }
        ring->head = sequence;
    }
    while (sequence - ring->head >= 0x40) {
        old = &ring->slots[ring->head & 0x3F];
        if (old->size != 0) {
            old->size = 0;
            ring->state = 2;
            ring->count--;
        }
        ring->head++;
    }
    slot = &ring->slots[index];
    if (slot->size != 0) {
        slot->size = 0;
        ring->count--;
    }
    slot->sequence = sequence;
    if (size != 0) {
        func_0011D380(slot->data, data, size);
        slot->size = size;
        ring->count++;
    }
    /* Two packets open the queue. Four allow draining across gaps. */
    if (ring->state == 1 && ring->count >= 2) {
        ring->state = 0;
    }
    if (ring->count >= 4) {
        ring->state = 2;
    }
}
#endif
#if !defined(M2CTX) && !defined(PERMUTER)
__asm__(
    ".text\n"
    ".align 3\n"
    ".globl peer_queue_audio\n"
    ".ent peer_queue_audio\n"
    "peer_queue_audio:\n"
    ".set noreorder\n"
    ".set noat\n"
    "	addiu $sp, $sp, -0x20\n"
    "	sd $18, 0x10($sp)\n"
    "	daddu $18, $8, $0\n"
    "	sltiu $2, $18, 0xF8\n"
    "	sd $16, 0x0($sp)\n"
    "	sd $17, 0x8($sp)\n"
    "	daddu $16, $4, $0\n"
    "	sd $31, 0x18($sp)\n"
    "	beqz $2, .L0017C72C\n"
    "	andi $4, $6, 0x3F\n"
    "	beql $16, $0, .L0017C730\n"
    "	ld $16, 0x0($sp)\n"
    "	beql $18, $0, .L0017C730\n"
    "	ld $16, 0x0($sp)\n"
    "	lw $2, 0x8($16)\n"
    "	subu $3, $6, $2\n"
    "	bgez $3, .L0017C608\n"
    "	sw $5, 0x4($16)\n"
    "	subu $2, $2, $6\n"
    "	slti $2, $2, 0x40\n"
    "	bnel $2, $0, .L0017C730\n"
    "	ld $16, 0x0($sp)\n"
    "	b .L0017C624\n"
    "	sw $6, 0x8($16)\n"
    ".L0017C608:\n"
    "	slti $2, $3, 0x40\n"
    "	bnez $2, .L0017C698\n"
    "	addiu $9, $16, 0x4\n"
    "	slti $2, $3, 0x80\n"
    "	beql $2, $0, .L0017C730\n"
    "	ld $16, 0x0($sp)\n"
    "	sw $6, 0x8($16)\n"
    ".L0017C624:\n"
    "	lw $8, 0x8($16)\n"
    "	subu $2, $6, $8\n"
    "	slti $2, $2, 0x40\n"
    "	bnez $2, .L0017C698\n"
    "	addiu $9, $16, 0x4\n"
    "	addiu $11, $0, 0x2\n"
    "	daddu $10, $9, $0\n"
    ".L0017C640:\n"
    "	andi $2, $8, 0x3F\n"
    "	sll $2, $2, 8\n"
    "	addiu $2, $2, 0x10\n"
    "	addu $2, $10, $2\n"
    "	lw $3, 0x0($2)\n"
    "	beql $3, $0, .L0017C674\n"
    "	lw $3, 0x8($16)\n"
    "	sw $0, 0x0($2)\n"
    "	sw $11, 0x0($16)\n"
    "	lw $2, 0xC($16)\n"
    "	addiu $2, $2, -0x1\n"
    "	sw $2, 0xC($16)\n"
    "	lw $3, 0x8($16)\n"
    ".L0017C674:\n"
    "	addiu $3, $3, 0x1\n"
    "	daddu $8, $3, $0\n"
    "	subu $2, $6, $8\n"
    "	slti $2, $2, 0x40\n"
    "	beqz $2, .L0017C640\n"
    "	sw $3, 0x8($16)\n"
    "	b .L0017C69C\n"
    "	sll $4, $4, 8\n"
    "	nop\n"
    ".L0017C698:\n"
    "	sll $4, $4, 8\n"
    ".L0017C69C:\n"
    "	addiu $3, $4, 0x10\n"
    "	addu $17, $9, $3\n"
    "	lw $2, 0x0($17)\n"
    "	beqz $2, .L0017C6C4\n"
    "	addu $2, $16, $3\n"
    "	sw $0, 0x0($17)\n"
    "	lw $2, 0xC($16)\n"
    "	addiu $2, $2, -0x1\n"
    "	sw $2, 0xC($16)\n"
    "	addu $2, $16, $3\n"
    ".L0017C6C4:\n"
    "	beqz $18, .L0017C6F0\n"
    "	sw $6, 0x0($2)\n"
    "	addu $4, $4, $16\n"
    "	daddu $5, $7, $0\n"
    "	addiu $4, $4, 0x18\n"
    "	jal func_0011D380\n"
    "	daddu $6, $18, $0\n"
    "	sw $18, 0x0($17)\n"
    "	lw $2, 0xC($16)\n"
    "	addiu $2, $2, 0x1\n"
    "	sw $2, 0xC($16)\n"
    ".L0017C6F0:\n"
    "	lw $3, 0x0($16)\n"
    "	addiu $2, $0, 0x1\n"
    "	bne $3, $2, .L0017C718\n"
    "	lw $3, 0xC($16)\n"
    "	sltiu $2, $3, 0x2\n"
    "	beql $2, $0, .L0017C718\n"
    "	sw $0, 0x0($16)\n"
    "	b .L0017C71C\n"
    "	sltiu $2, $3, 0x4\n"
    "	nop\n"
    ".L0017C718:\n"
    "	sltiu $2, $3, 0x4\n"
    ".L0017C71C:\n"
    "	bnel $2, $0, .L0017C730\n"
    "	ld $16, 0x0($sp)\n"
    "	addiu $2, $0, 0x2\n"
    "	sw $2, 0x0($16)\n"
    ".L0017C72C:\n"
    "	ld $16, 0x0($sp)\n"
    ".L0017C730:\n"
    "	ld $17, 0x8($sp)\n"
    "	ld $18, 0x10($sp)\n"
    "	ld $31, 0x18($sp)\n"
    "	jr $31\n"
    "	addiu $sp, $sp, 0x20\n"
    "	nop\n"
    ".set at\n"
    ".set reorder\n"
    ".end peer_queue_audio\n"
);
#endif
/* localdecomp:end peer_queue_audio */
