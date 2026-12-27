#include "common.h"
#include "names/levels/level_31.h"
#include "names/levels/shared.h"
#include "structs/moby.h"


/* localdecomp:start func_L31_0034A968 */
typedef struct {
    f32 unk_00;
    s16 unk_04;
    char pad6[0x10 - 0x6];
    f32 unk_10;
    char pad14[0x50 - 0x14];
    char motion[0x70 - 0x50];
    s32 unk_70;
    char pad74[0x80 - 0x74];
    s32 unk_80;
    char pad84[0x90 - 0x84];
    f32 unk_90;
    f32 unk_94;
    f32 unk_98;
} Vars;

typedef struct {
    char pad0[0x24];
    f32 unk_24;
} Class;


extern f32 vidcomic_thrower_default_size;
extern f32 vidcomic_thrower_default_throw_speed_x;
extern f32 vidcomic_thrower_default_throw_speed_z;
extern void vidcomic_motion_reset(struct Moby *, void *);

/* Initialises the throwing enemy's variables: scaled radius default, health, motion record and
   default throw speeds. */
void vidcomic_thrower_init(struct Moby *moby) {
    Vars *vars = moby->pvar;

    if (vars->unk_10 <= 0.0f) {
        vars->unk_10 = vidcomic_thrower_default_size * moby->scale / ((Class *)moby->pclass)->unk_24;
    }
    vars->unk_00 = vars->unk_04;
    vidcomic_motion_reset(moby, vars->motion);
    vars->unk_70 = 1;
    if (vars->unk_90 <= 0.0f) {
        vars->unk_90 = vidcomic_thrower_default_throw_speed_x;
    }
    if (vars->unk_94 <= 0.0f) {
        vars->unk_94 = vidcomic_thrower_default_throw_speed_z;
    }
    vars->unk_98 = 0.0f;
    vars->unk_80 = 0;
}
/* localdecomp:end func_L31_0034A968 */
