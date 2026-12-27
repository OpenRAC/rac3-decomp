#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_30.h"
#include "names/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"


/* localdecomp:start func_L30_0034BE60 */
#include "vu0.h"

typedef struct {
    vu0_v4 pos;
    u8 pad10[0x1A];
    u16 oclass;
    u8 pad2C[0x14];
} VidcomicShotProbe;

extern char *vidcomic_coll_hit_moby __attribute__((section(".data")));
extern f32 angle_add(f32, f32);
extern void moby_set_state(struct Moby *, s32, s32);
extern void damage_info_fill(void *, struct Moby *, s32, f32, struct VidcomicShot3Vars *);
extern s32 coll_line(void *, void *, s32, struct Moby *, void *);
extern s32 coll_sphere_push(void *, s32, struct Moby *, f32);
extern s32 timer_tick(void *);
extern void ball_damage_pushed(struct Moby *, void *, s32, s32, s32, s32, f32, f32, f32);
extern void light_release(void *);
extern void moby_remove(struct Moby *);
void vidcomic_shot_light_update(struct Moby *);
void vidcomic_shot_emit_particles(struct Moby *);

/* Update of a vid-comic shot: flies along its velocity until it hits the world or its timer runs
   out, damages what it hits unless that is its shooter or a moby of class 0x15F9, then removes
   itself and its light. */
void vidcomic_shot_update(struct Moby *moby) {
    struct VidcomicShot3Vars *pvars = moby->pvar;
    VidcomicShotProbe probe;
    struct Moby *hit_moby;

    switch (moby->state) {
    case 0:
        pvars->light_handle = -1;
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        moby->rotation.x = angle_add(moby->rotation.x, 0.12566371f);
        vec_add_ba(&probe.pos, &moby->position, pvars);
        damage_info_fill(probe.pad10, moby, 1, pvars->damage, pvars);
        probe.oclass = moby->oclass;
        if (coll_line(&moby->position, &probe, 0, moby, probe.pad10) == 0
            && coll_sphere_push(&moby->position, 0, moby, 0.3f) == 0
            && timer_tick(pvars->unk_10) == 0) {
            moby->position = probe.pos;
        } else {
            hit_moby = vidcomic_coll_hit_moby;
            if (hit_moby == 0) {
                moby_set_state(moby, 2, -1);
                return;
            }
            if (hit_moby != pvars->unk_14 && hit_moby->oclass != 0x15F9) {
                ball_damage_pushed(moby, &moby->position, 1, 0, 1, 0, 0.5f, pvars->damage, 1.0f);
                moby_set_state(moby, 2, -1);
                return;
            }
            moby->position = probe.pos;
        }
        break;
    case 2:
        light_release(&pvars->light_handle);
        moby_remove(moby);
        return;
    }
    vidcomic_shot_light_update(moby);
    vidcomic_shot_emit_particles(moby);
}
/* localdecomp:end func_L30_0034BE60 */
