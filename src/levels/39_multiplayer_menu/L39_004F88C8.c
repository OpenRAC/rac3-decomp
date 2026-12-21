#include "common.h"

extern s32 func_L39_004F6CA8(void *, void *, void *, void *);
extern s32 func_L39_004F6D38(void *, void *, void *, void *, void *, void *, void *, void *);
extern s32 func_L39_004F6E18(void *, void *, void *, void *, void *, void *);
extern s32 func_L39_004F6ED0(void *);
extern void func_L39_004F6F38(s32 *);
extern s32 func_L39_004F6FA0(void *, s32 (*)(void *), s32);

/* localdecomp:start func_L39_004F88C8 */
typedef struct A_004F88C8 {
    s32 a;
    s32 b;
} A_004F88C8;

extern A_004F88C8 D_00478E50;
extern s32 func_L39_004F4E58(void **);
extern s32 func_L39_004F4F68(void *, s32 (*)(void **), s32);
extern void func_L39_004F4F18(void **);
extern s32 func_L39_00508068(void **);
extern s32 func_L39_00508B30(void **);

/* crypto_process_buffer_128: Runs a buffer of len bytes through a cipher set up on the spot and returns the byte count in *outlen: new crypto handle, new object keyed with the 8 bytes (a2, a3), one update call and one final call. Only bits == 0x80 and len >= 0x80 are accepted; the 0x80 byte result goes to out.
 * Returns 0, or -1 on any failure. The handle and object are always freed. */
s32 func_L39_004F88C8(void *out, s32 key_bits, s32 key_lo, s32 key_hi, void *data, u32 data_len, u32 *outlen)
{
    A_004F88C8 algorithm;
    A_004F88C8 key;
    u32 update_len;
    u32 final_len;
    void *handle;
    void *key_obj;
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
        err = func_L39_004F4E58(&handle);
        if (err != 0) {
            break;
        }
        err = func_L39_004F4F68(handle, func_L39_00508068, 0);
        if (err != 0) {
            break;
        }
        err = func_L39_004F6ED0((void *)&key_obj);
        if (err != 0) {
            break;
        }
        err = func_L39_004F6FA0(key_obj, (void *)func_L39_00508B30, (s32)&key);
        if (err != 0) {
            break;
        }
        err = func_L39_004F6CA8(handle, key_obj, &algorithm, 0);
        if (err != 0) {
            break;
        }
        err = func_L39_004F6D38(handle, data, &update_len, (void *)data_len, out, (void *)0x80, 0, 0);
        if (err != 0) {
            break;
        }
        err = func_L39_004F6E18(handle, (u8 *)data + update_len, &final_len, (void *)(data_len - update_len), 0, 0);
        if (err != 0) {
            break;
        }
        *outlen = update_len + final_len;
    } while (0);
    if (err != 0) {
        err = -1;
    }
    func_L39_004F4F18(&handle);
    func_L39_004F6F38((void *)&key_obj);
    return err;
}
/* localdecomp:end func_L39_004F88C8 */
