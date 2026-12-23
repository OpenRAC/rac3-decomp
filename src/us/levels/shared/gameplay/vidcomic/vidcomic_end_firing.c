#include "common.h"
#include "names/us/levels/shared.h"

typedef struct {
    u8 pad0[0x43];
    u8 kind;
} VidcomicRecoilBody;

typedef struct {
    u8 pad0[0xC08];
    s32 flags;
    u8 pad1[0x1AC0 - 0xC0C];
    s32 active;
    u8 pad2[0x25C0 - 0x1AC4];
    VidcomicRecoilBody *part;
    s32 mode;
    u8 pad3[0x25CC - 0x25C8];
    s32 pending;
    u8 pad4[0x25E9 - 0x25D0];
    u8 changed;
    u8 pad5[0x25EB - 0x25EA];
    u8 disabled;
} VidcomicHeroRecoilView;

/* localdecomp:start func_L30_004E2E08 */
extern VidcomicHeroRecoilView hero_us;
extern void func_L30_004DC648(s32, s32, f32);

/* When bit 2 of the hero's flags is set and not disabled, calls func_L30_004DC648 for part kinds
 * 19, 22, 25, 28 or 31, and clears the changed flag; also clears it when a change is pending but
 * inactive. */
void vidcomic_end_firing_us(void) {
    if (((*(VidcomicHeroRecoilView *)&hero_us).flags & 2) != 0 &&
        (*(VidcomicHeroRecoilView *)&hero_us).disabled == 0) {
        s32 kind = (*(VidcomicHeroRecoilView *)&hero_us).part->kind;
        if (kind == 19 || kind == 22 || kind == 25 || kind == 28 || kind == 31) {
            func_L30_004DC648((*(VidcomicHeroRecoilView *)&hero_us).part->kind - 2, 0, 4.0f);
        }
        (*(VidcomicHeroRecoilView *)&hero_us).changed = 0;
    }
    if ((*(VidcomicHeroRecoilView *)&hero_us).pending != 0) {
        if ((*(VidcomicHeroRecoilView *)&hero_us).active == 0) {
            (*(VidcomicHeroRecoilView *)&hero_us).changed = 0;
        }
    }
}
/* localdecomp:end func_L30_004E2E08 */
