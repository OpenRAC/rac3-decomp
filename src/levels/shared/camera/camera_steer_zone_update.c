#include "common.h"
#include "names/levels/data_02.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_02.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/camera/camera_steer_zone_update.h"

typedef union { u8 b[0x2A00]; s32 i[0xA80]; f32 f[0xA80]; u8 *ptr[0xA80]; } Hero_003BBEF8;
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_003BBEF8;
typedef struct { u8 b[0x80]; } E_003BBEF8;

/* localdecomp:start func_L02_003BBEF8 */
extern Hero_003BBEF8 hero;
extern u8 hero_position[];

extern E_003BBEF8 *cuboids;
extern void moby_remove(void *);
extern s32 point_in_cuboid(void *, s32, s32);
extern void fps_cam_init(void *, V4_003BBEF8 *, f32, u8 *, f32);
extern void camera_steer_at(s32, void *, f32, f32);
extern void moby_set_state(void *, s32, s32);

/* Update of a cuboid zone: while the hero is inside, steers the camera along the cuboid and sets
   the hero's +0x238 to 10; after hero state 0x11 inside it, re-initializes the first-person
   camera. Removed if it has no cuboid. */
void camera_steer_zone_update(u8 *self) {
    s32 *vars = *(s32 **)(self + 0x68);
    u8 state = self[0x20];

    if (state == 0) {
        if (vars[0] == -1) {
            moby_remove(self);
            return;
        }
        self[0x30] = 0x20;
        self[0x20] = 1;
    } else if (state == 1) {
        if (vars[1] != 0 && hero.i[0x971] != 0x11) {
            vars[1] = 0;
            fps_cam_init(hero.b + 0x1540, (V4_003BBEF8 *)(hero.b + 0x80), hero.f[0x26], hero.ptr[0x970], 0.0f);
        }
        if (point_in_cuboid(hero_position, vars[0], 0) != 0) {
            moby_set_state(self, 2, -1);
        }
    } else if (state == 2) {
        s32 cuboid = vars[0];
        hero.i[0x8E] = 10;
        camera_steer_at(0, &cuboids[cuboid], 0.05235988f, 0.0f);
        if (hero.i[0x971] == 0x11) {
            vars[1] = 1;
        } else if (hero.i[0xD8] != 0) {
            vars[1] = 0;
        }
        if (point_in_cuboid(hero_position, vars[0], 0) == 0) {
            moby_set_state(self, 1, -1);
        }
    }
}
/* localdecomp:end func_L02_003BBEF8 */
