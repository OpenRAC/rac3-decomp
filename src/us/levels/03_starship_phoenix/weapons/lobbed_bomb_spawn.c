#include "common.h"
#include "names/us/levels/level_03.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L03_0039DB68 (src/levels/03_starship_phoenix/L03_0039DB68.c) */
/* localdecomp:start func_L03_0039C408 */
#include "vu0.h"
typedef int Q_0039DB68 __attribute__((mode(TI)));
typedef struct { vu0_v4 dir; s32 i10; s32 i14; s32 i18; s32 i1C; f32 f20; u8 b24; } LobbedBombVars;
typedef struct {
    u8 pad0[0x10]; vu0_v4 pos; u8 b20; u8 pad21[0xF]; u8 b30; u8 b31; s16 h32; u16 h34;
    u8 pad36[0x68 - 0x36]; LobbedBombVars *p68; u8 pad6C[0xB8 - 0x6C]; void *pB8; u8 padBC[0xF0 - 0xBC];
    f32 fF0; f32 fF4; f32 fF8; s32 iFC;
} LobbedBombMoby;
extern s32 D_001DE3E0_sda;
__asm__(".extern D_001DE3E0_sda, 4");
extern s32 D_001DE3E8_sda;
__asm__(".extern D_001DE3E8_sda, 4");
extern LobbedBombMoby *func_003BCFB0(s32, s32);
extern void func_00388830(void *, void *, f32);
extern f32 ballistic_launch_vz(f32 *a, f32 *b, f32 *out, f32 d, f32 e);
extern f32 func_0037E250(f32, f32);
extern void func_003C26C8(void *);

/* Spawns a projectile moby (class 0x1960) from one point towards another: computes the flat
 * direction scaled by speed and a launch z, stores it with random rotations, links an optional
 * parent, and updates bounds. Returns the moby or 0. */
LobbedBombMoby *lobbed_bomb_spawn_us(vu0_v4 *from, vu0_v4 *to, u8 *parent, s32 a3, s32 a4, f32 speed, f32 f) {
    LobbedBombMoby *m = func_003BCFB0(0x1960, 0x80);
    LobbedBombVars *v;
    vu0_v4 dir;
    if (m != 0) {
        m->b30 = 0xFF;
        m->h32 = 0x1FF;
        v = m->p68;
        m->b31 = 1;
        m->b20 = 1;
        if (parent != 0) {
            m->pB8 = parent;
            parent[0xBC] = 0;
            v->b24 = 0;
        }
        vec_sub_ba(&dir, to, from);
        dir.z = 0.0f;
        func_00388830(&dir, &dir, speed);
        dir.z = ballistic_launch_vz(&from->x, &to->x, 0, speed, -0.0027222224f);
        *(Q_0039DB68 *)&m->pos = *(Q_0039DB68 *)from;
        *(Q_0039DB68 *)&v->dir = *(Q_0039DB68 *)&dir;
        v->i10 = D_001DE3E0_sda;
        v->f20 = f;
        v->i1C = a3;
        v->i18 = a4;
        v->i14 = D_001DE3E8_sda;
        m->fF0 = func_0037E250(-3.1415927f, 3.1415927f);
        m->fF4 = func_0037E250(-3.1415927f, 3.1415927f);
        m->fF8 = func_0037E250(-3.1415927f, 3.1415927f);
        m->iFC = 0;
        m->h34 |= 0x10;
        func_003C26C8(m);
    }
    return m;
}
/* localdecomp:end func_L03_0039C408 */
