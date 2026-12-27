#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_00510BA8 */
typedef struct S_00510BA8_Obj S_00510BA8_Obj;
typedef struct {
    s32 (*fn0)(S_00510BA8_Obj *, void *, u32);
} S_00510BA8_Vt;
struct S_00510BA8_Obj {
    S_00510BA8_Vt *vt;
    s32 unk_04;
    s32 pad8;
    s32 nodes;
    u32 unk_10;
    void *unk_14;
    s32 pad18;
    S_00510BA8_Obj *unk_1C;
};

extern s32 ber_tokens_encoded_length(u32 *, s32 *, s32);
extern void mem_set_checked(void *, s32, s32);
extern void *lib_realloc(void *, u32);
extern void ber_tokens_encode_backwards(void *, u32 *, u32, s32 *, s32, s32);
extern void item_list_release_items(s32, s32);

/*
 * Flushes the entries collected by the writer: it measures them (`ber_tokens_encoded_length`),
 * grows the output buffer when needed (0x803 on failure), encodes them backwards into it
 * (`ber_tokens_encode_backwards`) and passes the bytes to the sink. Parameter arg0 is the writer.
 * Returns 0 or an error.
 */
s32 ber_flush_pending(S_00510BA8_Obj *writer) {
    u32 size;
    s32 info;
    s32 ret;
    void *p;

    if (writer->unk_04 == 0) {
        return 0;
    }
    ret = ber_tokens_encoded_length(&size, &info, writer->nodes);
    if (ret != 0) {
        return ret;
    }
    if (writer->unk_10 < size) {
        if (writer->unk_14 != 0) {
            mem_set_checked(writer->unk_14, 0, writer->unk_10);
        }
        p = lib_realloc(writer->unk_14, size);
        writer->unk_14 = p;
        if (p == 0) {
            return 0x803;
        }
        writer->unk_10 = size;
    }
    ber_tokens_encode_backwards(writer->unk_14, &size, size, &info, writer->nodes, writer->unk_04 - 1);
    item_list_release_items(*(s32 *)writer, 1);
    writer->unk_04 = 0;
    return writer->unk_1C->vt->fn0(writer->unk_1C, writer->unk_14, size);
}
/* localdecomp:end func_L39_00510BA8 */

LINKER_REMNANT("asm/levels", func_L39_00510C88);
