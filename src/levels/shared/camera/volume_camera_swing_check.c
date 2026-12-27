#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/level_02.h"
#include "names/levels/shared.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/shared_camera_records.h"
#include "structs/globals_camera.h"


/* declared by functions of L02_003C5150.c, which this file was cut from */
extern struct LevelCameras *level_cameras_florana;
extern s32 hero_state_type[];

/* localdecomp:start func_L02_003C5C48 */
extern u8 hero_body_kind[];
extern struct Hero hero;
extern s32 level_current;
extern void camera_volume_apply(struct Moby *);

/* Per-frame update of a camera swing volume: checks the one-shot, mission and hero-state
   restrictions of its kind, then applies it. Always returns 0. */
s32 volume_camera_swing_check(struct Moby *moby) {
    struct ClassL02_003c5c48Record *vars = level_cameras_florana[*(s16 *)&moby->bsphere_class.y].unk_1C;

    if (vars->unk_48 == 1 && vars->unk_4A != 0) {
        return 0;
    }
    if (vars->unk_2C == 11 && hero_body_kind[0] != 2) {
        return 0;
    }
    if (vars->unk_2C == 1 || vars->unk_2C == 10) {
        if (vars->unk_2E == 0) {
            if (hero.frames_off_any != 0) {
                if (level_current != 14) {
                    return 0;
                }
                if (hero.camera_request != 13) {
                    return 0;
                }
            }
        }
    }
    if (vars->unk_2C == 2 && hero_state_type[0] != 26) {
        vars->unk_2E = 0;
    } else {
        camera_volume_apply(moby);
    }
    return 0;
}
/* localdecomp:end func_L02_003C5C48 */
