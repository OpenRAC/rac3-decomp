#include "common.h"
#include "names/levels/data_13.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_13.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "structs/enemies_types.h"

/* localdecomp:start func_L13_003AF7F0 */
extern s16 *moby_groups[];
extern s32 moby_group_last_index;
__asm__(".extern D_L13_001DF5D8, 16");
extern struct Moby *moby_array;
__asm__(".extern D_L13_001DF59C, 16");
/* Returns the first class 0x1B39 moby in group g that is in the dormant state 0x25, or 0 if
   there is none. */
struct Moby *tyhrranoid_find_dormant(s32 group) {
    s16 *member = moby_groups[group];

    while ((group & 0xFF) != 0xFF && group <= moby_group_last_index && member != 0 && (member[-1] >= 0 || member == moby_groups[group])) {
        struct Moby *moby = &moby_array[*member & 0x7FFF];
        if (moby == 0) break;
        if (moby->oclass == 0x1B39 && moby->state == 0x25) {
            return moby;
        }
        member++;
    }
    return 0;
}
/* localdecomp:end func_L13_003AF7F0 */

/* localdecomp:start func_L13_003AF8C0 */
#include "vu0.h"


extern f32 tyhrranoid_appear_forward_speed;
__asm__(".extern D_L13_001DE6F0, 4");
extern f32 tyhrranoid_appear_start_scale;
__asm__(".extern D_L13_001DE6F4, 4");
extern f32 tyhrranoid_appear_start_alpha;
__asm__(".extern D_L13_001DE6FC, 4");
extern void mat3_from_euler_vu0(void *, void *);
extern void vec_scale(void *, void *, f32);
extern void moby_set_state(void *, s32, s32);

/* Brings a dormant Tyhrranoid in at the given position and yaw: restores collision, starts it
   small and transparent with a forward velocity, and enters the appearing state 0x26. */
void tyhrranoid_appear(struct Moby *moby, vu0_v4 *position, f32 yaw, s32 value) {
    vu0_v4 rotation;
    DormantTyhrranoidVars *pvars;

    qzero(&rotation);
    pvars = moby->pvar;
    rotation.z = yaw;
    ((TyhrranoidFindDormantView *)moby)->unk_10 = *position;
    ((TyhrranoidFindDormantView *)moby)->rotation = rotation;
    mat3_from_euler_vu0(moby->matrix, &rotation);
    moby->mode_flags = (moby->mode_flags & 0xFFBE);
    moby->mode_flags |= ((TyhrranoidClassView *)moby->pclass)->unk_44 & 0x1000;
    moby->collision = ((TyhrranoidClassView *)moby->pclass)->collision;
    pvars->unk_3DC = tyhrranoid_appear_start_scale;
    moby->scale = ((TyhrranoidClassView *)moby->pclass)->unk_24 * pvars->unk_3DC;
    pvars->unk_3D8 = value;
    vec_scale(pvars->unk_1F0, moby->matrix, tyhrranoid_appear_forward_speed * 0.020000001f);
    pvars->unk_200 = tyhrranoid_appear_forward_speed * 0.020000001f;
    moby->opacity = (s32)(tyhrranoid_appear_start_alpha * 0.020000001f * 127.0f);
    moby->mode_flags |= 0x2800;
    moby_set_state(moby, 0x26, 0);
}
/* localdecomp:end func_L13_003AF8C0 */
