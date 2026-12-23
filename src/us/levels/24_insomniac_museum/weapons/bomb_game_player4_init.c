#include "common.h"
#include "names/us/levels/level_24.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L24_003B8160 (src/levels/24_insomniac_museum/L24_003B7820.c) */
typedef int u128_t __attribute__((mode(TI)));
extern void func_L24_003B7A70_003B6568(u8 *);
extern void moby_set_state(void *, s32, s32);
extern void func_003BE4F0(void *, s32, s32, s32);
typedef struct { u8 p0[0x10]; s32 w10; u8 p14[0x30]; u16 h44; } BombGamePlayerClass;
typedef struct {
    u8 p0[0x24]; BombGamePlayerClass *p24; u8 p28[0xC]; u16 h34; u8 p36[0xD];
    u8 b43; u8 p44[0x24]; u8 *p68; u8 p6C[0x2C]; s32 w98;
} BombGamePlayerMoby;
extern s32 D_L24_001DD5C4_003B6568;
extern f32 D_L24_001DD5C0_003B6568;
extern f32 D_L24_001DD5BC;
extern void walker_set_params(void *, f32, f32, f32, f32);
extern void func_003BE4F0(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern void func_003BE4F0(void *, s32, s32, s32);
extern void walker_set_params(void *, f32, f32, f32, f32);
extern void bomb_game_player4_init(u8 *);
extern void moby_set_state(void *, s32, s32);
extern void func_003BE4F0(void *, s32, s32, s32);

/* localdecomp:start func_L24_003B6568 */
/* log: v1 from func_L24_003B7A70_003B6568 (same file), offsets +0x40 */
typedef struct {
    u8 p0[0x70]; f32 f70; f32 f74; f32 f78; f32 f7C; f32 f80; u8 p84[0x18]; f32 f9C; f32 fA0;
    u8 pA4[0xC4]; s32 w168; f32 f16C;
} BombGamePlayer4Vars;

void bomb_game_player4_init(u8 *a0) {
    BombGamePlayerMoby *m = (BombGamePlayerMoby *)a0;
    BombGamePlayer4Vars *p;
    m->h34 &= ~0x41;
    m->h34 |= m->p24->h44 & 0x1000;
    m->w98 = m->p24->w10;
    p = (BombGamePlayer4Vars *)m->p68;
    p->f74 = 0.1f;
    p->f70 = 0.5f;
    p->f78 = 0.5f;
    p->f7C = 1.0f;
    p->f80 = 0.7853982f;
    p->fA0 = 0.34906584f;
    p->f9C = 0.0027222223579883575f;
    p->w168 = D_L24_001DD5C4_003B6568;
    p->f16C = D_L24_001DD5C0_003B6568;
    *(u128_t *)((u8 *)p + 0x190) = *(u128_t *)(a0 + 0x10);
    walker_set_params(m, D_L24_001DD5BC, D_L24_001DD5BC, 0.41887906193733215f, 0.41887906193733215f);
    if (m->b43 != 0) func_003BE4F0(m, 0, 0, 4);
    moby_set_state(m, 1, -1);
}
/* localdecomp:end func_L24_003B6568 */
