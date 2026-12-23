#include "common.h"

/* localdecomp:start func_L39_00500A90 */
extern s32 func_L39_00500C78(void *, s32, s32);
extern s32 func_L39_00506198(void);
extern s32 func_L39_005061B8(void);
extern s32 func_11C090(s32);
extern void func_L39_004BC6C8(s32, s32, s32, s32, s32);
/* dir_ctrl: Control call of the directory lookup: command 2 adds directories. With argument type 3 (default) it adds the default certificate directory and then the one from the environment; otherwise it adds the directory given.
 * Parameters: self the lookup, a1 the command, a2 the string argument, a3 the type. Returns 1 on success, 0 on failure. */
s32 func_L39_00500A90(void *self, s32 cmd, s32 argp, long argl) {
    void *ctx = ((void **)self)[3];
    s32 ret = 0;
    if (cmd == 2) {
        if (argl == 3) {
            ret = func_L39_00500C78(ctx, func_L39_00506198(), 1);
            if (ret == 0) {
                func_L39_004BC6C8(0xB, 0xD7, 0x9C, 0, 0);
            } else {
                ret = func_L39_00500C78(ctx, func_11C090(func_L39_005061B8()), 1);
            }
        } else {
            ret = func_L39_00500C78(ctx, argp, argl);
        }
    }
    return ret;
}
/* localdecomp:end func_L39_00500A90 */

/* localdecomp:start func_L39_00500B50 */
extern void *func_L39_004BEED8(s32 size);
extern s32 func_L39_004DB110(void);
extern void func_L39_004BEF28(void *p);
typedef struct S_00500B50 { s32 a0, a4, a8, aC, a10; } S_00500B50;
/* new_dir: Creates the state of the directory lookup: a 0x14-byte record with a text buffer and an empty directory list, stored at +0xC of the lookup. Returns 1, or 0 when out of memory.
 * Parameter self is the lookup. */
s32 func_L39_00500B50(void *self) {
    S_00500B50 *ctx = func_L39_004BEED8(0x14);
    if (ctx == 0) return 0;
    ctx->a0 = func_L39_004DB110();
    if (ctx->a0 == 0) { func_L39_004BEF28(ctx); return 0; }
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
struct S_004DB110_00500EC8;
extern void func_L39_004DB168(struct S_004DB110_00500EC8 *);

/* free_dir: Frees the directory lookup state: every directory name, the name and flag arrays, the text buffer and the record.
 * Parameter self is the lookup. */
void func_L39_00500BC8(void *self) {
    L_00500BC8 *ctx = ((L_00500BC8 **)self)[3];
    s32 i;

    for (i = 0; i < ctx->count; i++) {
        if (ctx->names[i] != 0) {
            func_L39_004BEF28(ctx->names[i]);
        }
    }
    if (ctx->names != 0) {
        func_L39_004BEF28(ctx->names);
    }
    if (ctx->values != 0) {
        func_L39_004BEF28(ctx->values);
    }
    if (ctx->f0 != 0) {
        func_L39_004DB168(ctx->f0);
    }
    func_L39_004BEF28(ctx);
}
/* localdecomp:end func_L39_00500BC8 */

/* localdecomp:start func_L39_00500C78 */
extern void *func_L39_004BEED8(s32 size);
extern void func_L39_004BEF28(void *p);
extern void func_L39_004BC6C8(s32, s32, s32, s32, s32);
extern s32 func_120884(const char *);
extern s32 func_120B70(const char *, const char *, s32);
extern char *func_120D28(char *, const char *, s32);
extern void *func_11D380(void *, const void *, s32);
typedef struct S_00500C78 {
    s32 unk0;
    s32 count;
    char **names;
    s32 *values;
    s32 capacity;
} S_00500C78;
/* add_cert_dir: Adds the directories in a colon separated list (skipping empty parts and ones already present), each with the file type it is for. The arrays grow by 10 entries at a time.
 * Parameters: p0 the directory state, a1 the list string, value the file type. Returns 1 on success, 0 on failure. */
s32 func_L39_00500C78(void *ctx, s32 dir, s32 type) {
    S_00500C78 *ctx_state = ctx;
    char *str = (char *)dir;
    char *ptr;
    char *token_start;
    char *name;
    s32 name_len;
    s32 i;
    char **names;
    s32 *values;

    if (str == 0 || func_120884(str) == 0) {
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
            func_120B70(ctx_state->names[i], name, name_len);
        }
        if (ctx_state->capacity < ctx_state->count + 1) {
            ctx_state->capacity += 10;
            names = func_L39_004BEED8(ctx_state->capacity * 4);
            values = func_L39_004BEED8(ctx_state->capacity * 4);
            if (names == 0 || values == 0) {
                func_L39_004BC6C8(0xB, 0xD5, 0x21, 0, 0);
                return 0;
            }
            func_11D380(names, ctx_state->names, (ctx_state->capacity - 10) * 4);
            func_11D380(values, ctx_state->values, (ctx_state->capacity - 10) * 4);
            if (ctx_state->names != 0) {
                func_L39_004BEF28(ctx_state->names);
            }
            if (ctx_state->values != 0) {
                func_L39_004BEF28(ctx_state->values);
            }
            ctx_state->names = names;
            ctx_state->values = values;
        }
        ctx_state->values[ctx_state->count] = type;
        ctx_state->names[ctx_state->count] = func_L39_004BEED8(name_len + 1);
        if (ctx_state->names[ctx_state->count] == 0) {
            return 0;
        }
        func_120D28(ctx_state->names[ctx_state->count], name, name_len);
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
extern void func_L39_004BC6C8(s32, s32, s32, s32, s32);
extern s32 func_120884(const char *);
extern s32 func_120048(char *, const char *, ...);
extern s32 func_126A58(const char *, void *);
__asm__(".extern D_L39_004794A0, 16");
extern char D_L39_004794A0[1];
extern char D_L39_004794A8[];
extern char D_L39_004794B8[];
typedef struct S_004DB110_00500EC8 {
    s32 unk0;
    char *buf;
} S_004DB110_00500EC8;
typedef struct L_00500EC8 {
    s32 unk0;
    s32 count;
    char **names;
    s32 *values;
    s32 capacity;
} L_00500EC8;
typedef struct T_00500EC8 {
    s32 unk0;
    s32 unk4;
} T_00500EC8;
typedef struct S_00500EC8 {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    L_00500EC8 *list;
    T_00500EC8 *unk10;
} S_00500EC8;
typedef struct A_00500EC8 {
    s32 unk0;
    void *unk4;
    char pad8[0x14];
    char unk1C[0x14];
    void *unk30;
    char pad34[0x1C];
} A_00500EC8;
typedef struct C_00500EC8 {
    s32 mode;
    void *arg;
} C_00500EC8;

extern void func_L39_004DB168(S_004DB110_00500EC8 *);
extern s32 func_L39_004DB1C0(S_004DB110_00500EC8 *, s32);
extern long func_L39_004F1800(void *);
extern s32 func_L39_00501200(S_00500EC8 *, char *, s32);
extern s32 func_L39_004BECC0(s32, s32, char *, s32);
extern s32 *func_L39_004BCDE0(s32, C_00500EC8 *);
/* get_cert_by_subject: looks up a certificate or CRL by subject name through the lookup's
   directories: for each directory it tries the hashed file names "<hash>.<n>" in turn until one
   is missing (certificate files are loaded as they are found), then searches the store for the
   subject. Parameters: self the lookup, type the object type (1 certificate, 2 CRL), name the
   subject name, ret_obj receives the found object (two words). Returns 1 when found, else 0. */
s32 func_L39_00500EC8(S_00500EC8 *self, s32 type, void *name, s32 *ret_obj) {
    A_00500EC8 stub_cert;
    char file_stat[0x70];
    C_00500EC8 wanted;
    s32 result;
    long hash;
    S_004DB110_00500EC8 *path_buf;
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
        func_L39_004BC6C8(0xB, 0xD8, 0xA5, 0, 0);
        goto end;
    }
    path_buf = (S_004DB110_00500EC8 *)func_L39_004DB110();
    if (path_buf == 0) {
        func_L39_004BC6C8(0xB, 0xD8, 0x807, 0, 0);
        goto end;
    }
    dirs = self->list;
    hash = func_L39_004F1800(name);
    for (i = 0; i < dirs->count; i++) {
        if (func_L39_004DB1C0(path_buf, func_120884(dirs->names[i]) + 0x11) == 0) {
            func_L39_004BC6C8(0xB, 0xD8, 0x21, 0, 0);
            goto end;
        }
        suffix = 0;
        for (;;) {
            func_120048(path_buf->buf, D_L39_004794A8, dirs->names[i], hash, D_L39_004794A0, suffix);
            suffix++;
            if (func_126A58(path_buf->buf, file_stat) < 0) {
                break;
            }
            if (type == 1) {
                if (func_L39_00501200(self, path_buf->buf, dirs->values[i]) == 0) {
                    break;
                }
            }
        }
        func_L39_004BECC0(5, 0xB, D_L39_004794B8, 0x135);
        found = func_L39_004BCDE0(self->unk10->unk4, &wanted);
        func_L39_004BECC0(6, 0xB, D_L39_004794B8, 0x138);
        if (found != 0) {
            result = 1;
            ret_obj[0] = found[0];
            ret_obj[1] = found[1];
            goto end;
        }
    }
end:
    if (path_buf != 0) {
        func_L39_004DB168(path_buf);
    }
    return result;
}
/* localdecomp:end func_L39_00500EC8 */
