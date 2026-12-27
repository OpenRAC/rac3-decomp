#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_08.h"
#include "names/levels/shared.h"
#include "vu0.h"
#include "structs/moby.h"


/* localdecomp:start func_L08_003AA088 */
typedef struct ThrownExplosiveSpawnMoby {
    u8 pad0[0x10];
    vu0_q pos;
    u8 state;
    u8 pad21[2];
    u8 unk_23;
    u8 *unk_24;
    u8 pad28[4];
    f32 unk_2C;
    u8 unk_30;
    u8 unk_31;
    u16 unk_32;
    u16 unk_34;
    u8 pad36[0x68 - 0x36];
    u8 *pvars;
    u8 pad6C[0xB8 - 0x6C];
    u8 *owner;
    u8 padBC[0xF0 - 0xBC];
    f32 rot[3];
    s32 unk_FC;
} ThrownExplosiveSpawnMoby;

typedef struct ThrownExplosiveVars {
    vu0_q pos;
    s32 color_timer;
    s32 unk_14;
    s32 fuse_timer;
    s32 pad1C;
    f32 damage;
    s32 pad24;
    f32 gravity;
} ThrownExplosiveVars;

extern struct Moby *moby_spawn(s32, s32);
extern f32 rand_range(f32, f32);
extern void moby_update_bounds(ThrownExplosiveSpawnMoby *);
extern s32 thrown_explosive_tint_frames;
__asm__(".extern D_L08_001DE2B0, 4");
extern s32 thrown_explosive_fuse_frames;
__asm__(".extern D_L08_001DE2A8, 4");

/* Spawns a thrown explosive (moby class 0x1A98) at a position with a velocity, random
   orientation and the given owner, which its collision ignores. f12 is probably its damage and
   f13 its gravity. Returns the moby, or 0 if none was free. */
ThrownExplosiveSpawnMoby *thrown_explosive_spawn(u8 *position, u8 *velocity, u8 *owner, f32 damage, f32 gravity) {
    struct Moby *moby = moby_spawn(0x1A98, 0x80);
    ThrownExplosiveVars *pvars;

    if (moby != 0) {
        moby->update_dist = 0xFF;
        moby->draw_dist = 0x1FF;
        moby->mode_flags |= 0x2000;
        moby->in_view = 1;
        moby->opacity = 0x70;
        moby->state = 0;
        pvars = (ThrownExplosiveVars *)moby->pvar;
        moby->scale = moby->pclass->scale * 0.35f;
        if (owner != 0) {
            moby->parent = owner;
        }
        *(vu0_q *)&moby->position = *(vu0_q *)position;
        *(vu0_q *)pvars = *(vu0_q *)velocity;
        pvars->color_timer = (thrown_explosive_tint_frames * 5 + 2) / 6;
        pvars->fuse_timer = thrown_explosive_fuse_frames;
        pvars->gravity = gravity;
        pvars->damage = damage;
        pvars->unk_14 = 0;
        moby->rotation.x = rand_range(-3.14159274f, 3.14159274f);
        moby->rotation.y = rand_range(-3.14159274f, 3.14159274f);
        moby->rotation.z = rand_range(-3.14159274f, 3.14159274f);
        *(s32 *)&moby->rotation.w = 0;
        moby_update_bounds(moby);
    }
    return moby;
}
/* localdecomp:end func_L08_003AA088 */
