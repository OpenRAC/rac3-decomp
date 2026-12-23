#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_00510B58 */
extern u8 ber_end_of_contents_bytes[];

typedef struct S_00510B58_Obj S_00510B58_Obj;
typedef struct {
    s32 (*fn0)(S_00510B58_Obj *, u8 *, s32);
} S_00510B58_Vt;
struct S_00510B58_Obj {
    S_00510B58_Vt *vt;
    s32 unk4;
    s32 pad[5];
    S_00510B58_Obj *unk1C;
};

/* ber_end_indefinite: Writes the two zero bytes that end an indefinite length value, once, and clears the pending flag.
 * Parameter arg0 is the writer. Returns 0 when nothing was pending, or the sink result. */
s32 ber_end_indefinite(S_00510B58_Obj *writer) {
    if (writer->unk4 != 1) {
        return 0;
    }
    writer->unk4 = 0;
    writer = writer->unk1C;
    return writer->vt->fn0(writer, ber_end_of_contents_bytes, 2);
}
/* localdecomp:end func_L39_00510B58 */
