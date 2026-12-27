#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "vu0.h"
#include "structs/moby.h"

/* localdecomp:start func_L31_0034E0F0 */
typedef struct {
    /* 0x00 */ u8 pad[0x14];
    /* 0x14 */ s32 kind;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ u8 pad20[4];
    /* 0x24 */ s32 unk_24;
} VidcomicWeaponPickupVars;
extern struct Moby *moby_spawn(s32, s32);
extern s32 class_sound_play(s32, s32, struct Moby *, s32);
/* Spawns a class 0x1677 moby at the given position, stores the four settings in its pvars and
   plays its first sound. Returns the moby, or 0 if none could be spawned. */
struct Moby *vidcomic_weapon_pickup_spawn(vu0_q *position, s32 kind, s32 setting_18, s32 setting_1c, s32 setting_24) {
    struct Moby *moby = moby_spawn(5751, 48);
    if (moby == 0) {
        return 0;
    } else {
        VidcomicWeaponPickupVars *vars;
        moby->update_dist = 255;
        moby->draw_dist = 64;
        vars = *(VidcomicWeaponPickupVars **)&moby->pvar;
        *(vu0_q *)&moby->position = *position;
        vars->kind = kind;
        vars->unk_18 = setting_18;
        vars->unk_1C = setting_1c;
        vars->unk_24 = setting_24;
        moby->state = 0;
        class_sound_play(1, 0, moby, 5751);
    }
    return moby;
}
/* localdecomp:end func_L31_0034E0F0 */
