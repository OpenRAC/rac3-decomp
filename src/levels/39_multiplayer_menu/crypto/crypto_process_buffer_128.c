#include "common.h"
#include "names/levels/level_39.h"
#include "structs/multiplayer_menu_records.h"

extern s32 alg_load_decrypt_key_checked(void *, void *, void *, void *);
extern s32 alg_decrypt_update_checked(void *, void *, void *, void *, void *, void *, void *, void *);
extern s32 alg_decrypt_finish_checked(void *, void *, void *, void *, void *, void *);
extern s32 crypto_obj_new(void *);
extern void crypto_obj_free(s32 *);
extern s32 crypto_obj_apply_getter(void *, s32 (*)(void *), s32);

/* localdecomp:start func_L39_004F88C8 */
typedef struct CryptoBlock8 {
    s32 a;
    s32 b;
} CryptoBlock8;

extern CryptoBlock8 D_00478E50;
extern s32 crypto_handle_new(void **);
extern s32 crypto_handle_generate_and_set(void *, s32 (*)(void **), s32);
extern void crypto_handle_free(void **);
extern s32 alg_get_table_46ef10(void **);
extern s32 alg_get_table_46f030(void **);

/*
 * Runs a buffer of len bytes through a cipher set up on the spot and returns the byte count in
 * *outlen: new crypto handle, new object keyed with the 8 bytes (a2, a3), one update call and one
 * final call. Only bits == 0x80 and len >= 0x80 are accepted; the 0x80 byte result goes to out.
 * Returns 0, or -1 on any failure. The handle and object are always freed.
 */
s32 crypto_process_buffer_128(void *out, s32 key_bits, s32 key_lo, s32 key_hi, void *data, u32 data_len, u32 *outlen)
{
    CryptoBlock8 algorithm;
    CryptoBlock8 key;
    u32 update_len;
    u32 final_len;
    void *handle;
    struct CryptoRecord *key_obj;
    s32 err;

    algorithm = D_00478E50;
    handle = 0;
    key_obj = 0;
    do {
        err = -1;
        if (key_bits != 0x80) {
            break;
        }
        if (data_len < 0x80) {
            break;
        }
        key.b = key_hi;
        key.a = key_lo;
        err = crypto_handle_new(&handle);
        if (err != 0) {
            break;
        }
        err = crypto_handle_generate_and_set(handle, alg_get_table_46ef10, 0);
        if (err != 0) {
            break;
        }
        err = crypto_obj_new(&key_obj);
        if (err != 0) {
            break;
        }
        err = crypto_obj_apply_getter(key_obj, (void *)alg_get_table_46f030, (s32)&key);
        if (err != 0) {
            break;
        }
        err = alg_load_decrypt_key_checked(handle, key_obj, &algorithm, 0);
        if (err != 0) {
            break;
        }
        err = alg_decrypt_update_checked(handle, data, &update_len, (void *)data_len, out, (void *)0x80, 0, 0);
        if (err != 0) {
            break;
        }
        err = alg_decrypt_finish_checked(handle, (u8 *)data + update_len, &final_len, (void *)(data_len - update_len), 0, 0);
        if (err != 0) {
            break;
        }
        *outlen = update_len + final_len;
    } while (0);
    if (err != 0) {
        err = -1;
    }
    crypto_handle_free(&handle);
    crypto_obj_free((void *)&key_obj);
    return err;
}
/* localdecomp:end func_L39_004F88C8 */
