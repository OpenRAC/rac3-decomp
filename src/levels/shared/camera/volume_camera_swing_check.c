#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/level_02.h"
#include "names/levels/shared.h"

typedef struct {
    u8 pad0[0x50];
    u8 *p50;
    u8 pad54[0x460 - 0x54];
} Ent_003C5150;
typedef struct {
    u8 pad0[0x1C];
    u8 *st;
} LevelCameraVolumeEntry;

/* declared by functions of L02_003C5150.c, which this file was cut from */
extern LevelCameraVolumeEntry *level_cameras_florana;
extern s32 hero_state_type[];

/* localdecomp:start func_L02_003C5C48 */
typedef struct {
    char pad0[0x36C];
    s16 f36C;
    char pad1[0x280C - 0x36E];
    s32 f280C;
} CameraSwingHeroView;
extern u8 hero_body_kind[];
extern CameraSwingHeroView hero;
extern s32 level_current;
extern void camera_volume_apply(u8 *);

/* Per-frame update of a camera swing volume: checks the one-shot, mission and hero-state
   restrictions of its kind, then applies it. Always returns 0. */
s32 func_L02_003C5C48(u8 *moby) {
    u8 *vars = level_cameras_florana[*(s16 *)(moby + 0x84)].st;

    if (*(s16 *)(vars + 0x48) == 1 && *(s16 *)(vars + 0x4A) != 0) {
        return 0;
    }
    if (*(s16 *)(vars + 0x2C) == 11 && hero_body_kind[0] != 2) {
        return 0;
    }
    if (*(s16 *)(vars + 0x2C) == 1 || *(s16 *)(vars + 0x2C) == 10) {
        if (*(s16 *)(vars + 0x2E) == 0) {
            if (hero.f36C != 0) {
                if (level_current != 14) {
                    return 0;
                }
                if (hero.f280C != 13) {
                    return 0;
                }
            }
        }
    }
    if (*(s16 *)(vars + 0x2C) == 2 && hero_state_type[0] != 26) {
        *(s16 *)(vars + 0x2E) = 0;
    } else {
        camera_volume_apply(moby);
    }
    return 0;
}
/* localdecomp:end func_L02_003C5C48 */
