#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* A transfer to IOP memory. */
typedef struct {
    void *source;
    s32 destination;
    u32 size;
    s32 flags;
} IopTransfer;

extern u8 D_001A2B00[];
extern u8 D_001A30B5[];
extern u32 func_00120884(const char *);
extern char *func_00120D28(char *, const char *, u32);
extern s32 func_00126600(s32);
extern s32 func_00126620(IopTransfer *, s32);
extern s32 func_0012B9B0(s32, s32, s32);
extern s32 func_0012BA30(s32);
extern s32 func_0012C2E0(s32, s32, char *, u32 *);

/* localdecomp:start func_0016A270 */
s32 func_0016A270(const char *path, const char *arguments, u32 *result)
{
    IopTransfer transfer;
    char buffer[0x100];
    u32 status = 0;
    char *name = buffer;
    char *cursor;
    s32 length;
    u32 size;
    s32 memory;
    s32 id;

    *result = 0;
    if (arguments != 0) {
        length = func_00120884(path) + func_00120884(arguments) + 2;
        if (length >= 0xFB) {
            return 0;
        }
        func_00120D28(name, path, 0xFB);
        cursor = name + func_00120884(path);
        *cursor++ = 0;
        func_00120D28(cursor, arguments, 0xFB);
        cursor += func_00120884(arguments);
        *cursor = 0;
    } else {
        length = func_00120884(path) + 1;
        if (length >= 0xFB) {
            return 0;
        }
        func_00120D28(name, path, 0xFB);
        cursor = name + func_00120884(path);
        *cursor = 0;
    }
    size = (D_001A30B5 - D_001A2B00 + 0xF) & ~0xF;
    memory = func_0012B9B0(0, size, 0);
    if (memory != 0) {
        transfer.source = D_001A2B00;
        transfer.size = size;
        transfer.destination = memory;
        transfer.flags = 0;
        id = func_00126620(&transfer, 1);
        if (id != 0) {
            while (func_00126600(id) >= 0) {
            }
            func_0012C2E0(memory, length, name, &status);
            *result = status >> 8;
        }
        func_0012BA30(memory);
    }
    return 0;
}
/* localdecomp:end func_0016A270 */
/* localdecomp:start func_0016A410 */
s32 func_0016A410(u32 *code, u32 size)
{
    u32 *end = (u32 *)((u8 *)code + size);
    u32 word;

    while (code < end) {
        word = *code;
        switch (word >> 26) {
        case 0:
        case 2:
        case 3:
            *code = word & 0xFC000000;
            break;
        case 1:
        case 4:
        case 5:
        case 6:
        case 7:
        case 16:
        case 17:
        case 18:
        case 19:
            break;
        case 8:
        case 9:
        case 10:
        case 11:
        case 12:
        case 13:
        case 14:
        case 15:
        default:
            *code = word & 0xFFFF0000;
            break;
        }
        code++;
    }
    return 0;
}
/* localdecomp:end func_0016A410 */
