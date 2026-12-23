#include "common.h"
#include "names/levels/data_10.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_10.h"
#include "names/levels/shared.h"

typedef struct { u8 pad[0x34]; s32 frame; } S_Game;
typedef struct { u8 pad[0xB0]; } S_Rec;

/* declared by functions of L10_00407268.c, which this file was cut from */
extern u8 scene_arc_curves_zeldrin[];

/* localdecomp:start func_L10_004079E0 */
/* PAL port of the NTSC-U match src/us/levels/func_L10_00404678.c */

extern S_Game cutscene_scene;

extern u8 scene_arc_curves_zeldrin[];
extern void *scene_moby_by_class(s32);
extern void scene_arcs_init(s32);
extern void moby_spark_spray(void *);
extern void scene_arc_update(void *, void *);
extern s32 rand_below(s32);
extern void draw_callback2_add(void *, void *);
extern void scene_arcs_draw(void);

/* Runs the scripted spark and lightning effect on a scene moby according to the scene's frame
   counter. timing[0] is the moby's class, timing[1] to [6] are frame numbers in 60 Hz units, and
   timing[7] to [9] are one-in-n chances for the random bursts. */
void scene_spark_timeline(s32 *timing) {
    void *moby;
    s32 i;

    moby = scene_moby_by_class(timing[0]);
    if (moby == 0) {
        return;
    }
    if (cutscene_scene.frame == (timing[1] * 5 + 2) / 6) {
        scene_arcs_init(moby);
    }
    if (cutscene_scene.frame >= (timing[5] * 5 + 2) / 6 && cutscene_scene.frame <= (timing[1] * 5 + 2) / 6) {
        moby_spark_spray(moby);
    } else if (cutscene_scene.frame >= (timing[3] * 5 + 2) / 6 && cutscene_scene.frame <= (timing[6] * 5 + 2) / 6) {
        if (rand_below(timing[7]) == 0) {
            moby_spark_spray(moby);
        }
    } else if (cutscene_scene.frame >= (timing[1] * 5 + 2) / 6 && cutscene_scene.frame <= (timing[4] * 5 + 2) / 6) {
        if (rand_below(timing[8]) == 0) {
            moby_spark_spray(moby);
            for (i = 0; i < 3; i++) {
                scene_arc_update(moby, &((S_Rec *)scene_arc_curves_zeldrin)[i]);
                draw_callback2_add(scene_arcs_draw, 0);
            }
        }
    }
    if ((cutscene_scene.frame >= (timing[1] * 5 + 2) / 6 && cutscene_scene.frame <= (timing[2] * 5 + 2) / 6) || (cutscene_scene.frame >= (timing[3] * 5 + 2) / 6 && cutscene_scene.frame <= (timing[4] * 5 + 2) / 6)) {
        if (rand_below(timing[9]) == 0) {
            for (i = 0; i < 3; i++) {
                scene_arc_update(moby, &((S_Rec *)scene_arc_curves_zeldrin)[i]);
                draw_callback2_add(scene_arcs_draw, 0);
            }
        }
    }
}
/* localdecomp:end func_L10_004079E0 */
