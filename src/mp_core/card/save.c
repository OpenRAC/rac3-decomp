#include "common.h"
#include "structs/mp_core_records.h"
#include "structs/globals_save.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void mp_init_card_service(void);
extern s32 mp_pack_save_block();
extern s32 mp_validate_save_block();
extern void mp_read_slot_summary();
extern s32 mp_unpack_save_block();
/* --- end of declarations from other files --- */

/* localdecomp:start mp_init_card_service */
extern void sce_mc_init(void);
/* Start the memory card RPC service before the first card poll. */
void mp_init_card_service(void) {
    sce_mc_init();
}
/* localdecomp:end mp_init_card_service */

/* localdecomp:start mp_save_block_size */
/*
 * Return the serialized byte count for the descriptor table including both header words, aligned
 * records and the end tag.
 */
s32 mp_save_block_size(s32 *descriptors) {
    s32 bytes = 8;
    if (descriptors[0] != 0) {
        do {
            bytes += 8;
            bytes += descriptors[1];
            descriptors += 4;
            bytes = (bytes + 3) & ~3;
        } while (descriptors[0] != 0);
    }
    return bytes + 8;
}
/* localdecomp:end mp_save_block_size */

/* localdecomp:start mp_save_checksum */
extern s32 mp_save_block_size();
extern u8 mp_save_header_bindings[];
/*
 * Return the 16-bit checksum for length payload bytes, or zero when length exceeds the reference
 * save size.
 */
u16 mp_save_checksum(u8 *payload, u32 length) {
    u8 *end;
    s32 checksum;
    s32 bit;
    if (mp_save_block_size((s32 *)mp_save_header_bindings) < length) return 0;
    end = payload + length;
    checksum = 0xEDB88320;
    for (; payload < end; payload++) {
        checksum ^= *payload << 8;
        for (bit = 7; bit >= 0; bit--) {
            if (checksum & 0x8000) checksum = (checksum << 1) ^ 0x1F45;
            else checksum = checksum << 1;
        }
    }
    return checksum;
}
/* localdecomp:end mp_save_checksum */

/* localdecomp:start mp_validate_save_block */
s32 mp_save_checksum_0028B228(void *, s32);

/* Return 1 if the block has a nonzero stored checksum matching its payload. Otherwise return 0. */
s32 mp_validate_save_block(struct MpRecord *block) {
    s32 valid = 0;
    s32 stored = block->bytes;
    s32 length = block->block;

    if (stored != 0) {
        valid = mp_save_checksum_0028B228(block->unk_08, length) == stored;
    }
    return valid;
}
/* localdecomp:end mp_validate_save_block */

/* localdecomp:start mp_pack_save_block */
extern void func_00280130(void *, s32, s32);
extern void func_00280180();
extern u16 mp_save_checksum(u8 *p, u32 n);

typedef struct {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ s32 unk_04;
} SaveDst;

typedef struct {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ s32 unk_04;
} SaveCursor;


/*
 * Write the indexed records described by table to dst, including length and checksum. Return the
 * total byte count.
 */
s32 mp_pack_save_block(u8 *dst, s32 index, s32 *table) {
    s32 payloadLength = 0;
    u8 *cursor = dst + 8;
    s32 *descriptor;
    s32 source, base, displacement;
    if (table[0] != 0) {
        descriptor = table;
        do {
            payloadLength += 8;
            displacement = index * descriptor[1];
            base = descriptor[0];
            source = base + displacement;
            *(s32 *)cursor = descriptor[2];
            ((SaveCursor *)cursor)->unk_04 = descriptor[1];
            cursor += 8;
            /* Record 0x1770 reserves space that is always zeroed on write. */
            if (descriptor[2] == 0x1770) {
                func_00280130(cursor, 0, descriptor[1]);
            } else {
                func_00280180(cursor, source, descriptor[1]);
            }
            cursor += descriptor[1];
            payloadLength += descriptor[1];
            descriptor += 4;
            cursor = (u8 *)((s32)cursor + 3 & ~3);
            payloadLength = (payloadLength + 3) & ~3;
        } while (descriptor[0] != 0);
    }
    payloadLength += 8;
    ((SaveCursor *)cursor)->unk_04 = 0;
    *(s32 *)cursor = -1;
    ((SaveDst *)dst)->unk_04 = mp_save_checksum(dst + 8, payloadLength);
    *(s32 *)dst = payloadLength;
    return payloadLength + 8;
}
/* localdecomp:end mp_pack_save_block */

/* localdecomp:start mp_read_slot_summary */
typedef struct {
    /* 0x00 */ u8 bytes[8];
} SummaryBytes;
typedef struct {
    /* 0x00 */ s32 slotId;
    /* 0x04 */ s32 previewWord;
    /* 0x08 */ s32 previewByte;
    /* 0x0C */ s32 progress;
    /* 0x10 */ SummaryBytes stamp;
    /* 0x18 */ s32 invalid;
} SlotSummary;
typedef struct {
    /* 0x00 */ u8 unk_00[0x30];
    /* 0x30 */ SlotSummary slots[4];
} SlotDirectory;
extern SlotDirectory mp_memcard_block_0028B380[];
/* The end of a save block's summary, from its progress word on. */
typedef struct {
    /* 0x00 */ s32 progress;
    /* 0x04 */ u8 pad_04[8];
    /* 0x0C */ SummaryBytes stamp;
} SaveSummaryTail;

/*
 * Extract the slot summary from block into the given card and slot. Record checksum failure
 * alongside the preview data.
 */
void mp_read_slot_summary(u8 *block, s32 card, s32 slot) {
    s32 invalid = mp_validate_save_block(block) == 0;
    block += 0x10;
    mp_memcard_block_0028B380[card].slots[slot].invalid = invalid;
    mp_memcard_block_0028B380[card].slots[slot].slotId = *(s32 *)block;
    block += 0xC;
    mp_memcard_block_0028B380[card].slots[slot].previewWord = *(s32 *)block;
    mp_memcard_block_0028B380[card].slots[slot].previewByte = block[0x32];
    block += 0x88;
    mp_memcard_block_0028B380[card].slots[slot].progress = *(s32 *)block;
    *(SummaryBytes *)((u8 *)mp_memcard_block_0028B380 + 0x40 + slot * 0x1C + card * 0xA0) = ((SaveSummaryTail *)block)->stamp;
}
/* localdecomp:end mp_read_slot_summary */

/* localdecomp:start mp_unpack_save_block */
extern struct MpMemcardBlock mp_memcard_block_0028B438;
typedef struct {
    /* 0x00 */ u8 *base;
    /* 0x04 */ s32 size;
    /* 0x08 */ s32 type;
    /* 0x0C */ s32 match;
} RecordBinding;
extern s32 mp_changed_record_count;
extern s32 func_0011D2EC();
/*
 * Validate the block up to end and copy matching records to the indexed destinations in table.
 * Return the number of validation errors.
 */
s32 mp_unpack_save_block(u8 *block, u8 *end, s32 index, RecordBinding *table) {
    s32 errors, total, entry, bytes;
    u8 *destination, *payload;
    s32 *errorCount;
    s32 accumulated;

    if (mp_validate_save_block(block) == 0) return 1;
    block += 8;
    errors = 0;
    total = 8;
    for (entry = 0; table[entry].base != 0; entry++) table[entry].match = 0;
    while (block < end && *(s32 *)block != -1) {
        for (entry = 0; table[entry].base != 0; entry++) {
            if (table[entry].type == *(s32 *)block) break;
        }
        if (table[entry].base != 0) {
            destination = table[entry].base + index * table[entry].size;
            if (((s32 *)block)[1] == table[entry].size) {
                table[entry].match = 1;
                bytes = table[entry].size;
            } else if (((s32 *)block)[1] < table[entry].size) {
                bytes = ((s32 *)block)[1];
                table[entry].match = -1;
            } else {
                table[entry].match = -2;
                bytes = table[entry].size;
            }
            payload = block + 8;
            if (func_0011D2EC(destination, payload, bytes)) mp_changed_record_count++;
            /* Skip the reserved payload while still counting its padded length. */
            if (table[entry].type != 0x1770) {
                func_00280180(destination, payload, bytes);
                total += 8 + ((bytes + 3) & ~3);
            } else {
                total += 8 + ((((s32 *)block)[1] + 3) & ~3);
            }
        } else {
            errors++;
        }
        block += 8 + ((((s32 *)block)[1] + 3) & ~3);
    }
    total += 8;
    if (total != mp_save_block_size(table)) errors++;
    block += 8;
    for (entry = 0; table[entry].base != 0 && table[entry].type != *(s32 *)block; entry++) {
        if (table[entry].match <= 0) errors++;
    }
    errorCount = &((struct MpMemcardBlockCards *)&mp_memcard_block_0028B438.unk_00)[mp_memcard_block_0028B438.port].record_errors;
    accumulated = *errorCount;
    accumulated += errors;
    *errorCount = accumulated;
    return errors;
}
/* localdecomp:end mp_unpack_save_block */
