#include "common.h"
#include "names/levels/data_12.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "vu0.h"


/* declared by functions of L12_003D2E60.c, which this file was cut from */
extern void turret_l12_destroy(struct Moby *, u8 *, s32);

/* localdecomp:start func_L12_003D3538 */
extern s32 explosion_spawn(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                             s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void moby_play_sound(s32, s32, void *);
extern void moby_break_apart(void *m, s32 a, void *b, s32 c, s32 d, f32 x0, f32 x1, f32 x2,
                              f32 x3, f32 x4, u8 e, f32 x5, f32 x6, s32 f, s32 g);
extern void moby_killed(void *, s32, s32);
extern u8 zero_vector[];

typedef struct {
    /* 0x00 */ u8 pad_00[0x40];
    /* 0x40 */ f32 unk_40;
} TurretL12DestroyPvars;


/* Kills the turret. With flag set it first spawns an explosion, plays a sound and throws debris. */
void turret_l12_destroy(struct Moby *moby, u8 *pvars, s32 explode) {
    vu0_v4 pos;

    if (explode) {
        pos = *(vu0_v4 *)&moby->position;
        pos.z += ((TurretL12DestroyPvars *)pvars)->unk_40;
        explosion_spawn(&pos, 1, 0x19, 0x14, 0x14, 0x14, 0x2D, 2,
                          moby->scale / moby->pclass->scale, 0.0f, 0.0f, 2.0f,
                          1, 1, 1, 0, 1, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF,
                          0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
        moby_play_sound(1, 0, moby);
        moby_break_apart(moby, 0x1F, zero_vector, 1, 0x23, -1.0f, 3.0f, 6.0f, 3.0f, 6.0f,
                          0xFF, -1.0f, -1.0f, 0xB4, 0);
    }
    moby_killed(moby, 0, 3);
}
/* localdecomp:end func_L12_003D3538 */
