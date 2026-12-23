#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"

/* declared by functions of L39_004F4E58.c, which this file was cut from */
typedef struct CryptoHandle { u8 pad[0x30]; s32 *a; struct CryptoHandle *b; } CryptoHandle;

/* declared by functions of L39_004F5DA0.c, which this file was cut from */
extern void mem_clear_12(void *);
extern void mem_set_checked(void *, s32, s32);

/* declared by functions of L39_004F5F38.c, which this file was cut from */
extern void mem_set_checked(void *, s32, s32);
extern void lib_free(void *);
extern void *lib_malloc(void *n);
extern s32 pool_track_or_free(void *a0, void **a1, void *a2);
extern void mem_copy_checked(void *dst, const void *src, u32 n);

/* localdecomp:start func_L39_004F62B0 */
typedef struct S_004F62B0 { void *p; s32 n; } S_004F62B0;

S_004F62B0 *pool_find(void *, void *);
extern void *lib_realloc(void *, s32);
extern s32 pool_track_or_free(void *a0, void **a1, void *a2);

/* pool_realloc: Resizes the tracked buffer *a1 to a2 bytes (`lib_realloc`) and updates its pool record. When the buffer was not tracked yet, the new buffer is tracked with `pool_track_or_free`. On allocation failure, the record's pointer is cleared.
 * Returns 0, or 0x206. */
s32 pool_realloc(void *pool, void **buf_ptr, s32 new_size) {
    S_004F62B0 *entry;
    void *new_buf;

    entry = pool_find(pool, *buf_ptr);
    new_buf = lib_realloc(*buf_ptr, new_size);
    *buf_ptr = new_buf;
    if (new_buf == 0) {
        if (entry != 0) {
            entry->p = 0;
        }
        return 0x206;
    }
    if (entry == 0) {
        return pool_track_or_free(pool, buf_ptr, (void *)new_size);
    }
    entry->p = new_buf;
    entry->n = new_size;
    return 0;
}
/* localdecomp:end func_L39_004F62B0 */

/* localdecomp:start func_L39_004F6368 */
typedef struct PoolRecord { void *h; s32 n; void *fn; } PoolRecord;
typedef struct RecordPool { u32 n; s32 pad; PoolRecord *e; } RecordPool;

/* pool_find: Finds the pool record that tracks pointer a1.
 * Parameters: a0 is the pool (count at +0, records at +8), a1 the buffer. Returns the record, or 0 when a1 is null or not tracked. */
S_004F62B0 *pool_find(void *pool, void *buf)
{
    RecordPool *list = pool;
    u32 remaining;
    PoolRecord *entry;

    if (buf == 0) {
        return 0;
    }
    remaining = list->n;
    entry = list->e;
    while (remaining-- > 0) {
        if (entry->h == buf) {
            return (S_004F62B0 *)entry;
        }
        entry++;
    }
    return 0;
}
/* localdecomp:end func_L39_004F6368 */

/* localdecomp:start func_L39_004F63B8 */
typedef struct { s32 a; s32 b; } DesSubkeyPair;
extern void des_set_key_schedule();

/* des_set_key_decrypt: Builds a DES key schedule for decryption: runs des_set_key (`des_set_key_schedule`) and then reverses the order of the 16 subkey pairs.
 * Parameter lo is the 0x80-byte schedule; its first 8 bytes hold the key on entry (the call passes lo as both schedule and key). */
void des_set_key_decrypt(DesSubkeyPair *sched)
{
    DesSubkeyPair *last;
    s32 tmp;

    des_set_key_schedule(sched);
    for (last = sched + 15; sched < last; sched++, last--) {
        tmp = sched->a; sched->a = last->a; last->a = tmp;
        tmp = sched->b; sched->b = last->b; last->b = tmp;
    }
}
/* localdecomp:end func_L39_004F63B8 */

/* localdecomp:start func_L39_004F6420 */
/* libdes des_set_key: `dnas_des_shift_table` = shifts2, `dnas_des_skb_tables` = des_skb */
extern signed char dnas_des_shift_table[16];
extern u32 dnas_des_skb_tables[8][64];

#define PERM_OP(a,b,t,n,m) ((t)=((((a)>>(n))^(b))&(m)),\
	(b)^=(t),\
	(a)^=((t)<<(n)))

#define HPERM_OP(a,t,n,m) ((t)=((((a)<<(16-(n)))^(a))&(m)),\
	(a)=(a)^(t)^(t>>(16-(n))))

/* des_set_key_schedule: Builds a DES key schedule: the 16 round subkeys, as 32 words in ks, from the 8-byte key. This is libdes's des_set_key (PC1, the shift table `dnas_des_shift_table` and the skb tables `dnas_des_skb_tables`).
 * Parameters: ks is the schedule (0x80 bytes), key the 8 key bytes. */
void des_set_key_schedule(void *schedule, void *key_bytes)
{
    u32 *out = schedule;
    u32 *key_words = key_bytes;
    u32 c_half, d_half, tmp, subkey;
    s32 round;

    c_half = key_words[0];
    d_half = key_words[1];

    PERM_OP(d_half, c_half, tmp, 4, 0x0f0f0f0fL);
    HPERM_OP(c_half, tmp, -2, 0xcccc0000L);
    HPERM_OP(d_half, tmp, -2, 0xcccc0000L);
    PERM_OP(d_half, c_half, tmp, 1, 0x55555555L);
    PERM_OP(c_half, d_half, tmp, 8, 0x00ff00ffL);
    PERM_OP(d_half, c_half, tmp, 1, 0x55555555L);
    d_half = (((d_half & 0x000000ffL) << 16L) | (d_half & 0x0000ff00L) |
         ((d_half & 0x00ff0000L) >> 16L) | ((c_half & 0xf0000000L) >> 4L));
    c_half &= 0x0fffffffL;

    for (round = 0; round < 16; round++) {
        if (dnas_des_shift_table[round]) {
            c_half = ((c_half >> 2) | (c_half << 26)); d_half = ((d_half >> 2) | (d_half << 26));
        } else {
            c_half = ((c_half >> 1) | (c_half << 27)); d_half = ((d_half >> 1) | (d_half << 27));
        }
        c_half &= 0x0fffffff;
        d_half &= 0x0fffffff;
        subkey = dnas_des_skb_tables[0][(c_half) & 0x3f] |
            dnas_des_skb_tables[1][((c_half >> 6) & 0x03) | ((c_half >> 7) & 0x3c)] |
            dnas_des_skb_tables[2][((c_half >> 13) & 0x0f) | ((c_half >> 14) & 0x30)] |
            dnas_des_skb_tables[3][((c_half >> 20) & 0x01) | ((c_half >> 21) & 0x06) | ((c_half >> 22) & 0x38)];
        tmp = dnas_des_skb_tables[4][(d_half) & 0x3f] |
            dnas_des_skb_tables[5][((d_half >> 7) & 0x03) | ((d_half >> 8) & 0x3c)] |
            dnas_des_skb_tables[6][(d_half >> 15) & 0x3f] |
            dnas_des_skb_tables[7][((d_half >> 21) & 0x0f) | ((d_half >> 22) & 0x30)];
        *(out++) = (tmp << 16) | (subkey & 0x0000ffff);
        subkey = (subkey >> 16) | (tmp & 0xffff0000);
        subkey = (subkey << 4) | (subkey >> 28);
        *(out++) = subkey;
    }
}
/* localdecomp:end func_L39_004F6420 */

/* localdecomp:start func_L39_004F66E8 */
extern u32 dnas_des_sp_boxes[8][64];

/* des_crypt_block: Runs one DES block through a 16-round schedule: the initial permutation, 16 rounds with the combined S-box and P tables `dnas_des_sp_boxes`, and the final permutation.
 * Parameters: ks is the key schedule, out the 8-byte result, in the 8 input bytes. The schedule order decides encryption or decryption. */
void des_crypt_block(void *schedule, void *out, void *in) {
    u32 left, right, tmp, even_bits;
    s32 i;
    u32 *round_keys;

    left = ((u32 *)in)[0];
    right = ((u32 *)in)[1];
    tmp = ((right >> 4) ^ left) & 0x0f0f0f0f;
    left ^= tmp;
    right ^= tmp << 4;
    tmp = ((left >> 16) ^ right) & 0x0000ffff;
    right ^= tmp;
    left ^= tmp << 16;
    tmp = ((right >> 2) ^ left) & 0x33333333;
    left ^= tmp;
    right ^= tmp << 2;
    tmp = ((left >> 8) ^ right) & 0x00ff00ff;
    right ^= tmp;
    left ^= tmp << 8;
    tmp = ((right >> 1) ^ left) & 0x55555555;
    left ^= tmp;
    right ^= tmp << 1;
    tmp = (right << 1) | (right >> 31);
    right = (left << 1) | (left >> 31);
    left = tmp;

    round_keys = schedule;
    for (i = 0; i < 32;) {
        even_bits = right ^ round_keys[i];
        tmp = right ^ round_keys[i + 1];
        tmp = (tmp >> 4) | (tmp << 28);
        left ^= dnas_des_sp_boxes[1][tmp & 0x3f];
        tmp >>= 8;
        left ^= dnas_des_sp_boxes[3][tmp & 0x3f];
        tmp >>= 8;
        left ^= dnas_des_sp_boxes[5][tmp & 0x3f];
        tmp >>= 8;
        left ^= dnas_des_sp_boxes[7][tmp & 0x3f];
        left ^= dnas_des_sp_boxes[0][even_bits & 0x3f];
        even_bits >>= 8;
        left ^= dnas_des_sp_boxes[2][even_bits & 0x3f];
        even_bits >>= 8;
        left ^= dnas_des_sp_boxes[4][even_bits & 0x3f];
        even_bits >>= 8;
        left ^= dnas_des_sp_boxes[6][even_bits & 0x3f];
        i += 2;
        even_bits = left ^ round_keys[i];
        tmp = left ^ round_keys[i + 1];
        tmp = (tmp >> 4) | (tmp << 28);
        right ^= dnas_des_sp_boxes[1][tmp & 0x3f];
        tmp >>= 8;
        right ^= dnas_des_sp_boxes[3][tmp & 0x3f];
        tmp >>= 8;
        right ^= dnas_des_sp_boxes[5][tmp & 0x3f];
        tmp >>= 8;
        right ^= dnas_des_sp_boxes[7][tmp & 0x3f];
        right ^= dnas_des_sp_boxes[0][even_bits & 0x3f];
        even_bits >>= 8;
        right ^= dnas_des_sp_boxes[2][even_bits & 0x3f];
        even_bits >>= 8;
        right ^= dnas_des_sp_boxes[4][even_bits & 0x3f];
        even_bits >>= 8;
        right ^= dnas_des_sp_boxes[6][even_bits & 0x3f];
        i += 2;
    }
    left = (left >> 1) | (left << 31);
    right = (right >> 1) | (right << 31);

    tmp = ((right >> 1) ^ left) & 0x55555555;
    left ^= tmp;
    right ^= tmp << 1;
    tmp = ((left >> 8) ^ right) & 0x00ff00ff;
    right ^= tmp;
    left ^= tmp << 8;
    tmp = ((right >> 2) ^ left) & 0x33333333;
    left ^= tmp;
    right ^= tmp << 2;
    tmp = ((left >> 16) ^ right) & 0x0000ffff;
    right ^= tmp;
    left ^= tmp << 16;
    tmp = ((right >> 4) ^ left) & 0x0f0f0f0f;
    left ^= tmp;
    right ^= tmp << 4;
    ((u32 *)out)[0] = left;
    ((u32 *)out)[1] = right;
}
/* localdecomp:end func_L39_004F66E8 */

/* localdecomp:start func_L39_004F6A30 */
void des_crypt_block(void *, void *, void *);

/* des3_crypt_block: Runs one block through three DES passes in a row, using the three 0x80-byte schedules at a, a+0x80 and a+0x100 (triple DES). The first pass goes from c to b, the others work in place on b.
 * Parameters: a is the 0x180-byte schedule, b the output block, c the input block. */
void des3_crypt_block(u8 *schedules, void *out, void *in)
{
    des_crypt_block(schedules, out, in);
    des_crypt_block(schedules + 0x80, out, out);
    des_crypt_block(schedules + 0x100, out, out);
}
/* localdecomp:end func_L39_004F6A30 */

/* localdecomp:start func_L39_004F6A80 */
s32 crypto_handle_validate(CryptoHandle *);
s32 crypto_obj_validate(void *);
s32 alg_load_encrypt_key(void *, void *, void *, void *);

/* crypto_call_checked_005076F8: Validates the crypto handle a (`crypto_handle_validate`) and the object b (`crypto_obj_validate`), then forwards all four arguments to `alg_load_encrypt_key`. Returns the first error code, otherwise that function's result. */
s32 alg_load_encrypt_key_checked(void *handle, void *obj, void *c, void *d) {
    s32 err;

    err = crypto_handle_validate(handle);
    if (err != 0) {
        return err;
    }
    err = crypto_obj_validate(obj);
    if (err != 0) {
        return err;
    }
    return alg_load_encrypt_key(handle, obj, c, d);
}
/* localdecomp:end func_L39_004F6A80 */

/* localdecomp:start func_L39_004F6B10 */
s32 crypto_handle_check(void *);
s32 alg_obj_call_method_10(void *, void *, void *, void *, void *, void *, void *, void *);

/* Validates the crypto handle (`crypto_handle_validate`) and random_handle (`crypto_handle_check`), then
   forwards all eight arguments to `alg_obj_call_method_10`. Probably the encrypt update step: input
   goes in and at most max_output_len bytes come out. Returns the first error code, otherwise
   that function's result. */
s32 alg_encrypt_update_checked(void *handle, void *output, void *output_len, void *max_output_len, void *input, void *input_len, void *random_handle, void *last_arg) {
    s32 err;

    err = crypto_handle_validate(handle);
    if (err != 0) {
        return err;
    }
    err = crypto_handle_check(random_handle);
    if (err != 0) {
        return err;
    }
    return alg_obj_call_method_10(handle, output, output_len, max_output_len, input, input_len, random_handle, last_arg);
}
/* localdecomp:end func_L39_004F6B10 */

/* localdecomp:start func_L39_004F6BF0 */
s32 crypto_handle_check(void *);
s32 alg_obj_call_method_18(void *, void *, void *, void *, void *, void *);

/* Validates the crypto handle (`crypto_handle_validate`) and random_handle (`crypto_handle_check`), then
   forwards all six arguments to `alg_obj_call_method_18`. Probably the encrypt final step, which writes
   the remaining output. Returns the first error code, otherwise that function's result. */
s32 alg_encrypt_finish_checked(void *handle, void *output, void *output_len, void *max_output_len, void *random_handle, void *last_arg) {
    s32 err;

    err = crypto_handle_validate(handle);
    if (err != 0) {
        return err;
    }
    err = crypto_handle_check(random_handle);
    if (err != 0) {
        return err;
    }
    return alg_obj_call_method_18(handle, output, output_len, max_output_len, random_handle, last_arg);
}
/* localdecomp:end func_L39_004F6BF0 */

/* localdecomp:start func_L39_004F6CA8 */
s32 crypto_obj_validate(void *);
s32 alg_load_decrypt_key(void *, void *, void *, void *);

/* crypto_call_checked_005077B8: Validates the crypto handle a0 (`crypto_handle_validate`) and the object a1 (`crypto_obj_validate`), then forwards all four arguments to `alg_load_decrypt_key`. Returns the first error code, otherwise that function's result. */
s32 alg_load_decrypt_key_checked(void *handle, void *obj, void *a2, void *a3) {
    s32 err;

    err = crypto_handle_validate(handle);
    if (err != 0) {
        return err;
    }
    err = crypto_obj_validate(obj);
    if (err != 0) {
        return err;
    }
    return alg_load_decrypt_key(handle, obj, a2, a3);
}
/* localdecomp:end func_L39_004F6CA8 */

/* localdecomp:start func_L39_004F6D38 */
s32 crypto_handle_check(void *);
s32 alg_obj_call_method_14(void *, void *, void *, void *, void *, void *, void *, void *);

/* Validates the crypto handle (`crypto_handle_validate`) and random_handle (`crypto_handle_check`), then
   forwards all eight arguments to `alg_obj_call_method_14`. Probably the decrypt update step: input
   goes in and at most max_output_len bytes come out. Returns the first error code, otherwise
   that function's result. */
s32 alg_decrypt_update_checked(void *handle, void *output, void *output_len, void *max_output_len, void *input, void *input_len, void *random_handle, void *last_arg) {
    s32 err;

    err = crypto_handle_validate(handle);
    if (err != 0) {
        return err;
    }
    err = crypto_handle_check(random_handle);
    if (err != 0) {
        return err;
    }
    return alg_obj_call_method_14(handle, output, output_len, max_output_len, input, input_len, random_handle, last_arg);
}
/* localdecomp:end func_L39_004F6D38 */

/* localdecomp:start func_L39_004F6E18 */
s32 crypto_handle_check(void *);
s32 alg_obj_call_method_1c(void *, void *, void *, void *, void *, void *);

/* Validates the crypto handle (`crypto_handle_validate`) and random_handle (`crypto_handle_check`), then
   forwards all six arguments to `alg_obj_call_method_1c`. Probably the decrypt final step, which writes
   the remaining output. Returns the first error code, otherwise that function's result. */
s32 alg_decrypt_finish_checked(void *handle, void *output, void *output_len, void *max_output_len, void *random_handle, void *last_arg)
{
    s32 err;

    err = crypto_handle_validate(handle);
    if (err != 0) {
        return err;
    }
    err = crypto_handle_check(random_handle);
    if (err != 0) {
        return err;
    }
    return alg_obj_call_method_1c(handle, output, output_len, max_output_len, random_handle, last_arg);
}
/* localdecomp:end func_L39_004F6E18 */

/* localdecomp:start func_L39_004F6ED0 */
typedef struct CryptoObject {
    u8 pad0[0x14];
    u8 state[0x14];
    void *tag;
    struct CryptoObject *self;
} CryptoObject;
extern void crypto_handle_reset_sub(void *);
extern u8 crypto_obj_type_tag[];

/* crypto_obj_new: Allocates a 0x30-byte crypto object, initialises its entry list (`entry_list_init`) and sub-object at +0x14, sets its type tag at +0x28 to `crypto_obj_type_tag` and its self pointer at +0x2C to itself.
 * Parameter out receives the object. Returns 0, or 0x206 when the allocation fails. */
s32 crypto_obj_new(CryptoObject **out)
{
    CryptoObject *obj;

    obj = *out = ((CryptoObject *(*)(s32))lib_malloc)(0x30);
    if (obj) {
        entry_list_init((u8 *)obj);
        crypto_handle_reset_sub(obj->state);
        obj->tag = crypto_obj_type_tag;
        obj->self = obj;
        return 0;
    }
    return 0x206;
}
/* localdecomp:end func_L39_004F6ED0 */

/* localdecomp:start func_L39_004F6F38 */
extern s32 crypto_obj_validate(void *arg0);
extern void crypto_handle_release_sub(void *arg0);
extern void lib_free(void *arg0);

/* crypto_obj_free: Frees a crypto object if it validates (`crypto_obj_validate`): clears its self field, releases the sub-object at +0x14, frees its pool (`pool_destroy`) and the object. Always sets *arg0 to 0.
 * Parameter arg0 points at the object pointer. */
void crypto_obj_free(s32 *obj_ptr)
{
    s32 *obj = (s32 *)*obj_ptr;
    if (obj != 0) {
        if (crypto_obj_validate(obj) == 0) {
            obj[11] = 0;
            crypto_handle_release_sub(obj + 5);
            pool_destroy((u8 *)obj);
            lib_free(obj);
        }
        *obj_ptr = 0;
    }
}
/* localdecomp:end func_L39_004F6F38 */

/* localdecomp:start func_L39_004F6FA0 */
s32 alg_call_init_if_unset(void *arg0, s32 (**arg1)(void *, s32), s32 arg2);

/* crypto_obj_apply_getter: Validates the crypto object a0, calls the getter get with a local pointer (0x205 when it returns 0) and passes that pointer and a2 to `alg_call_init_if_unset`.
 * Returns the first error code, otherwise `alg_call_init_if_unset`'s result. */
s32 crypto_obj_apply_getter(void *obj, s32 (*get)(void *), s32 arg)
{
    void *value;
    s32 err;

    err = crypto_obj_validate(obj);
    if (err != 0) {
        return err;
    }
    if (get(&value) == 0) {
        return 0x205;
    }
    return alg_call_init_if_unset(obj, value, arg);
}
/* localdecomp:end func_L39_004F6FA0 */

LINKER_REMNANT("asm/levels", func_L39_004F7010);

/* localdecomp:start func_L39_004F7018 */
/* crypto_obj_validate: Checks a crypto object made by crypto_obj_new: its self pointer at +0x2C points at itself and its tag at +0x28 is `crypto_obj_type_tag`. A null pointer passes. Returns 0 if valid, otherwise 0x212. */
s32 crypto_obj_validate(void *obj)
{
    s32 err;

    if (obj == 0) {
        return 0;
    }
    if (((CryptoObject *)obj)->self != obj || ((CryptoObject *)obj)->tag != crypto_obj_type_tag) {
        err = 0x212;
    } else {
        err = 0;
    }
    return err;
}
/* localdecomp:end func_L39_004F7018 */

/* localdecomp:start func_L39_004F7050 */
extern u8 des3_key_info_type[];

/* get_param_table_0046E9B0: Stores the address of the table `des3_key_info_type` in *arg0 and returns 1.
 * Parameter arg0 receives the table. */
s32 des3_key_info_type_get(void **out) {
    *out = des3_key_info_type;
    return 1;
}
/* localdecomp:end func_L39_004F7050 */

/* localdecomp:start func_L39_004F7068 */
extern s32 alg_register_pair(void *, s32, s32);
extern s32 entry_list_append(void *, void *, s32);
extern u8 des3_key_info_type[];

/* crypto_obj_add_param_0x18: Copies 0x18 bytes from a1 into a tracked buffer in pool a0, checks them with `alg_register_pair` and adds the buffer to the entry list under the key `des3_key_info_type`.
 * Returns 0 or the first error code. */
s32 crypto_obj_add_param_0x18(void *ctx, void *src)
{
    s32 copy;
    s32 err;

    err = pool_alloc_copy(ctx, &copy, src, (void *)0x18);
    if (err == 0) {
        err = alg_register_pair(ctx, copy, 0x18);
        if (err == 0) {
            err = entry_list_append(ctx, des3_key_info_type, copy);
        }
    }
    return err;
}
/* localdecomp:end func_L39_004F7068 */

/* localdecomp:start func_L39_004F70C8 */
extern s32 alg_fetch_or_make_entry(void *, void *, void *);
extern u8 secret_key_data_id[];

/* crypto_obj_get_param_0x18: Looks up the entry stored under `secret_key_data_id` (`alg_fetch_or_make_entry`), requires its length to be 0x18 (else 0x21E) and stores its first word in *a0.
 * Parameters: a0 receives the value, a1 is the object. Returns 0 or an error code. */
s32 crypto_obj_get_param_0x18(s32 *out, void *obj)
{
    s32 *entry;
    s32 err;

    err = alg_fetch_or_make_entry(obj, &entry, secret_key_data_id);
    if (err != 0) {
        return err;
    }
    if (entry[1] != 0x18) {
        return 0x21E;
    }
    *out = entry[0];
    return 0;
}
/* localdecomp:end func_L39_004F70C8 */

LINKER_REMNANT("asm/levels", func_L39_004F7128);

/* localdecomp:start func_L39_004F7130 */
extern s32 alg_register_pair(void *, s32, s32);
extern s32 entry_list_append(void *, void *, s32);
extern u8 des_key_info_type[];

/* crypto_obj_add_param_8: Copies 8 bytes from a1 into a tracked buffer in pool a0, checks them with `alg_register_pair` and adds the buffer to the entry list under the key `des_key_info_type`.
 * Returns 0 or the first error code. */
s32 crypto_obj_add_param_8(void *ctx, void *src)
{
    s32 copy;
    s32 err;

    err = pool_alloc_copy(ctx, &copy, src, (void *)8);
    if (err == 0) {
        err = alg_register_pair(ctx, copy, 8);
        if (err == 0) {
            err = entry_list_append(ctx, des_key_info_type, copy);
        }
    }
    return err;
}
/* localdecomp:end func_L39_004F7130 */

/* localdecomp:start func_L39_004F7190 */
extern s32 alg_fetch_or_make_entry(void *, void *, void *);
extern u8 secret_key_data_id[];

/* crypto_obj_get_param_8: Looks up the entry stored under `secret_key_data_id` (`alg_fetch_or_make_entry`), requires its length to be 8 (else 0x21E) and stores its first word in *a0.
 * Parameters: a0 receives the value, a1 is the object. Returns 0 or an error code. */
s32 crypto_obj_get_param_8(s32 *out, void *obj)
{
    s32 *entry;
    s32 err;

    err = alg_fetch_or_make_entry(obj, &entry, secret_key_data_id);
    if (err != 0) {
        return err;
    }
    if (entry[1] != 8) {
        return 0x21E;
    }
    *out = entry[0];
    return 0;
}
/* localdecomp:end func_L39_004F7190 */

/* localdecomp:start func_L39_004F71F0 */
extern s32 des_parity_key_info_type[];
/* get_param_table_0046E9C0: Stores the address of the table `des_parity_key_info_type` in *out and returns 1.
 * Parameter out receives the table. */
s32 des_parity_key_info_type_get(s32 **out) {
    *out = des_parity_key_info_type;
    return 1;
}
/* localdecomp:end func_L39_004F71F0 */

/* localdecomp:start func_L39_004F7208 */
extern s32 pool_alloc_copy(void *, s32 *, void *, void *);
extern void des_set_odd_parity(u8 *);
extern s32 alg_register_pair(void *, s32, s32);
extern s32 entry_list_append(void *, void *, s32);
extern s32 des_parity_key_info_type[];

/* crypto_obj_add_param_8_init: Copies 8 bytes from a1 into a tracked buffer in pool a0, initialises them with `des_set_odd_parity`, checks them with `alg_register_pair` and adds the buffer to the entry list under `des_parity_key_info_type`.
 * Returns 0 or the first error code. */
s32 crypto_obj_add_param_8_init(void *ctx, void *src) {
    s32 copy;
    s32 err;

    err = ((s32 (*)(void *, s32 *, void *, s32))pool_alloc_copy)(ctx, &copy, src, 8);
    if (err != 0)
        return err;
    des_set_odd_parity((u8 *)copy);
    err = alg_register_pair(ctx, copy, 8);
    if (err != 0)
        return err;
    return entry_list_append(ctx, des_parity_key_info_type, copy);
}
/* localdecomp:end func_L39_004F7208 */

/* localdecomp:start func_L39_004F7270 */
extern s32 alg_fetch_or_make_entry(void *, void *, void *);
extern s32 des_check_key_parity_status(void *);
extern u8 des_key_info_type[];

/* crypto_obj_get_param_converted: Looks up the entry stored under `des_key_info_type` in x (`alg_fetch_or_make_entry`) and, when found, returns `des_check_key_parity_status` of it. The entry is also stored in *obj. Has no return statement on a failed lookup.
 * Parameters: obj receives the entry, x is the object. */
s32 crypto_obj_get_param_converted(void **obj, void *x) {
    if (alg_fetch_or_make_entry(x, obj, des_key_info_type) == 0) {
        return des_check_key_parity_status(*obj);
    }
}
/* localdecomp:end func_L39_004F7270 */

LINKER_REMNANT("asm/levels", func_L39_004F72C0);

/* localdecomp:start func_L39_004F72C8 */
extern s32 alg_register_pair(void *, s32, s32);

/* crypto_obj_add_bytes_param: Copies the byte string a1 (pointer, length) into a tracked buffer in pool a0 and checks it with `alg_register_pair`. Returns 0 or the first error code. */
s32 crypto_obj_add_bytes_param(void *ctx, s32 *bytes)
{
    s32 copy;
    s32 err;

    err = pool_alloc_copy(ctx, &copy, (void *)bytes[0], (void *)bytes[1]);
    if (err == 0) {
        err = alg_register_pair(ctx, copy, bytes[1]);
    }
    return err;
}
/* localdecomp:end func_L39_004F72C8 */

/* localdecomp:start func_L39_004F7318 */
/* return_error_0x21E: Returns 0x21E (not supported); a stub method. */
s32 return_error_0x21E(void) {
    return 0x21E;
}
/* localdecomp:end func_L39_004F7318 */

/* localdecomp:start func_L39_004F7320 */
extern s32 lib_strcmp(const char *, const char *);

typedef struct NamedEntry { char *name; } NamedEntry;

/* name_table_lookup: Looks up a name in a null-terminated table of entries (whose first field is a lower case name string). The name is lower-cased into a 48-byte buffer first, so the lookup is case-insensitive.
 * Parameters: out receives the entry, list is the table, name the name to find. Returns 0, or 0x217 when no entry has that name. */
s32 name_table_lookup(NamedEntry **entry_out, NamedEntry **table, const u8 *name) {
    char lower_name[48];
    s32 index;

    for (index = 0; name[index] != 0; index++) {
        lower_name[index] = ((u8)(name[index] - 'A') < 26) ? name[index] + 0x20 : name[index];
    }
    lower_name[index] = 0;
    for (index = 0; table[index] != 0; index++) {
        if (lib_strcmp(table[index]->name, lower_name) == 0) {
            *entry_out = table[index];
            return 0;
        }
    }
    return 0x217;
}
/* localdecomp:end func_L39_004F7320 */

/* localdecomp:start func_L39_004F73F0 */
/* sub_state_clear: Clears a sub-object: sets its word at +8 to 0 and zeroes its first 0xC bytes. */
void sub_state_clear(void *sub)
{
    ((s32 *)sub)[2] = 0;
    mem_set_checked(sub, 0, 0xC);
}
/* localdecomp:end func_L39_004F73F0 */

/* localdecomp:start func_L39_004F7410 */
typedef struct { void *buf; s32 size; void (*callback)(void *); } S_004F7410;

/* buffer_record_release: Releases buf record that holds buf buffer (pointer, size, optional callback): runs the callback on the buffer if there is one, wipes the buffer, sets the size to 0 and frees it.
 * Parameter p is the record. */
void buffer_record_release(S_004F7410 *rec) {
    if (rec->callback != 0) {
        rec->callback(rec->buf);
    }
    mem_set_checked(rec->buf, 0, rec->size);
    rec->size = 0;
    lib_free(rec->buf);
}
/* localdecomp:end func_L39_004F7410 */

/* localdecomp:start func_L39_004F7460 */
typedef struct CallbackBuffer {
    void *buf;
    s32 size;
    void (*callback)(void *);
} CallbackBuffer;
extern void mem_set_checked(void *, s32, s32);
extern void *lib_realloc(void *, s32);

/* buffer_record_resize: Resizes the buffer of a record (pointer, size, callback) to n bytes: calls the callback first if set, returns 0 when the size is unchanged, otherwise wipes the old contents and reallocates. On failure the size is set to 0.
 * Parameters: p is the record, n the new size. Returns 0, or 0x206 when the allocation fails. */
s32 buffer_record_resize(CallbackBuffer *rec, s32 new_size)
{
    void *new_buf;

    if (rec->callback != 0) {
        rec->callback(rec->buf);
    }
    if (rec->size == new_size) {
        return 0;
    }
    mem_set_checked(rec->buf, 0, rec->size);
    new_buf = lib_realloc(rec->buf, new_size);
    rec->buf = new_buf;
    if (new_buf == 0) {
        rec->size = 0;
        return 0x206;
    }
    rec->size = new_size;
    return 0;
}
/* localdecomp:end func_L39_004F7460 */

/* localdecomp:start func_L39_004F74E8 */
extern void func_004F7738(void *, s32, s32);

/* mem_set_checked: Fills n bytes at p with the byte c (func_004F7738), doing nothing when n is 0. */
void mem_set_checked(void *dst, s32 value, s32 count) {
    if (count != 0) {
        func_004F7738(dst, value, count);
    }
}
/* localdecomp:end func_L39_004F74E8 */

/* localdecomp:start func_L39_004F7510 */
extern void func_004F7778(void *, const void *, u32);

/* mem_copy_checked: Copies n bytes from src to dst (func_004F7778), doing nothing when n is 0. */
void mem_copy_checked(void *dst, const void *src, u32 count) {
    if (count != 0) {
        func_004F7778(dst, src, count);
    }
}
/* localdecomp:end func_L39_004F7510 */

/* localdecomp:start func_L39_004F7538 */
extern void func_004F77F0(void *, void *, s32);

/* mem_move_checked: Copies n bytes from src to dst with overlap handling (func_004F77F0), doing nothing when n is 0. */
void mem_move_checked(void *dst, void *src, s32 count) {
    if (count) {
        func_004F77F0(dst, src, count);
    }
}
/* localdecomp:end func_L39_004F7538 */

/* localdecomp:start func_L39_004F7560 */
extern s32 func_004F77B0(const void *, const void *, s32);

/* mem_compare_checked: Compares n bytes of a and b (func_004F77B0). Returns 0 when n is 0. */
s32 mem_compare_checked(const void *a, const void *b, s32 count) {
    if (count == 0) {
        return 0;
    }
    return func_004F77B0(a, b, count);
}
/* localdecomp:end func_L39_004F7560 */

/* localdecomp:start func_L39_004F7590 */
extern void *_sce_dnas_malloc(u32);

/* lib_malloc: Allocates n bytes with the DNAS allocator (`_sce_dnas_malloc`). A size of 0 is bumped to 1.
 * Parameter n is the size (passed as a pointer-sized value). Returns the block or 0. */
void *lib_malloc(void *size_arg) {
    u32 size = (u32)size_arg;

    if (size == 0) {
        size = 1;
    }
    return _sce_dnas_malloc(size);
}
/* localdecomp:end func_L39_004F7590 */

/* localdecomp:start func_L39_004F75B0 */
extern void *lib_malloc(void *n);
void *_sce_dnas_realloc(void *, u32);
extern void _sce_dnas_free(void *);

/* lib_realloc: Resizes block p to size bytes with the DNAS allocator (`_sce_dnas_realloc`); a null p allocates through lib_malloc, a size of 0 is bumped to 1, and when the resize fails the old block is freed (`_sce_dnas_free`). Returns the block or 0. */
void *lib_realloc(void *p, s32 size) {
    void *new_block;

    if (p == 0) {
        return lib_malloc((void *)size);
    }
    new_block = _sce_dnas_realloc(p, size ? size : 1);
    if (new_block == 0) {
        _sce_dnas_free(p);
    }
    return new_block;
}
/* localdecomp:end func_L39_004F75B0 */

/* localdecomp:start func_L39_004F7620 */
extern void _sce_dnas_free(void *);

/* lib_free: Frees p with the DNAS allocator (`_sce_dnas_free`). A null pointer is ignored. */
void lib_free(void *p) {
    if (p) {
        _sce_dnas_free(p);
    }
}
/* localdecomp:end func_L39_004F7620 */

/* localdecomp:start func_L39_004F7648 */
extern s32 func_004F76C0(const char *);

/* lib_strlen: Returns the length of the string s (wrapper for func_004F76C0). */
s32 lib_strlen(const char *s) {
    return func_004F76C0(s);
}
/* localdecomp:end func_L39_004F7648 */

/* localdecomp:start func_L39_004F7660 */
extern char *func_004F7690(char *, const char *);

/* lib_strcpy: Copies the string src to dst (wrapper for func_004F7690) and returns dst. */
char *lib_strcpy(char *dst, const char *src) {
    return func_004F7690(dst, src);
}
/* localdecomp:end func_L39_004F7660 */

/* localdecomp:start func_L39_004F7678 */
extern s32 dnas_strcmp(const char *, const char *);

/* lib_strcmp: Compares two strings (wrapper for `dnas_strcmp`) and returns its result. */
s32 lib_strcmp(const char *a, const char *b) {
    return dnas_strcmp(a, b);
}

/* dnas_strcpy: Copies the string src, including its terminating 0, to dst and returns dst. */
char *func_L39_004F7690(char *dst, const unsigned char *src) {
    char *start = dst;

    while ((*dst++ = *src++) != 0) {
    }
    return start;
}
/* localdecomp:end func_L39_004F7678 */

/* localdecomp:start func_L39_004F76C0 */
/* strlen */
/* dnas_strlen: Returns the length of the string s. */
u32 dnas_strlen(const char *str) {
    const char *begin = str;

    while (*str) {
        str++;
    }
    return str - begin;
}
/* localdecomp:end func_L39_004F76C0 */

/* localdecomp:start func_L39_004F76F8 */
/* strcmp */
/* dnas_strcmp: Compares two strings byte by byte and returns the difference of the first bytes that differ (0 when equal). */
s32 dnas_strcmp(const char *a, const char *b) {
    while (*a && *a == *b) {
        a++;
        b++;
    }
    return *(const u8 *)a - *(const u8 *)b;
}
/* localdecomp:end func_L39_004F76F8 */

/* localdecomp:start func_L39_004F7738 */
/* memset */
/* dnas_memset: Fills n bytes at dst with the byte c and returns dst. */
void *dnas_memset(void *dst, s32 c, u32 n) {
    u8 *out = dst;

    while (n--) {
        *out++ = c;
    }
    return dst;
}
/* localdecomp:end func_L39_004F7738 */

/* localdecomp:start func_L39_004F7778 */
/* memcpy */
/* dnas_memcpy: Copies n bytes from src to dst, front to back, and returns dst. The areas must not overlap. */
void *dnas_memcpy(u8 *dst, const u8 *src, u32 n) {
    u8 *start = dst;

    while (n--) {
        *dst++ = *src++;
    }
    return start;
}
/* localdecomp:end func_L39_004F7778 */

/* localdecomp:start func_L39_004F77B0 */
/* memcmp */
/* dnas_memcmp: Compares n bytes of a and b and returns the difference of the first bytes that differ (0 when equal). */
s32 dnas_memcmp(const void *a, const void *b, u32 n) {
    const u8 *pa = a;
    const u8 *pb = b;

    while (n--) {
        if (*pa != *pb) {
            return *pa - *pb;
        }
        pa++;
        pb++;
    }
    return 0;
}
/* localdecomp:end func_L39_004F77B0 */

/* localdecomp:start func_L39_004F77F0 */
/* memmove */
/* dnas_memmove: Copies n bytes from src to dst, safely when the areas overlap (copies backwards when dst lies inside the source), and returns dst. */
void *dnas_memmove(void *dst, const void *src, u32 n)
{
    u8 *out = dst;
    const u8 *in = src;

    if (in < out && out < in + n) {
        in += n;
        out += n;
        while (n--) {
            *--out = *--in;
        }
    } else {
        while (n--) {
            *out++ = *in++;
        }
    }
    return dst;
}
/* localdecomp:end func_L39_004F77F0 */

/* localdecomp:start func_L39_004F7890 */
extern void dnas_key_table_lookup(u32, s32 *, s32 *, s32 *);
extern s32 dnas_decrypt_words(s32, s32, s32, s32, s32, s32);
extern s32 dnas_encrypt_words(s32, s32, s32, s32, s32, s32);
extern void mp_flush_cache(s32);

/* dnas_block_driver_2: The driver every protected block of the second DNAS library calls: driver(block, k1, k2, k3).
 * The block is k1 ^ k2 bytes long. Bit 0 of k3 is the direction (0 decrypt [block, block + len), 1 encrypt [block - len, block)), and k3 >> 1 is the key id. It finds the key table entry (dnas_key_table_lookup), runs the cipher schedule over the block, sets the record flag at block - 0x14 (to its own address when decrypted, 0 when encrypted again) and flushes the instruction cache.
 * Parameters: block, k1, k2, k3 as above. */
void dnas_block_driver_2(s32 block, s32 k1, s32 k2, u32 k3) {
    s32 *record_flag;
    s32 base_off, skip_count, skip_list;
    s32 len = k1 ^ k2;
    u32 key_id = k3 >> 1;
    s32 encrypt = k3 & 1;

    if (!encrypt) {
        record_flag = (s32 *)(block - 0x14);
    } else {
        record_flag = (s32 *)(block - len - 0x14);
    }
    if (!encrypt) {
        *record_flag = (s32)record_flag;
        dnas_key_table_lookup(key_id, &base_off, &skip_count, &skip_list);
        dnas_decrypt_words(block, block + len, block - base_off, k2, skip_count, skip_list);
    } else {
        *record_flag = 0;
        dnas_key_table_lookup(key_id, &base_off, &skip_count, &skip_list);
        dnas_encrypt_words(block - len, block, block - len - base_off, k2, skip_count, skip_list);
    }
    mp_flush_cache(0);
    mp_flush_cache(2);
}
/* localdecomp:end func_L39_004F7890 */

/* localdecomp:start func_L39_004F7968 */
typedef struct { u32 key; s32 off; } DnasKeyEntry;
typedef struct { s32 count; DnasKeyEntry ent[1]; } DnasKeyTable;
extern DnasKeyTable dnas_block_key_table_2 __attribute__((section(".sdata")));

/* dnas_key_table_lookup: Looks up a key id in the second library's key table (`dnas_block_key_table_2`). Each entry lists the offsets of words the cipher leaves alone.
 * Parameters: key is the key id (the table stores id * 2), out0 receives the offset from the block to the address the offsets count from, out1 the number of offsets, out2 the list. Key 0 or an unknown id gives three zeros. */
void dnas_key_table_lookup(u32 key, s32 *out0, s32 *out1, s32 *out2) {
    DnasKeyTable *table;
    u32 zero = 0;
    s32 entry_off;
    s32 index;
    s32 *entry_data = 0;
    DnasKeyTable *table_hdr;
    if (key > zero) {
        table = &dnas_block_key_table_2;
        if (table == 0) table = 0;
        entry_off = -1;
        table_hdr = table;
        for (index = 0; index < table_hdr->count; index++) {
            if ((table->ent[index].key >> 1) == key) {
                entry_off = table->ent[index].off;
                break;
            }
        }
        if (entry_off >= 0) {
            entry_data = (s32 *)table_hdr;
            entry_data = (s32 *)&((DnasKeyTable *)entry_data)->ent[((DnasKeyTable *)entry_data)->count];
            entry_data = (s32 *)((u8 *)entry_data + entry_off);
            *out0 = entry_data[0];
            *out1 = entry_data[1];
            *out2 = (s32)&entry_data[2];
            return;
        }
    }
    *out0 = 0;
    *out1 = 0;
    *out2 = 0;
}
/* localdecomp:end func_L39_004F7968 */

/* localdecomp:start func_L39_004F7A20 */
/* log: 1) copy of `dnas_decrypt_words`'s shape with table `dnas_encrypt_steps` */
extern u32 alg_mask_nibbles(s32);
extern s32 (*dnas_encrypt_steps[])(s32, s32, s32, s32, s32);

/* dnas_encrypt_words: Runs the encryption schedule over a block: `alg_mask_nibbles` turns k2 into a schedule code (steps in the top 4 bits, one transform number per nibble), then each step calls its transform from the table `dnas_encrypt_steps` (dnas_encrypt_step0 to 7).
 * Parameters: a0 start, a1 end, a2 the base for the key table offsets, a3 the k2 value, a4 and a5 the key table entry. Returns 0. */
s32 dnas_encrypt_words(s32 start, s32 limit, s32 block_base, s32 k2, s32 skip_count, s32 skip_list) {
    s32 i;
    u32 code = alg_mask_nibbles(k2);
    s32 steps = code >> 28;

    for (i = 0; i < steps; i++) {
        dnas_encrypt_steps[((s32)code >> (i * 4)) & 0xF](start, limit, block_base, skip_count, skip_list);
    }
    return 0;
}
/* localdecomp:end func_L39_004F7A20 */

/* localdecomp:start func_L39_004F7AF8 */
/* dnas_encrypt_step0: Step 0 of the DNAS block cipher, encrypt direction: xors every word with 0x09F8ED17. It applies to each word of [word, limit) except the ones the block's key table leaves alone (`alg_id_not_in_list` says which, from the offset to block_base, skip_count and skip_list). The words are the code of a protected block.
 * Parameters: word is the first word, limit the end, block_base the address the key table offsets count from, skip_count and skip_list the key table entry. Returns 0. */
s32 dnas_encrypt_step0(s32 word, s32 limit, s32 block_base, s32 skip_count, s32 skip_list)
{
    for (; word < limit; word += 4) {
        if (alg_id_not_in_list(word - block_base, skip_count, skip_list) > 0) {
            *(u32 *)word ^= 0x9F8ED17;
        }
    }
    return 0;
}
/* localdecomp:end func_L39_004F7AF8 */

/* localdecomp:start func_L39_004F7B98 */
/* dnas_encrypt_step1: Step 1 of the DNAS block cipher, encrypt direction: xors every word with 0xA95128C3. It applies to each word of [word, limit) except the ones the block's key table leaves alone (`alg_id_not_in_list` says which, from the offset to block_base, skip_count and skip_list). The words are the code of a protected block.
 * Parameters: word is the first word, limit the end, block_base the address the key table offsets count from, skip_count and skip_list the key table entry. Returns 0. */
s32 dnas_encrypt_step1(s32 word, s32 limit, s32 block_base, s32 skip_count, s32 skip_list)
{
    while (word < limit) {
        if (alg_id_not_in_list(word - block_base, skip_count, skip_list) > 0) {
            *(u32 *)word ^= 0xA95128C3;
        }
        word += 4;
    }
    return 0;
}
/* localdecomp:end func_L39_004F7B98 */

/* localdecomp:start func_L39_004F7C38 */
/* dnas_encrypt_step2: Step 2 of the DNAS block cipher, encrypt direction: rotates every word left by 13. It applies to each word of [word, limit) except the ones the block's key table leaves alone (`alg_id_not_in_list` says which, from the offset to block_base, skip_count and skip_list). The words are the code of a protected block.
 * Parameters: word is the first word, limit the end, block_base the address the key table offsets count from, skip_count and skip_list the key table entry. Returns 0. */
s32 dnas_encrypt_step2(s32 *word, s32 *limit, s32 block_base, s32 skip_count, s32 skip_list)
{
    while ((s32)word < (s32)limit) {
        if (alg_id_not_in_list((s32)word - block_base, skip_count, skip_list) > 0) {
            *word = ((*word << 13) & 0xFFFFE000) | ((*word >> 19) & 0x1FFF);
        }
        word++;
    }
    return 0;
}
/* localdecomp:end func_L39_004F7C38 */

/* localdecomp:start func_L39_004F7CE8 */
/* dnas_encrypt_step3: Step 3 of the DNAS block cipher, encrypt direction: rotates every word left by 8. It applies to each word of [word, limit) except the ones the block's key table leaves alone (`alg_id_not_in_list` says which, from the offset to block_base, skip_count and skip_list). The words are the code of a protected block.
 * Parameters: word is the first word, limit the end, block_base the address the key table offsets count from, skip_count and skip_list the key table entry. Returns 0. */
s32 dnas_encrypt_step3(s32 *word, s32 *limit, s32 block_base, s32 skip_count, s32 skip_list)
{
    while ((s32)word < (s32)limit) {
        if (alg_id_not_in_list((s32)word - block_base, skip_count, skip_list) > 0) {
            *word = ((*word << 8) & 0xFFFFFF00) | ((*word >> 24) & 0xFF);
        }
        word++;
    }
    return 0;
}
/* localdecomp:end func_L39_004F7CE8 */

/* localdecomp:start func_L39_004F7D98 */
extern s32 alg_id_not_in_list(s32, s32, s32);

/* dnas_encrypt_step4: Step 4 of the DNAS block cipher, encrypt direction: permutes the bytes of every word (b3 b2 b1 b0 becomes b2 b0 b3 b1). It applies to each word of [word, limit) except the ones the block's key table leaves alone (`alg_id_not_in_list` says which, from the offset to block_base, skip_count and skip_list). The words are the code of a protected block.
 * Parameters: word is the first word, limit the end, block_base the address the key table offsets count from, skip_count and skip_list the key table entry. Returns 0. */
s32 dnas_encrypt_step4(s32 *word, s32 *limit, s32 block_base, s32 skip_count, s32 skip_list) {
    while ((s32)word < (s32)limit) {
        if (alg_id_not_in_list((s32)word - block_base, skip_count, skip_list) > 0) {
            *word = ((*word << 16) & 0xFF0000) | ((*word >> 8) & 0xFF) | ((*word << 8) & 0xFF000000) | ((*word >> 16) & 0xFF00);
        }
        word++;
    }
    return 0;
}
/* localdecomp:end func_L39_004F7D98 */

/* localdecomp:start func_L39_004F7E70 */
extern s32 alg_id_not_in_list(s32, s32, s32);

/* dnas_encrypt_step5: Step 5 of the DNAS block cipher, encrypt direction: rotates every word left by 13, then xors it with 0x09F8ED17. It applies to each word of [word, limit) except the ones the block's key table leaves alone (`alg_id_not_in_list` says which, from the offset to block_base, skip_count and skip_list). The words are the code of a protected block.
 * Parameters: word is the first word, limit the end, block_base the address the key table offsets count from, skip_count and skip_list the key table entry. Returns 0. */
s32 dnas_encrypt_step5(s32 word, s32 limit, s32 block_base, s32 skip_count, s32 skip_list)
{
    for (; word < limit; word += 4) {
        if (alg_id_not_in_list(word - block_base, skip_count, skip_list) > 0) {
            *(u32 *)word = (((*(u32 *)word << 13) & 0xFFFFE000) | (*(u32 *)word >> 19)) ^ 0x9F8ED17;
        }
    }
    return 0;
}
/* localdecomp:end func_L39_004F7E70 */

/* localdecomp:start func_L39_004F7F30 */
extern s32 alg_id_not_in_list(s32, s32, s32);

/* dnas_encrypt_step6: Step 6 of the DNAS block cipher, encrypt direction: rotates every word left by 8, xors it with 0xA95128C3, then permutes its bytes. It applies to each word of [word, limit) except the ones the block's key table leaves alone (`alg_id_not_in_list` says which, from the offset to block_base, skip_count and skip_list). The words are the code of a protected block.
 * Parameters: word is the first word, limit the end, block_base the address the key table offsets count from, skip_count and skip_list the key table entry. Returns 0. */
s32 dnas_encrypt_step6(s32 *word, s32 *limit, s32 block_base, s32 skip_count, s32 skip_list) {
    while ((s32)word < (s32)limit) {
        if (alg_id_not_in_list((s32)word - block_base, skip_count, skip_list) > 0) {
            *word = ((*word << 8) & 0xFFFFFF00) | ((u32)*word >> 24);
            *word ^= 0xA95128C3;
            *word = ((*word << 16) & 0xFF0000) | ((*word >> 8) & 0xFF) | ((*word << 8) & 0xFF000000) | ((*word >> 16) & 0xFF00);
        }
        word++;
    }
    return 0;
}
/* localdecomp:end func_L39_004F7F30 */

/* localdecomp:start func_L39_004F8030 */
extern s32 alg_id_not_in_list(s32, s32, s32);

/* dnas_encrypt_step7: Step 7 of the DNAS block cipher, encrypt direction: permutes the bytes, rotates left by 13, rotates left by 8, then xors with 0x09F8ED17. It applies to each word of [word, limit) except the ones the block's key table leaves alone (`alg_id_not_in_list` says which, from the offset to block_base, skip_count and skip_list). The words are the code of a protected block.
 * Parameters: word is the first word, limit the end, block_base the address the key table offsets count from, skip_count and skip_list the key table entry. Returns 0. */
s32 dnas_encrypt_step7(s32 word, s32 limit, s32 block_base, s32 skip_count, s32 skip_list)
{
    s32 w;
    u32 x, y, z;

    for (; word < limit; word += 4) {
        if (alg_id_not_in_list(word - block_base, skip_count, skip_list) > 0) {
            w = *(s32 *)word;
            x = ((w << 16) & 0xFF0000) | ((w >> 8) & 0xFF) | ((w << 8) & 0xFF000000) | ((w >> 16) & 0xFF00);
            y = ((x << 13) & 0xFFFFE000) | (x >> 19);
            z = ((y << 8) & 0xFFFFFF00) | (y >> 24);
            *(s32 *)word = z ^ 0x09F8ED17;
        }
    }
    return 0;
}
/* localdecomp:end func_L39_004F8030 */

/* localdecomp:start func_L39_004F8148 */
extern u32 alg_mask_nibbles(s32);
extern s32 (*dnas_decrypt_steps[])(s32, s32, s32, s32, s32);

/* dnas_decrypt_words: Runs the decryption schedule over a block: `alg_mask_nibbles` turns k2 into a schedule code, then each step calls its transform from the table `dnas_decrypt_steps` (dnas_decrypt_step0 to 7).
 * Parameters: a0 start, a1 end, a2 the base for the key table offsets, a3 the k2 value, a4 and a5 the key table entry. Returns 0. */
s32 dnas_decrypt_words(s32 start, s32 limit, s32 block_base, s32 k2, s32 skip_count, s32 skip_list) {
    s32 i;
    u32 code = alg_mask_nibbles(k2);
    s32 steps = code >> 28;

    for (i = 0; i < steps; i++) {
        dnas_decrypt_steps[((s32)code >> (i * 4)) & 0xF](start, limit, block_base, skip_count, skip_list);
    }
    return 0;
}
/* localdecomp:end func_L39_004F8148 */

/* localdecomp:start func_L39_004F8220 */
/* best 15 diff: only register allocation. Retail gives end $s1, key $s2 (ours swapped), so prologue moves differ. Signed int compare needed (slt). Tried pointer types with casts, key local, while/for, separate cursor: all 15-16. */
s32 alg_id_not_in_list(s32, s32, s32);

/* dnas_decrypt_step0: Step 0 of the DNAS block cipher, decrypt direction: xors every word with 0x09F8ED17. It applies to each word of [word, limit) except the ones the block's key table leaves alone (`alg_id_not_in_list` says which, from the offset to block_base, skip_count and skip_list). The words are the code of a protected block.
 * Parameters: word is the first word, limit the end, block_base the address the key table offsets count from, skip_count and skip_list the key table entry. Returns 0. */
s32 dnas_decrypt_step0(s32 word, s32 limit, s32 block_base, s32 skip_count, s32 skip_list) {
    for (; word < limit; word += 4) {
        if (alg_id_not_in_list(word - block_base, skip_count, skip_list) > 0) {
            *(u32 *)word ^= 0x9F8ED17;
        }
    }
    return 0;
}
/* localdecomp:end func_L39_004F8220 */

/* localdecomp:start func_L39_004F82C0 */
s32 alg_id_not_in_list(s32, s32, s32);

/* dnas_decrypt_step1: Step 1 of the DNAS block cipher, decrypt direction: xors every word with 0xA95128C3. It applies to each word of [word, limit) except the ones the block's key table leaves alone (`alg_id_not_in_list` says which, from the offset to block_base, skip_count and skip_list). The words are the code of a protected block.
 * Parameters: word is the first word, limit the end, block_base the address the key table offsets count from, skip_count and skip_list the key table entry. Returns 0. */
s32 dnas_decrypt_step1(s32 word, s32 limit, s32 block_base, s32 skip_count, s32 skip_list) {
    while (word < limit) {
        if (alg_id_not_in_list(word - block_base, skip_count, skip_list) > 0) {
            *(u32 *)word ^= 0xA95128C3;
        }
        word += 4;
    }
    return 0;
}
/* localdecomp:end func_L39_004F82C0 */

/* localdecomp:start func_L39_004F8360 */
/* best: 17 diff. Logic right; retail keeps end in $s1 and mask 0x7FFFF in $s2, ours swaps them (plus resulting prologue schedule, and-operand order). Tried int params, for loop with temp v, pointer params with (s32) compare: same. */
extern s32 alg_id_not_in_list(s32, s32, s32);

/* dnas_decrypt_step2: Step 2 of the DNAS block cipher, decrypt direction: rotates every word right by 13. It applies to each word of [word, limit) except the ones the block's key table leaves alone (`alg_id_not_in_list` says which, from the offset to block_base, skip_count and skip_list). The words are the code of a protected block.
 * Parameters: word is the first word, limit the end, block_base the address the key table offsets count from, skip_count and skip_list the key table entry. Returns 0. */
s32 dnas_decrypt_step2(s32 *word, s32 *limit, s32 block_base, s32 skip_count, s32 skip_list) {
    while ((s32)word < (s32)limit) {
        if (alg_id_not_in_list((s32)word - block_base, skip_count, skip_list) > 0) {
            *word = ((*word >> 13) & 0x7FFFF) | ((*word << 19) & 0xFFF80000);
        }
        word++;
    }
    return 0;
}
/* localdecomp:end func_L39_004F8360 */

/* localdecomp:start func_L39_004F8420 */
extern s32 alg_id_not_in_list(s32, s32, s32);

/* dnas_decrypt_step3: Step 3 of the DNAS block cipher, decrypt direction: rotates every word right by 8. It applies to each word of [word, limit) except the ones the block's key table leaves alone (`alg_id_not_in_list` says which, from the offset to block_base, skip_count and skip_list). The words are the code of a protected block.
 * Parameters: word is the first word, limit the end, block_base the address the key table offsets count from, skip_count and skip_list the key table entry. Returns 0. */
s32 dnas_decrypt_step3(s32 *word, s32 *limit, s32 block_base, s32 skip_count, s32 skip_list) {
    while ((s32)word < (s32)limit) {
        if (alg_id_not_in_list((s32)word - block_base, skip_count, skip_list) > 0) {
            *word = ((*word >> 8) & 0xFFFFFF) | ((*word << 24) & 0xFF000000);
        }
        word++;
    }
    return 0;
}
/* localdecomp:end func_L39_004F8420 */

/* localdecomp:start func_L39_004F84E0 */
extern s32 alg_id_not_in_list(s32, s32, s32);

/* dnas_decrypt_step4: Step 4 of the DNAS block cipher, decrypt direction: permutes the bytes of every word back (b3 b2 b1 b0 becomes b1 b3 b0 b2). It applies to each word of [word, limit) except the ones the block's key table leaves alone (`alg_id_not_in_list` says which, from the offset to block_base, skip_count and skip_list). The words are the code of a protected block.
 * Parameters: word is the first word, limit the end, block_base the address the key table offsets count from, skip_count and skip_list the key table entry. Returns 0. */
s32 dnas_decrypt_step4(s32 *word, s32 *limit, s32 block_base, s32 skip_count, s32 skip_list) {
    while ((s32)word < (s32)limit) {
        if (alg_id_not_in_list((s32)word - block_base, skip_count, skip_list) > 0) {
            *word = (((*word << 8) & 0xFF00) | ((*word >> 8) & 0xFF0000)) | (((*word >> 16) & 0xFF) | ((*word << 16) & 0xFF000000));
        }
        word++;
    }
    return 0;
}
/* localdecomp:end func_L39_004F84E0 */

/* localdecomp:start func_L39_004F85B8 */
extern s32 alg_id_not_in_list(s32, s32, s32);

/* dnas_decrypt_step5: Step 5 of the DNAS block cipher, decrypt direction: xors every word with 0x09F8ED17, then rotates it right by 13. It applies to each word of [word, limit) except the ones the block's key table leaves alone (`alg_id_not_in_list` says which, from the offset to block_base, skip_count and skip_list). The words are the code of a protected block.
 * Parameters: word is the first word, limit the end, block_base the address the key table offsets count from, skip_count and skip_list the key table entry. Returns 0. */
s32 dnas_decrypt_step5(s32 *word, s32 *limit, s32 block_base, s32 skip_count, s32 skip_list) {
    while ((s32)word < (s32)limit) {
        if (alg_id_not_in_list((s32)word - block_base, skip_count, skip_list) > 0) {
            *word ^= 0x9F8ED17;
            *word = ((*word >> 13) & 0x7FFFF) | ((*word << 19) & 0xFFF80000);
        }
        word++;
    }
    return 0;
}
/* localdecomp:end func_L39_004F85B8 */

/* localdecomp:start func_L39_004F8690 */
extern s32 alg_id_not_in_list(s32, s32, s32);

/* dnas_decrypt_step6: Step 6 of the DNAS block cipher, decrypt direction: permutes the bytes back, xors with 0xA95128C3, then rotates right by 8. It applies to each word of [word, limit) except the ones the block's key table leaves alone (`alg_id_not_in_list` says which, from the offset to block_base, skip_count and skip_list). The words are the code of a protected block.
 * Parameters: word is the first word, limit the end, block_base the address the key table offsets count from, skip_count and skip_list the key table entry. Returns 0. */
s32 dnas_decrypt_step6(s32 word, s32 limit, s32 block_base, s32 skip_count, s32 skip_list)
{
    s32 w;
    s32 x;

    for (; word < limit; word += 4) {
        if (alg_id_not_in_list(word - block_base, skip_count, skip_list) > 0) {
            w = *(s32 *)word;
            x = (((w << 8) & 0xFF00) | ((w >> 8) & 0xFF0000)) | (((w >> 16) & 0xFF) | ((w << 16) & 0xFF000000));
            x ^= 0xA95128C3;
            *(s32 *)word = ((x >> 8) & 0xFFFFFF) | ((x << 24) & 0xFF000000);
        }
    }
    return 0;
}
/* localdecomp:end func_L39_004F8690 */

/* localdecomp:start func_L39_004F87A0 */
extern s32 alg_id_not_in_list(s32, s32, s32);

/* dnas_decrypt_step7: Step 7 of the DNAS block cipher, decrypt direction: xors with 0x09F8ED17, rotates right by 8, rotates right by 13, then permutes the bytes back. It applies to each word of [word, limit) except the ones the block's key table leaves alone (`alg_id_not_in_list` says which, from the offset to block_base, skip_count and skip_list). The words are the code of a protected block.
 * Parameters: word is the first word, limit the end, block_base the address the key table offsets count from, skip_count and skip_list the key table entry. Returns 0. */
s32 dnas_decrypt_step7(s32 *word, s32 *limit, s32 block_base, s32 skip_count, s32 skip_list) {
    while ((s32)word < (s32)limit) {
        if (alg_id_not_in_list((s32)word - block_base, skip_count, skip_list) > 0) {
            *word ^= 0x9F8ED17;
            *word = ((*word >> 8) & 0xFFFFFF) | ((*word << 24) & 0xFF000000);
            *word = ((*word >> 13) & 0x7FFFF) | ((*word << 19) & 0xFFF80000);
            *word = (((*word << 8) & 0xFF00) | ((*word >> 8) & 0xFF0000)) | (((*word >> 16) & 0xFF) | ((*word << 16) & 0xFF000000));
        }
        word++;
    }
    return 0;
}
/* localdecomp:end func_L39_004F87A0 */
