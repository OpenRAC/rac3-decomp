#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

typedef struct {
    s32 lengthOrResult;
    s32 status;
    char path[0xFC];
    char arguments[0xFC];
} LoaderPacket_12C300;

typedef struct {
    char bytes[0xFC];
} ModuleArguments_12C300;

extern LoaderPacket_12C300 mp_loader_packet;
extern u8 mp_loader_client[];
extern s32 module_loader_bind();
extern s32 loader_tag_mismatch();
extern s32 sce_sif_call_rpc();
extern void func_0011D380(void *, void *, s32);
extern char *func_00120D28(char *, const char *, u32);

/* localdecomp:start module_load_path */
/* module_load_path: Request loader command for path and up to 252 bytes of arguments from
 * length. Write the start status and return the module ID or error. */
s32 module_load_path(const char *path, s32 length, s32 arguments, s32 *status, s32 command)
{
    if (module_loader_bind() < 0) {
        return 0xFFFF0000;
    }
    if (loader_tag_mismatch() != 0) {
        return 0xFFFEFFFC;
    }
    func_00120D28(mp_loader_packet.path, path, 0xFC);
    mp_loader_packet.path[0xFB] = 0;
    if (arguments != 0) {
        if (length > 0xFC) {
            *(ModuleArguments_12C300 *)mp_loader_packet.arguments = *(ModuleArguments_12C300 *)arguments;
            mp_loader_packet.lengthOrResult = 0xFC;
        } else {
            func_0011D380(mp_loader_packet.arguments, (void *)arguments, length);
            mp_loader_packet.lengthOrResult = length;
        }
    } else {
        mp_loader_packet.arguments[0] = 0;
        mp_loader_packet.lengthOrResult = 0;
    }
    if (sce_sif_call_rpc(mp_loader_client, command, 0, &mp_loader_packet, 0x200, &mp_loader_packet, 8, 0, 0) < 0) {
        return 0xFFFEFFFF;
    }
    {
        s32 result = mp_loader_packet.lengthOrResult;
        *status = mp_loader_packet.status;
        return result;
    }
}
/* localdecomp:end module_load_path */

extern s32 module_load_path(const char *, s32, s32, s32 *, s32);

/* localdecomp:start sce_sif_load_module */
/* sce_sif_load_module: Load path with length bytes of arguments through loader command zero.
 * Return the module ID or error, discarding the start status. */
s32 sce_sif_load_module(s32 path, s32 length, s32 arguments) {
    u32 status;

    return module_load_path(path, length, arguments, &status, 0);
}
/* localdecomp:end sce_sif_load_module */

LINKER_REMNANT("asm/mp_core/remnants", func_0012C548);
