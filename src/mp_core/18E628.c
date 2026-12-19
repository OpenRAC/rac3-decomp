#include "structs/mp_voice_rpc.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern s32 D_001A3480;
extern s32 D_001A3484;
extern void *D_001A3488;
extern VoiceRpc *D_001A348C;
extern s32 *D_001A3490;
extern s32 D_001A3494;
extern VoiceAlloc D_001A3498;
extern VoiceFree D_001A349C;
extern s32 D_001A34A0;
extern u8 D_001E8040[];
extern VoiceRpc D_001E8080;
extern s32 D_001E81F8;
extern s32 D_001E8200[];
extern const char D_001C1DB8[];
extern const char D_001C1DE8[];
extern const char D_001C1E30[];
extern const char D_001C1E50[];
extern const char D_001C1E70[];
extern const char D_001C1E88[];
extern const char D_001C1EB0[];
extern const char D_001C1EF8[];
extern const char D_001C1F10[];
extern const char D_001C1F40[];
extern const char D_001C1F68[];
extern void *func_0011C7B8(u32);
extern void func_0011C810(void *);
extern void *func_0011D534(void *, s32, u32);
extern s32 func_0011E718(const char *, ...);
extern s32 func_00126260(VoiceSema *);
extern void func_00126C58(void *, void *);
extern void func_00129490(s32);
extern s32 func_00129C38(void *, s32, s32);
extern s32 func_00129E18(void *, s32, s32, void *, s32, void *, s32, void *, void *);

/* localdecomp:start func_0018E628 */
s32 func_0018E628(VoiceAlloc allocate, VoiceFree release)
{
    s32 i;
    s32 version;
    s32 size;
    VoiceSema sema;
    VoiceSema *params;

    func_00129490(0);
    D_001A3490 = (s32 *)((u32)D_001E8200 | 0x20000000);
    *D_001A3490 = 0;
    D_001E81F8 = 0;

    /* Bind to the IOP service, allowing a retry delay until the server is available. */
    for (;;) {
        i = 0x10000;
        if (func_00129C38(D_001E8040, 0x50494C42, 0) < 0) {
            func_0011E718(D_001C1E30);
            func_0011E718(D_001C1E50);
            for (;;) {
            }
        }
        if (((VoiceClient *)D_001E8040)->server) {
            break;
        }
        while (i--) {
        }
    }

    /* Command 16 returns the version in the device field and the buffer size in the payload. */
    D_001E8080.device = 0;
    if (func_00129E18(D_001E8040, 16, 0, &D_001E8080, 32, &D_001E8080, 48, 0, 0)) {
        func_0011E718(D_001C1E70);
        func_0011E718(D_001C1E50);
        for (;;) {
        }
    }
    if (D_001E8080.device != 0x01090600) {
        if ((D_001E8080.device & 0xFFFF0000) != 0x01090000) {
            func_0011E718(D_001C1E88);
            version = D_001E8080.device;
            func_0011E718(D_001C1DB8, 1, 9, 6);
            func_0011E718(D_001C1DE8, version >> 24, (version >> 16) & 255, (version >> 8) & 255);
            func_0011E718(D_001C1E50);
            for (;;) {
            }
        }
        func_0011E718(D_001C1EB0);
        version = D_001E8080.device;
        func_0011E718(D_001C1DB8, 1, 9, 6);
        func_0011E718(D_001C1DE8, version >> 24, (version >> 16) & 255, (version >> 8) & 255);
        func_0011E718(D_001C1EF8);
    }

    if (!allocate) {
        allocate = func_0011C7B8;
    }
    if (!release) {
        release = func_0011C810;
    }
    D_001A3498 = allocate;
    D_001A349C = release;
    if (D_001A3488 && D_001A3480 != D_001E8080.payload.size) {
        release(D_001A3488);
        D_001A3488 = 0;
    }
    if (!D_001A3488) {
        if ((u32)D_001E8080.payload.size <= 0x170) {
            D_001A348C = &D_001E8080;
            D_001A3480 = 0x170;
            D_001A3484 = 0x140;
        } else {
            void **storage = &D_001A3488;

            size = (D_001E8080.payload.size + 63) & ~63;
            size += 64;
            *storage = allocate(size);
            if (!*storage) {
                func_0011E718(D_001C1F10, size);
                func_0011E718(D_001C1E50);
                for (;;) {
                }
            }
            D_001A348C = (VoiceRpc *)(((u32)D_001A3488 + 63) & ~63);
            D_001A3480 = D_001E8080.payload.size;
            D_001A3484 = D_001E8080.payload.size - 48;
        }
    }

    if (D_001A3494 == -1) {
        params = &sema;
        func_0011D534(params, 0, sizeof(sema));
        sema.initial = 1;
        sema.option = 1;
        sema.name = 0;
        D_001A3494 = func_00126260(params);
        if (D_001A3494 == -1) {
            func_0011E718(D_001C1F40);
            func_0011E718(D_001C1E50);
            for (;;) {
            }
        }
    }

    func_00126C58(D_001E8200, (u8 *)D_001E8200 + 63);
    D_001E8080.payload.size = (s32)D_001E8200;
    func_00129E18(D_001E8040, 23, 0, &D_001E8080, 48, &D_001E8080, 0, 0, 0);
    func_0011E718(D_001C1F68, D_001A34A0, D_001A3484);
    return 0;
}
/* localdecomp:end func_0018E628 */

extern s32 func_001262A0(s32);
extern s32 func_00126280(s32);

extern const char D_001C2028[];
extern const char D_001C2050[];
extern const char D_001C2080[];
extern const char D_001C20B0[];

/* localdecomp:start func_0018EAE0 */
s32 func_0018EAE0(s32 device, VoiceStreamConfig *config, s32 *handle)
{
    s32 result;

    if (D_001A3494 == -1) {
        return 0x8000000A;
    }
    if (!handle) {
        func_0011E718(D_001C2028);
        return 0x80000004;
    }
    if (!config) {
        func_0011E718(D_001C2050);
        return 0x80000004;
    }
    if (!config->mode) {
        func_0011E718(D_001C2080);
        return 0x80000004;
    }
    func_001262A0(D_001A3494);
    D_001A348C->device = device;
    D_001A348C->payload.config = *config;
    if (func_00129E18(D_001E8040, 2, 0, D_001A348C, 48, D_001A348C, 32, 0, 0) == 0) {
        result = D_001A348C->result;
        *handle = D_001A348C->handle;
        func_00126280(D_001A3494);
        return result;
    }
    func_0011E718(D_001C20B0);
    func_00126280(D_001A3494);
    return 0x80000000;
}
/* localdecomp:end func_0018EAE0 */

extern const char D_001C20F0[];
extern const char D_001C2118[];

extern void *func_0011D380(void *, const void *, u32);
extern const char D_001C2148[];

/* localdecomp:start func_0018EC48 */
s32 func_0018EC48(s32 handle, s32 channels, void *data, s32 *size)
{
    s32 result;

    if (D_001A3494 == -1) {
        return 0x8000000A;
    }
    if (!data) {
        func_0011E718(D_001C20F0);
        return 0x80000004;
    }
    if (!size || *size > D_001A3484) {
        func_0011E718(D_001C2118);
        return 0x80000004;
    }
    func_001262A0(D_001A3494);
    D_001A348C->handle = handle;
    D_001A348C->payload.size = *size;
    D_001A348C->direction = channels;
    /* Include the 48-byte header and round the transfer up to 16 bytes. */
    if (func_00129E18(D_001E8040, 8, 0, D_001A348C, 48, D_001A348C, ((*size + 63) >> 4) << 4, 0, 0) == 0) {
        result = D_001A348C->result;
        func_0011D380(data, (u8 *)D_001A348C + 48, D_001A348C->payload.size);
        *size = D_001A348C->payload.size;
        func_00126280(D_001A3494);
        return result;
    }
    *size = 0;
    func_0011E718(D_001C2148);
    func_00126280(D_001A3494);
    return 0x80000000;
}
/* localdecomp:end func_0018EC48 */

extern const char D_001C2168[];
extern const char D_001C2190[];

extern const char D_001C21C0[];

/* localdecomp:start func_0018EDB8 */
s32 func_0018EDB8(s32 handle, s32 channels, void *data, s32 *size)
{
    s32 result;

    if (D_001A3494 == -1) {
        return 0x8000000A;
    }
    if (!data) {
        func_0011E718(D_001C2168);
        return 0x80000004;
    }
    if (!size || *size > D_001A3484) {
        func_0011E718(D_001C2190);
        return 0x80000004;
    }
    func_001262A0(D_001A3494);
    D_001A348C->handle = handle;
    D_001A348C->payload.size = *size;
    func_0011D380((u8 *)D_001A348C + 48, data, *size);
    D_001A348C->direction = channels;
    /* Include the 48-byte header and round the transfer up to 16 bytes. */
    if (func_00129E18(D_001E8040, 9, 0, D_001A348C, ((*size + 63) >> 4) << 4, D_001A348C, 48, 0, 0) == 0) {
        result = D_001A348C->result;
        *size = D_001A348C->payload.size;
        func_00126280(D_001A3494);
        return result;
    }
    *size = 0;
    func_0011E718(D_001C21C0);
    func_00126280(D_001A3494);
    return 0x80000000;
}
/* localdecomp:end func_0018EDB8 */
