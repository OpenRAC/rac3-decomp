#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/weapons_types.h"
#include "structs/moby.h"

/*
 * NTSC-U version of `small_carrier_seat_riders` in
 * src/levels/01_veldin/weapons/small_carrier_update.c. Constants changed from PAL to NTSC-U: 6 ->
 * 7.
 */
/* localdecomp:start func_L01_003BBDC0 */
extern u8 *moby_array_base_veldin_us;
__asm__(".extern D_L01_001E009C, 16");
__asm__(".extern D_L01_001E009C, 16");
extern s32 D_001E00D8_sda;
__asm__(".extern D_001E00D8_sda, 4");
extern s16 *moby_groups_us[];
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern void moby_attach_to_joint(void *, void *, s32, s32);

/* Switches the mobys linked to the moby's two slots (0x324 and 0x328) to animation 5 or 0 depending
 * on class (0x16BD or 0x16E4), then attaches each one to the caller by index. */
void small_carrier_seat_riders_us(void *a0, SmallCarrierRiderLinks *p) {
    struct Moby *r;
    s16 *q;
    s32 i;
    if (p->moby_index != -1) {
        r = (struct Moby *)(moby_array_base_veldin_us + (p->moby_index << 8));
        if (r->cur_seq != 5) moby_anim_blend_us(r, 5, 0, 7);
        moby_attach_to_joint(a0, r, 1, 0);
        r->collision = 0;
    }
    if (p->moby_group_index != -1) {
        i = 0;
        q = moby_groups_us[p->moby_group_index];
        while ((p->moby_group_index & 0xFF) != 0xFF && p->moby_group_index <= D_001E00D8_sda && q != 0 && (q[-1] >= 0 || q == moby_groups_us[p->moby_group_index])) {
            r = (struct Moby *)(moby_array_base_veldin_us + ((*(u16 *)q & 0x7FFF) << 8));
            if (r == 0) break;
            switch (r->oclass) {
            case 0x16BD:
                if (r->cur_seq != 0) moby_anim_blend_us(r, 0, 0, 7);
                break;
            case 0x16E4:
                if (r->cur_seq != 5) moby_anim_blend_us(r, 5, 0, 7);
                break;
            }
            if (r->oclass == 0x16BD || r->oclass == 0x16E4) {
                moby_attach_to_joint(a0, r, i + 2, 0);
                i++;
                r->collision = 0;
            }
            q++;
        }
    }
}
/* localdecomp:end func_L01_003BBDC0 */
