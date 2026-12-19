#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_0015FC68();
extern s32 func_0015FD48();
extern s32 func_0015FE10();
extern s32 func_0015FEB8();
extern s32 func_0015FFA8();
extern s32 func_00160070();
extern s32 func_00160110();
/* --- end of declarations from other files --- */

extern s32 func_00160CE8(DmeItem *);
extern s32 func_001602F8(DmeItem *, s32 *);
extern s32 func_001614E0(s32, const void *, u32, u32 *);
extern void func_00160DA0(u32, u32, u32);

extern s32 func_00160CE8(DmeItem *);
extern s32 func_00161560(s32, u32, u32, const void *, u32, u32 *);
extern void func_00160DA0(u32, u32, u32);

extern s32 func_00160CE8(DmeItem *);
extern s32 func_00161638(s32, s32 *, u32, s32);
extern void func_00160DA0(u32, u32, u32);

extern s32 func_00160CE8(DmeItem *);
extern s32 func_001602F8(DmeItem *, s32 *);
extern s32 func_001616E8(s32, void *, u32, u32 *);
extern void func_00160DA0(u32, u32, u32);

extern s32 func_00160CE8(DmeItem *);
extern s32 func_001617A0(s32, u32 *, s32 *, void *, u32, u32 *);
extern void func_00160DA0(u32, u32, u32);

extern s32 func_00160CE8(DmeItem *);
extern s32 func_00161878(s32, s32 *, s32 *, s32 *);
extern void func_00160DA0(u32, u32, u32);

extern s32 func_00160CE8(DmeItem *);
extern s32 func_001602F8(DmeItem *, s32 *);
extern s32 func_00161930(s32, s32 *);

/* localdecomp:start func_0015FC68 */
s32 func_0015FC68(DmeItem *ctx, const void *data, u32 size, u32 *out) {
    s32 result;
    s32 available;

    *out = 0;
    if (!func_00160CE8(ctx)) {
        return 2;
    }
    if (ctx->options.flags != 0 && ctx->options.flags != 2) {
        return 12;
    }
    if (!ctx->cached && !ctx->options.flags) {
        available = 0;
        result = func_001602F8(ctx, &available);
        if (result != 0) {
            return result;
        }
        if (!available) {
            *out = 0;
            return 0;
        }
        ctx->cached = 1;
    }
    result = func_001614E0(ctx->index, data, size, out);
    if (result != 0) {
        return result;
    }
    func_00160DA0(*out, 0, 0x28);
    return 0;
}
/* localdecomp:end func_0015FC68 */

/* localdecomp:start func_0015FD48 */
s32 func_0015FD48(DmeItem *ctx, u32 address, s32 port, const void *data, u32 length, u32 *out) {
    s32 result;
    if (!address) {
        return 2;
    }
    *out = 0;
    if (!data) {
        return 2;
    }
    if (!func_00160CE8(ctx)) {
        return 2;
    }
    if (ctx->options.flags != 1) {
        return 12;
    }
    result = func_00161560(ctx->index, address, port, data, length, out);
    if (result) {
        return result;
    }
    func_00160DA0(*out, 0, 0x1C);
    return 0;
}
/* localdecomp:end func_0015FD48 */

/* localdecomp:start func_0015FE10 */
s32 func_0015FE10(DmeItem *ctx, s32 *out, u32 address, s32 port) {
    s32 result;

    if (!out) {
        return 2;
    }
    *out = 0;
    if (!address) {
        return 2;
    }
    if (!func_00160CE8(ctx)) {
        return 2;
    }
    if (ctx->options.flags != 3) {
        return 12;
    }
    result = func_00161638(ctx->index, out, address, port);
    if (result) {
        return result;
    }
    func_00160DA0(28, 0, 0);
    return 0;
}
/* localdecomp:end func_0015FE10 */

/* localdecomp:start func_0015FEB8 */
s32 func_0015FEB8(DmeItem *stream, void *buffer, u32 size, u32 *count) {
    s32 result;
    s32 available;

    *count = 0;
    if (!buffer) {
        return 2;
    }
    if (!func_00160CE8(stream)) {
        return 2;
    }
    if (stream->options.flags != 0 && stream->options.flags != 2) {
        return 12;
    }
    if (!stream->cached && !stream->options.flags) {
        available = 0;
        result = func_001602F8(stream, &available);
        if (result) {
            return result;
        }
        if (!available) {
            *count = 0;
            return 0;
        }
        stream->cached = 1;
    }
    result = func_001616E8(stream->index, buffer, size, count);
    if (result) {
        return result;
    }
    func_00160DA0(0, *count, 40);
    return 0;
}
/* localdecomp:end func_0015FEB8 */

/* localdecomp:start func_0015FFA8 */
s32 func_0015FFA8(DmeItem *ctx, u32 *address, s32 *port, void *data, u32 length, u32 *out) {
    s32 result;

    if (out == 0) {
        return 2;
    }
    *out = 0;
    if (data == 0) {
        return 2;
    }
    if (!func_00160CE8(ctx)) {
        return 2;
    }
    if (ctx->options.flags != 1) {
        return 12;
    }

    result = func_001617A0(ctx->index, address, port, data, length, out);
    if (result != 0) {
        return result;
    }

    func_00160DA0(0, *out, 28);
    return 0;
}
/* localdecomp:end func_0015FFA8 */

/* localdecomp:start func_00160070 */
s32 func_00160070(DmeItem *ctx, s32 *out, s32 *address, s32 *port) {
    s32 result;

    *out = 0;
    if (!func_00160CE8(ctx)) {
        return 2;
    }
    if (ctx->options.flags != 3) {
        return 12;
    }

    result = func_00161878(ctx->index, out, address, port);
    if (result != 0) {
        return result;
    }
    if (*out != 0) {
        func_00160DA0(0, 28, 0);
    }
    return 0;
}
/* localdecomp:end func_00160070 */

/* localdecomp:start func_00160110 */
s32 func_00160110(DmeItem *ctx, s32 *out) {
    s32 available;
    s32 result;

    *out = 0;
    if (!func_00160CE8(ctx)) {
        return 2;
    }

    if (!ctx->cached && !ctx->options.flags) {
        available = 0;
        result = func_001602F8(ctx, &available);
        if (result != 0) {
            return result;
        }
        if (!available) {
            *out = 0;
            return 0;
        }
        ctx->cached = 1;
    }
    return func_00161930(ctx->index, out);
}
/* localdecomp:end func_00160110 */
