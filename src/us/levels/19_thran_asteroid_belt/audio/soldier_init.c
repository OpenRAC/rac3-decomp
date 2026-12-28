#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_19.h"
#include "names/us/levels/shared.h"
#include "pvars/thran_asteroid_belt.h"
#include "structs/moby.h"
#include "vu0.h"

/* localdecomp:start func_L19_003AFAE0 */
extern s32 D_L19_001E198C_003AFAE0;
extern s32 D_L19_001E1990_003AFAE0;
extern s32 D_L19_001E1984_003AFAE0;
extern s32 D_L19_001E1988_003AFAE0;
__asm__(".extern D_L19_001E1970_003AFAE0, 16");
extern s32 D_L19_001E1970_003AFAE0;
extern s32 rand_below_us(s32);
extern void walker_set_params(struct Moby *a0, f32 a, f32 b, f32 c, f32 d);
extern f32 raycast_down_height_us(void *, s32, void *, f32);
extern u8 *moby_spawn_us(s32, s32);
extern void moby_set_state(void *, s32, s32);
extern void moby_sounds_stop(void *, s32);
extern void moby_anim_blend_us(void *, s32, s32, s32);

/* Initialises a walker moby's variables: shuffles five saved ints into a global list, sets many
 * defaults, walker_set_params, snaps it to the ground, spawns a class 0x1D62 child, and picks its
 * starting state from the saved fields. */
s32 soldier_init_us(struct Moby *self) {
    struct SoldierVars *v = self->pvar;
    s32 a[5];
    s32 i;
    s32 r;
    s32 k;
    s32 t;
    struct Moby *p;

    D_L19_001E1984_003AFAE0 = rand_below_us(2);
    D_L19_001E1988_003AFAE0 = 0;
    D_L19_001E198C_003AFAE0 = -600;
    D_L19_001E1990_003AFAE0 = -600;
    for (i = 0; i < 3; i++)
        a[i] = ((s32 *)v->unk_3B4)[i];
    for (i = 0; i < 2; i++)
        a[i + 3] = ((s32 *)&v->unk_3B4[20])[i];
    k = 0;
    for (i = 5; i > 0; i--) {
        r = rand_below_us(i);
        t = a[r];
        a[r] = a[i - 1];
        (&D_L19_001E1970_003AFAE0)[k++] = t;
    }
    v->reaction.heavy_hit_share = 2.0f;
    v->reaction.state = 0x1D;
    v->reaction.behavior = 3;
    v->reaction.no_flinch = 1;
    v->unk_378 = 1;
    v->reaction.light_hit_share = 0.3f;
    v->clearance = 0.25f;
    v->walker_radius = 1.0f;
    v->step_up = 1.0f;
    v->step_down = 1.75f;
    v->max_slope = DEG_TO_RAD(95.0f);
    v->turn_limit = DEG_TO_RAD(20.0f);
    v->gravity = 0.0027222223579883575f;
    v->unk_370 = 1;
    v->walker_flags |= 0x10;
    walker_set_params(self, 0.004166666883975267f, 0.125f, DEG_TO_RAD(24.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(720.0f) * NTSC_FRAME_TIME);
    v->damage.look_distance = 0x14;
    v->damage.look_height = 0xE;
    if (v->damage.max_health == 0) {
        v->damage.max_health = 100;
        v->damage.health = 100.0f;
    }
    v->damage.suckable = 0;
    self->position.z = raycast_down_height_us(&self->position, 0, 0, 0.5f);
    v->damage.aim_height = 2.0f;
    v->damage.life_state = 1;
    v->damage.suckable = 0;
    p = moby_spawn_us(0x1D62, 0);
    v->child = p;
    p->position = *(vu0_v4 *)&self->position;
    if (v->moby_index != -1) {
        moby_set_state(self, 2, 4);
        self->mode_flags = (self->mode_flags | 0x41) & 0xEFFF;
        self->collision = 0;
        moby_sounds_stop(self, 1);
    } else if (v->unk_3A8 != 0) {
        moby_set_state(self, 5, 0);
        self->mode_flags = (self->mode_flags | 0x41) & 0xEFFF;
        self->collision = 0;
        moby_sounds_stop(self, 1);
    } else if (v->unk_3AA != 0) {
        moby_set_state(self, 4, 0);
    } else {
        moby_set_state(self, 1, 0);
    }
    moby_anim_blend_us(self, 0, 0, 0);
    self->bangles = 0x1EFF;
    v->current_point = -1;
    v->unk_382 = 4;
    v->state = 12;
    return 0;
}
/* localdecomp:end func_L19_003AFAE0 */
