#include "common.h"
#include "names/levels/level_39.h"
#include "dnas.h"

/* declared by functions of L39_004BCDE0.c, which this file was cut from */
typedef struct LhashRetrieveView {
    u8 _00[0x88];
    long f88;
    long f90;
    u8 _98[8];
    s32 fA0;
} LhashRetrieveView;
extern s32 **lh_find_slot(LhashRetrieveView *, s32, s32 *);

/* localdecomp:start func_L39_004BD5B8 */
/* log: 1) loop over words, xor where the callee says so */
extern s32 crypto_id_not_listed(s32, s32, s32);

/* dnas_exit_mask_a: Apply the first mask to words before end except the listed offsets relative
 * to base. Return zero. */
s32 dnas_exit_mask_a(s32 word, s32 end, s32 base, s32 count, s32 skip)
{
    while (word < end) {
        if (crypto_id_not_listed(word - base, count, skip) > 0) {
            *(s32 *)word ^= 0x9F8ED17;
        }
        word += 4;
    }
    return 0;
}
/* localdecomp:end func_L39_004BD5B8 */

/* localdecomp:start func_L39_004BD658 */
/* dnas_exit_mask_b: Apply the second mask to words before end outside the skip list. Return
 * zero. */
s32 dnas_exit_mask_b(s32 word, s32 end, s32 base, s32 count, s32 skip)
{
    while (word < end) {
        if (crypto_id_not_listed(word - base, count, skip) > 0) {
            *(u32 *)word ^= 0xA95128C3;
        }
        word += 4;
    }
    return 0;
}
/* localdecomp:end func_L39_004BD658 */

/* localdecomp:start func_L39_004BD6F8 */
/* dnas_exit_rotate_bits: Rotate eligible words left by 13 before end. Skip listed offsets from
 * base and return zero. */
s32 dnas_exit_rotate_bits(s32 word, s32 end, s32 base, s32 count, s32 skip)
{
    while (word < end) {
        if (crypto_id_not_listed(word - base, count, skip) > 0) {
            *(u32 *)word = ((*(u32 *)word << 13) & 0xFFFFE000) | ((*(u32 *)word >> 19) & 0x1FFF);
        }
        word += 4;
    }
    return 0;
}
/* localdecomp:end func_L39_004BD6F8 */

/* localdecomp:start func_L39_004BD7A8 */
/* dnas_exit_rotate_byte: Cycle eligible words left by one byte up to end using the base-relative
 * skip list. Return zero. */
s32 dnas_exit_rotate_byte(s32 word, s32 end, s32 base, s32 count, s32 skip)
{
    while (word < end) {
        if (crypto_id_not_listed(word - base, count, skip) > 0) {
            *(u32 *)word = ((*(u32 *)word << 8) & 0xFFFFFF00) | ((*(u32 *)word >> 24) & 0xFF);
        }
        word += 4;
    }
    return 0;
}
/* localdecomp:end func_L39_004BD7A8 */

/* localdecomp:start func_L39_004BD858 */
extern s32 crypto_id_not_listed(s32, s32, s32);

/* dnas_exit_shuffle: Reorder bytes in each eligible word before end. Skip listed offsets from
 * base and return zero. */
s32 dnas_exit_shuffle(s32 word, s32 end, s32 base, s32 count, s32 skip) {
    s32 value;

    for (; word < end; word += 4) {
        if (crypto_id_not_listed(word - base, count, skip) > 0) {
            value = *(s32 *)word;
            *(s32 *)word = ((value << 16) & 0xFF0000) | ((value >> 8) & 0xFF) | ((value << 8) & 0xFF000000) | ((value >> 16) & 0xFF00);
        }
    }
    return 0;
}
/* localdecomp:end func_L39_004BD858 */

/* localdecomp:start func_L39_004BD930 */
extern s32 crypto_id_not_listed(s32, s32, s32);

/* dnas_exit_rotate_mask: Rotate and mask eligible words before end, honoring the base-relative
 * skip list. Return zero. */
s32 dnas_exit_rotate_mask(s32 word, s32 end, s32 base, s32 count, s32 skip)
{
    for (; word < end; word += 4) {
        if (crypto_id_not_listed(word - base, count, skip) > 0) {
            *(u32 *)word = (((*(u32 *)word << 13) & 0xFFFFE000) | (*(u32 *)word >> 19)) ^ 0x9F8ED17;
        }
    }
    return 0;
}
/* localdecomp:end func_L39_004BD930 */

/* localdecomp:start func_L39_004BD9F0 */
extern s32 crypto_id_not_listed(s32, s32, s32);

/* dnas_exit_byte_mix: Cycle, mask and shuffle eligible words up to end using the base-relative
 * skip list. Return zero. */
s32 dnas_exit_byte_mix(s32 word, s32 end, s32 base, s32 count, s32 skip)
{
    u32 value;
    s32 mixed;

    for (; word < end; word += 4) {
        if (crypto_id_not_listed(word - base, count, skip) > 0) {
            value = *(u32 *)word;
            mixed = ((value << 8) & 0xFFFFFF00) | (value >> 24);
            mixed ^= 0xA95128C3;
            *(s32 *)word = ((mixed << 16) & 0xFF0000) | ((mixed >> 8) & 0xFF) | ((mixed << 8) & 0xFF000000) | ((mixed >> 16) & 0xFF00);
        }
    }
    return 0;
}
/* localdecomp:end func_L39_004BD9F0 */

/* localdecomp:start func_L39_004BDAF0 */
/* log: candidate C, with the file's prototype of `crypto_id_not_listed` (s32, s32, s32): last parameter now s32 */
extern s32 crypto_id_not_listed(s32, s32, s32);

/* dnas_exit_word_mix: Shuffle, rotate and mask words before end outside the base-relative skip
 * list. Return zero. */
s32 dnas_exit_word_mix(s32 word, s32 end, s32 base, s32 count, s32 skip)
{
    s32 value;
    u32 shuffled, rotated, cycled;

    for (; word < end; word += 4) {
        if (crypto_id_not_listed(word - base, count, skip) > 0) {
            value = *(s32 *)word;
            shuffled = ((value << 16) & 0xFF0000) | ((value >> 8) & 0xFF) | ((value << 8) & 0xFF000000) | ((value >> 16) & 0xFF00);
            rotated = ((shuffled << 13) & 0xFFFFE000) | (shuffled >> 19);
            cycled = ((rotated << 8) & 0xFFFFFF00) | (rotated >> 24);
            *(s32 *)word = cycled ^ 0x09F8ED17;
        }
    }
    return 0;
}
/* localdecomp:end func_L39_004BDAF0 */

/* localdecomp:start func_L39_004BDC08 */
/* log: 1) loop over the nibbles of `crypto_normalize_id`'s result, calling the table entry each names */
extern s32 crypto_normalize_id(s32);
extern s32 (*dnas_entry_operations[])(s32, s32, s32, s32, s32);

/* dnas_block_entry: Run the selected entry operations over start through end using the counted
 * offset list relative to base. Return zero. */
s32 dnas_block_entry(s32 start, s32 end, s32 base, s32 selector, s32 count, s32 offsets)
{
    u32 steps;
    s32 step_count;
    s32 i;

    steps = crypto_normalize_id(selector);
    step_count = steps >> 28;
    for (i = 0; i < step_count; i++) {
        dnas_entry_operations[((s32)steps >> (i * 4)) & 0xF](start, end, base, count, offsets);
    }
    return 0;
}
/* localdecomp:end func_L39_004BDC08 */

/* localdecomp:start func_L39_004BDCE0 */
/* dnas_entry_mask_a: Apply the first mask before end except at listed offsets from base. Return
 * zero. */
s32 dnas_entry_mask_a(s32 word, s32 end, s32 base, s32 count, s32 skip)
{
    while (word < end) {
        if (crypto_id_not_listed(word - base, count, skip) > 0) {
            *(u32 *)word ^= 0x09F8ED17;
        }
        word += 4;
    }
    return 0;
}
/* localdecomp:end func_L39_004BDCE0 */

/* localdecomp:start func_L39_004BDD80 */
/* dnas_entry_mask_b: Apply the second mask before end except at listed offsets from base. Return
 * zero. */
s32 dnas_entry_mask_b(s32 word, s32 end, s32 base, s32 count, s32 skip)
{
    while (word < end) {
        if (crypto_id_not_listed(word - base, count, skip) > 0) {
            *(u32 *)word ^= 0xA95128C3;
        }
        word += 4;
    }
    return 0;
}
/* localdecomp:end func_L39_004BDD80 */

/* localdecomp:start func_L39_004BDE20 */
extern s32 crypto_id_not_listed(s32, s32, s32);

/* dnas_entry_rotate_bits: Rotate eligible words right by 13 up to end using the base-relative
 * skip list. Return zero. */
s32 dnas_entry_rotate_bits(s32 word, s32 end, s32 base, s32 count, s32 skip)
{
    for (; word < end; word += 4) {
        if (crypto_id_not_listed(word - base, count, skip) > 0) {
            *(s32 *)word = ((*(s32 *)word >> 13) & 0x7FFFF) | ((*(s32 *)word << 19) & 0xFFF80000);
        }
    }
    return 0;
}
/* localdecomp:end func_L39_004BDE20 */

/* localdecomp:start func_L39_004BDEE0 */
extern s32 crypto_id_not_listed(s32, s32, s32);

/* dnas_entry_rotate_byte: Cycle words right by one byte before end except at listed offsets from
 * base. Return zero. */
s32 dnas_entry_rotate_byte(s32 word, s32 end, s32 base, s32 count, s32 skip)
{
    for (; word < end; word += 4) {
        if (crypto_id_not_listed(word - base, count, skip) > 0) {
            *(s32 *)word = ((*(s32 *)word >> 8) & 0xFFFFFF) | ((*(s32 *)word << 24) & 0xFF000000);
        }
    }
    return 0;
}
/* localdecomp:end func_L39_004BDEE0 */

/* localdecomp:start func_L39_004BDFA0 */
extern s32 crypto_id_not_listed(s32, s32, s32);

/* dnas_entry_shuffle: Undo the byte permutation before end except at listed offsets from base.
 * Return zero. */
s32 dnas_entry_shuffle(s32 word, s32 end, s32 base, s32 count, s32 skip) {
    s32 value;

    for (; word < end; word += 4) {
        if (crypto_id_not_listed(word - base, count, skip) > 0) {
            value = *(s32 *)word;
            *(s32 *)word = (((value << 8) & 0xFF00) | ((value >> 8) & 0xFF0000)) | (((value >> 16) & 0xFF) | ((value << 16) & 0xFF000000));
        }
    }
    return 0;
}
/* localdecomp:end func_L39_004BDFA0 */

/* localdecomp:start func_L39_004BE078 */
extern s32 crypto_id_not_listed(s32, s32, s32);

/* dnas_entry_unmask_rotate: Unmask and rotate eligible words before end using the base-relative
 * skip list. Return zero. */
s32 dnas_entry_unmask_rotate(s32 word, s32 end, s32 base, s32 count, s32 skip) {
    s32 value;

    for (; word < end; word += 4) {
        if (crypto_id_not_listed(word - base, count, skip) > 0) {
            value = *(s32 *)word ^ 0x9F8ED17;
            *(s32 *)word = ((value >> 13) & 0x7FFFF) | ((value << 19) & 0xFFF80000);
        }
    }
    return 0;
}
/* localdecomp:end func_L39_004BE078 */

/* localdecomp:start func_L39_004BE150 */
/* dnas_entry_byte_mix: Restore byte order, unmask and cycle words before end outside the
 * base-relative skip list. Return zero. */
s32 dnas_entry_byte_mix(s32 word, s32 end, s32 base, s32 count, s32 skip)
{
    s32 value;
    s32 shuffled;

    for (; word < end; word += 4) {
        if (crypto_id_not_listed(word - base, count, skip) > 0) {
            value = *(s32 *)word;
            shuffled = (((value << 8) & 0xFF00) | ((value >> 8) & 0xFF0000)) | (((value >> 16) & 0xFF) | ((value << 16) & 0xFF000000));
            shuffled ^= 0xA95128C3;
            *(s32 *)word = ((shuffled >> 8) & 0xFFFFFF) | ((shuffled << 24) & 0xFF000000);
        }
    }
    return 0;
}
/* localdecomp:end func_L39_004BE150 */

/* localdecomp:start func_L39_004BE260 */
/* log: candidate C, with the file's prototype of `crypto_id_not_listed` (s32, s32, s32): last parameter now s32 */
extern s32 crypto_id_not_listed(s32, s32, s32);

/* dnas_entry_word_mix: Unmask, rotate and restore byte order before end except at listed offsets
 * from base. Return zero. */
s32 dnas_entry_word_mix(s32 word, s32 end, s32 base, s32 count, s32 skip)
{
    s32 value;
    s32 cycled, rotated;

    for (; word < end; word += 4) {
        if (crypto_id_not_listed(word - base, count, skip) > 0) {
            value = *(s32 *)word ^ 0x09F8ED17;
            cycled = ((value >> 8) & 0xFFFFFF) | ((value << 24) & 0xFF000000);
            rotated = ((cycled >> 13) & 0x7FFFF) | ((cycled << 19) & 0xFFF80000);
            *(s32 *)word = (((rotated << 8) & 0xFF00) | ((rotated >> 8) & 0xFF0000)) | (((rotated >> 16) & 0xFF) | ((rotated << 16) & 0xFF000000));
        }
    }
    return 0;
}
/* localdecomp:end func_L39_004BE260 */

DNAS_KEY_TABLE("asm/levels", func_L39_004BE388);
