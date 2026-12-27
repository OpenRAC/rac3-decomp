#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_09.h"
#include "names/us/levels/shared.h"
#include "structs/shared_vehicles_records.h"
#include "common.h"
#include "vu0.h"
#include "structs/particle.h"
extern int func_L09_00459DD0_003C6408(int, int);
#include "vu0.h"
extern f32 fast_cos_us(f32);
extern f32 fast_sin_us(f32);
#include "vu0.h"
#include "vu0.h"
extern float func_L09_00459E18_003C6408(float, float);
#include "vu0.h"
#include "vu0.h"
#include "structs/globals_gameplay.h"


/* localdecomp:start func_L09_003C6408 */
#include "vu0.h"

__asm__(".extern D_L09_001DE9D4, 4");
__asm__(".extern D_L09_001DE9D8, 4");
extern f32 hover_vehicle_splash_size_us;
extern f32 hover_vehicle_droplet_size_us;

extern struct ParticleTextureLists particle_texture_lists_tyhrranosis_us;
extern s32 func_L09_0046FD10_003C6408(void *, s32, f32);
extern f32 func_L09_00459E18_003C6408(f32, f32);
extern void fx_ring_spawn_level(void *, s32, f32, f32);
extern void func_L09_00480F38_003C6408(void *, void *, s32, f32, f32);
extern f32 func_L09_00459ED0_003C6408(void);
extern s32 func_L09_00459DD0_003C6408(s32, s32);
extern struct Particle *particle_spawn_spinning_sprite(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32);

/* If the vehicle is near the view, spawns n1 rings, n2 ripples and n3 flying droplets around the
   point offset by a1, probably a splash while it sinks. */
void hover_vehicle_splash_spawn_us(struct HoverVehicleSplashRecord *a0, f32 *a1, s32 n2, s32 n3, s32 n1) {
    vu0_v4 q;
    vu0_v4 v;
    vu0_v4 vel;
    vu0_v4 pos;
    f32 r, ang, spd;
    s32 i, j;
    struct Particle *e;
    vu0_v4 *pv;

    q = a0->unk_10;
    q.w = 5.0f;
    if (func_L09_0046FD10_003C6408(&q, 0, 32.0f) > 0) {
        for (i = 0; i < n1; i++) {
            vec_add_ab(&v, a1, &a0->unk_10);
            fx_ring_spawn_level(&v, 3, func_L09_00459E18_003C6408(hover_vehicle_splash_size_us * 0.75f, hover_vehicle_splash_size_us * 1.25f), 1.025f);
        }
        for (i = 0; i < n2; i++) {
            pv = &v;
            v.x = a0->unk_10.x + a1[0] + func_L09_00459E18_003C6408(-0.3f, 0.3f);
            v.y = a0->unk_10.y + a1[1] + func_L09_00459E18_003C6408(-0.3f, 0.3f);
            v.z = a0->unk_10.z + a1[2];
            r = func_L09_00459E18_003C6408(0.3f, 0.6f);
            func_L09_00480F38_003C6408(pv, a1 + 2, -1, r * hover_vehicle_splash_size_us * 0.5f, 5250.0f);
        }
        for (j = 0; j < n3; j++) {
            ang = func_L09_00459ED0_003C6408();
            spd = func_L09_00459E18_003C6408(0.0333333351f, 0.100000009f);
            vel.x = fast_cos_us(ang) * spd;
            vel.y = fast_sin_us(ang) * spd;
            vel.z = func_L09_00459E18_003C6408(0.0833333358f, 0.13333334f);
            pos.x = a0->unk_10.x + a1[0] + vel.x * 8.0f;
            pos.y = a0->unk_10.y + a1[1] + vel.x * 8.0f;
            pos.z = a0->unk_10.z + a1[2] - func_L09_00459E18_003C6408(0.0f, 0.2f);
            e = particle_spawn_spinning_sprite(&pos, &vel, (func_L09_00459DD0_003C6408(60, 120)), 2, 0x80808080, 0x808080, 0,
                                  hover_vehicle_droplet_size_us * 210000.0f,
                                  func_L09_00459E18_003C6408(hover_vehicle_droplet_size_us * 0.5f, hover_vehicle_droplet_size_us) * 210000.0f, 10.0f);
            if (e != 0) {
                e->blend = 0x44;
                e->texture = *particle_texture_lists_tyhrranosis_us.unk_8C;
            }
        }
    }
}
/* localdecomp:end func_L09_003C6408 */
