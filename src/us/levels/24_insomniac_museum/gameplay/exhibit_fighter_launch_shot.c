#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_24.h"
#include "names/us/levels/shared.h"
#include "pvars/insomniac_museum.h"

#include "vu0.h"
#include "structs/moby.h"

/* localdecomp:start func_L24_003A5B78 */
typedef struct {
    u8 pad0[0x14];
    f32 unk_14;
    s32 unk_18;
    s32 unk_1C;
    s32 unk_20;
    f32 unk_24;
    f32 unk_28;
    u8 pad2C[4];
} ExhibitFighterPowerLevel;
extern ExhibitFighterPowerLevel D_L24_002B9460_003A5B78[];
extern u8 *D_L24_001DF51C_003A5B78;
extern void vec3_lerp_us(void *, void *, void *, f32);
extern void vec_set_length_us(void *, void *, f32);
extern void glow_shot_spawn(void *, void *, void *, s32, s32, s32, f32, f32, f32);

typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ vu0_q unk_10;
} ExhibitFighterLaunchShotTab;


/* Fires an effect object (`glow_shot_spawn`) from a moby's position raised 3.5 units, with a
 * velocity blended from two vectors and scaled by a size factor from a table entry. */
void exhibit_fighter_launch_shot_us(struct Moby *a0, struct ExhibitFighterVars *a1) {
    f32 a[4] __attribute__((aligned(16)));
    f32 b[4] __attribute__((aligned(16)));
    f32 c[4] __attribute__((aligned(16)));
    f32 f21 = 8.0f;
    f32 f20 = 0.6f;
    u8 *tab = D_L24_001DF51C_003A5B78;
    s32 n;
    *(vu0_q *)c = ((ExhibitFighterLaunchShotTab *)(tab + (a1->moby_index << 8)))->unk_10;
    *(vu0_q *)a = *(vu0_q *)&a0->position;
    a[2] += 3.5f;
    vec3_lerp_us(b, &a0->matrix[0], &a0->matrix[2], a1->unk_98C);
    vec_set_length_us(b, b, 0.10000001f);
    n = a1->power_level;
    if (n != 0) {
        f32 s = D_L24_002B9460_003A5B78[n - 1].unk_28;
        f21 = s * f21;
        f20 = s * f20;
    }
    glow_shot_spawn(a0, a, b, 0x10001, 0x1F4, 0, f21, f20, -0.0016666667f);
}
/* localdecomp:end func_L24_003A5B78 */
