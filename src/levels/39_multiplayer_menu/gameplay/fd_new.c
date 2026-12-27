#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "structs/gameplay_types.h"

/* declared by functions of L39_005000E0.c, which this file was cut from */
extern s32 mp_strlen(void *);

/* localdecomp:start func_L39_005004F8 */
typedef struct S_005004F8 {
    s32 pad0[3];
    s32 unk_0C;
    s32 pad10;
    s32 unk_14;
    s32 pad18;
    s32 unk_1C;
    s32 unk_20;
} S_005004F8;

/*
 * Creates the state of a file descriptor BIO: clears init, the descriptor and the flags. Returns
 * 1. Parameter p is the BIO.
 */
s32 fd_new(S_005004F8 *bio) {
    bio->unk_0C = 0;
    bio->unk_1C = 0;
    bio->unk_20 = 0;
    bio->unk_14 = 0;
    return 1;
}
/* localdecomp:end func_L39_005004F8 */

/* localdecomp:start func_L39_00500510 */
extern s32 sce_close(s32);

typedef struct FdBio {
    s32 pad0[3];
    s32 unk_0C;
    s32 unk_10;
    s32 unk_14;
    s32 pad18;
    s32 descriptor;
} FdBio;

/*
 * Frees a file descriptor BIO: closes the descriptor when the BIO owns it (close flag), clears the
 * init flag. Returns 1, or 0 for a null BIO. Parameter p is the BIO.
 */
s32 fd_free(FdBio *bio) {
    if (bio == 0) {
        return 0;
    }
    if (bio->unk_10 == 0) {
        return 1;
    }
    if (bio->unk_0C == 0) {
        bio->unk_14 = 0;
    } else {
        sce_close(bio->descriptor);
        bio->unk_14 = 0;
    }
    bio->unk_0C = 0;
    return 1;
}
/* localdecomp:end func_L39_00500510 */

/* localdecomp:start func_L39_00500568 */
s32 *libc_context_slot(void);
s32 sce_read(s32, void *, s32);
void bio_reset_retry_flags(void *);
void bio_mark_read_retry(void *);
s32 bio_fd_should_retry(s32);

/*
 * Reads up to arg2 bytes from the descriptor into arg1. Returns the byte count; on error or end of
 * file it sets the retry flags according to the error. Parameters: arg0 the BIO, arg1 the buffer,
 * arg2 the size.
 */
s32 fd_read(FdNewType1 *bio, void *out, s32 outl) {
    s32 r = 0;

    if (out != 0) {
        *libc_context_slot() = 0;
        r = sce_read(bio->descriptor, out, outl);
        bio_reset_retry_flags(bio);
        if (r <= 0 && bio_fd_should_retry(r) != 0) {
            bio_mark_read_retry(bio);
        }
    }
    return r;
}
/* localdecomp:end func_L39_00500568 */

/* localdecomp:start func_L39_00500600 */
s32 *libc_context_slot(void);
s32 sce_write(s32, void *, s32);
void bio_reset_retry_flags(void *);
void bio_mark_write_retry(void *);
s32 bio_fd_should_retry(s32);

/*
 * Writes arg2 bytes of arg1 to the descriptor. Returns the byte count; on error it sets the retry
 * flags according to the error. Parameters: arg0 the BIO, arg1 the data, arg2 the size.
 */
s32 fd_write(FdNewType1 *bio, void *in, s32 inl) {
    s32 r;

    *libc_context_slot() = 0;
    r = sce_write(bio->descriptor, in, inl);
    bio_reset_retry_flags(bio);
    if (r <= 0 && bio_fd_should_retry(r) != 0) {
        bio_mark_write_retry(bio);
    }
    return r;
}
/* localdecomp:end func_L39_00500600 */

/* localdecomp:start func_L39_00500680 */
typedef struct FdOpenRequest {
    char *name;
    char *desc;
    s32 flags;
} FdOpenRequest;

s32 sce_lseek(s32, s32, s32);
s32 sce_open(char *, s32);
void ERR_put_error(s32, s32, s32, s32, s32);
extern char fd_mode_create_rdwr_text[] __attribute__((aligned(8)));
extern char fd_mode_create_wronly_text[] __attribute__((aligned(8)));
extern char fd_mode_rdwr_text[] __attribute__((aligned(8)));
extern char fd_mode_wronly_text[] __attribute__((aligned(8)));
extern char fd_mode_create_trunc_wronly_text[] __attribute__((aligned(8)));
extern char fd_mode_rdonly_text[] __attribute__((aligned(8)));

/*
 * Control call of the file descriptor BIO: seek (1, 128), tell (3, 133), open a file by name with
 * a mode chosen from the read/write/append flags (108, 136), set and get the descriptor (104,
 * 105), get and set the close flag (8, 9), flush (11, 12). Parameters: arg0 the BIO, cmd the
 * command, arg the number argument, arg3 the pointer argument. Returns the command result.
 */
s32 fd_ctrl(void *bio, s32 cmd, s64 num, s32 *ptr) {
    s32 *b = bio;
    s32 ret = 1;
    s32 fd;
    s32 flags;
    char buf[64] __attribute__((aligned(8)));
    FdOpenRequest open;

    switch (cmd) {
    case 1:
        num = 0;
    case 128:
        if (sce_lseek(b[7], num, 0) != num) {
            ret = -1;
        }
        break;
    case 3:
    case 133:
        ret = sce_lseek(b[7], 0, 1);
        break;
    case 108:
        if (num & 8) {
            if (num & 2) {
                flags = 0x203;
                __builtin_memcpy(buf, fd_mode_create_rdwr_text, 21);
            } else {
                flags = 0x202;
                __builtin_memcpy(buf, fd_mode_create_wronly_text, 23);
            }
        } else if ((num & 6) == 6) {
            flags = 3;
            __builtin_memcpy(buf, fd_mode_rdwr_text, 9);
        } else if (num & 4) {
            __builtin_memcpy(buf, fd_mode_wronly_text, 11);
            flags = 0x602;
            __builtin_memcpy(buf, fd_mode_create_trunc_wronly_text, 35);
        } else if (!(num & 2)) {
            ERR_put_error(0x20, 0x6E, 0x64, 0, 0);
            ret = 0;
            break;
        } else {
            flags = 1;
            __builtin_memcpy(buf, fd_mode_rdonly_text, 11);
        }
        open.flags = flags;
        open.name = (char *)ptr;
        open.desc = buf;
        goto do_open;
    case 104:
        fd_free((FdBio *)b);
        b[7] = *ptr;
        b[4] = (num & 1) ? 1 : 0;
        b[3] = 1;
        break;
    case 105:
        if (b[3] == 0) {
            ret = -1;
        } else {
            if (ptr != 0) {
                *ptr = b[7];
            }
            ret = b[7];
        }
        break;
    case 136:
        open.name = ((FdOpenRequest *)ptr)->name;
        open.desc = ((FdOpenRequest *)ptr)->desc;
    do_open:
        fd_free((FdBio *)b);
        b[7] = *ptr;
        b[4] = (num & 1) ? 1 : 0;
        fd = sce_open(open.name, open.flags);
        if (fd < 0) {
            ret = 0;
            break;
        }
        b[7] = fd;
        b[3] = 1;
        break;
    case 8:
        ret = b[4];
        break;
    case 9:
        b[4] = (num & 1) ? 1 : 0;
        break;
    case 11:
    case 12:
        ret = 1;
        break;
    case 2:
    case 106:
        break;
    case 4:
    case 5:
    case 6:
    case 7:
    default:
        ret = 0;
        break;
    }
    return ret;
}
/* localdecomp:end func_L39_00500680 */

/* localdecomp:start func_L39_00500948 */
/*
 * Writes a C string to the descriptor BIO (fd_write with the string length). Parameters: a0 the
 * BIO, a1 the string. Uses the file's declarations of `mp_strlen` and `fd_write`.
 */
s32 fd_puts(void *bio, u8 *str) {
    return fd_write(bio, str, mp_strlen(str));
}
/* localdecomp:end func_L39_00500948 */

/* localdecomp:start func_L39_00500990 */
s32 sce_lseek(s32, s32, s32);
s32 mp_strcspn(char *, char *);
extern char fd_gets_newline[];

typedef struct {
    /* 0x00 */ u8 pad_00[0x1C];
    /* 0x1C */ s32 descriptor;
} FdNewBio;


/*
 * Reads a line from the descriptor: reads up to size - 1 bytes, cuts the buffer after the first
 * newline and seeks the descriptor back to just past that line. Parameters: arg0 the BIO, buf the
 * buffer, size its size. Returns the line length, or 0.
 */
s32 fd_gets(FdNewBio *bio, char *buf, s32 size) {
    s32 len;
    s32 pos;
    s32 n;

    len = 0;
    buf[0] = 0;
    if (size <= 0) {
        return 0;
    }
    pos = sce_lseek(bio->descriptor, 0, 1);
    if (pos == -1) {
        return 0;
    }
    if (sce_read(bio->descriptor, buf, size - 1) <= 0) {
        return 0;
    }
    n = mp_strcspn(buf, fd_gets_newline);
    if (buf[n] == '\n') {
        n++;
    }
    buf[n] = 0;
    if (buf[0] != 0) {
        len = mp_strlen(buf);
    }
    if (sce_lseek(bio->descriptor, pos + n, 0) == -1) {
        len = 0;
    }
    return len;
}
/* localdecomp:end func_L39_00500990 */
