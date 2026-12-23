#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_005000E0 */
typedef struct Type1 {
    char _p0[0xC];
    s32 fC;
    char _p10[0x1C - 0x10];
    s32 f1C;
    s32 f20;
} Type1;

/* from rac4-decomp's func_L00_0053BEF0, renamed */
/* file_new: Creates the state of a file BIO: clears the init flag, the file pointer and the flags. Returns 1.
 * Parameter arg0 is the BIO. */
s32 file_new(Type1 *bio) {
    bio->fC = 0;
    bio->f1C = 0;
    bio->f20 = 0;
    return 1;
}
/* localdecomp:end func_L39_005000E0 */

/* localdecomp:start func_L39_005000F8 */
extern s32 mp_fclose(s32);

typedef struct S_005000F8 {
    s32 pad0[3];
    s32 f0C;
    s32 f10;
    s32 pad14[2];
    s32 f1C;
    s32 f20;
} S_005000F8;

/* file_free: Frees a file BIO: when it owns an open file (close flag at +0x10) it closes it, then clears the init flag. Returns 1, or 0 for a null BIO.
 * Parameter p is the BIO. */
s32 file_free(S_005000F8 *bio) {
    if (bio == 0) {
        return 0;
    }
    if (bio->f10 == 0) {
        return 1;
    }
    if (bio->f0C != 0) {
        if (bio->f20 != 0) {
            mp_fclose(bio->f20);
            bio->f20 = 0;
        }
    }
    bio->f0C = 0;
    return 1;
}
/* localdecomp:end func_L39_005000F8 */

/* localdecomp:start func_L39_00500158 */
s32 mp_fread(s32, s32, s32, s32);
/* file_read: Reads up to arg2 bytes from the BIO file into arg1 with fread. Returns the byte count, or 0 when the BIO is not open or has no buffer.
 * Parameters: arg0 the BIO, arg1 the buffer, arg2 the size. */
s32 file_read(void *bio, s32 out, s32 outl) {
    s32 ret;

    ret = 0;
    if ((*(s32 *)((u8 *)bio + 0xC)) != 0) {
        if (out != 0) {
            ret = mp_fread(out, 1, outl, (*(s32 *)((u8 *)bio + 0x20)));
        }
    }
    return ret;
}
/* localdecomp:end func_L39_00500158 */

/* localdecomp:start func_L39_00500198 */
extern s32 mp_fwrite(void *, void *, s32, s32);

/* file_write: Writes arg2 bytes of arg1 to the BIO file with fwrite. Returns the byte count on success, else 0.
 * Parameters: arg0 the BIO, arg1 the data, arg2 the size (the count is passed in arg2 as an address-sized value). */
s32 file_write(void *bio, void *in, void *inl) {
    s32 ret;

    ret = 0;
    if ((*(s32 *)((u8 *)bio + 0xC)) != 0) {
        if (in != 0) {
            if (mp_fwrite(in, inl, 1, (*(s32 *)((u8 *)bio + 0x20))) != 0) {
                ret = (s32)inl;
            }
        }
    }
    return ret;
}
/* localdecomp:end func_L39_00500198 */

/* localdecomp:start func_L39_005001E8 */
/* OpenSSL BIO file_ctrl (crypto/bio/bss_file.c): seek, eof, tell, set/get file pointer, set filename
   (the fopen mode chain), get/set close, flush. */
extern s32 mp_fseek(s32, long, s32);
extern s32 mp_ftell(s32);
extern s32 mp_fopen(s32, s32);
extern s32 mp_fflush(s32);
extern s32 *libc_context_slot(void);
extern void ERR_put_error(s32, s32, s32, s32, s32);
extern void ERR_add_error_data(s32, void *, s32, void *, s32, void *);

typedef struct FopenMode {
    u16 h;
    u8 b;
} FopenMode;

extern FopenMode bio_file_mode_append_read[];
extern u16 bio_file_mode_append[];
extern FopenMode bio_file_mode_read_write[];
extern u16 bio_file_mode_write[];
extern u16 bio_file_mode_read[];
extern u8 bio_file_fopen_error_prefix[];
extern u8 bio_file_fopen_error_separator[];
extern u8 bio_file_fopen_error_suffix[];

typedef struct FileBio {
    s32 pad0[3];
    s32 f0C;
    s32 f10;
    s32 pad14[2];
    s32 f1C;
    s32 f20;
} FileBio;

/* file_ctrl: Control call of the stdio file BIO: seek (1, 128), end-of-file test (2), tell (3, 133), set the file pointer (106), open a file by name with a mode chosen from the read/write/append flags (108, 136), get the pointer (107), get and set the close flag (8, 9), flush (11), and 12 (always 1).
 * Parameters: s the BIO, cmd the command, flags the number argument, ptr the pointer argument. Returns the command result, 0 for unknown commands. */
s32 file_ctrl(FileBio *bio, s32 cmd, long num, s32 *ptr_arg) {
    s32 ret;
    s32 h;
    s32 v;
    FopenMode mode;
    s32 args[2];

    ret = 1;
    h = bio->f20;
    switch (cmd) {
    case 1:
    case 128:
        v = mp_fseek(h, num, 0);
        if (v != 0) {
            ret = -1;
        }
        break;
    case 2:
        {
            unsigned long fl = *(u16 *)(h + 0xC);
            ret = (fl & 0x20) >> 5;
        }
        break;
    case 3:
    case 133:
        ret = mp_ftell(h);
        break;
    case 106:
        file_free((S_005000F8 *)bio);
        bio->f10 = num & 1 ? 1 : 0;
        bio->f20 = (s32)ptr_arg;
        bio->f0C = 1;
        break;
    case 108:
        if (num & 8) {
            if (num & 2) {
                mode.h = bio_file_mode_append_read[0].h;
                mode.b = bio_file_mode_append_read[0].b;
            } else {
                mode.h = bio_file_mode_append[0];
            }
        } else if ((num & 2) && (num & 4)) {
            mode.h = bio_file_mode_read_write[0].h;
            mode.b = bio_file_mode_read_write[0].b;
        } else if (num & 4) {
            mode.h = bio_file_mode_write[0];
        } else if (num & 2) {
            mode.h = bio_file_mode_read[0];
        } else {
            ERR_put_error(0x20, 0x6E, 0x64, 0, 0);
            ret = 0;
            break;
        }
        args[0] = (s32)ptr_arg;
        args[1] = (s32)&mode;
        if (0) {
    case 136:
            args[0] = ptr_arg[0];
            args[1] = ptr_arg[1];
        }
        file_free((S_005000F8 *)bio);
        bio->f10 = num & 1 ? 1 : 0;
        h = mp_fopen(args[0], args[1]);
        if (h == 0) {
            ret = 0;
            ERR_put_error(2, 1, *libc_context_slot(), 0, 0);
            ERR_add_error_data(5, bio_file_fopen_error_prefix, args[0], bio_file_fopen_error_separator, args[1], bio_file_fopen_error_suffix);
            ERR_put_error(0x20, 0x6E, 0x802, 0, 0);
            break;
        }
        bio->f20 = h;
        bio->f0C = 1;
        break;
    case 107:
        if (ptr_arg != 0) {
            *ptr_arg = h;
        }
        break;
    case 8:
        ret = bio->f10;
        break;
    case 9:
        bio->f10 = num & 1 ? 1 : 0;
        break;
    case 11:
        v = mp_fflush(bio->f20);
        if (v != 0) {
            ret = -1;
        }
        break;
    case 12:
        ret = 1;
        break;
    case 4:
    default:
        ret = 0;
        break;
    }
    return ret;
}
/* localdecomp:end func_L39_005001E8 */

/* localdecomp:start func_L39_00500450 */
extern s32 mp_fgets(void *, s32, s32);
extern s32 mp_strlen(void *);

typedef struct S_00500450 {
    s32 pad0[8];
    s32 f20;
} S_00500450;

/* file_gets: Reads one line (at most a2 - 1 bytes) from the BIO file into a1 with fgets, and returns its length (0 when nothing was read).
 * Parameters: a0 the BIO, a1 the buffer, a2 the size. */
s32 file_gets(S_00500450 *bio, s8 *buf, s32 size) {
    s32 ret = 0;

    *buf = 0;
    mp_fgets(buf, size, bio->f20);
    if (*buf != 0) {
        ret = mp_strlen(buf);
    }
    return ret;
}
/* localdecomp:end func_L39_00500450 */

/* localdecomp:start func_L39_005004B0 */
/* from rac2-decomp's func_L00_00323F28 */
/* Uses the file's declarations of `mp_strlen` and `file_write`. */
/* file_puts: Writes a C string to the BIO file (file_write with the string length).
 * Parameters: a0 the BIO, a1 the string. */
s32 file_puts(void *bio, u8 *str) {
    return file_write(bio, str, (void *)mp_strlen(str));
}
/* localdecomp:end func_L39_005004B0 */
