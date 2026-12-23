#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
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

/* localdecomp:start func_0011FEB8 */
#include "cpu.h"

extern void func_0011EE50(s32);

/* Passes its fourth argument to func_0011EE50, synchronizes, enables interrupts and returns 0;
   the other arguments are unused. */
s32 func_0011FEB8(s32 arg0, s32 arg1, s32 arg2, s32 value) {
    func_0011EE50(value);
    CpuSync();
    CpuEnableInt();
    return 0;
}
/* localdecomp:end func_0011FEB8 */

/* localdecomp:start func_0011FEE0 */
extern s32 func_0011F250(s32, s32 *);
extern u8 D_152C10[];
/* Opens a debug-link socket for a protocol number with the given handler, passing opt to it.
   Returns the socket number, negative on failure. */
s32 func_0011FEE0(u16 protocol, s32 opt, s32 handler) {
    s32 params[4];
    params[0] = protocol;
    params[1] = opt;
    params[2] = handler;
    params[3] = (s32)D_152C10 | 0x20000000;
    return func_0011F250(1, params);
}
/* localdecomp:end func_0011FEE0 */

LINKER_REMNANT("asm/boot_elf/remnants", func_0011FF28);

/* localdecomp:start func_0011FF30 */
extern s32 func_0011F250(s32, s32 *);
/* Asks the debug link to send what the socket has queued to the destination node. Returns the
   call's result. */
s32 func_0011FF30(s32 socket, s8 destination) {
    s32 params[4];
    params[0] = socket;
    params[1] = destination;
    return func_0011F250(3, params);
}
/* localdecomp:end func_0011FF30 */

/* localdecomp:start func_0011FF60 */
extern s32 func_0011F250(s32, s32 *);
/* Debug-link call number 4 on a socket, probably the poll that lets a pending send make
   progress. Returns the call's result. */
s32 func_0011FF60(s32 socket) {
    s32 params[4];
    params[0] = socket;
    return func_0011F250(4, params);
}
/* localdecomp:end func_0011FF60 */

LINKER_REMNANT("asm/boot_elf/remnants", func_0011FF88);

/* localdecomp:start func_0011FF90 */
extern s32 func_0011F250(s32, s32 *);
/* Receives up to length bytes from a debug-link socket into dest, from inside the socket's
   handler. Returns the number of bytes received, negative on failure. */
s32 func_0011FF90(s32 socket, s32 dest, u16 length) {
    s32 params[4];
    params[0] = socket;
    params[1] = dest;
    params[2] = length;
    return func_0011F250(-5, params);
}
/* localdecomp:end func_0011FF90 */

/* localdecomp:start func_0011FFC8 */
extern s32 func_0011F250(s32, s32 *);
/* Sends up to length bytes from src on a debug-link socket, from inside the socket's handler.
   Returns the number of bytes sent, negative on failure. */
s32 func_0011FFC8(s32 socket, s32 src, u16 length) {
    s32 params[4];
    params[0] = socket;
    params[1] = src;
    params[2] = length;
    return func_0011F250(-6, params);
}
/* localdecomp:end func_0011FFC8 */

LINKER_REMNANT("asm/boot_elf/remnants", func_00120000);

LINKER_REMNANT("asm/boot_elf/remnants", func_00120008);

/* localdecomp:start func_00120010 */
extern s32 func_0011F250(s32, s32 *);
/* Prints a string through the debug-link kernel call. */
s32 func_00120010(s32 string) {
    s32 params[4];
    params[0] = string;
    return func_0011F250(0x10, params);
}
/* localdecomp:end func_00120010 */

LINKER_REMNANT("asm/boot_elf/nonmatchings/core", func_00120034);

/* localdecomp:start func_00120038 */
typedef struct { s32 size; s32 count; s32 read; s32 write; u8 data[0x10]; } S_120038;
extern S_120038 D_152C40;
/* Initializes the byte ring queue as empty with the given capacity and returns it. */
S_120038 *func_00120038(s32 size) {
    D_152C40.size = size;
    D_152C40.count = 0;
    D_152C40.write = (s32)D_152C40.data;
    D_152C40.read = (s32)D_152C40.data;
    return &D_152C40;
}
/* localdecomp:end func_00120038 */

/* localdecomp:start func_00120060 */
typedef struct { s32 size; s32 count; u8 *rd; u8 *wr; u8 buf[1]; } R_120060;
/* Commits one byte just stored in the ring queue: increments the count and advances the write
   pointer, wrapping at the end. */
void func_00120060(R_120060 *ring) {
    ring->count++;
    ring->wr++;
    if (ring->wr == ring->buf + ring->size) {
        ring->wr = ring->buf;
    }
}
/* localdecomp:end func_00120060 */

/* localdecomp:start func_001200A0 */
typedef struct { s32 size; s32 count; u8 *rd; u8 *wr; u8 buf[1]; } R_1200A0;
/* Removes one byte from the ring queue: decrements the count and advances the read pointer,
   wrapping at the end. */
void func_001200A0(R_1200A0 *ring) {
    ring->count--;
    ring->rd++;
    if (ring->rd == ring->buf + ring->size) {
        ring->rd = ring->buf;
    }
}
/* localdecomp:end func_001200A0 */
