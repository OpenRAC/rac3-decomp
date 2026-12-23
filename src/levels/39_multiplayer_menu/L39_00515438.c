#include "common.h"

/* localdecomp:start func_L39_00515438 */
typedef struct { s32 cap; s32 n; unsigned long *d; } S_00515438;
extern unsigned long func_001306F8(unsigned long, unsigned long);
/* Adds the square of each word of num into result at the matching double position (the diagonal
   terms of a Montgomery squaring): each square is built from 32-bit products, and a final carry
   is run upwards. Parameters: num the number, result the array, already holding the doubled
   cross products. */
void func_L39_00515438(S_00515438 *num, S_00515438 *result) {
    unsigned long carry;
    s32 i;
    s32 end_index;
    unsigned long *result_words;
    unsigned long *num_words;
    unsigned long *source;
    unsigned long *dest;
    unsigned long word, word_low, word_high, low, high, cross, doubled_cross;
    carry = 0;
    i = 0;
    result_words = result->d;
    num_words = num->d;
    end_index = 0;
    if (num->n > 0) {
        source = num_words;
        dest = result_words;
        do {
            word = *source++;
            word_low = word & 0xFFFFFFFFUL;
            word_high = word >> 32;
            end_index += 2;
            low = func_001306F8(word_low, word_low);
            high = func_001306F8(word_high, word_high);
            cross = func_001306F8(word_low, word_high);
            doubled_cross = cross << 1;
            if (doubled_cross < cross) high += (unsigned long)1 << 32;
            high += doubled_cross >> 32;
            doubled_cross <<= 32;
            low += doubled_cross;
            high += low < doubled_cross;
            low += dest[0];
            high += low < dest[0];
            low += carry;
            high += low < carry;
            dest[0] = low;
            i++;
            high += dest[1];
            carry = high < dest[1];
            dest[1] = high;
            dest += 2;
        } while (i < num->n);
    }
    if (carry) {
        while (result_words[end_index] == (unsigned long)-1) {
            result_words[end_index] = 0;
            end_index++;
        }
        result_words[end_index]++;
    }
}
/* localdecomp:end func_L39_00515438 */

/* localdecomp:start func_L39_005155E8 */
typedef struct { u8 *bytes; s32 len; } S_005155E8;
extern s32 func_L39_004F60D8(void *, void *, u8 *, s32);

/* Copies count length-prefixed byte strings (the fields of a key record) from a source record to
   a destination one: leading zero bytes are dropped and each string is stored with
   pool_alloc_copy. Parameters: dst and src the records, base the first field of the source,
   fields the field addresses, count their number, pool the pool. Returns 0 or the pool error. */
s32 func_L39_005155E8(u8 *dst, u8 *src, u8 *base, u8 **fields, u32 count, void *pool) {
    u32 i;
    s32 err;
    for (i = 0; i < count; i++) {
        s32 offset = fields[i] - base;
        S_005155E8 field = *(S_005155E8 *)(src + offset);
        S_005155E8 *dst_field = (S_005155E8 *)(dst + offset);
        while (field.len != 0 && *field.bytes == 0) {
            field.len--;
            field.bytes++;
        }
        dst_field->len = field.len;
        err = func_L39_004F60D8(pool, dst_field, field.bytes, field.len);
        if (err != 0) return err;
    }
    return 0;
}
/* localdecomp:end func_L39_005155E8 */

LINKER_REMNANT("asm/levels", func_L39_005156F8);

/* localdecomp:start func_L39_00515708 */
typedef struct {
    s32 f0, f4, f8, fC, f10, f14;
    s32 a[4], b[4], c[4];
} P_00515708;
typedef struct {
    s32 f0, f4, f8, fC, f10, f14;
    s32 f18;
    s32 *f1C, *f20, *f24;
} S_00515708;
extern s32 func_L39_00515778(void *, S_00515708 *);
/* Builds a local key record from a two-prime RSA private key (modulus, public exponent, private
   exponent and the per-prime tables, prime count fixed to 2) and deep-copies it with
   rsa_key_copy. Parameters: pool the pool, key the key record. */
void func_L39_00515708(void *pool, P_00515708 *key) {
    S_00515708 record;
    s32 *primes = key->a;
    s32 *exponents = key->b;
    s32 *coefficients = key->c;
    record.f0 = key->f0;
    record.f4 = key->f4;
    record.f8 = key->f8;
    record.fC = key->fC;
    record.f10 = key->f10;
    record.f14 = key->f14;
    record.f18 = 2;
    record.f1C = primes;
    record.f20 = exponents;
    record.f24 = coefficients;
    func_L39_00515778(pool, &record);
}
/* localdecomp:end func_L39_00515708 */

/* localdecomp:start func_L39_00515778 */
typedef struct { u8 *s; s32 len; } E_00515778;
typedef struct {
    E_00515778 f0, f8, f10;
    s32 f18;
    E_00515778 *f1C, *f20, *f24;
} K_00515778;
extern void *func_L39_004F7590(s32);
extern void func_L39_004F7620(void *);
extern s32 func_L39_004F6060(void *, void *, s32);
extern s32 func_L39_004F5EA0(void *, void *, void *);
extern u8 D_L39_0046F468[];

/* rsa_key_copy: Deep copies a multi prime RSA private key into a new record held by the pool: it lays out the list of every field (n, e, d, then the primes, exponents and coefficients of each prime), allocates the tables and copies the fields with key_fields_copy_trimmed, then registers the new key under D_L39_0046F468.
 * Parameters: ctx the pool, arg the key record. Returns 0, 0x206 when out of memory, or a copy error. */
s32 func_L39_00515778(void *pool, S_00515708 *key) {
    K_00515778 *source = (K_00515778 *)key;
    K_00515778 *copy = 0;
    E_00515778 **source_fields;
    E_00515778 **copy_fields = 0;
    s32 err;
    s32 field_count = source->f18 * 3 + 2;
    s32 i, j, offset;

    while ((err = 0x206, (source_fields = func_L39_004F7590(field_count * 4)) != 0) && (copy_fields = func_L39_004F7590(field_count * 4)) != 0
           && (err = func_L39_004F6060(pool, &copy, 0x28)) == 0) {
        if ((err = func_L39_004F6060(pool, &copy->f1C, source->f18 * 8)) != 0) break;
        if ((err = func_L39_004F6060(pool, &copy->f20, source->f18 * 8)) != 0) break;
        if ((err = func_L39_004F6060(pool, &copy->f24, (source->f18 - 1) << 3)) != 0) break;
        source_fields[0] = &source->f0;
        source_fields[1] = &source->f8;
        source_fields[2] = &source->f10;
        copy_fields[0] = &copy->f0;
        copy_fields[1] = &copy->f8;
        copy_fields[2] = &copy->f10;
        i = 3;
        j = 0;
        for (;;) {
            offset = j * 8;
            source_fields[i] = (E_00515778 *)((u8 *)source->f1C + offset);
            copy_fields[i] = (E_00515778 *)((u8 *)copy->f1C + offset);
            source_fields[i + source->f18] = (E_00515778 *)((u8 *)source->f20 + offset);
            copy_fields[i + source->f18] = (E_00515778 *)((u8 *)copy->f20 + offset);
            if (j == source->f18 - 1) break;
            source_fields[source->f18 * 2 + i] = (E_00515778 *)((u8 *)source->f24 + offset);
            copy_fields[source->f18 * 2 + i] = (E_00515778 *)((u8 *)copy->f24 + offset);
            i++;
            j++;
        }
        copy->f18 = source->f18;
        for (i = 0; i < field_count; i++) {
            if ((err = func_L39_005155E8((u8 *)copy_fields[i], (u8 *)source_fields[i], (u8 *)source_fields[0], (u8 **)source_fields, 1, pool)) != 0) break;
        }
        break;
    }
    func_L39_004F7620(source_fields);
    func_L39_004F7620(copy_fields);
    if (err != 0) return err;
    return func_L39_004F5EA0(pool, D_L39_0046F468, copy);
}
/* localdecomp:end func_L39_00515778 */
