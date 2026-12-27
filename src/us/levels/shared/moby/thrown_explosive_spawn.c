#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "vu0.h"
#include "structs/moby.h"

/* localdecomp:start func_L08_003A81D8 */
typedef struct ThrownExplosiveSpawnMoby {
    u8 pad0[0x10];
    vu0_q pos;
    u8 unk_20;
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
    u8 *unk_68;
    u8 pad6C[0xB8 - 0x6C];
    u8 *unk_B8;
    u8 padBC[0xF0 - 0xBC];
    f32 rot[3];
    s32 unk_FC;
} ThrownExplosiveSpawnMoby;

typedef struct ThrownExplosiveVars {
    vu0_q pos;
    s32 unk_10;
    s32 unk_14;
    s32 unk_18;
    s32 pad1C;
    f32 unk_20;
    s32 pad24;
    f32 unk_28;
} ThrownExplosiveVars;

extern ThrownExplosiveSpawnMoby *moby_spawn_us(s32, s32);
extern f32 rand_range_us(f32, f32);
extern void moby_update_bounds_us(ThrownExplosiveSpawnMoby *);
extern s32 D_L08_001DE2F0_003A81D8;
__asm__(".extern D_L08_001DE2F0_003A81D8, 4");
extern s32 D_L08_001DE2E8_003A81D8;
__asm__(".extern D_L08_001DE2E8_003A81D8, 4");

/* Spawns a thrown explosive (moby class 0x1A98) at a position with a velocity, random orientation
   and the given owner, which its collision ignores. f12 is probably its damage and f13 its
   gravity. Returns the moby, or 0 if none was free. */
ThrownExplosiveSpawnMoby *thrown_explosive_spawn_us(u8 *a0, u8 *a1, u8 *a2, f32 f12, f32 f13) {
    ThrownExplosiveSpawnMoby *m = moby_spawn_us(0x1A98, 0x80);
    ThrownExplosiveVars *d;
    s32 t;

    if (m != 0) {
        m->unk_30 = 0xFF;
        m->unk_32 = 0x1FF;
        m->unk_23 = 0x70;
        m->unk_34 |= 0x2000;
        m->unk_31 = 1;
        m->unk_20 = 0;
        d = (ThrownExplosiveVars *)m->unk_68;
        m->unk_2C = *(f32 *)&((struct Moby *)m->unk_24)->pclass * 0.35f;
        if (a2 != 0) {
            m->unk_B8 = a2;
        }
        m->pos = *(vu0_q *)a0;
        *(vu0_q *)d = *(vu0_q *)a1;
        t = D_L08_001DE2F0_003A81D8;
        d->unk_28 = f13;
        d->unk_10 = t;
        d->unk_18 = D_L08_001DE2E8_003A81D8;
        d->unk_20 = f12;
        d->unk_14 = 0;
        m->rot[0] = rand_range_us(-3.14159274f, 3.14159274f);
        m->rot[1] = rand_range_us(-3.14159274f, 3.14159274f);
        m->rot[2] = rand_range_us(-3.14159274f, 3.14159274f);
        m->unk_FC = 0;
        moby_update_bounds_us(m);
    }
    return m;
}
/* localdecomp:end func_L08_003A81D8 */
