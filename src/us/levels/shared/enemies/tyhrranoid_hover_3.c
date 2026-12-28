#include "common.h"
#include "names/us/levels/level_13.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"


/* declared by functions of L13_003ADA98.c, which this file was cut from */

/* localdecomp:start func_L13_003ACE60 */
#include "vu0.h"
extern f32 tyhrranoid_hover_bob_height_us, tyhrranoid_hover_bob_rate_us, tyhrranoid_bank_ease_us;
__asm__(".extern D_L13_001DE70C, 4");
__asm__(".extern D_L13_001DE710, 4");
__asm__(".extern D_L13_001DE71C, 4");
extern void func_L13_0042C000(void *, void *, void *, f32, f32, f32);

typedef struct {
    /* 0x000 */ u8 pad_00[0x204];
    /* 0x204 */ s32 unk_204;
} TyhrranoidHover3Data;


/* Hovers in place: bobs the moby, stops its movement and turning, and eases its tilt back to
   level. */
void tyhrranoid_hover_us(struct Moby *obj) {
    f32 *o = (f32 *)obj;
    u8 *d = obj->pvar;
    f32 k;

    func_L13_0042C000(obj, d + 0x3B0, d + 0x3B4, tyhrranoid_hover_bob_height_us, tyhrranoid_hover_bob_rate_us * DEG_TO_RAD(1.0f) * NTSC_FRAME_TIME, -1.0f);
    qzero(d + 0x1F0);
    k = 1.0f - tyhrranoid_bank_ease_us;
    ((TyhrranoidHover3Data *)d)->unk_204 = 0;
    o[0xF0 / 4] *= k;
    o[0xF4 / 4] *= k;
}
/* localdecomp:end func_L13_003ACE60 */
