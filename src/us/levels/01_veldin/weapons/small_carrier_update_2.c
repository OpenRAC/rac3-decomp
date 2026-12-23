#include "common.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L01_003BD608 (src/levels/01_veldin/L01_003BCDF8.c): 6 -> 7 */
/* localdecomp:start func_L01_003BBDC0 */
typedef struct { u8 p0[0x43]; u8 b43; u8 p44[0x54]; s32 f98; u8 p9C[0xE]; s16 hAA; } SmallCarrierRider;
typedef struct { u8 p0[0x324]; s32 f324; s32 f328; } SmallCarrierRiderLinks;
extern u8 *moby_array_base_veldin_us;
__asm__(".extern D_L01_001E009C, 16");
extern u8 *moby_array_base_veldin_us;
__asm__(".extern D_L01_001E009C, 16");
extern s32 D_001E00D8_sda;
__asm__(".extern D_001E00D8_sda, 4");
extern s16 *moby_groups_us[];
extern void func_003BE4F0(void *, s32, s32, s32);
extern void moby_attach_to_joint(void *, void *, s32, s32);

/* Switches the mobys linked to the moby's two slots (0x324 and 0x328) to animation 5 or 0 depending
 * on class (0x16BD or 0x16E4), then attaches each one to the caller by index. */
void small_carrier_seat_riders_us(void *a0, SmallCarrierRiderLinks *p) {
    SmallCarrierRider *r;
    s16 *q;
    s32 i;
    if (p->f324 != -1) {
        r = (SmallCarrierRider *)(moby_array_base_veldin_us + (p->f324 << 8));
        if (r->b43 != 5) func_003BE4F0(r, 5, 0, 7);
        moby_attach_to_joint(a0, r, 1, 0);
        r->f98 = 0;
    }
    if (p->f328 != -1) {
        i = 0;
        q = moby_groups_us[p->f328];
        while ((p->f328 & 0xFF) != 0xFF && p->f328 <= D_001E00D8_sda && q != 0 && (q[-1] >= 0 || q == moby_groups_us[p->f328])) {
            r = (SmallCarrierRider *)(moby_array_base_veldin_us + ((*(u16 *)q & 0x7FFF) << 8));
            if (r == 0) break;
            switch (r->hAA) {
            case 0x16BD:
                if (r->b43 != 0) func_003BE4F0(r, 0, 0, 7);
                break;
            case 0x16E4:
                if (r->b43 != 5) func_003BE4F0(r, 5, 0, 7);
                break;
            }
            if (r->hAA == 0x16BD || r->hAA == 0x16E4) {
                moby_attach_to_joint(a0, r, i + 2, 0);
                i++;
                r->f98 = 0;
            }
            q++;
        }
    }
}
/* localdecomp:end func_L01_003BBDC0 */
