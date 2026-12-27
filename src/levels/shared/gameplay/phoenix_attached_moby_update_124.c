#include "common.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l03_001df99c.h"
#include "structs/moby.h"
#include "vu0.h"

/* localdecomp:start func_L03_003B2518 */
extern u8 *moby_array;
__asm__(".extern D_L03_001DF99C, 16");
extern f32 D_L03_001DE970;
__asm__(".extern D_L03_001DE970, 4");
extern f32 D_L03_001DE974[];
__asm__(".extern D_L03_001DE974, 16");
extern f32 D_L03_001DE978[];
__asm__(".extern D_L03_001DE978, 16");
extern void moby_point_local(void *, void *, f32, f32, f32);

typedef struct {
    /* 0x000 */ u8 pad_00[0x124];
    /* 0x124 */ s32 unk_124;
} PhoenixAttachedMobyUpdate124Vars;


/* Attaches the moby to the moby whose index is at pvars+0x124: copies that moby's rotation and
   places this one at a fixed offset in its frame. */
void phoenix_attached_moby_update_124(struct Moby *moby) {
    struct Moby *parent = moby_array + (((PhoenixAttachedMobyUpdate124Vars *)moby->pvar)->unk_124 << 8);
    *(vu0_q *)&moby->rotation = *(vu0_q *)&parent->rotation;
    moby_point_local(parent, &moby->position, D_L03_001DE970, D_L03_001DE974[0], D_L03_001DE978[0]);
}
/* localdecomp:end func_L03_003B2518 */
