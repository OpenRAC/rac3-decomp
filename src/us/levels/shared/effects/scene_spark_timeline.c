#include "common.h"
#include "names/us/levels/level_10.h"
#include "names/us/levels/shared.h"

/* localdecomp:start func_L10_00404678 */
typedef struct { u8 pad[0x34]; s32 frame; } S_Game;
extern S_Game cutscene_scene_us;
typedef struct { u8 pad[0xB0]; } S_Rec;
extern S_Rec D_L10_001EE490[];
extern u8 scene_arc_curves_zeldrin_us[];
extern void *scene_moby_by_class(s32);
extern void scene_arcs_init(void *);
extern void moby_spark_spray(void *);
extern void scene_arc_update(void *, void *);
extern s32 func_0037E1D8(s32);
extern void draw_callback2_add(void *, void *);

/* Runs one timed effect cue on its object by comparing the current frame with the cue's frame
 * table: starts or continues effects, with random chances, and queues draw callbacks. */
void scene_spark_timeline(s32 *c) {
    void *obj;
    s32 i;

    obj = scene_moby_by_class(c[0]);
    if (obj == 0) {
        return;
    }
    if (cutscene_scene_us.frame == c[1]) {
        scene_arcs_init(obj);
    }
    if (cutscene_scene_us.frame >= c[5] && cutscene_scene_us.frame <= c[1]) {
        moby_spark_spray(obj);
    } else if (cutscene_scene_us.frame >= c[3] && cutscene_scene_us.frame <= c[6]) {
        if (func_0037E1D8(c[7]) == 0) {
            moby_spark_spray(obj);
        }
    } else if (cutscene_scene_us.frame >= c[1] && cutscene_scene_us.frame <= c[4]) {
        if (func_0037E1D8(c[8]) == 0) {
            moby_spark_spray(obj);
            for (i = 0; i < 3; i++) {
                scene_arc_update(obj, &D_L10_001EE490[i]);
                draw_callback2_add(scene_arc_curves_zeldrin_us, 0);
            }
        }
    }
    if ((cutscene_scene_us.frame >= c[1] && cutscene_scene_us.frame <= c[2]) || (cutscene_scene_us.frame >= c[3] && cutscene_scene_us.frame <= c[4])) {
        if (func_0037E1D8(c[9]) == 0) {
            for (i = 0; i < 3; i++) {
                scene_arc_update(obj, &D_L10_001EE490[i]);
                draw_callback2_add(scene_arc_curves_zeldrin_us, 0);
            }
        }
    }
}
/* localdecomp:end func_L10_00404678 */
