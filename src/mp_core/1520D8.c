#include "structs/mp_dme.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_00152318(DmeBuffer *);
extern s32 func_00152150(void *out, unsigned long size);
extern s32 func_00152368(DmeAllocate allocate, DmeFree release);
extern s32 func_00152150(void *, unsigned long);
/* --- end of declarations from other files --- */

extern DmeAllocate D_001A1DE4;
extern DmeFree D_001A1DE8;
extern void *func_0011C7B8(u32);
extern void func_0011C810(void *);
extern void *func_0011D534(void *, s32, u32);
extern s32 func_001520D8(void *, unsigned long);
extern s32 func_001521C0(void *);
extern s32 func_00152218(DmeBuffer *, u32, u16);
extern s32 func_00152380(void **, void *, u16);

/* localdecomp:start func_001520D8 */
s32 func_001520D8(void *out, unsigned long size) {
    void **block = out;

    if (!D_001A1DE4) {
        *block = func_0011C7B8((u32)size);
        if (!*block) {
            return 1;
        }
    } else {
        *block = D_001A1DE4((s32)size);
        if (!*block) {
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_001520D8 */

/* localdecomp:start func_00152150 */
s32 func_00152150(void *out, unsigned long size) {
    void **block = out;
    s32 status;

    if (!block) {
        return 1;
    }
    *block = 0;
    status = func_001520D8(block, size);
    if (status) {
        return status;
    }
    if (*block) {
        func_0011D534(*block, 0, (u32)size);
        return 0;
    }
    return 1;
}
/* localdecomp:end func_00152150 */

/* localdecomp:start func_001521C0 */
s32 func_001521C0(void *out) {
    void **block = out;

    if (*block) {
        if (!D_001A1DE8) {
            func_0011C810(*block);
        } else {
            D_001A1DE8(*block);
        }
        *block = 0;
    }
    return 0;
}
/* localdecomp:end func_001521C0 */

/* localdecomp:start func_00152218 */
s32 func_00152218(DmeBuffer *buffer, u32 size, u16 alignment) {
    s32 status;

    if (!buffer || !size) {
        return 1;
    }
    buffer->base = 0;
    buffer->data = 0;
    if (alignment > 1) {
        size += alignment - 1;
        size += alignment - size % alignment;
    }
    status = func_001520D8(&buffer->base, size);
    if (status) {
        return status;
    }
    status = func_00152380(&buffer->data, buffer->base, alignment);
    if (status) {
        return status;
    }
    return 0;
}
/* localdecomp:end func_00152218 */

/* localdecomp:start func_001522A8 */
s32 func_001522A8(DmeBuffer *buffer, u32 size, u16 alignment) {
    s32 status;

    if (!buffer || !size) {
        return 1;
    }
    buffer->base = 0;
    buffer->data = 0;
    status = func_00152218(buffer, size, alignment);
    if (status) {
        return status;
    }
    if (buffer->data) {
        func_0011D534(buffer->data, 0, size);
        return 0;
    }
    return 1;
}
/* localdecomp:end func_001522A8 */

/* localdecomp:start func_00152318 */
s32 func_00152318(DmeBuffer *buffer) {
    s32 status;

    if (!buffer) {
        return 1;
    }
    if (buffer->base) {
        status = func_001521C0(&buffer->base);
        if (status) {
            return status;
        }
        buffer->base = 0;
    }
    buffer->data = 0;
    return 0;
}
/* localdecomp:end func_00152318 */

/* localdecomp:start func_00152368 */
s32 func_00152368(DmeAllocate alloc, DmeFree release) {
    D_001A1DE4 = alloc;
    D_001A1DE8 = release;
    return 0;
}
/* localdecomp:end func_00152368 */

/* localdecomp:start func_00152380 */
s32 func_00152380(void **out, void *base, u16 alignment) {
    u32 remainder;

    if (!out || !base) {
        return 1;
    }
    *out = base;
    if (alignment > 1) {
        remainder = (u32)(unsigned long)base % alignment;
        if (remainder) {
            *out = (u8 *)base + (alignment - remainder);
        }
    }
    return 0;
}
/* localdecomp:end func_00152380 */
TEXT_PADDING(2);
