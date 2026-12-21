#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*net_app_handlers[16])(void *, s32, s32, void *);
extern void (*mp_pre_draw_callbacks[])(s32);
extern void (*mp_post_draw_callbacks[])(s32);
extern void mp_moby_joint_world_matrix(u8 *, s32, u8 *);
extern void func_0029C6F0();
/* --- end of declarations from other files --- */

/* localdecomp:start mp_moby_joint_world_matrix */
#include "vu0.h"
extern void func_0029E078(u8 *, s32, s32 *, u8 *);
extern void mp_scale_vector_xyz(f32 *, void *, f32);
extern void func_002808B8(f32 *, void *);
extern void func_00280920();

/* Port of frontbin's func_003C2EC0. */
/* mp_moby_joint_world_matrix: Write a joint's world matrix to the output. Scale its local
   translation, apply the moby's orientation and add the moby's world position. */
void mp_moby_joint_world_matrix(u8 *moby, s32 jointIndex, u8 *out) {
    s32 joint;
    f32 orientation[16];
    f32 scale;
    joint = jointIndex;
    /* Joint positions use 1024 units per model unit. */
    scale = *(f32 *)(moby + 0x2C) * 0.0009765625f;
    func_0029E078(moby, 1, &joint, out);
    mp_scale_vector_xyz((f32 *)(out + 0x30), out + 0x30, scale);
    func_002808B8(orientation, moby + 0xC0);
    func_00280920(out, orientation, out);
    vec_add_ba(out + 0x30, out + 0x30, moby + 0x10);
}
/* localdecomp:end mp_moby_joint_world_matrix */
LINKER_REMNANT("asm/mp_core/remnants", func_0029C650);
/* Uses the assembler temporary as a color component across shifts and stores, boot_elf 003C7368. */
ASM_FUNC("asm/mp_core/handwritten", func_0029C6B8);
LINKER_REMNANT("asm/mp_core/remnants", func_0029C6E8);
ASM_FUNC("asm/mp_core/handwritten", func_0029C6F0);
