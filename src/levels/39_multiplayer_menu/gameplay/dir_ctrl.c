#include "common.h"
#include "names/levels/level_39.h"
#include "names/variants/levels/39_multiplayer_menu/gameplay/dir_ctrl.h"

/* localdecomp:start func_L39_00500A90 */
extern s32 add_cert_dir(void *, s32, s32);
extern s32 x509_default_cert_dir(void);
extern s32 x509_default_cert_dir_env(void);
extern s32 mp_getenv(s32);
extern void ERR_put_error(s32, s32, s32, s32, s32);
/* dir_ctrl: Control call of the directory lookup: command 2 adds directories. With argument type 3 (default) it adds the default certificate directory and then the one from the environment; otherwise it adds the directory given.
 * Parameters: self the lookup, a1 the command, a2 the string argument, a3 the type. Returns 1 on success, 0 on failure. */
s32 dir_ctrl(void *self, s32 cmd, s32 argp, long argl) {
    void *ctx = ((void **)self)[3];
    s32 ret = 0;
    if (cmd == 2) {
        if (argl == 3) {
            ret = add_cert_dir(ctx, x509_default_cert_dir(), 1);
            if (ret == 0) {
                ERR_put_error(0xB, 0xD7, 0x9C, 0, 0);
            } else {
                ret = add_cert_dir(ctx, mp_getenv(x509_default_cert_dir_env()), 1);
            }
        } else {
            ret = add_cert_dir(ctx, argp, argl);
        }
    }
    return ret;
}
/* localdecomp:end func_L39_00500A90 */

/* localdecomp:start func_L39_00500B50 */
extern void *CRYPTO_malloc(s32 size);
extern s32 buf_mem_new(void);
extern void CRYPTO_free(void *p);
typedef struct S_00500B50 { s32 a0, a4, a8, aC, a10; } S_00500B50;
/* new_dir: Creates the state of the directory lookup: a 0x14-byte record with a text buffer and an empty directory list, stored at +0xC of the lookup. Returns 1, or 0 when out of memory.
 * Parameter self is the lookup. */
s32 new_dir(void *self) {
    S_00500B50 *ctx = CRYPTO_malloc(0x14);
    if (ctx == 0) return 0;
    ctx->a0 = buf_mem_new();
    if (ctx->a0 == 0) { CRYPTO_free(ctx); return 0; }
    ctx->a4 = 0; ctx->a8 = 0; ctx->aC = 0; ctx->a10 = 0;
    ((s32 *)self)[3] = (s32)ctx;
    return 1;
}
/* localdecomp:end func_L39_00500B50 */

/* localdecomp:start func_L39_00500BC8 */
typedef struct L_00500BC8 {
    void *f0;
    s32 count;
    void **names;
    void *values;
} L_00500BC8;
struct BufMem;
extern void buf_mem_free(struct BufMem *);

/* free_dir: Frees the directory lookup state: every directory name, the name and flag arrays, the text buffer and the record.
 * Parameter self is the lookup. */
void free_dir(void *self) {
    L_00500BC8 *ctx = ((L_00500BC8 **)self)[3];
    s32 i;

    for (i = 0; i < ctx->count; i++) {
        if (ctx->names[i] != 0) {
            CRYPTO_free(ctx->names[i]);
        }
    }
    if (ctx->names != 0) {
        CRYPTO_free(ctx->names);
    }
    if (ctx->values != 0) {
        CRYPTO_free(ctx->values);
    }
    if (ctx->f0 != 0) {
        buf_mem_free(ctx->f0);
    }
    CRYPTO_free(ctx);
}
/* localdecomp:end func_L39_00500BC8 */

/* localdecomp:start func_L39_00500C78 */
extern void *CRYPTO_malloc(s32 size);
extern void CRYPTO_free(void *p);
extern void ERR_put_error(s32, s32, s32, s32, s32);
extern s32 mp_strlen(const char *);
extern s32 mp_strncmp(const char *, const char *, s32);
extern char *mp_strncpy(char *, const char *, s32);
extern void *mp_memcpy(void *, const void *, s32);
typedef struct ByDir {
    s32 unk0;
    s32 count;
    char **names;
    s32 *values;
    s32 capacity;
} ByDir;
/* add_cert_dir: Adds the directories in a colon separated list (skipping empty parts and ones already present), each with the file type it is for. The arrays grow by 10 entries at a time.
 * Parameters: p0 the directory state, a1 the list string, value the file type. Returns 1 on success, 0 on failure. */
s32 add_cert_dir(void *ctx, s32 dir, s32 type) {
    ByDir *ctx_state = ctx;
    char *str = (char *)dir;
    char *ptr;
    char *token_start;
    char *name;
    s32 name_len;
    s32 i;
    char **names;
    s32 *values;

    if (str == 0 || mp_strlen(str) == 0) {
        return 0;
    }
    ptr = str;
    token_start = ptr;
    for (;;) {
        goto test;
    adv:
        ptr++;
    test:
        if (*ptr != ':' && *ptr != 0) {
            goto adv;
        }
        name = token_start;
        name_len = ptr - name;
        token_start = ptr + 1;
        if (name_len == 0) {
            continue;
        }
        for (i = 0; i < ctx_state->count; i++) {
            mp_strncmp(ctx_state->names[i], name, name_len);
        }
        if (ctx_state->capacity < ctx_state->count + 1) {
            ctx_state->capacity += 10;
            names = CRYPTO_malloc(ctx_state->capacity * 4);
            values = CRYPTO_malloc(ctx_state->capacity * 4);
            if (names == 0 || values == 0) {
                ERR_put_error(0xB, 0xD5, 0x21, 0, 0);
                return 0;
            }
            mp_memcpy(names, ctx_state->names, (ctx_state->capacity - 10) * 4);
            mp_memcpy(values, ctx_state->values, (ctx_state->capacity - 10) * 4);
            if (ctx_state->names != 0) {
                CRYPTO_free(ctx_state->names);
            }
            if (ctx_state->values != 0) {
                CRYPTO_free(ctx_state->values);
            }
            ctx_state->names = names;
            ctx_state->values = values;
        }
        ctx_state->values[ctx_state->count] = type;
        ctx_state->names[ctx_state->count] = CRYPTO_malloc(name_len + 1);
        if (ctx_state->names[ctx_state->count] == 0) {
            return 0;
        }
        mp_strncpy(ctx_state->names[ctx_state->count], name, name_len);
        ctx_state->names[ctx_state->count][name_len] = 0;
        ctx_state->count++;
        if (*ptr == 0) {
            break;
        }
        goto adv;
    }
    return 1;
}
/* localdecomp:end func_L39_00500C78 */

/* localdecomp:start func_L39_00500EC8 */
extern void ERR_put_error(s32, s32, s32, s32, s32);
extern s32 mp_strlen(const char *);
extern s32 mp_sprintf(char *, const char *, ...);
extern s32 runtime_io_error(const char *, void *);
__asm__(".extern D_L39_004794A0, 16");
extern char by_dir_file_postfix[1];
extern char by_dir_hashed_path_format[];
extern char by_dir_source_file[];
typedef struct BufMem {
    s32 unk0;
    char *buf;
} BufMem;
typedef struct L_00500EC8 {
    s32 unk0;
    s32 count;
    char **names;
    s32 *values;
    s32 capacity;
} L_00500EC8;
typedef struct X509LookupStore {
    s32 unk0;
    s32 unk4;
} X509LookupStore;
typedef struct X509Lookup {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    L_00500EC8 *list;
    X509LookupStore *unk10;
} X509Lookup;
typedef struct ByDirStubCert {
    s32 unk0;
    void *unk4;
    char pad8[0x14];
    char unk1C[0x14];
    void *unk30;
    char pad34[0x1C];
} ByDirStubCert;
typedef struct X509Object {
    s32 mode;
    void *arg;
} X509Object;

extern void buf_mem_free(BufMem *);
extern s32 buf_mem_grow(BufMem *, s32);
extern long X509_NAME_hash(void *);
extern s32 X509_load_cert_file(X509Lookup *, char *, s32);
extern s32 crypto_lock(s32, s32, char *, s32);
extern s32 *lh_retrieve(s32, X509Object *);
/* get_cert_by_subject: looks up a certificate or CRL by subject name through the lookup's
   directories: for each directory it tries the hashed file names "<hash>.<n>" in turn until one
   is missing (certificate files are loaded as they are found), then searches the store for the
   subject. Parameters: self the lookup, type the object type (1 certificate, 2 CRL), name the
   subject name, ret_obj receives the found object (two words). Returns 1 when found, else 0. */
s32 get_cert_by_subject(X509Lookup *self, s32 type, void *name, s32 *ret_obj) {
    ByDirStubCert stub_cert;
    char file_stat[0x70];
    X509Object wanted;
    s32 result;
    long hash;
    BufMem *path_buf;
    L_00500EC8 *dirs;
    s32 i;
    s32 suffix;
    s32 *found;

    path_buf = 0;
    result = 0;
    if (name == 0) {
        return 0;
    }
    wanted.mode = type;
    if (type == 1) {
        stub_cert.unk30 = name;
        stub_cert.unk4 = stub_cert.unk1C;
        wanted.arg = &stub_cert;
    } else if (type != 2) {
        ERR_put_error(0xB, 0xD8, 0xA5, 0, 0);
        goto end;
    }
    path_buf = (BufMem *)buf_mem_new();
    if (path_buf == 0) {
        ERR_put_error(0xB, 0xD8, 0x807, 0, 0);
        goto end;
    }
    dirs = self->list;
    hash = X509_NAME_hash(name);
    for (i = 0; i < dirs->count; i++) {
        if (buf_mem_grow(path_buf, mp_strlen(dirs->names[i]) + 0x11) == 0) {
            ERR_put_error(0xB, 0xD8, 0x21, 0, 0);
            goto end;
        }
        suffix = 0;
        for (;;) {
            mp_sprintf(path_buf->buf, by_dir_hashed_path_format, dirs->names[i], hash, by_dir_file_postfix, suffix);
            suffix++;
            if (runtime_io_error(path_buf->buf, file_stat) < 0) {
                break;
            }
            if (type == 1) {
                if (X509_load_cert_file(self, path_buf->buf, dirs->values[i]) == 0) {
                    break;
                }
            }
        }
        crypto_lock(5, 0xB, by_dir_source_file, 0x135);
        found = lh_retrieve(self->unk10->unk4, &wanted);
        crypto_lock(6, 0xB, by_dir_source_file, 0x138);
        if (found != 0) {
            result = 1;
            ret_obj[0] = found[0];
            ret_obj[1] = found[1];
            goto end;
        }
    }
end:
    if (path_buf != 0) {
        buf_mem_free(path_buf);
    }
    return result;
}
/* localdecomp:end func_L39_00500EC8 */
