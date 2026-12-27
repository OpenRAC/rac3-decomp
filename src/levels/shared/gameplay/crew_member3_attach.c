#include "common.h"
#include "names/levels/level_03.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l03_001df99c.h"
#include "structs/moby.h"
#include "vu0.h"

/* localdecomp:start func_L03_003B18E0 */
extern u8 *moby_array;
__asm__(".extern D_L03_001DF99C, 16");
extern f32 crew_member3_attach_offset_x;
__asm__(".extern D_L03_001DE930, 4");
extern f32 crew_member3_attach_offset_y[];
__asm__(".extern D_L03_001DE934, 16");
extern f32 crew_member3_attach_offset_z[];
__asm__(".extern D_L03_001DE938, 16");
extern void moby_point_local(void *, void *, f32, f32, f32);

typedef struct {
    /* 0x000 */ u8 pad_00[0x120];
    /* 0x120 */ s32 unk_120;
} CrewMember3AttachVars;


/* Attaches the moby to the moby whose index is at pvars+0x120: copies that moby's rotation and
   places this one at a fixed offset in its frame. */
void crew_member3_attach(struct Moby *moby) {
    struct Moby *parent = moby_array + (((CrewMember3AttachVars *)moby->pvar)->unk_120 << 8);
    *(vu0_q *)&moby->rotation = *(vu0_q *)&parent->rotation;
    moby_point_local(parent, &moby->position, crew_member3_attach_offset_x, crew_member3_attach_offset_y[0], crew_member3_attach_offset_z[0]);
}
/* localdecomp:end func_L03_003B18E0 */
