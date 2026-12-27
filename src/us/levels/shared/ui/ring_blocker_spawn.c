#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_03.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"

#include "vu0.h"

/* localdecomp:start func_L03_003B50B0 */
typedef struct {
    u8 pad_00[0x10];
    vu0_v4 position;
    u8 state;
    u8 pad21[0xF];
    u8 update_dist;
    u8 in_view;
    s16 draw_dist;
    u8 pad34[0x34];
    u8 *pvar;
    u8 pad6C[0x24];
    u16 h90pad;
    u8 pad92[4];
    s16 state_time;
    u8 pad98[0x20];
    u8 *parent;
} RingBlockerSpawnMobyUs;
typedef struct {
    u8 pad0[0x10];
    vu0_v4 position;
    f32 unk_20;
    s32 unk_24;
    u8 *unk_28;
    u8 pad2C[4];
    u8 *pos;
    s32 unk_34;
    f32 unk_38;
    f32 unk_3C;
    u8 pad40[4];
    f32 unk_44;
    s32 unk_48;
} RingBlockerSpawnVarsUs;
extern f32 D_001DEAA8_sda;
__asm__(".extern D_001DEAA8_sda, 4");
extern f32 D_001DEAA4_sda;
__asm__(".extern D_001DEAA4_sda, 4");
extern s32 D_001DEA78_sda;
__asm__(".extern D_001DEA78_sda, 4");
extern u8 ring_blocker_emitter_us;
extern u8 *moby_spawn_us(s32, s32);
extern void moby_point_position_us(void *, void *, void *);
extern void particle_emitter_init(f32, void *, s32, s32, s32, void *);
extern void ring_blocker_particle_update(void);

typedef struct {
    /* 0x00 */ u8 pad_00[0xF0];
    /* 0xF0 */ f32 unk_F0;
} RingBlockerSpawnData;


/* Spawns a moby (class 0x1C06) attached to a parent, copies the parent's joint positions into it
 * with moby_point_position, and on first use registers a draw hook; returns the new moby or 0. */
RingBlockerSpawnMobyUs *ring_blocker_spawn_us(struct Moby *parent, u8 *pos, f32 f) {
    RingBlockerSpawnMobyUs *o = (RingBlockerSpawnMobyUs *)moby_spawn_us(0x1C06, 0x80);
    RingBlockerSpawnVarsUs *st;
    u8 **ps;
    if (o != 0) {
        o->update_dist = 0xFF;
        o->in_view = 1;
        o->state = 5;
        o->draw_dist = 0x40;
        st = (RingBlockerSpawnVarsUs *)o->pvar;
        o->parent = parent;
        o->state_time = 0;
        st->unk_20 = f * 0.016666668f;
        st->unk_38 = D_001DEAA8_sda;
        st->unk_3C = D_001DEAA4_sda;
        st->unk_24 = 0;
        st->pos = pos;
        st->unk_34 = 0;
        st->unk_48 = 0;
        ps = parent->pvar;
        moby_point_position_us(*ps, pos, &st->position);
        moby_point_position_us(*ps, pos + 0x20, st);
        st->unk_44 = ((RingBlockerSpawnData *)(*ps))->unk_F0;
        st->unk_28 = *ps;
        o->position = st->position;
    }
    if (D_001DEA78_sda == 0) {
        D_001DEA78_sda = 1;
        particle_emitter_init(2.1f, &ring_blocker_emitter_us, 0x1E, 0x14, 0, ring_blocker_particle_update);
    }
    return o;
}
/* localdecomp:end func_L03_003B50B0 */
