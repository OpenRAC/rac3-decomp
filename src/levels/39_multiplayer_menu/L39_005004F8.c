#include "common.h"

/* declared by functions of L39_005000E0.c, which this file was cut from */
extern s32 func_00120884(void *);
typedef struct Type1 {
    char _p0[0xC];
    s32 fC;
    char _p10[0x1C - 0x10];
    s32 f1C;
    s32 f20;
} Type1;

/* localdecomp:start func_L39_005004F8 */
typedef struct S_005004F8 {
    s32 pad0[3];
    s32 f0C;
    s32 pad10;
    s32 f14;
    s32 pad18;
    s32 f1C;
    s32 f20;
} S_005004F8;

/* fd_new: Creates the state of a file descriptor BIO: clears init, the descriptor and the flags. Returns 1.
 * Parameter p is the BIO. */
s32 func_L39_005004F8(S_005004F8 *bio) {
    bio->f0C = 0;
    bio->f1C = 0;
    bio->f20 = 0;
    bio->f14 = 0;
    return 1;
}
/* localdecomp:end func_L39_005004F8 */

/* localdecomp:start func_L39_00500510 */
extern s32 func_0012ACC8(s32);

typedef struct S_00500510 {
    s32 pad0[3];
    s32 f0C;
    s32 f10;
    s32 f14;
    s32 pad18;
    s32 f1C;
} S_00500510;

/* fd_free: Frees a file descriptor BIO: closes the descriptor when the BIO owns it (close flag at +0x10), clears the init flag. Returns 1, or 0 for a null BIO.
 * Parameter p is the BIO. */
s32 func_L39_00500510(S_00500510 *bio) {
    if (bio == 0) {
        return 0;
    }
    if (bio->f10 == 0) {
        return 1;
    }
    if (bio->f0C == 0) {
        bio->f14 = 0;
    } else {
        func_0012ACC8(bio->f1C);
        bio->f14 = 0;
    }
    bio->f0C = 0;
    return 1;
}
/* localdecomp:end func_L39_00500510 */

/* localdecomp:start func_L39_00500568 */
s32 *func_0011A6E0(void);
s32 func_0012B080(s32, void *, s32);
void func_L39_004BB428(void *);
void func_L39_004BB400(void *);
s32 func_L39_00505BC8(s32);

/* fd_read: Reads up to arg2 bytes from the descriptor into arg1. Returns the byte count; on error or end of file it sets the retry flags according to the error.
 * Parameters: arg0 the BIO, arg1 the buffer, arg2 the size. */
s32 func_L39_00500568(Type1 *bio, void *out, s32 outl) {
    s32 r = 0;

    if (out != 0) {
        *func_0011A6E0() = 0;
        r = func_0012B080(bio->f1C, out, outl);
        func_L39_004BB428(bio);
        if (r <= 0 && func_L39_00505BC8(r) != 0) {
            func_L39_004BB400(bio);
        }
    }
    return r;
}
/* localdecomp:end func_L39_00500568 */

/* localdecomp:start func_L39_00500600 */
s32 *func_0011A6E0(void);
s32 func_0012B2F0(s32, void *, s32);
void func_L39_004BB428(void *);
void func_L39_004BB410(void *);
s32 func_L39_00505BC8(s32);

/* fd_write: Writes arg2 bytes of arg1 to the descriptor. Returns the byte count; on error it sets the retry flags according to the error.
 * Parameters: arg0 the BIO, arg1 the data, arg2 the size. */
s32 func_L39_00500600(Type1 *bio, void *in, s32 inl) {
    s32 r;

    *func_0011A6E0() = 0;
    r = func_0012B2F0(bio->f1C, in, inl);
    func_L39_004BB428(bio);
    if (r <= 0 && func_L39_00505BC8(r) != 0) {
        func_L39_004BB410(bio);
    }
    return r;
}
/* localdecomp:end func_L39_00500600 */

/* localdecomp:start func_L39_00500680 */
typedef struct S_00500680 {
    char *name;
    char *desc;
    s32 flags;
} S_00500680;

s32 func_0012AE40(s32, s32, s32);
s32 func_0012AA38(char *, s32);
void func_L39_004BC6C8(s32, s32, s32, s32, s32);
extern char D_L39_004791C0[] __attribute__((aligned(8)));
extern char D_L39_004791D8[] __attribute__((aligned(8)));
extern char D_L39_004791F0[] __attribute__((aligned(8)));
extern char D_L39_00479200[] __attribute__((aligned(8)));
extern char D_L39_00479210[] __attribute__((aligned(8)));
extern char D_L39_00479238[] __attribute__((aligned(8)));

/* fd_ctrl: Control call of the file descriptor BIO: seek (1, 128), tell (3, 133), open a file by name with a mode chosen from the read/write/append flags (108, 136), set and get the descriptor (104, 105), get and set the close flag (8, 9), flush (11, 12).
 * Parameters: arg0 the BIO, cmd the command, arg the number argument, arg3 the pointer argument. Returns the command result. */
s32 func_L39_00500680(void *bio, s32 cmd, s64 num, s32 *ptr) {
    s32 *b = bio;
    s32 ret = 1;
    s32 fd;
    s32 flags;
    char buf[64] __attribute__((aligned(8)));
    S_00500680 open;

    switch (cmd) {
    case 1:
        num = 0;
    case 128:
        if (func_0012AE40(b[7], num, 0) != num) {
            ret = -1;
        }
        break;
    case 3:
    case 133:
        ret = func_0012AE40(b[7], 0, 1);
        break;
    case 108:
        if (num & 8) {
            if (num & 2) {
                flags = 0x203;
                __builtin_memcpy(buf, D_L39_004791C0, 21);
            } else {
                flags = 0x202;
                __builtin_memcpy(buf, D_L39_004791D8, 23);
            }
        } else if ((num & 6) == 6) {
            flags = 3;
            __builtin_memcpy(buf, D_L39_004791F0, 9);
        } else if (num & 4) {
            __builtin_memcpy(buf, D_L39_00479200, 11);
            flags = 0x602;
            __builtin_memcpy(buf, D_L39_00479210, 35);
        } else if (!(num & 2)) {
            func_L39_004BC6C8(0x20, 0x6E, 0x64, 0, 0);
            ret = 0;
            break;
        } else {
            flags = 1;
            __builtin_memcpy(buf, D_L39_00479238, 11);
        }
        open.flags = flags;
        open.name = (char *)ptr;
        open.desc = buf;
        goto do_open;
    case 104:
        func_L39_00500510((S_00500510 *)b);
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
        open.name = ((S_00500680 *)ptr)->name;
        open.desc = ((S_00500680 *)ptr)->desc;
    do_open:
        func_L39_00500510((S_00500510 *)b);
        b[7] = *ptr;
        b[4] = (num & 1) ? 1 : 0;
        fd = func_0012AA38(open.name, open.flags);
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
/* Uses the file's declarations of func_00120884 and func_L39_00500600. */
/* fd_puts: Writes a C string to the descriptor BIO (fd_write with the string length).
 * Parameters: a0 the BIO, a1 the string. */
s32 func_L39_00500948(void *bio, u8 *str) {
    return func_L39_00500600(bio, str, func_00120884(str));
}
/* localdecomp:end func_L39_00500948 */

/* localdecomp:start func_L39_00500990 */
s32 func_0012AE40(s32, s32, s32);
s32 func_00120808(char *, char *);
extern char D_00479470[];

/* fd_gets: Reads a line from the descriptor: reads up to size - 1 bytes, cuts the buffer after the first newline and seeks the descriptor back to just past that line.
 * Parameters: arg0 the BIO, buf the buffer, size its size. Returns the line length, or 0. */
s32 func_L39_00500990(void *bio, char *buf, s32 size) {
    s32 len;
    s32 pos;
    s32 n;

    len = 0;
    buf[0] = 0;
    if (size <= 0) {
        return 0;
    }
    pos = func_0012AE40(*(s32 *)((u8 *)bio + 0x1C), 0, 1);
    if (pos == -1) {
        return 0;
    }
    if (func_0012B080(*(s32 *)((u8 *)bio + 0x1C), buf, size - 1) <= 0) {
        return 0;
    }
    n = func_00120808(buf, D_00479470);
    if (buf[n] == '\n') {
        n++;
    }
    buf[n] = 0;
    if (buf[0] != 0) {
        len = func_00120884(buf);
    }
    if (func_0012AE40(*(s32 *)((u8 *)bio + 0x1C), pos + n, 0) == -1) {
        len = 0;
    }
    return len;
}
/* localdecomp:end func_L39_00500990 */
