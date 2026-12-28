#include "common.h"
#include "names/levels/data_02.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/camera/camera_steer_zone_update.h"
#include "pvars/shared_camera.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/globals_gameplay.h"
#include "structs/cuboid.h"


/* localdecomp:start func_L02_003BBEF8 */
extern struct Hero hero;
extern u8 hero_position[];

extern Cuboid *cuboids;
extern void moby_remove(void *);
extern s32 point_in_cuboid(void *, s32, s32);
extern void fps_cam_init(void *, vu0_v4 *, f32, u8 *, f32);
extern void camera_steer_at(s32, void *, f32, f32);
extern void moby_set_state(void *, s32, s32);

/* Update of a cuboid zone: while the hero is inside, steers the camera along the cuboid and sets
   the hero's +0x238 to 10; after hero state 0x11 inside it, re-initializes the first-person
   camera. Removed if it has no cuboid. */
void camera_steer_zone_update(struct Moby *self) {
    struct CameraSteerZoneVars *vars = self->pvar;
    u8 state = self->state;

    if (state == 0) {
        if (vars->cuboid == -1) {
            moby_remove(self);
            return;
        }
        self->update_dist = 0x20;
        self->state = 1;
    } else if (state == 1) {
        if (vars->unk_04 != 0 && hero.state != 0x11) {
            vars->unk_04 = 0;
            fps_cam_init(hero.look_cam_matrix, &hero.pos, hero.rot.z, (u8 *)hero.body_moby, 0.0f);
        }
        if (point_in_cuboid(hero_position, vars->cuboid, 0) != 0) {
            moby_set_state(self, 2, -1);
        }
    } else if (state == 2) {
        s32 cuboid = vars->cuboid;
        hero.look_lockout = 10;
        camera_steer_at(0, &cuboids[cuboid], DEG_TO_RAD(3.0f), 0.0f);
        if (hero.state == 0x11) {
            vars->unk_04 = 1;
        } else if (hero.ground_frames != 0) {
            vars->unk_04 = 0;
        }
        if (point_in_cuboid(hero_position, vars->cuboid, 0) == 0) {
            moby_set_state(self, 1, -1);
        }
    }
}
/* localdecomp:end func_L02_003BBEF8 */
