#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_00515438 */
typedef struct {
    /* 0x00 */ s32 cap;
    /* 0x04 */ s32 n;
    /* 0x08 */ unsigned long *d;
} BigInt;
extern unsigned long func_001306F8(unsigned long, unsigned long);
/* Adds the square of each word of num into result at the matching double position (the diagonal
   terms of a Montgomery squaring): each square is built from 32-bit products, and a final carry
   is run upwards. Parameters: num the number, result the array, already holding the doubled
   cross products. */
void bigint_square_words(BigInt *num, BigInt *result) {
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
typedef struct {
    /* 0x00 */ u8 *bytes;
    /* 0x04 */ s32 len;
} ByteString;
extern s32 pool_alloc_copy(void *, void *, u8 *, s32);

/* Copies count length-prefixed byte strings (the fields of a key record) from a source record to
   a destination one: leading zero bytes are dropped and each string is stored with
   pool_alloc_copy. Parameters: dst and src the records, base the first field of the source,
   fields the field addresses, count their number, pool the pool. Returns 0 or the pool error. */
s32 key_fields_copy_trimmed(u8 *dst, u8 *src, u8 *base, u8 **fields, u32 count, void *pool) {
    u32 i;
    s32 err;
    for (i = 0; i < count; i++) {
        s32 offset = fields[i] - base;
        ByteString field = *(ByteString *)(src + offset);
        ByteString *dst_field = (ByteString *)(dst + offset);
        while (field.len != 0 && *field.bytes == 0) {
            field.len--;
            field.bytes++;
        }
        dst_field->len = field.len;
        err = pool_alloc_copy(pool, dst_field, field.bytes, field.len);
        if (err != 0) return err;
    }
    return 0;
}
/* localdecomp:end func_L39_005155E8 */

LINKER_REMNANT("asm/levels", func_L39_005156F8);

/* localdecomp:start func_L39_00515708 */
typedef struct {
    s32 unk_00, unk_04, unk_08, unk_0C, unk_10, unk_14;
    s32 a[4], b[4], coefficients[4];
} RsaTwoPrimeKey;
typedef struct {
    s32 unk_00, unk_04, unk_08, unk_0C, unk_10, unk_14;
    s32 unk_18;
    s32 *primes, *exponents, *coefficients;
} S_00515708;
extern s32 rsa_key_copy(void *, S_00515708 *);
/* Builds a local key record from a two-prime RSA private key (modulus, public exponent, private
   exponent and the per-prime tables, prime count fixed to 2) and deep-copies it with
   rsa_key_copy. Parameters: pool the pool, key the key record. */
void rsa_key_copy_two_prime(void *pool, RsaTwoPrimeKey *key) {
    S_00515708 record;
    s32 *primes = key->a;
    s32 *exponents = key->b;
    s32 *coefficients = key->coefficients;
    record.unk_00 = key->unk_00;
    record.unk_04 = key->unk_04;
    record.unk_08 = key->unk_08;
    record.unk_0C = key->unk_0C;
    record.unk_10 = key->unk_10;
    record.unk_14 = key->unk_14;
    record.unk_18 = 2;
    record.primes = primes;
    record.exponents = exponents;
    record.coefficients = coefficients;
    rsa_key_copy(pool, &record);
}
/* localdecomp:end func_L39_00515708 */

/* localdecomp:start func_L39_00515778 */
typedef struct {
    /* 0x00 */ u8 *s;
    /* 0x04 */ s32 len;
} E_00515778;
typedef struct {
    E_00515778 unk_00, unk_08, unk_10;
    s32 unk_18;
    E_00515778 *unk_1C, *unk_20, *unk_24;
} RsaPrivateKey;
extern void *lib_malloc(s32);
extern void lib_free(void *);
extern s32 pool_alloc(void *, void *, s32);
extern s32 entry_list_append(void *, void *, void *);
extern u8 rsa_private_key_id[];

/*
 * Deep copies a multi prime RSA private key into a new record held by the pool: it lays out the
 * list of every field (n, e, d, then the primes, exponents and coefficients of each prime),
 * allocates the tables and copies the fields with key_fields_copy_trimmed, then registers the new
 * key under `rsa_private_key_id`. Parameters: ctx the pool, arg the key record. Returns 0, 0x206
 * when out of memory, or a copy error.
 */
s32 rsa_key_copy(void *pool, S_00515708 *key) {
    RsaPrivateKey *source = (RsaPrivateKey *)key;
    RsaPrivateKey *copy = 0;
    E_00515778 **source_fields;
    E_00515778 **copy_fields = 0;
    s32 err;
    s32 field_count = source->unk_18 * 3 + 2;
    s32 i, j, offset;

    while ((err = 0x206, (source_fields = lib_malloc(field_count * 4)) != 0) && (copy_fields = lib_malloc(field_count * 4)) != 0
           && (err = pool_alloc(pool, &copy, 0x28)) == 0) {
        if ((err = pool_alloc(pool, &copy->unk_1C, source->unk_18 * 8)) != 0) break;
        if ((err = pool_alloc(pool, &copy->unk_20, source->unk_18 * 8)) != 0) break;
        if ((err = pool_alloc(pool, &copy->unk_24, (source->unk_18 - 1) << 3)) != 0) break;
        source_fields[0] = &source->unk_00;
        source_fields[1] = &source->unk_08;
        source_fields[2] = &source->unk_10;
        copy_fields[0] = &copy->unk_00;
        copy_fields[1] = &copy->unk_08;
        copy_fields[2] = &copy->unk_10;
        i = 3;
        j = 0;
        for (;;) {
            offset = j * 8;
            source_fields[i] = (E_00515778 *)((u8 *)source->unk_1C + offset);
            copy_fields[i] = (E_00515778 *)((u8 *)copy->unk_1C + offset);
            source_fields[i + source->unk_18] = (E_00515778 *)((u8 *)source->unk_20 + offset);
            copy_fields[i + source->unk_18] = (E_00515778 *)((u8 *)copy->unk_20 + offset);
            if (j == source->unk_18 - 1) break;
            source_fields[source->unk_18 * 2 + i] = (E_00515778 *)((u8 *)source->unk_24 + offset);
            copy_fields[source->unk_18 * 2 + i] = (E_00515778 *)((u8 *)copy->unk_24 + offset);
            i++;
            j++;
        }
        copy->unk_18 = source->unk_18;
        for (i = 0; i < field_count; i++) {
            if ((err = key_fields_copy_trimmed((u8 *)copy_fields[i], (u8 *)source_fields[i], (u8 *)source_fields[0], (u8 **)source_fields, 1, pool)) != 0) break;
        }
        break;
    }
    lib_free(source_fields);
    lib_free(copy_fields);
    if (err != 0) return err;
    return entry_list_append(pool, rsa_private_key_id, copy);
}
/* localdecomp:end func_L39_00515778 */
