#include "common.h"
#include "names/levels/level_03.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l03_001df99c.h"

/* localdecomp:start func_L03_003B18E0 */
typedef int u128_t __attribute__((mode(TI)));
extern u8 *moby_array;
__asm__(".extern D_L03_001DF99C, 16");
extern f32 crew_member3_attach_offset_x;
__asm__(".extern D_L03_001DE930, 4");
extern f32 crew_member3_attach_offset_y[];
__asm__(".extern D_L03_001DE934, 16");
extern f32 crew_member3_attach_offset_z[];
__asm__(".extern D_L03_001DE938, 16");
extern void moby_point_local(void *, void *, f32, f32, f32);

/* Attaches the moby to the moby whose index is at pvars+0x120: copies that moby's rotation and
   places this one at a fixed offset in its frame. */
void crew_member3_attach(u8 *moby) {
    u8 *parent = moby_array + (*(s32 *)(*(u8 **)(moby + 0x68) + 0x120) << 8);
    *(u128_t *)(moby + 0xF0) = *(u128_t *)(parent + 0xF0);
    moby_point_local(parent, moby + 0x10, crew_member3_attach_offset_x, crew_member3_attach_offset_y[0], crew_member3_attach_offset_z[0]);
}
/* localdecomp:end func_L03_003B18E0 */
