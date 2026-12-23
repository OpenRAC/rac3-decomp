#include "common.h"
#include "names/us/mp_core.h"

/* NTSC-U version of func_0029BF88 (src/mp_core/moby/read_reaction_sequence.c): 0.02 -> 0.0166667; 0.0004 -> 0.000277778 */

extern void mp_read_reaction_sequence_us();

/* localdecomp:start func_U_0029BF18 */
typedef struct { u8 pad[0x48]; void *a[1]; } ReactionModelUs;
void mp_read_reaction_sequence_us(void *arg0, s32 arg1, f32 *arg2, f32 *arg3, f32 *arg4, f32 *arg5, f32 *arg6, f32 *arg7, f32 *arg_sp0, u8 *arg_sp8) {
    u8 temp_3_2;
    void *temp_3;
    ReactionModelUs *s;

    s = *(ReactionModelUs **)((u8 *)arg0 + 0x24);
    temp_3 = (*(void **)((u8 *)s->a[arg1] + 0x14));
    if (temp_3 != 0) {
        *arg2 = (*(f32 *)((u8 *)temp_3 + 8)) * 0.0166666675f;
        *arg3 = (*(f32 *)((u8 *)temp_3 + 0xC)) * 0.0166666675f;
        *arg4 = (*(f32 *)((u8 *)temp_3 + 0x10)) * 0.000277777785f;
        *arg5 = (*(f32 *)((u8 *)temp_3 + 0x14)) * 0.000277777785f;
        *arg_sp0 = (*(f32 *)((u8 *)temp_3 + 4)) * 0.000277777785f;
        *arg6 = (*(f32 *)((u8 *)temp_3 + 0x18));
        *arg7 = (*(f32 *)((u8 *)temp_3 + 0x1C));
        temp_3_2 = (*(u8 *)((u8 *)temp_3 + 1));
        if (temp_3_2 != 0) {
            *arg_sp8 = temp_3_2;
        }
    }
}
/* localdecomp:end func_U_0029BF18 */
