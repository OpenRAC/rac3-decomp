#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
extern s32 func_003B2C68(void *);
extern void func_003B2BF8();
extern s32 func_003B2C50();
extern s32 func_003B2A00();
extern s32 func_003B2A30();
extern s32 func_003B2A58();
extern s32 func_003B2A80();
extern s32 func_003B2AC8();
extern void func_003B2C58();
extern s32 func_003B2CF0();
extern void func_003B2C80();
/* --- end of declarations from other files --- */

/* localdecomp:start func_003B2A00 */
extern void func_003AFD88(void);
extern s32 func_003B19A0(u8 *);
extern u8 *D_001DA0B4[];
/* MPEG decoder callback for running out of data: yields to the other threads and feeds more of
   the input ring to the DMA. Returns 1. */
s32 func_003B2A00(void) {
    func_003AFD88();
    func_003B19A0(D_001DA0B4[0] + 0x48);
    return 1;
}
/* localdecomp:end func_003B2A00 */

/* localdecomp:start func_003B2A30 */
extern s32 func_003B1B88(void *);
extern u8 *D_001DA0B4[];

/* MPEG decoder callback that stops the input DMA. Returns 1. */
s32 func_003B2A30(void) {
    func_003B1B88(D_001DA0B4[0] + 0x48);
    return 1;
}
/* localdecomp:end func_003B2A30 */

/* localdecomp:start func_003B2A58 */
extern s32 func_003B1C98(void *);
extern u8 *D_001DA0B4[];

/* MPEG decoder callback that restarts the input DMA. Returns 1. */
s32 func_003B2A58(void) {
    func_003B1C98(D_001DA0B4[0] + 0x48);
    return 1;
}
/* localdecomp:end func_003B2A58 */

/* localdecomp:start func_003B2A80 */
typedef struct { unsigned long a, b, c; } Q_3AD4D8;
extern u8 *D_001DA0B4[];
extern s32 func_003B22E0(u8 *, Q_3AD4D8 *);
/* MPEG decoder time stamp callback: stores the current picture's PTS and DTS in the request.
   Returns 1. */
s32 func_003B2A80(s32 unused, u8 *request) {
    Q_3AD4D8 stamp;
    func_003B22E0(D_001DA0B4[0] + 0x48, &stamp);
    *(unsigned long *)(request + 8) = stamp.a;
    *(unsigned long *)(request + 0x10) = stamp.b;
    return 1;
}
/* localdecomp:end func_003B2A80 */

/* localdecomp:start func_003B2AC8 */
extern void func_11A0B0();
/* A second copy of func_003B11D8: copies two source spans into two destination spans and returns
   the number of bytes copied, or 0 if they do not fit. */
s32 func_003B2AC8(u8 *dst1, s32 dst1_size, u8 *dst2, s32 dst2_size, u8 *src1, s32 len1, u8 *src2, s32 len2) {
    s32 first_room;
    if (dst1_size + dst2_size < len1 + len2) return 0;
    if (len1 >= dst1_size) {
        first_room = dst1_size - len1;
        func_11A0B0(dst1, src1, dst1_size);
        func_11A0B0(dst2, src1 + dst1_size, len1 - dst1_size);
        func_11A0B0(dst2 + len1 - dst1_size, src2, len2);
    } else {
        first_room = dst1_size - len1;
        if (len2 >= first_room) {
            func_11A0B0(dst1, src1, len1);
            func_11A0B0(dst1 + len1, src2, first_room);
            func_11A0B0(dst2, src2 + dst1_size - len1, len2 - first_room);
        } else {
            func_11A0B0(dst1, src1, len1);
            func_11A0B0(dst1 + len1, src2, len2);
        }
    }
    return len1 + len2;
}
/* localdecomp:end func_003B2AC8 */

typedef struct {
    s32 frames;
    u8 *tags;
    s32 write_index;
    s32 count;
    s32 capacity;
} Queue_003AD650;
/* localdecomp:start func_003B2BF8 */
/* Sets up the decoded frame queue over the given frame and tag buffers, marking every tag empty
   and numbering it. */
void func_003B2BF8(volatile Queue_003AD650 *vo_buf, s32 frames, u8 *tags, s32 frame_count) {
    s32 index = 0;
    vo_buf->count = 0;
    vo_buf->frames = frames;
    do { vo_buf->tags = tags; vo_buf->capacity = frame_count; } while (0);
    vo_buf->write_index = 0;
    if (frame_count > 0) {
        do {
            *(s32 *)(index * 0x27E40 + (s32)vo_buf->tags) = 0;
            *(s32 *)(index * 0x27E40 + (s32)vo_buf->tags + 4) = index;
            index++;
        } while (index < frame_count);
    }
}
/* localdecomp:end func_003B2BF8 */

/* localdecomp:start func_003B2C50 */
/* Releases the decoded frame queue; there is nothing to do. */
s32 func_003B2C50(void) {
}
/* localdecomp:end func_003B2C50 */

/* localdecomp:start func_003B2C58 */
/* Empties the decoded frame queue. */
void func_003B2C58(void *vo_buf) {
    *(volatile s32 *)((u8 *)vo_buf + 0xC) = 0;
    *(volatile s32 *)((u8 *)vo_buf + 0x8) = 0;
}
/* localdecomp:end func_003B2C58 */

/* localdecomp:start func_003B2C68 */
/* Returns whether the decoded frame queue is full. */
s32 func_003B2C68(void *vo_buf) {
    return *(s32 *)((u8 *)vo_buf + 0xc) == *(s32 *)((u8 *)vo_buf + 0x10);
}
/* localdecomp:end func_003B2C68 */

/* localdecomp:start func_003B2C80 */
typedef struct { s32 x0; s32 x4; volatile s32 x8; volatile s32 xC; s32 x10; } S_3AD6D8;
void func_124920(void);
void func_124970(void);
/* Marks the frame just decoded as ready (tag status 2) and adds it to the queue, with interrupts
   disabled. */
void func_003B2C80(S_3AD6D8 *vo_buf) {
    func_124920();
    *(s32 *)(vo_buf->x8 * 0x27E40 + vo_buf->x4) = 2;
    vo_buf->xC++;
    vo_buf->x8 = (vo_buf->x8 + 1) % vo_buf->x10;
    func_124970();
}
/* localdecomp:end func_003B2C80 */

/* localdecomp:start func_003B2CF0 */
/* Returns the frame buffer to decode into next, or 0 if the queue is full. */
s32 func_003B2CF0(s32 *vo_buf) {
    if (func_003B2C68(vo_buf)) return 0;
    return vo_buf[0] + vo_buf[2] * 0xD0000;
}
/* localdecomp:end func_003B2CF0 */

/* localdecomp:start func_003B2D30 */
/* Returns whether the decoded frame queue is empty. */
s32 func_003B2D30(void *vo_buf) {
    return *(s32 *)((u8 *)vo_buf + 0xC) == 0;
}
/* localdecomp:end func_003B2D30 */

/* localdecomp:start func_003B2D40 */
typedef struct { s32 x0; s32 x4; volatile s32 x8; volatile s32 xC; s32 x10; } S_3AD798;
/* Returns the tag of the oldest queued frame, or 0 if the queue is empty. */
s32 func_003B2D40(S_3AD798 *vo_buf) {
 if (func_003B2D30(vo_buf)) return 0; return vo_buf->x4 + ((vo_buf->x8 - vo_buf->xC + vo_buf->x10) % vo_buf->x10) * 0x27E40;
}
/* localdecomp:end func_003B2D40 */

/* localdecomp:start func_003B2DA0 */
/* Drops one frame from the decoded frame queue, if it holds any. */
void func_003B2DA0(volatile s32 *vo_buf) {
    if (vo_buf[3] > 0) {
        vo_buf[3]--;
    }
}
/* localdecomp:end func_003B2DA0 */

LINKER_REMNANT("asm/remnants", func_003B2DC0);

/* localdecomp:start func_003B2DC8 */
extern s32 D_001DA0E8;
extern s32 D_001DA0FC;
extern s32 *func_003E5918(s32 *);
/* Returns the GUI context object at index, constructing all five on first use. */
s32 *func_003B2DC8(s32 index) {
    s32 i;
    s32 *context;
    if (D_001DA0FC == 0) {
        context = &D_001DA0E8;
        i = 4;
        do {
            func_003E5918(context);
            i--;
            context++;
        } while (i != -1);
        D_001DA0FC = 1;
    }
    return &D_001DA0E8 + index;
}
/* localdecomp:end func_003B2DC8 */

LINKER_REMNANT("asm/remnants", func_003B2E48);
