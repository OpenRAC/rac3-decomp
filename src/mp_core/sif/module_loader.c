#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

typedef struct {
    u8 bytes[4];
} LoaderTag_12BBB8;

extern s32 mp_loader_status[];
extern u8 mp_loader_client[];
extern u8 mp_loader_tag[];
extern u8 mp_loader_packet_12BBB8[];
extern s32 sce_sif_bind_rpc(void *, u32, s32);
extern s32 sce_sif_call_rpc();

LINKER_REMNANT("asm/mp_core/remnants", func_0012BBA8);
/* localdecomp:start module_loader_bind */
/* module_loader_bind: Bind loader service 0x80000006 if needed and fetch its four byte tag
 * with operation 255. Return zero or a negative RPC error. */
s32 module_loader_bind(void)
{
    s32 delay;

    if (mp_loader_status[0] < 0) {
        for (;;) {
            if (sce_sif_bind_rpc(mp_loader_client, 0x80000006, 0) < 0) {
                return -1;
            }
            if (*(s32 *)(mp_loader_client + 0x24) != 0) {
                mp_loader_status[0] = 0;
                if (sce_sif_call_rpc(mp_loader_client, 0xFF, 0, 0, 0, mp_loader_packet_12BBB8, 4, 0, 0) < 0) {
                    return 0xFFFEFFFF;
                }
                *(LoaderTag_12BBB8 *)mp_loader_tag = *(LoaderTag_12BBB8 *)mp_loader_packet_12BBB8;
                return 0;
            }
            delay = 0x100000;
            while (--delay != -1) {
            }
        }
    }
    return 0;
}
/* localdecomp:end module_loader_bind */

/* localdecomp:start loader_tag_mismatch */
extern u8 mp_loader_tag[];
extern u8 mp_runtime_tag[];
extern s32 mp_loader_wildcard_tag;
extern s32 func_0011D2EC(void *, s32, s32);

/* loader_tag_mismatch: Return one for a different module loader tag unless either side
 * matches the wildcard. Zero permits the request. */
s32 loader_tag_mismatch(void) {
    s32 mismatch = 0;
    u8 *runtimeTag = mp_runtime_tag;

    if (func_0011D2EC(mp_loader_tag, (s32)runtimeTag, 4) != 0) {
        if (func_0011D2EC(mp_loader_tag, mp_loader_wildcard_tag, 4) != 0) {
            mismatch = func_0011D2EC(runtimeTag, mp_loader_wildcard_tag, 4) != 0;
        }
    }
    return mismatch;
}
/* localdecomp:end loader_tag_mismatch */

/* localdecomp:start module_loader_reset */
extern s32 func_0011D534(s32, s32, s32);
extern s32 mp_loader_status[];
extern u8 mp_loader_tag[];
/* module_loader_reset: Invalidate the loader binding and clear its four byte tag. Return
 * zero. */
s32 module_loader_reset(void) {
    mp_loader_status[0] = -1;
    ((void (*)(void *, s32, s32))func_0011D534)(mp_loader_tag, 0, 4);
    return 0;
}
/* localdecomp:end module_loader_reset */

/* localdecomp:start module_start_buffer */
typedef struct {
    s32 addressOrResult;
    s32 lengthOrStatus;
    char path[0xFC];
    char arguments[0xFC];
} LoaderPacket_123ED8;

typedef struct {
    char bytes[0xFC];
} ModuleArguments_123ED8;

extern LoaderPacket_123ED8 mp_loader_packet;
extern u8 mp_loader_client[];
extern s32 module_loader_bind();
extern s32 loader_tag_mismatch();
extern s32 sce_sif_call_rpc();
extern void func_0011D380(void *, void *, s32);

/* module_start_buffer: Load a module from IOP address with up to 252 bytes of arguments from
 * length. Store its start status and return the module ID or a negative error. */
s32 module_start_buffer(s32 address, s32 length, s32 arguments, s32 *status)
{
    if (module_loader_bind() < 0) {
        return 0xFFFF0000;
    }
    if (loader_tag_mismatch() != 0) {
        return 0xFFFEFFFC;
    }
    mp_loader_packet.addressOrResult = address;
    if (arguments != 0) {
        /* The argument area occupies the last 252 bytes of this 512 byte packet. */
        if (length > 0xFC) {
            *(ModuleArguments_123ED8 *)mp_loader_packet.arguments = *(ModuleArguments_123ED8 *)arguments;
            mp_loader_packet.lengthOrStatus = 0xFC;
        } else {
            func_0011D380(mp_loader_packet.arguments, (void *)arguments, length);
            mp_loader_packet.lengthOrStatus = length;
        }
    } else {
        mp_loader_packet.lengthOrStatus = 0;
    }
    if (sce_sif_call_rpc(mp_loader_client, 6, 0, &mp_loader_packet, 0x200, &mp_loader_packet, 8, 0, 0) < 0) {
        return 0xFFFEFFFF;
    }
    {
        s32 result = mp_loader_packet.addressOrResult;
        *status = mp_loader_packet.lengthOrStatus;
        return result;
    }
}
/* localdecomp:end module_start_buffer */

typedef struct {
    s32 moduleIdOrResult;
    s32 lengthOrStatus;
    char path[0xFC];
    char arguments[0xFC];
} LoaderPacket_12BF88;

typedef struct {
    char bytes[0xFC];
} ModuleArguments_12BF88;

extern LoaderPacket_12BF88 mp_loader_packet_0012BF88;
extern u8 mp_loader_client[];
extern s32 module_loader_bind();
extern s32 loader_tag_mismatch();
extern s32 sce_sif_call_rpc();
extern void func_0011D380(void *, void *, s32);
extern char *func_00120D28(char *, const char *, u32);

/* localdecomp:start module_stop */
/* module_stop: Stop moduleId with length bytes of arguments capped at 252. Store its stop
 * status and return the loader result or a negative error. */
s32 module_stop(s32 moduleId, s32 length, s32 arguments, s32 *status)
{
    if (module_loader_bind() < 0) {
        return 0xFFFF0000;
    }
    if (loader_tag_mismatch() != 0) {
        return 0xFFFEFFFC;
    }
    mp_loader_packet_0012BF88.moduleIdOrResult = moduleId;
    if (arguments != 0) {
        if (length > 0xFC) {
            *(ModuleArguments_12BF88 *)mp_loader_packet_0012BF88.arguments = *(ModuleArguments_12BF88 *)arguments;
            mp_loader_packet_0012BF88.lengthOrStatus = 0xFC;
        } else {
            func_0011D380(mp_loader_packet_0012BF88.arguments, (void *)arguments, length);
            mp_loader_packet_0012BF88.lengthOrStatus = length;
        }
    } else {
        mp_loader_packet_0012BF88.lengthOrStatus = 0;
    }
    if (sce_sif_call_rpc(mp_loader_client, 7, 0, &mp_loader_packet_0012BF88, 0x200, &mp_loader_packet_0012BF88, 8, 0, 0) < 0) {
        return 0xFFFEFFFF;
    }
    {
        s32 result = mp_loader_packet_0012BF88.moduleIdOrResult;
        *status = mp_loader_packet_0012BF88.lengthOrStatus;
        return result;
    }
}
/* localdecomp:end module_stop */
/* localdecomp:start module_unload */
/* module_unload: Submit loader command 8 to unload moduleId after stopping it. Return the
 * loader result or a negative error. */
s32 module_unload(s32 moduleId)
{
    if (module_loader_bind() < 0) {
        return 0xFFFF0000;
    }
    if (loader_tag_mismatch() != 0) {
        return 0xFFFEFFFC;
    }
    mp_loader_packet_0012BF88.moduleIdOrResult = moduleId;
    if (sce_sif_call_rpc(mp_loader_client, 8, 0, &mp_loader_packet_0012BF88, 4, &mp_loader_packet_0012BF88, 4, 0, 0) < 0) {
        return 0xFFFEFFFF;
    }
    return mp_loader_packet_0012BF88.moduleIdOrResult;
}
/* localdecomp:end module_unload */
/* localdecomp:start sce_sif_search_module */
/* sce_sif_search_module: Find the loaded module named by name with command 9. Terminate the
 * fixed path field and return the module ID or a negative error. */
s32 sce_sif_search_module(const char *name)
{
    if (module_loader_bind() < 0) {
        return 0xFFFF0000;
    }
    if (loader_tag_mismatch() != 0) {
        return 0xFFFEFFFC;
    }
    func_00120D28(mp_loader_packet_0012BF88.path, name, 0xFC);
    mp_loader_packet_0012BF88.path[0xFB] = 0;
    if (sce_sif_call_rpc(mp_loader_client, 9, 0, &mp_loader_packet_0012BF88, 0x200, &mp_loader_packet_0012BF88, 4, 0, 0) < 0) {
        return 0xFFFEFFFF;
    }
    return mp_loader_packet_0012BF88.moduleIdOrResult;
}
/* localdecomp:end sce_sif_search_module */

/* localdecomp:start sce_sif_load_module_buffer */
extern s32 module_start_buffer(s32, s32, s32, s32 *);
/* sce_sif_load_module_buffer: Load the module at IOP address with length bytes of arguments.
 * Discard its start status and return the module ID or error. */
s32 sce_sif_load_module_buffer(s32 address, s32 length, s32 arguments) {
    s32 status[4];
    return module_start_buffer(address, length, arguments, status);
}
/* localdecomp:end sce_sif_load_module_buffer */
