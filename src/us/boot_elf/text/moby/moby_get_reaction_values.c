#include "common.h"
#include "names/us/boot_elf.h"
#include "structs/boot_elf_records.h"
#include "vu0.h"
#include "structs/moby_types.h"

/*
 * NTSC-U version of `moby_get_reaction_values`: (boot_elf): 0.02 -> 0.0166667; 0.0004 ->
 * 0.000277778.
 */

void matrix_transpose_rotation(MobySpaceMatrix *, void *);
void vec_rotate_by_matrix(void *, void *, MobySpaceMatrix *);
extern void moby_get_reaction_values_boot_us();

typedef struct {
    /* 0x00 */ u8 pad_00[0x24];
    /* 0x24 */ void *unk_24;
} MobyGetReactionValuesData;


/* localdecomp:start func_U_003C6530 */
/* Reads the reaction values of one animation sequence of a moby, scaled to per-frame units,
   without random variation. Writes nothing if the sequence has no reaction data, and leaves the
   keyframe alone if it is 0. */
void moby_get_reaction_values_boot_us(MobyGetReactionValuesData *arg0, s32 arg1, f32 *arg2, f32 *arg3, f32 *arg4, f32 *arg5, f32 *arg6, f32 *arg7, f32 *arg_sp0, u8 *arg_sp8) {
    u8 temp_3_2;
    struct MobyGetReactionRecord2 *temp_3;
    ReactionModelUs *s;

    s = (arg0->unk_24);
    temp_3 = (((ReactionModelUsA *)s->a[arg1])->unk_14);
    if (temp_3 != 0) {
        *arg2 = (temp_3->unk_08) * 0.0166666675f;
        *arg3 = (temp_3->unk_0C) * 0.0166666675f;
        *arg4 = (temp_3->unk_10) * 0.000277777785f;
        *arg5 = (temp_3->unk_14) * 0.000277777785f;
        *arg_sp0 = (temp_3->unk_04) * 0.000277777785f;
        *arg6 = (temp_3->unk_18);
        *arg7 = (temp_3->unk_1C);
        temp_3_2 = (temp_3->unk_01);
        if (temp_3_2 != 0) {
            *arg_sp8 = temp_3_2;
        }
    }
}
/* localdecomp:end func_U_003C6530 */
