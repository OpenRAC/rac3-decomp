#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L36_00348BB8 */
extern void func_0038D328(void *, void *);
extern void func_0038D028(void *, void *, void *);
extern void func_0038D640(void *, void *, void *);
extern void func_003C48A8(void *, void *);
extern void func_0038D308(void *, void *);
/* Turns the moby by the angles (x, y, z) and shifts its position by how far that rotation moves
   the offset from the moby to pivot. */
void func_L36_00348BB8(u8 *moby, f32 *pivot, f32 x, f32 y, f32 z) {
    vu0_v4 old_matrix[4];
    vu0_v4 turn_matrix[4];
    vu0_v4 new_matrix[4];
    vu0_v4 offset, angles, turned_offset, shift;
    func_0038D328(old_matrix, moby + 0xF0);
    vec_sub_ba(&offset, pivot, moby + 0x10);
    angles.x = x;
    angles.y = y;
    angles.z = z;
    func_0038D328(turn_matrix, &angles);
    func_0038D028(&turned_offset, &offset, turn_matrix);
    vec_sub_ba(&shift, &turned_offset, &offset);
    vec_add_ba(moby + 0x10, moby + 0x10, &shift);
    func_0038D640(new_matrix, old_matrix, turn_matrix);
    func_003C48A8(new_matrix, moby + 0xF0);
    func_0038D308(moby + 0xC0, moby + 0xF0);
}
/* localdecomp:end func_L36_00348BB8 */

LINKER_REMNANT("asm/levels", func_L36_00348CB8);
