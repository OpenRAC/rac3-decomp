#include "common.h"
#include "names/us/levels/level_05.h"
#include "names/us/levels/shared.h"
#include "structs/shared_movie_records.h"
#include "structs/globals_movie.h"
#include "structs/cutscene.h"

/* localdecomp:start func_L05_0041A6E8 */
typedef struct {
    u8 pad_0[0x20];
    void *unk_20;
    u8 pad_24[0xC];
    s32 unk_30;
} Tbl;


typedef struct {
    u8 pad_0[0x3C];
    s32 unk_3C;
} Ent;

extern f32 D_L05_001D6B44;
__asm__(".extern D_L05_001D6B44, 4");
extern s32 D_L05_001D6AB0;
__asm__(".extern D_L05_001D6AB0, 4");
extern u8 D_L05_001D6AA5;
__asm__(".extern D_L05_001D6AA5, 1");
extern u8 D_L05_001D6AA4;
__asm__(".extern D_L05_001D6AA4, 1");
extern s32 D_L05_001D6B88;
__asm__(".extern D_L05_001D6B88, 4");
extern s32 D_L05_001D6B70;
__asm__(".extern D_L05_001D6B70, 4");
extern s32 D_L05_001D6BA0;
__asm__(".extern D_L05_001D6BA0, 4");
extern s32 D_L05_001D6BB8;
__asm__(".extern D_L05_001D6BB8, 4");
extern s32 D_L05_001D6B74;
extern s32 level_current_us;
extern Tbl D_L05_002E92E0;
extern CutscenePlayback playing_scene_daxx_us;
extern u8 D_L05_002E9330[];
extern Ent D_L05_002E93A0;
extern u8 D_L05_002E9400[];
extern u8 D_L05_002E9460[];
extern void cutscene_screen_setup_us(void *, void *, void *, s32, s32, s32, s32);
extern void cutscene_screen_setup_corners_us(void *, void *, void *, s32);

/* Picks a target and parameters from the current mode (case 0, 1 or 2 of a level-state field) and a
 * threshold compare, then calls `cutscene_screen_setup_us` or `cutscene_screen_setup_corners_us` with them when the game mode
 * is 5. */
void daxx_scene_screen_select_us(void) {
    void *obj = 0;
    void *src = 0;
    struct Picture *dst = 0;
    struct CutsceneScreenSetupRecord *other = 0;
    s32 flag = 0;

    D_L05_001D6B44 = 1.0f;
    D_L05_002E92E0.unk_20 = &D_L05_001D6AB0;
    D_L05_002E92E0.unk_30 = 1;
    D_L05_001D6AA5 = 0;
    if (level_current_us == 5) {
        switch (playing_scene_daxx_us.slot) {
        case 0:
            other = D_L05_002E9330;
            dst = &D_L05_001D6B88;
            if (playing_scene_daxx_us.frame < D_L05_001D6B74) {
                dst = &D_L05_001D6B70;
            }
            break;
        case 1:
            D_L05_001D6B44 = -1.0f;
            if (playing_scene_daxx_us.frame < D_L05_002E93A0.unk_3C) {
                obj = &D_L05_002E93A0;
            } else {
                obj = D_L05_002E9400;
            }
            break;
        case 2:
            D_L05_001D6AA4 = 1;
            other = D_L05_002E9460;
            if (playing_scene_daxx_us.frame >= D_L05_001D6BB8) {
                flag = 1;
            } else {
                dst = &D_L05_001D6BA0;
            }
            src = &D_L05_001D6BB8;
            break;
        }
    }
    if (obj != 0) {
        cutscene_screen_setup_us(obj, dst, src, flag, 0, 1, 0);
    } else if (other != 0) {
        cutscene_screen_setup_corners_us(other, dst, src, flag);
    }
}
/* localdecomp:end func_L05_0041A6E8 */
