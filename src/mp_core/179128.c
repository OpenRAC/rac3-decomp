#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void func_00179448();
extern s32 func_00179128(void *, u32, u8 *, const void *, u32);
/* --- end of declarations from other files --- */

typedef struct {
    u8 pad00[0x38];
    u32 flags;
} SendNode;

extern u32 func_00175F70(u32 *state);
extern u32 func_00175F88(u32 *state);
extern u32 func_00175FA0(u32 *state);
extern u32 func_00177398(const u32 *session);
extern u32 func_00177390(const u32 *session);
extern s32 func_00177100(void *arg0, void *arg1, s32 initial, LobbyNode *entry);
extern void *func_0011D380(void *, const void *, u32);

/* localdecomp:start func_00179128 */
s32 func_00179128(void *arg0, u32 self, u8 *header, const void *data, u32 size) {
    PeerRoom *room = (PeerRoom *)arg0;
    u8 buffer[0x500];
    u32 tag;
    s32 first;
    s32 mode;
    s32 result;
    s32 length;
    const u8 *src;
    u32 chunk;
    s32 i;
    LobbyNode *node;
    LobbyNode *end;
    u8 *out;

    out = buffer;
    first = 1;
    __builtin_memcpy(buffer, header, 8);
    mode = 0;
    result = 0;
    src = data;
next:
    {
        length = 8;
        switch (header[0] & 0x7F) {
        case 0x20:
        case 0x21:
        case 0x22:
        case 0x23:
        case 0x2F:
            mode = 1;
            tag = func_00175F70((u32 *)room->transport);
            length = 12;
            __builtin_memcpy(out + 8, &tag, sizeof(tag));
            break;
        case 0x30:
            tag = func_00175F88((u32 *)room->transport);
            if (first) {
                tag |= 0x20000000;
            }
            if (size < 0x1F9) {
                tag |= 0x40000000;
            }
            __builtin_memcpy(out + 8, &tag, sizeof(tag));
            length = 12;
            mode = 2;
            break;
        }
        chunk = size;
        if ((header[0] & 0x7F) == 0x30) {
            chunk = (s32)size < 0x1F9 ? size : 0x1F8;
            *(u16 *)(buffer + 2) = chunk;
        }
        func_0011D380(buffer + length, src, chunk);
        size -= chunk;
        length += chunk;
        src += chunk;
        if (room->id > 0) {
            for (i = 0; i < room->count; i++) {
                node = room->entries[i].entry;
                if (node == 0) {
                    continue;
                }
                if (room->enabled == 0) {
                    if (mode == 1 && (((SendNode *)node)->flags & 0x20000)) {
                        continue;
                    }
                    if (mode == 2 && (((SendNode *)node)->flags & 0x10000)) {
                        continue;
                    }
                }
                if (room->entries[i].flags != 2) {
                    continue;
                }
                if (room->entries[i].id == self) {
                    continue;
                }
                if (length != func_00177100(room->transport, buffer, length, node)) {
                    result = -1;
                }
            }
        } else {
            node = (LobbyNode *)func_00177398((u32 *)room->transport);
            while ((end = (LobbyNode *)func_00177390((u32 *)room->transport)) != (node = node->next)) {
                if (length != func_00177100(room->transport, buffer, length, node)) {
                    result = -1;
                }
            }
        }
        if (size != 0) {
            first = 0;
            *(u16 *)(buffer + 6) = func_00175FA0((u32 *)room->transport);
            goto next;
        }
    }
    return result;
}
/* localdecomp:end func_00179128 */
INCLUDE_ASM("asm/mp_core/nonmatchings/core", func_00179448);
