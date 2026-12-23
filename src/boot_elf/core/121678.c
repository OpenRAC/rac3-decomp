#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
typedef s32 (*Out_00120730)(s32, s32 *, s32);
extern s32 func_001216C8(Out_00120730, s32, s32 *, char *, ...);
/* --- end of declarations from other files --- */

/* declarations of 11FA10.c's earlier functions (tools/port_from_us.py) */
typedef struct {
    u8 type;
    u8 id;
} Ent_11FA10;
typedef struct {
    s32 x0;
    s32 x4;
    Ent_11FA10 ent[0x200];
} Q_11FA10;
extern s32 D_152800;
extern char D_00150788[];
extern s32 func_0011EE60_0011FA10(s32);
extern void func_0011ED50(s32);
extern void func_0011ECD0(s32);
extern void func_0011ED90(s32);
extern void func_001217E0(const char *, ...);
typedef struct {
    int status;
    void *entry;
    void *stack;
    int stackSize;
    void *gpReg;
    int initPriority;
    int currentPriority;
    u32 attr;
    u32 option;
    u8 pad24[0x30 - 0x24];
} ThreadParam_11FAE8;
typedef struct {
    int count;
    int max_count;
    int init_count;
    int wait_threads;
    u32 attr;
    u32 option;
} SemaParam_11FAE8;
extern int D_0013DBF0;
extern int D_152800;
extern int D_152808[];
extern u8 D_152400[];
extern u8 D_1DC8B0[];
extern char D_001507B0[];
extern int func_0011EE20();
extern int func_0011EE30();
extern int func_0011EC20();
extern int func_0011FD40();
extern int func_0011ED10();
extern int func_0011ECB0();
extern void func_0011FA10();
typedef struct {
    s32 status;
    void *entry;
    u8 *stack;
    s32 stackSize;
    s32 pad[8];
} ThreadInfo_11FD40;
extern s32 func_0011F860(void);
extern s32 func_00124920(void);
extern s32 func_00124970(void);
extern s32 func_0011ED20(s32, ThreadInfo_11FD40 *);
extern s32 func_0011EC40(s32, s32);
extern s32 func_0011F250(s32, s32 *);
extern u8 D_152C10[];
extern s32 func_0011F250(s32, s32 *);
extern s32 func_0011F250(s32, s32 *);
extern s32 func_0011F250(s32, s32 *);
extern s32 func_0011F250(s32, s32 *);
extern s32 func_0011F250(s32, s32 *);
typedef struct { s32 x0; s32 x4; s32 x8; s32 xC; u8 x10[0x10]; } S_120038;
extern S_120038 D_152C40;
typedef struct { s32 size; s32 count; u8 *rd; u8 *wr; u8 buf[1]; } R_120060;
typedef struct { s32 size; s32 count; u8 *rd; u8 *wr; u8 buf[1]; } R_1200A0;
typedef struct {
    s32 fd;
    volatile s32 count;
    volatile u32 len;
    volatile s32 xC;
    u8 *ptr;
    u8 *buf;
    R_120060 *ring;
} S_1200E0;
extern char D_001507E0[];
extern char D_00150808[];
extern char D_00150820[];
extern char D_00150838[];
extern void func_00120060_001200E0();
extern void func_001217E0(const char *, ...);
typedef struct {
    s32 sock;
    volatile s32 len;
    s32 pad8;
    volatile s32 busy;
    s8 *pkt;
} St_120278;
extern volatile St_120278 D_152D50;
extern u8 D_152D80[];
extern s32 func_00124920(void);
extern s32 func_00124970(void);
extern s32 func_0011FF30(s32, s8);
extern s32 func_0011FF60(s32);
typedef struct {
    int f0;
    volatile int f4;
    u8 *f8;
} Ring_1203F0;
typedef struct {
    u8 pad0[0x18];
    Ring_1203F0 *f18;
} Sio_1203F0;
extern Sio_1203F0 D_152D50_001203F0;
extern void func_001200A0();
extern int D_0013DBF4;
extern char D_153000[];
extern s32 func_00120010();

/* localdecomp:start func_00121678 */
extern void func_001205B8(s32);
/* Character output callback for the formatter: sends c through func_001205B8 (the DECI2 putchar)
   unless it is 0. Always returns 1; the first two arguments are unused. */
s32 func_00121678(s32 cursor, s32 remaining, s32 ch) {
    if (ch != 0) {
        func_001205B8(ch);
    }
    return 1;
}
/* localdecomp:end func_00121678 */

/* localdecomp:start func_001216A0 */
extern void func_00120668(s32);
/* Character output callback for the formatter: sends c through func_00120668 (the serial
   putchar) unless it is 0. Always returns 1; the first two arguments are unused. */
s32 func_001216A0(s32 cursor, s32 remaining, s32 ch) {
    if (ch != 0) {
        func_00120668(ch);
    }
    return 1;
}
/* localdecomp:end func_001216A0 */

/* localdecomp:start func_001216C8 */
typedef char *va_list_1216C8;
/* Runs the formatter with the trailing arguments, sending characters to out with context ctx and
   a limit of *remaining. Subtracts the number of characters produced from *remaining and returns
   that number. */
s32 func_001216C8(Out_00120730 out, s32 ctx, s32 *remaining, char *fmt, ...) {
    extern s32 func_00120908();
    va_list_1216C8 ap;
    s32 written;
    ap = (char *)__builtin_next_arg(fmt)
         - (__builtin_args_info(2) >= 8 ? 0 : (8 - __builtin_args_info(2)) * 8);
    written = func_00120908(out, ctx, *remaining, fmt, ap);
    *remaining -= written;
    return written;
}
/* localdecomp:end func_001216C8 */
