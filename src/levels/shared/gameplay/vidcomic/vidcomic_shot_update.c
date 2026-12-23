#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_30.h"
#include "names/levels/shared.h"

typedef int u128_t __attribute__((mode(TI)));

/* localdecomp:start func_L30_0034BE60 */
#include "vu0.h"

typedef struct {
    vu0_v4 pos;
    u8 pad10[0x1A];
    u16 h2A;
    u8 pad2C[0x14];
} VidcomicShotProbe;

extern char *vidcomic_coll_hit_moby __attribute__((section(".data")));
extern f32 angle_add(f32, f32);
extern void moby_set_state(char *, s32, s32);
extern void damage_info_fill(void *, char *, s32, f32, char *);
extern s32 coll_line(void *, void *, s32, char *, void *);
extern s32 coll_sphere_push(void *, s32, char *, f32);
extern s32 timer_tick(void *);
extern void ball_damage_pushed(char *, void *, s32, s32, s32, s32, f32, f32, f32);
extern void light_release(void *);
extern void moby_remove(char *);
void vidcomic_shot_light_update(char *);
void vidcomic_shot_emit_particles(char *);

/* Update of a vid-comic shot: flies along its velocity until it hits the world or its timer runs
   out, damages what it hits unless that is its shooter or a moby of class 0x15F9, then removes
   itself and its light. */
void vidcomic_shot_update(char *moby) {
    char *pvars = *(char **)(moby + 0x68);
    VidcomicShotProbe probe;
    char *hit_moby;

    switch (*(u8 *)(moby + 0x20)) {
    case 0:
        *(s32 *)(pvars + 0x28) = -1;
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        *(f32 *)(moby + 0xF0) = angle_add(*(f32 *)(moby + 0xF0), 0.12566371f);
        vec_add_ba(&probe.pos, moby + 0x10, pvars);
        damage_info_fill(probe.pad10, moby, 1, *(f32 *)(pvars + 0x18), pvars);
        probe.h2A = *(u16 *)(moby + 0xAA);
        if (coll_line(moby + 0x10, &probe, 0, moby, probe.pad10) == 0
            && coll_sphere_push(moby + 0x10, 0, moby, 0.3f) == 0
            && timer_tick(pvars + 0x10) == 0) {
            *(vu0_q *)(moby + 0x10) = *(vu0_q *)&probe.pos;
        } else {
            hit_moby = vidcomic_coll_hit_moby;
            if (hit_moby == 0) {
                moby_set_state(moby, 2, -1);
                return;
            }
            if (hit_moby != *(char **)(pvars + 0x14) && *(s16 *)(hit_moby + 0xAA) != 0x15F9) {
                ball_damage_pushed(moby, moby + 0x10, 1, 0, 1, 0, 0.5f, *(f32 *)(pvars + 0x18), 1.0f);
                moby_set_state(moby, 2, -1);
                return;
            }
            *(vu0_q *)(moby + 0x10) = *(vu0_q *)&probe.pos;
        }
        break;
    case 2:
        light_release(pvars + 0x28);
        moby_remove(moby);
        return;
    }
    vidcomic_shot_light_update(moby);
    vidcomic_shot_emit_particles(moby);
}
/* localdecomp:end func_L30_0034BE60 */
