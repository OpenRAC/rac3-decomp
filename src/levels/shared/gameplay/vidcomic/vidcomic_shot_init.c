#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_31.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L31_003A11E0 */
extern f32 vidcomic_l31_shot_scale;
extern void moby_sounds_stop(u8 *, s32);
/* Initializes a shot: sets its scale (smaller for secondary shots, which also lose their
   collision and sounds) and two parameters at +0xC and +0xE of its pvars. */
void vidcomic_shot_init(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 104);
    f32 scale = 1.0f;
    if (*(s32 *)(vars + 60) == 0) {
        scale = *(f32 *)(vars + 96);
    }
    *(f32 *)(moby + 44) = *(f32 *)(*(u8 **)(moby + 36) + 36) * vidcomic_l31_shot_scale * scale;
    if (*(s32 *)(vars + 60) == 0) {
        *(s32 *)(moby + 152) = 0;
        *(u16 *)(moby + 52) = (*(u16 *)(moby + 52) | 0x41) & 0xEFFF;
        moby_sounds_stop(moby, 1);
    }
    *(s16 *)(vars + 12) = 4;
    *(s16 *)(vars + 14) = 15;
}
/* localdecomp:end func_L31_003A11E0 */

/* localdecomp:start func_L31_003A1270 */
typedef struct {
    u8 pad[0x68];
    u8 *w68;
} VidcomicShotRemoveMoby;

extern void light_release(void *);
extern void moby_remove(VidcomicShotRemoveMoby *);

/* Removes a shot, first releasing its light if it is a primary one. */
void vidcomic_shot_remove(VidcomicShotRemoveMoby *moby) {
    u8 *vars = moby->w68;
    if (*(s32 *)(vars + 60)) light_release(vars + 84);
    moby_remove(moby);
}
/* localdecomp:end func_L31_003A1270 */
