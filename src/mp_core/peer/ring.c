#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 peer_read_image();
extern struct ReplyTable *peer_allocate_image_ring(void);
extern void peer_queue_image_fragment();
extern void peer_free_image_ring(void *);
/* --- end of declarations from other files --- */

typedef struct ReplySlot {
    u32 state;
    u32 count;
    u8 padding[0x1F8];
} ReplySlot;
typedef struct ReplyTable {
    u32 count;
    u32 capacity;
    u32 flags;
    ReplySlot entries[64];
} ReplyTable;
extern s32 dme_heap_calloc(void *, unsigned long);

/* localdecomp:start peer_allocate_image_ring */
/* peer_allocate_image_ring: Allocate 64 image fragment slots and clear their sequence and size
 * words. Return the table or null. */
ReplyTable *peer_allocate_image_ring(void) {
    ReplyTable *table = 0;
    u32 slotIndex;

    dme_heap_calloc(&table, sizeof(ReplyTable));
    if (table != 0) {
        table->count = 0;
        table->capacity = 0;
        table->flags = 0;
        for (slotIndex = 0; slotIndex < 64; slotIndex++) {
            table->entries[slotIndex].state = 0;
            table->entries[slotIndex].count = 0;
        }
    }
    return table;
}
/* localdecomp:end peer_allocate_image_ring */

extern s32 dme_heap_free(void *);

/* localdecomp:start peer_free_image_ring */
/* peer_free_image_ring: Release the image reassembly ring if allocated. */
void peer_free_image_ring(void *ring) {
    if (ring) {
        dme_heap_free(&ring);
    }
}
/* localdecomp:end peer_free_image_ring */

typedef struct {
    u32 sequence;
    u32 size;
    u8 data[0x1F8];
} ImageSlot_17C948;

typedef struct {
    u32 head;
    u32 latest;
    s32 count;
    ImageSlot_17C948 slots[64];
} ImageRing_17C948;


extern void *func_0011D380(void *, const void *, u32);
extern s32 peer_image_size(ImageRing_17C948 *ring);

/* localdecomp:start peer_queue_image_fragment */
/* peer_queue_image_fragment: Store size bytes of image data by sequence in ring. Reject
 * superseded fragments and payloads over 504 bytes. */
void peer_queue_image_fragment(ImageRing_17C948 *ring, u32 sequence, void *data, u32 size) {
    ImageSlot_17C948 *slot;
    u32 slotIndex = sequence & 0x3F;
    s32 age;
    /* The low 29 bits number fragments. The next two bits delimit frames. */
    u32 index = sequence & 0x1FFFFFFF;

    if (ring == 0) {
        return;
    }
    slot = &ring->slots[slotIndex];
    if (slot->size != 0) {
        age = slot->sequence & 0x3F;
        age = (age - index) & 0x1FFFFFFF;
        if (age - 1U < 0xFFFFFFE) {
            return;
        }
        slot->size = 0;
        ring->count--;
    }
    if (sequence & 0x40000000) {
        /* FAKEMATCH: register pins: retail computes the difference into $v1 and the masked
         * values into $v0; unpinned, gcc reuses $v0 for the difference. */
        register u32 latest __asm__("$2") = ring->latest & 0x1FFFFFFF;
        register u32 delta __asm__("$3") = index - latest;
        register u32 windowBit __asm__("$2") = delta & 0x40;
        if (windowBit) {
            ring->latest = sequence;
        }
    }
    slot->sequence = sequence;
    if (size == 0) {
        return;
    }
    if (size > 0x1F8) {
        return;
    }
    func_0011D380(slot->data, data, size);
    slot->size = size;
    ring->count++;
}
/* localdecomp:end peer_queue_image_fragment */
/* localdecomp:start peer_image_size */
/* FAKEMATCH: asm body: whole function (admin-approved last resort for PAL 100%). The C version
 * under #if 0 is at 18 diffs: expected and start/n sit in swapped registers ($a2/$a3);
 * register pins only make it worse. Retail's instructions, with symbol names. */
#if 0 /* C version (18 diffs) */
/* peer_image_size: Find a continuous frame in ring and move the read head to its start. Return
 * the complete byte count or 0. */
s32 peer_image_size(ImageRing_17C948 *ring) {
    u32 head;
    u32 expected;
    u32 firstSequence = 0;
    s32 total = 0;
    u32 sequence;
    s32 start;
    s32 slotIndex;
    u32 scanned;
    ImageSlot_17C948 *slot;

    if (ring == 0) {
        return 0;
    }
    head = ring->head;
    expected = head & 0x1FFFFFFF;
    start = head & 0x3F;
    if (ring->count == 0) {
        return 0;
    }
    if (ring->slots[start].size == 0 || !(ring->slots[start].sequence & 0x20000000)) {
        slotIndex = start;
        for (;;) {
            slotIndex = (slotIndex + 1) & 0x3F;
            if (slotIndex == start) {
                break;
            }
            if (ring->slots[slotIndex].size != 0 && (ring->slots[slotIndex].sequence & 0x20000000)) {
                break;
            }
        }
        sequence = ring->slots[slotIndex].sequence;
        if (head < (sequence & 0x1FFFFFFF)) {
            ring->head = sequence & 0x1FFFFFFF;
            expected = sequence & 0x1FFFFFFF;
            start = sequence & 0x3F;
        } else {
            return 0;
        }
    }
    slotIndex = start;
    for (scanned = 0; scanned < 64; scanned++) {
        slot = &ring->slots[slotIndex];
        sequence = slot->sequence;
        if (sequence & 0x20000000) {
            firstSequence = sequence;
            total = slot->size;
            expected = firstSequence & 0x1FFFFFFF;
        } else if (total == 0 || slot->size == 0 || expected != (sequence & 0x1FFFFFFF)) {
            total = 0;
            goto next;
        } else {
            total += slot->size;
            if (sequence & 0x40000000) {
                break;
            }
        }
        expected++;
    next:
        slotIndex = (slotIndex + 1) & 0x3F;
    }
    if (scanned == 64) {
        total = 0;
    }
    if (total != 0) {
        ring->head = firstSequence;
    }
    return total;
}
#endif
#if !defined(M2CTX) && !defined(PERMUTER)
__asm__(
    ".text\n"
    ".align 3\n"
    ".globl peer_image_size\n"
    ".ent peer_image_size\n"
    "peer_image_size:\n"
    ".set noreorder\n"
    ".set noat\n"
    "	daddu $9, $4, $0\n"
    "	daddu $14, $0, $0\n"
    "	daddu $10, $0, $0\n"
    "	beqz $9, .L0017CBD4\n"
    "	daddu $2, $0, $0\n"
    "	lw $12, 0x0($9)\n"
    "	lui $2, (0x1FFFFFFF >> 16)\n"
    "	lw $3, 0x8($9)\n"
    "	ori $2, $2, (0x1FFFFFFF & 0xFFFF)\n"
    "	and $6, $12, $2\n"
    "	daddu $2, $0, $0\n"
    "	beqz $3, .L0017CBD4\n"
    "	andi $7, $12, 0x3F\n"
    "	sll $5, $7, 9\n"
    "	addiu $11, $9, 0x10\n"
    "	addu $2, $11, $5\n"
    "	lw $3, 0x0($2)\n"
    "	beqz $3, .L0017CAA8\n"
    "	addiu $8, $9, 0xC\n"
    "	lui $4, (0x20000000 >> 16)\n"
    "	addu $3, $8, $5\n"
    "	lw $2, 0x0($3)\n"
    "	and $2, $2, $4\n"
    "	bnel $2, $0, .L0017CB34\n"
    "	lui $8, (0x1FFFFFFF >> 16)\n"
    "	b .L0017CAAC\n"
    "	daddu $6, $11, $0\n"
    "	nop\n"
    ".L0017CAA8:\n"
    "	daddu $6, $11, $0\n"
    ".L0017CAAC:\n"
    "	daddu $11, $8, $0\n"
    "	daddu $5, $7, $0\n"
    "	lui $13, (0x20000000 >> 16)\n"
    ".L0017CAB8:\n"
    "	addiu $2, $5, 0x1\n"
    "	andi $5, $2, 0x3F\n"
    "	beq $5, $7, .L0017CAF8\n"
    "	sll $4, $5, 9\n"
    "	addu $2, $6, $4\n"
    "	lw $3, 0x0($2)\n"
    "	nop\n"
    "	.word 0x1060FFF8\n" /* beqz $3, .L0017CAB8 -- raw so ee-as can't pad the short loop */
    "	addu $3, $11, $4\n"
    "	lw $2, 0x0($3)\n"
    "	and $2, $2, $13\n"
    "	.word 0x1040FFF4\n" /* beqz $2, .L0017CAB8 -- raw so ee-as can't pad the short loop */
    "	addu $2, $8, $4\n"
    "	b .L0017CB00\n"
    "	lui $3, (0x1FFFFFFF >> 16)\n"
    "	nop\n"
    ".L0017CAF8:\n"
    "	addu $2, $8, $4\n"
    "	lui $3, (0x1FFFFFFF >> 16)\n"
    ".L0017CB00:\n"
    "	lw $4, 0x0($2)\n"
    "	ori $3, $3, (0x1FFFFFFF & 0xFFFF)\n"
    "	and $3, $4, $3\n"
    "	sltu $2, $12, $3\n"
    "	beqz $2, .L0017CB28\n"
    "	daddu $6, $3, $0\n"
    "	sw $3, 0x0($9)\n"
    "	b .L0017CB30\n"
    "	andi $7, $4, 0x3F\n"
    "	nop\n"
    ".L0017CB28:\n"
    "	jr $31\n"
    "	daddu $2, $0, $0\n"
    ".L0017CB30:\n"
    "	lui $8, (0x1FFFFFFF >> 16)\n"
    ".L0017CB34:\n"
    "	daddu $5, $7, $0\n"
    "	lui $12, (0x20000000 >> 16)\n"
    "	ori $8, $8, (0x1FFFFFFF & 0xFFFF)\n"
    "	daddu $7, $0, $0\n"
    "	lui $11, (0x40000000 >> 16)\n"
    ".L0017CB48:\n"
    "	sll $2, $5, 9\n"
    "	addu $2, $9, $2\n"
    "	addiu $3, $2, 0xC\n"
    "	lw $4, 0x0($3)\n"
    "	and $2, $4, $12\n"
    "	beqz $2, .L0017CB78\n"
    "	nop\n"
    "	daddu $14, $4, $0\n"
    "	lw $10, 0x4($3)\n"
    "	b .L0017CBA8\n"
    "	and $6, $14, $8\n"
    "	nop\n"
    ".L0017CB78:\n"
    "	beql $10, $0, .L0017CBAC\n"
    "	daddu $10, $0, $0\n"
    "	lw $3, 0x4($3)\n"
    "	beqz $3, .L0017CB94\n"
    "	and $2, $4, $8\n"
    "	beq $6, $2, .L0017CBA0\n"
    "	and $2, $4, $11\n"
    ".L0017CB94:\n"
    "	b .L0017CBAC\n"
    "	daddu $10, $0, $0\n"
    "	nop\n"
    ".L0017CBA0:\n"
    "	bnez $2, .L0017CBC0\n"
    "	addu $10, $10, $3\n"
    ".L0017CBA8:\n"
    "	addiu $6, $6, 0x1\n"
    ".L0017CBAC:\n"
    "	addiu $7, $7, 0x1\n"
    "	addiu $2, $5, 0x1\n"
    "	sltiu $3, $7, 0x40\n"
    "	bnez $3, .L0017CB48\n"
    "	andi $5, $2, 0x3F\n"
    ".L0017CBC0:\n"
    "	xori $2, $7, 0x40\n"
    "	movz $10, $0, $2\n"
    "	bnel $10, $0, .L0017CBD0\n"
    "	sw $14, 0x0($9)\n"
    ".L0017CBD0:\n"
    "	daddu $2, $10, $0\n"
    ".L0017CBD4:\n"
    "	jr $31\n"
    "	nop\n"
    "	nop\n"
    ".set at\n"
    ".set reorder\n"
    ".end peer_image_size\n"
);
#endif
/* localdecomp:end peer_image_size */
/* localdecomp:start peer_read_image */
/* peer_read_image: Assemble and consume a frame from ring into buffer. Return its size, 0 when
 * incomplete or -1 if capacity is too small. */
s32 peer_read_image(ImageRing_17C948 *ring, u8 *buffer, u32 capacity) {
    ImageSlot_17C948 *slot;
    u32 total;
    u32 expected;
    u32 sequence;
    s32 slotIndex;
    s32 start;
    u32 scanned;

    total = peer_image_size(ring);
    if (total == 0) {
        return 0;
    }
    if (capacity < total) {
        return -1;
    }
    expected = ring->head & 0x1FFFFFFF;
    start = ring->head & 0x3F;
    total = 0;
    if (ring->count == 0) {
        return 0;
    }
    slotIndex = start;
    for (scanned = 0; scanned < 64; scanned++) {
        slot = &ring->slots[slotIndex];
        sequence = slot->sequence;
        if (sequence & 0x20000000) {
            func_0011D380(buffer + total, slot->data, slot->size);
            total += slot->size;
            slot->size = 0;
            expected = slot->sequence & 0x1FFFFFFF;
            ring->count--;
            expected++;
        } else if (total == 0 || slot->size == 0 || expected != (sequence & 0x1FFFFFFF)) {
            total = 0;
        } else {
            func_0011D380(buffer + total, slot->data, slot->size);
            total += slot->size;
            slot->size = 0;
            ring->count--;
            if (slot->sequence & 0x40000000) {
                break;
            }
            expected++;
        }
        slotIndex = (slotIndex + 1) & 0x3F;
    }
    if (scanned == 64) {
        total = 0;
    }
    if (total != 0) {
        ring->head = expected + 1;
    }
    return total;
}
/* localdecomp:end peer_read_image */
