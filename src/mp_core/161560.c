#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_00161560(s32, u32, u32, const void *, u32, u32 *);
extern s32 func_00161638(s32, s32 *, u32, s32);
extern s32 func_001616E8(s32, void *, u32, u32 *);
extern s32 func_001617A0(s32, u32 *, s32 *, void *, u32, u32 *);
extern s32 func_00161878(s32, s32 *, s32 *, s32 *);
/* --- end of declarations from other files --- */

extern s32 D_001A2A58;
extern u8 D_001D3CC0[];
extern u8 D_001D3D00[];
extern void func_00160F28(AddressRecord *, u32);
extern s32 func_00149840(void *, void *, s32, const void *, u32, s32 *, AddressRecord *, u32, s32);

extern s32 D_001A2A58;
extern u8 D_001D3CC0[];
extern u8 D_001D3D00[];
extern void func_00160F28(AddressRecord *, u32);
extern s32 func_00149998(u8 *, u8 *, s32, u16, AddressRecord *);
extern s32 D_001A2A58;
extern u8 D_001D3CC0[];
extern u8 D_001D3D00[];
extern s32 func_00149388(void *, void *, s32, void *, u32, u32 *, s32);
typedef struct { u32 words[4]; } NetAddress;
extern s32 D_001A2A58;
extern u8 D_001D3CC0[];
extern u8 D_001D3D00[];
extern s32 func_00149590(void *, void *, s32, void *, u32, s32 *, NetAddress *, u32 *, s32);
extern u32 func_00160F80(const u8 *);
typedef struct { u32 data[4]; } Record;
typedef struct { u16 id; u8 padding[14]; } RecordInfo;
typedef struct { Record record; RecordInfo info; } QueryResult;
extern s32 D_001A2A58;
extern u8 D_001D3CC0[];
extern u8 D_001D3D00[];
extern s32 func_001496E8(void *, void *, void *, void *, void *);
extern u32 func_00160F80(const u8 *);

/* localdecomp:start func_00161560 */
s32 func_00161560(s32 id, u32 data, u32 port, const void *buffer, u32 size, u32 *out) {
    AddressRecord info;
    s32 status = 0;
    s32 result;
    s32 requestId = id;
    u32 requestPort = port;
    u32 *destination = out;
    const void *requestBuffer = buffer;
    u32 requestSize = size;

    if (D_001A2A58 == 0) {
        return 5;
    }
    if (requestId < 0) {
        return 2;
    }
    if (data == 0) {
        return 2;
    }
    if (requestPort & 0xFFFF0000U) {
        return 2;
    }

    *destination = 0;
    func_00160F28(&info, data);
    result = func_00149840(D_001D3CC0, D_001D3D00, requestId, requestBuffer, requestSize, &status, &info, requestPort, 0);
    if (result >= 0) {
        *destination = result;
        return 0;
    }
    return 1;
}
/* localdecomp:end func_00161560 */

/* localdecomp:start func_00161638 */
s32 func_00161638(s32 id, s32 *matched, u32 target, s32 port) {
    AddressRecord address;
    s32 state;
    s32 result;

    *matched = 0;
    state = D_001A2A58;
    if (state != 1) {
        return 5;
    }
    if (id < 0) {
        return 2;
    }
    if (!target) {
        return 2;
    }

    func_00160F28(&address, target);
    result = func_00149998(D_001D3CC0, D_001D3D00, id, (u16)port, &address);
    if (result < 0) {
        return 1;
    }
    if (result > 0)
        *matched = state;
    return 0;
}
/* localdecomp:end func_00161638 */

/* localdecomp:start func_001616E8 */
s32 func_001616E8(s32 handle, void *buffer, u32 size, u32 *outCount) {
    u32 flags = 0;
    s32 count;

    if (!D_001A2A58) {
        return 5;
    }
    if (handle < 0) {
        return 2;
    }
    if (size > 0x1000)
        size = 0x1000;
    count = func_00149388(D_001D3CC0, D_001D3D00, handle, buffer, size, &flags, 2);
    if (count < 0) {
        if (flags & 4) {
            return 13;
        }
        return 1;
    }
    if (flags & 4) {
        *outCount = count & 0xFFFF;
        return 13;
    }
    *outCount = count;
    return 0;
}
/* localdecomp:end func_001616E8 */

/* localdecomp:start func_001617A0 */
s32 func_001617A0(s32 socket, u32 *address, s32 *port, void *buffer, u32 length, u32 *received) {
    NetAddress source;
    s32 flags = 0;
    u32 sourcePort;
    s32 count;

    if (!D_001A2A58) {
        return 5;
    }
    if (socket < 0) {
        return 2;
    }

    *received = 0;
    if (length > 0x1000)
        length = 0x1000;

    count = func_00149590(D_001D3CC0, D_001D3D00, socket, buffer, length, &flags, &source, &sourcePort, 2);
    if (count < 0) {
        if (count != -500) {
            return 1;
        }
        count = 0;
    }
    if (count > 0) {
        *port = sourcePort;
        *address = func_00160F80((const u8 *)&source);
    }
    *received = count;
    return 0;
}
/* localdecomp:end func_001617A0 */

/* localdecomp:start func_00161878 */
s32 func_00161878(s32 index, s32 *found, s32 *value, s32 *id) {
    QueryResult result;
    s32 status;

    *found = 0;
    if (D_001A2A58 == 0) {
        return 5;
    }
    if (index < 0) {
        return 2;
    }
    status = func_001496E8(D_001D3CC0, D_001D3D00, (void *)index, &result.info, &result.record);
    if (status < 0) {
        if (status == -500)
            status = 0;
        else
            return 1;
    }
    if (status <= 0) {
        return 0;
    }
    *found = 1;
    *id = result.info.id;
    *value = func_00160F80((const u8 *)&result.record);
    return 0;
}
/* localdecomp:end func_00161878 */
