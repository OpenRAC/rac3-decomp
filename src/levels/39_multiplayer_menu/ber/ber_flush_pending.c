#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_00510BA8 */
typedef struct S_00510BA8_Obj S_00510BA8_Obj;
typedef struct {
    s32 (*fn0)(S_00510BA8_Obj *, void *, u32);
} S_00510BA8_Vt;
struct S_00510BA8_Obj {
    S_00510BA8_Vt *vt;
    s32 unk4;
    s32 pad8;
    s32 unkC;
    u32 unk10;
    void *unk14;
    s32 pad18;
    S_00510BA8_Obj *unk1C;
};

extern s32 ber_tokens_encoded_length(u32 *, s32 *, s32);
extern void mem_set_checked(void *, s32, s32);
extern void *lib_realloc(void *, u32);
extern void ber_tokens_encode_backwards(void *, u32 *, u32, s32 *, s32, s32);
extern void item_list_release_items(s32, s32);

/* ber_flush_pending: Flushes the entries collected by the writer: it measures them (`ber_tokens_encoded_length`), grows the output buffer when needed (0x803 on failure), encodes them backwards into it (`ber_tokens_encode_backwards`) and passes the bytes to the sink.
 * Parameter arg0 is the writer. Returns 0 or an error. */
s32 ber_flush_pending(S_00510BA8_Obj *writer) {
    u32 size;
    s32 info;
    s32 ret;
    void *p;

    if (writer->unk4 == 0) {
        return 0;
    }
    ret = ber_tokens_encoded_length(&size, &info, writer->unkC);
    if (ret != 0) {
        return ret;
    }
    if (writer->unk10 < size) {
        if (writer->unk14 != 0) {
            mem_set_checked(writer->unk14, 0, writer->unk10);
        }
        p = lib_realloc(writer->unk14, size);
        writer->unk14 = p;
        if (p == 0) {
            return 0x803;
        }
        writer->unk10 = size;
    }
    ber_tokens_encode_backwards(writer->unk14, &size, size, &info, writer->unkC, writer->unk4 - 1);
    item_list_release_items(*(s32 *)writer, 1);
    writer->unk4 = 0;
    return writer->unk1C->vt->fn0(writer->unk1C, writer->unk14, size);
}
/* localdecomp:end func_L39_00510BA8 */

LINKER_REMNANT("asm/levels", func_L39_00510C88);
