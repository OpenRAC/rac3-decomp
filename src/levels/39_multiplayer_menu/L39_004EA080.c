#include "common.h"

/* localdecomp:start func_L39_004EA080 */
/* log: v1 digest-mix shape */
typedef struct {
    u8 state[0x18];
    u8 *buf;
    u32 count;
    void *md;
    void *ctx;
} RandomState_004EA080;

typedef struct {
    u8 _p0[0xC];
    RandomState_004EA080 *st;
} RandomGenerator_004EA080;

extern void *func_L39_004DE940(void);
extern s32 func_L01_00494120(void *);
extern s32 func_L39_004DD690(void *, void *);
extern void func_L39_004DD778(void *, void *, s32);
extern void func_L39_004DD7A8(void *, u8 *, s32 *);
extern void func_L39_004DE9B8(void *);

/* crypto_random_add: Mix num bytes of data into the two state buffers of generator. Return num
 * or zero if temporary allocation fails. */
s32 func_L39_004EA080(RandomGenerator_004EA080 *generator, void *data, s32 num) {
    RandomState_004EA080 *state = generator->st;
    void *digest = state->ctx;
    u8 hash[0x20];
    s32 written;
    s32 digest_len, i, first, second;

    if (digest == 0) {
        digest = func_L39_004DE940();
        if (digest == 0) {
            return 0;
        }
    }
    digest_len = func_L01_00494120(state->md);
    func_L39_004DD690(digest, state->md);
    func_L39_004DD778(digest, data, num);
    func_L39_004DD778(digest, state->state, 0x18);
    func_L39_004DD778(digest, state->buf, 0x18);
    func_L39_004DD778(digest, &state->count, 4);
    state->count++;
    func_L39_004DD7A8(digest, hash, &written);
    first = (state->count * (digest_len / 2)) % 0x18;
    second = (first + digest_len / 2) % 0x18;
    for (i = 0; i < digest_len / 2; i++) {
        state->state[(first + i) % 0x18] ^= hash[i];
        state->buf[(second + i) % 0x18] ^= hash[i + digest_len / 2];
    }
    if (state->ctx == 0) {
        func_L39_004DE9B8(digest);
    }
    return num;
}
/* localdecomp:end func_L39_004EA080 */

/* localdecomp:start func_L39_004EA230 */
typedef struct {
    u64 w[3];
} RandomBuffer_004EA230;

typedef struct {
    RandomBuffer_004EA230 state;
    u8 *buf;
    u32 count;
    void *md;
    void *ctx;
    u64 counter;
    s32 flags;
} RandomState_004EA230;

typedef struct {
    u8 _p0[0xC];
    RandomState_004EA230 *st;
} RandomGenerator_004EA230;

extern RandomGenerator_004EA230 D_L39_0046D398;
extern void *func_L39_004BEED8(s32);
extern void func_L39_004BEF28(void *);
extern s32 func_L39_004ECA10(void);

/* crypto_random_control: Handle generator state copying, cleanup, counter reads and clock
 * updates. Command selects the use of arg. Return 1 on allocation failure or zero. */
s32 func_L39_004EA230(RandomGenerator_004EA230 *generator, s32 command, void *arg) {
    RandomState_004EA230 *state;
    RandomState_004EA230 *source;
    u64 seed;

    switch (command) {
    case 1:
        if (generator == 0) {
            generator = &D_L39_0046D398;
        }
        state = func_L39_004BEED8(0x38);
        if (state == 0) {
            return 1;
        }
        source = generator->st;
        state->buf = source->buf;
        state->state = source->state;
        state->counter = source->counter;
        state->count = 0;
        state->md = source->md;
        state->ctx = func_L39_004DE940();
        state->flags = command;
        ((RandomGenerator_004EA230 *)arg)->st = state;
        return 0;
    case 2:
        if (generator == 0) {
            generator = &D_L39_0046D398;
        }
        state = generator->st;
        if (state == 0) {
            return 0;
        }
        if (state->ctx != 0) {
            func_L39_004DE9B8(state->ctx);
            state->ctx = 0;
        }
        if (state->flags & 1) {
            func_L39_004BEF28(generator->st);
        }
        return 0;
    case 3:
        state = generator->st;
        if (arg == 0) {
            return 0;
        }
        *(u64 *)arg = state->counter;
        return 0;
    /* Refresh the state from the console clock. */
    case 0x10:
        state = generator->st;
        seed = func_L39_004ECA10();
        func_L39_004EA080((RandomGenerator_004EA080 *)generator, &seed, 8);
        state->counter++;
        return 0;
    }
    return 0;
}
/* localdecomp:end func_L39_004EA230 */
