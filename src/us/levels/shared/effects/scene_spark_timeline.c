#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_10.h"
#include "names/us/levels/shared.h"
#include "structs/shared_effects_records.h"
#include "structs/globals_movie.h"
#include "structs/effects_types.h"
#include "structs/cutscene.h"

/* localdecomp:start func_L10_00404678 */
extern CutscenePlayback cutscene_scene_us;
extern SceneSparkTimelineView D_L10_001EE490[];
extern u8 scene_arc_curves_zeldrin_us[];
extern void *scene_moby_by_class(s32);
extern void scene_arcs_init(void *);
extern void moby_spark_spray_us(void *);
extern void scene_arc_update(void *, void *);
extern s32 rand_below_us(s32);
extern void draw_callback2_add(void *, void *);

/* Runs one timed effect cue on its object by comparing the current frame with the cue's frame
 * table: starts or continues effects, with random chances, and queues draw callbacks. */
void scene_spark_timeline_us(struct SceneSparkTimelineTiming *c) {
    void *obj;
    s32 i;

    obj = scene_moby_by_class(c->class_id);
    if (obj == 0) {
        return;
    }
    if (cutscene_scene_us.frame == c->unk_04) {
        scene_arcs_init(obj);
    }
    if (cutscene_scene_us.frame >= c->unk_14 && cutscene_scene_us.frame <= c->unk_04) {
        moby_spark_spray_us(obj);
    } else if (cutscene_scene_us.frame >= c->unk_0C && cutscene_scene_us.frame <= c->unk_18) {
        if (rand_below_us(c->unk_1C) == 0) {
            moby_spark_spray_us(obj);
        }
    } else if (cutscene_scene_us.frame >= c->unk_04 && cutscene_scene_us.frame <= c->unk_10) {
        if (rand_below_us(c->unk_20) == 0) {
            moby_spark_spray_us(obj);
            for (i = 0; i < 3; i++) {
                scene_arc_update(obj, &D_L10_001EE490[i]);
                draw_callback2_add(scene_arc_curves_zeldrin_us, 0);
            }
        }
    }
    if ((cutscene_scene_us.frame >= c->unk_04 && cutscene_scene_us.frame <= c->unk_08) || (cutscene_scene_us.frame >= c->unk_0C && cutscene_scene_us.frame <= c->unk_10)) {
        if (rand_below_us(c->unk_24) == 0) {
            for (i = 0; i < 3; i++) {
                scene_arc_update(obj, &D_L10_001EE490[i]);
                draw_callback2_add(scene_arc_curves_zeldrin_us, 0);
            }
        }
    }
}
/* localdecomp:end func_L10_00404678 */
