#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_23.h"
#include "names/us/levels/shared.h"
#include "pvars/holostar_studios_clank.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/weapons_types.h"

/*
 * NTSC-U version of `holostar_boss_init` in
 * src/levels/23_holostar_studios_clank/weapons/holostar_projectile_spawn.c: 60 Hz timers (40, 80
 * frames).
 */
/* localdecomp:start func_L23_003B2090 */
typedef struct Moby_3B2090 Moby_3B2090;

extern Moby_3B2090 *holostar_boss_moby;
extern void moby_set_state(void *, s32, s32);
extern u16 holostar_boss_default_health;
__asm__(".extern D_L23_001DE370, 4");
extern f32 holostar_boss_radius_us;
__asm__(".extern D_L23_001DE368, 4");
extern s32 D_L23_001DDFE0_003B2090;

extern f32 raycast_down_height_us(void *, s32, s32, f32);

/* Initializes the boss: health (reduced by 10% per step of `holostar_fight_phase2_entries`, down
   to a quarter), movement and animation settings and its saved positions, then sets state 1. */
void holostar_boss_init(struct Moby *self)
{
    struct HolostarBossVars *v = self->pvar;
    f32 f;
    f32 s;

    v->damage.look_distance = 0x14;
    v->damage.look_height = 0xE;
    if (v->damage.max_health == 0)
        v->damage.max_health = holostar_boss_default_health;
    if (D_L23_001DDFE0_003B2090 > 0) {
        f = 1.0f - D_L23_001DDFE0_003B2090 * 0.1f;
#ifdef VERSION_KR
        s = f > 0.25f ? f : 0.25f;
#else
        if (f > 0.25f)
            s = f;
        else
            s = 0.25f;
#endif
        v->damage.max_health = v->damage.max_health * s;
    }
    v->damage.health = v->damage.max_health;
    v->damage.hit_sound = 1;
    v->unk_2DC = 0;
    v->walker.radius = holostar_boss_radius_us;
    v->damage.aim_height = 3.5f;
    v->unk_2E0 = 0x28;
    v->unk_2E4 = 0x50;
    v->unk_2B8 = 1.0f;
    v->unk_300 = 0;
    v->unk_2A4 = DEG_TO_RAD(50.0f);
    v->walker.clearance = holostar_boss_radius_us;
    v->unk_304 = 0;
    v->walker.max_slope = DEG_TO_RAD(80.0f);
    v->walker.flags = 1;
    v->walker.step_up = 1.0f;
    v->walker.step_down = 1.0f;
    v->rotation_z = self->rotation.z;
    v->unk_30C = 0;
    v->unk_318 = 0;
    v->unk_31C = 0;
    v->unk_324 = 0;
    v->unk_328 = 0;
    v->unk_32C = 0;
    v->unk_330 = 0;
    v->unk_334 = 0;
    v->unk_314 = -1;
    v->unk_33C = 0;
    v->max_health = v->damage.max_health;
    v->unk_340 = 0;
    v->unk_344 = 0;
    v->unk_348 = 0;
    v->unk_34C = 0;
    *(vu0_v4 *)&v->start_position = *(vu0_v4 *)&self->position;
    *(vu0_v4 *)&v->unk_360 = *(vu0_v4 *)&self->position;
    *(vu0_v4 *)&v->pos = *(vu0_v4 *)&self->position;
    v->pos.z = raycast_down_height_us(&v->pos, 0, 0, 0.5f);
    v->unk_390 = -1;
    v->unk_380 = 0;
    v->unk_384 = 0;
    v->unk_388 = 0;
    v->unk_38C = 0;
    v->unk_398 = 0;
    self->draw_dist = 0xF0;
    self->update_dist = 0xF0;
    self->bangles = 0xFF;
    holostar_boss_moby = (Moby_3B2090 *)self;
    moby_set_state(self, 1, 0);
}
/* localdecomp:end func_L23_003B2090 */
