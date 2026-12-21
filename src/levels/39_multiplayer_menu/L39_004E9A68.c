#include "common.h"

/* localdecomp:start func_L39_004E9A68 */
extern u8 D_L39_00453B40[];
extern u8 D_L39_00477400[];
extern void *func_0011D380(void *, const void *, unsigned int);

typedef struct { u16 data[64]; } RC2_KEY_004E9A68;

/* RC2 key schedule (RFC 2268). Matches with Sony's ee-gcc 2.9-ee-991111 (ee29check.sh), not 2.96:
 * 16-byte save slots with $ra highest. */
/* RC2_set_key: Expand len bytes from data into the RC2 schedule in key. Limit the effective size
 * to bits, using 1024 for zero. */
void func_L39_004E9A68(RC2_KEY_004E9A68 *key, s32 len, u8 *data, s32 bits) {
    u8 expanded[128];
    s32 i;
    s32 effective_bytes;
    u32 mask;

    if (len < 0) {
        data = D_L39_00453B40;
        len = 1;
    } else if (len > 128) {
        len = 128;
    }
    if (bits == 0) {
        bits = 1024;
    }
    effective_bytes = (bits + 7) / 8;
    mask = ~(0xff << (8 + bits - 8 * effective_bytes));
    func_0011D380(expanded, data, len);
    for (i = len; i < 128; i++) {
        expanded[i] = D_L39_00477400[(expanded[i - 1] + expanded[i - len]) & 0xff];
    }
    expanded[128 - effective_bytes] = D_L39_00477400[expanded[128 - effective_bytes] & mask];
    for (i = 127 - effective_bytes; i >= 0; i--) {
        expanded[i] = D_L39_00477400[expanded[i + 1] ^ expanded[i + effective_bytes]];
    }
    for (i = 0; i < 128; i += 2) {
        key->data[i / 2] = expanded[i] | (expanded[i + 1] << 8);
    }
}
/* localdecomp:end func_L39_004E9A68 */

/* localdecomp:start func_L39_004E9C10 */
typedef struct {
    u32 x;
    u32 y;
    u32 data[256];
} RC4_KEY_004E9C10;

/* rc4_transform: Transform len bytes from indata to outdata and save the updated permutation and
 * indices in key. */
void func_L39_004E9C10(RC4_KEY_004E9C10 *key, u64 len, u8 *indata, u8 *outdata) {
    u32 *permutation;
    u32 x, y, value_x, value_y, index;
    u8 *dst;

    if (len == 0) {
        return;
    }
    permutation = key->data;
    x = (key->x + 1) & 0xff;
    y = key->y;
    value_x = permutation[x];
    do {
        y = (y + value_x) & 0xff;
        value_y = permutation[y];
        permutation[x] = value_y;
        permutation[y] = value_x;
        x = (x + 1) & 0xff;
        index = (value_x + value_y) & 0xff;
        value_x = permutation[x];
        dst = outdata++;
        *dst = *indata++ ^ permutation[index];
    } while (--len);
    key->x = (x - 1) & 0xff;
    key->y = y;
}
/* localdecomp:end func_L39_004E9C10 */

/* localdecomp:start func_L39_004E9CD0 */
typedef struct {
    u32 x;
    u32 y;
    u32 data[256];
} RC4_KEY_004E9CD0;

/* rc4_set_key: Initialize the RC4 permutation in key from len bytes of data and reset both
 * stream indices. */
void func_L39_004E9CD0(RC4_KEY_004E9CD0 *key, s32 len, u8 *data) {
    u32 saved;
    s32 key_index, swap_index;
    u32 *permutation;
    s32 i;

    permutation = key->data;
    key->x = 0;
    key->y = 0;
    for (i = 0; i < 256; i++) {
        permutation[i] = i;
    }
    key_index = swap_index = 0;
    for (i = 0; i < 256; i++) {
        saved = permutation[i];
        swap_index = (data[key_index] + saved + swap_index) & 0xff;
        if (++key_index == len) key_index = 0;
        permutation[i] = permutation[swap_index];
        permutation[swap_index] = saved;
    }
}
/* localdecomp:end func_L39_004E9CD0 */

LINKER_REMNANT("asm/levels", func_L39_004E9D68);

/* localdecomp:start func_L39_004E9D70 */
typedef struct CryptoRandomDefaultView_004E9D70 {
    u8 pad0[0x18];
    struct CryptoRandomDefaultView_004E9D70 *self;
    u8 pad1C[4];
    void *digest;
    s32 ctx;
    u8 pad28[8];
    u32 flags;
    u8 pad34[4];
} CryptoRandomDefaultView_004E9D70;

extern CryptoRandomDefaultView_004E9D70 D_L39_0046D360;
extern u8 D_L39_0046D398[];
extern void *func_L39_004DF6A8(void);
extern void func_L39_004EA230(void *, s32, void *);

/* crypto_random_default: Set up the default digest generator and mix in the clock on first use.
 * Return the shared method. */
void *func_L39_004E9D70(s32 unused) {
    s32 mode;

    if (!(D_L39_0046D360.flags & 2)) {
        mode = 2;
        D_L39_0046D360.flags |= 2;
        D_L39_0046D360.self = &D_L39_0046D360;
        D_L39_0046D360.digest = func_L39_004DF6A8();
        D_L39_0046D360.ctx = 0;
        func_L39_004EA230(D_L39_0046D398, 16, &mode);
    }
    return D_L39_0046D398;
}
/* localdecomp:end func_L39_004E9D70 */

/* localdecomp:start func_L39_004E9DE8 */
typedef struct {
    u8 state[24];
    u8 *state2;
    u32 count;
    void *md;
    void *ctx;
} RandomState_004E9DE8;

typedef struct {
    u8 pad[0xC];
    RandomState_004E9DE8 *st;
} RandomGenerator_004E9DE8;

extern void *func_L39_004DE940(void);
extern void func_L39_004EA080(RandomGenerator_004E9DE8 *, u8 *, s32);
extern s32 func_L01_00494120(void *);
extern s32 func_L39_004DD690(void *, void *);
extern void func_L39_004DD778(void *, void *, s32);
extern void func_L39_004DD7A8(void *, void *, s32 *);
extern void func_L39_004DE9B8(void *);

/* crypto_random_generate: Mix the input buffer into generator state and fill buf with num
 * generated bytes. Return num or zero if the digest allocation fails. */
s32 func_L39_004E9DE8(RandomGenerator_004E9DE8 *generator, u8 *buf, s32 num) {
    RandomState_004E9DE8 *state;
    void *digest;
    s32 written, j, first, second, digest_len;
    s32 written_len;
    u8 hash[32];

    state = generator->st;
    digest = state->ctx;
    if (digest == 0) {
        digest = func_L39_004DE940();
        if (digest == 0) {
            return 0;
        }
    }
    func_L39_004EA080(generator, buf, num);
    written = 0;
    digest_len = func_L01_00494120(state->md);
    while (written < num) {
        func_L39_004DD690(digest, state->md);
        func_L39_004DD778(digest, state->state, 24);
        func_L39_004DD778(digest, state->state2, 24);
        func_L39_004DD778(digest, &state->count, 4);
        state->count++;
        func_L39_004DD7A8(digest, hash, &written_len);
        j = digest_len;
        while (written < num && j != 0) {
            buf[written++] = hash[--j];
        }
        func_L39_004DD690(digest, state->md);
        func_L39_004DD778(digest, state->state, 24);
        func_L39_004DD778(digest, state->state2, 24);
        func_L39_004DD778(digest, &state->count, 4);
        func_L39_004DD778(digest, hash, digest_len);
        func_L39_004DD7A8(digest, hash, &written_len);
        first = (state->count * (digest_len / 2)) % 24;
        second = (first + digest_len / 2) % 24;
        for (j = 0; j < digest_len / 2; j++) {
            state->state[(first + j) % 24] ^= hash[j];
            state->state2[(second + j) % 24] ^= hash[j + digest_len / 2];
        }
    }
    if (state->ctx == 0) {
        func_L39_004DE9B8(digest);
    }
    return num;
}
/* localdecomp:end func_L39_004E9DE8 */
