#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_03.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_ui.h"
#include "structs/moby.h"
#include "vu0.h"

/* localdecomp:start func_L03_003B7158 */
extern struct Moby *moby_spawn_us(s32, s32);
extern void moby_point_position_us(void *, s32, void *);
extern void particle_emitter_init(u8 *, s32, s32, f32, s32, void *);
extern void ring_shot_particle_update_us(u8 *, void *);
__asm__(".extern D_L03_001DEAC8, 4");
extern s32 ring_shot_emitter_ready_us;
extern u8 ring_shot_emitter_us[8];

typedef struct {
    /* 0x00 */ u8 pad_00[0x68];
    /* 0x68 */ u8 *unk_68;
} RingShotSpawnData;


/* Fires a player shot (class 0x1C16) down the lane at the given joint and speed, creating its
   particle emitter on first use. */
struct Moby *ring_shot_spawn_us(RingShotSpawnData *a0, s32 a1, f32 a2) {
    struct Moby *m = moby_spawn_us(0x1C16, 0x80);
    struct RingShot2Vars *mv;
    struct RingShotVars *pv;
    if (m != 0) {
        mv = m->pvar;
        m->update_dist = 0xFF;
        m->draw_dist = 0x40;
        m->in_view = 1;
        m->parent = a0;
        mv->unk_20 = a2 * 0.0166666675f;
        mv->unk_24 = 0;
        mv->joint = a1;
        pv = a0->unk_68;
        moby_point_position_us(*(void **)pv, a1, &mv->position);
        moby_point_position_us(*(void **)pv, a1 - 0x20, mv);
        mv->owner = *(s32 *)pv;
        m->position = mv->position;
    }
    if (ring_shot_emitter_ready_us == 0) {
        ring_shot_emitter_ready_us = 1;
        particle_emitter_init(ring_shot_emitter_us, 0x1E, 0x14, 2.1f, 2, ring_shot_particle_update_us);
    }
    return m;
}
/* localdecomp:end func_L03_003B7158 */
