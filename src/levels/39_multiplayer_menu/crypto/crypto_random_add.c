#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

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

extern void *evp_md_ctx_new(void);
extern s32 hash_method_digest_size(void *);
extern s32 evp_digest_init(void *, void *);
extern void evp_digest_update(void *, void *, s32);
extern void evp_digest_final(void *, u8 *, s32 *);
extern void evp_md_ctx_free(void *);

/* crypto_random_add: Mix num bytes of data into the two state buffers of generator. Return num
 * or zero if temporary allocation fails. */
s32 crypto_random_add(RandomGenerator_004EA080 *generator, void *data, s32 num) {
    RandomState_004EA080 *state = generator->st;
    void *digest = state->ctx;
    u8 hash[0x20];
    s32 written;
    s32 digest_len, i, first, second;

    if (digest == 0) {
        digest = evp_md_ctx_new();
        if (digest == 0) {
            return 0;
        }
    }
    digest_len = hash_method_digest_size(state->md);
    evp_digest_init(digest, state->md);
    evp_digest_update(digest, data, num);
    evp_digest_update(digest, state->state, 0x18);
    evp_digest_update(digest, state->buf, 0x18);
    evp_digest_update(digest, &state->count, 4);
    state->count++;
    evp_digest_final(digest, hash, &written);
    first = (state->count * (digest_len / 2)) % 0x18;
    second = (first + digest_len / 2) % 0x18;
    for (i = 0; i < digest_len / 2; i++) {
        state->state[(first + i) % 0x18] ^= hash[i];
        state->buf[(second + i) % 0x18] ^= hash[i + digest_len / 2];
    }
    if (state->ctx == 0) {
        evp_md_ctx_free(digest);
    }
    return num;
}
/* localdecomp:end func_L39_004EA080 */

/* localdecomp:start func_L39_004EA230 */
typedef struct {
    u64 w[3];
} RandomDigestState;

typedef struct {
    RandomDigestState state;
    u8 *buf;
    u32 count;
    void *md;
    void *ctx;
    u64 counter;
    s32 flags;
} RandomState;

typedef struct {
    u8 _p0[0xC];
    RandomState *st;
} RandomGenerator;

extern RandomGenerator crypto_default_random_method;
extern void *CRYPTO_malloc(s32);
extern void CRYPTO_free(void *);
extern s32 ssl_read_clock(void);

/* crypto_random_control: Handle generator state copying, cleanup, counter reads and clock
 * updates. Command selects the use of arg. Return 1 on allocation failure or zero. */
s32 crypto_random_control(RandomGenerator *generator, s32 command, void *arg) {
    RandomState *state;
    RandomState *source;
    u64 seed;

    switch (command) {
    case 1:
        if (generator == 0) {
            generator = &crypto_default_random_method;
        }
        state = CRYPTO_malloc(0x38);
        if (state == 0) {
            return 1;
        }
        source = generator->st;
        state->buf = source->buf;
        state->state = source->state;
        state->counter = source->counter;
        state->count = 0;
        state->md = source->md;
        state->ctx = evp_md_ctx_new();
        state->flags = command;
        ((RandomGenerator *)arg)->st = state;
        return 0;
    case 2:
        if (generator == 0) {
            generator = &crypto_default_random_method;
        }
        state = generator->st;
        if (state == 0) {
            return 0;
        }
        if (state->ctx != 0) {
            evp_md_ctx_free(state->ctx);
            state->ctx = 0;
        }
        if (state->flags & 1) {
            CRYPTO_free(generator->st);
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
        seed = ssl_read_clock();
        crypto_random_add((RandomGenerator_004EA080 *)generator, &seed, 8);
        state->counter++;
        return 0;
    }
    return 0;
}
/* localdecomp:end func_L39_004EA230 */
