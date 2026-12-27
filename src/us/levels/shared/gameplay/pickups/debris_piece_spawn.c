#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "common.h"
#include "vu0.h"

typedef struct {
    float a[4];
    float b[4];
} BoltCoinSpinPair;
typedef struct {
    float scale;
    float unk_04;
    float unk_08;
    float pitch;
    float f;
    float speed;
    s32 bolts;
} BoltCoinKind;
typedef struct {
    /* 0x00 */ f32 scale;
    /* 0x04 */ u8 pad4[8];
    /* 0x0C */ f32 pitch;
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 speed;
    /* 0x18 */ s32 bolts;
} Kind;
extern u8 D_L01_001DFE80[] __attribute__((section(".sdata")));
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
extern struct Moby *moby_spawn_us(s32, s32);
extern f32 func_L01_004408C0_002FB638(f32, f32);
extern void moby_set_colour(struct Moby *, s32, s32, s32);
extern void moby_update_bounds_us(struct Moby *);
#include "vu0.h"
#include "vu0.h"


/* localdecomp:start func_L01_002FB638 */
struct Moby *debris_piece_spawn_us(vu0_q *position, vu0_q *origin, s32 life, s32 mode, s32 flag, s32 value) {
    struct Moby *moby = moby_spawn_us(0x7A, 0x80);
    struct DebrisPieceVars *vars;
    if (moby) {
        vars = moby->pvar;
        moby->update_dist = 0xFF;
        moby->draw_dist = 0xFF;
        moby->in_view = 1;
        moby->opacity = 0x80;
        vars->bounces = value;
        moby_set_colour(moby, 0x7F, 0x7F, 0x7F);
        *(vu0_q *)&moby->position = *position;
        *(vu0_q *)&vars->unk_00 = *origin;
        vars->angle = func_L01_004408C0_002FB638(0.104719765f, 0.209439531f);
        vars->angle2 = func_L01_004408C0_002FB638(0.104719765f, 0.209439531f);
        vars->life_18 = life;
        vars->life_1A = life;
        if (mode == 2) {
            mode = 1;
            vars->mode = mode;
        }
        if (mode == 0) moby->scale *= func_L01_004408C0_002FB638(0.5f, 0.75f);
        vars->scale = moby->scale;
        moby->class_byte = mode | (flag << 1);
        moby_update_bounds_us(moby);
    }
    return moby;
}
/* localdecomp:end func_L01_002FB638 */
