#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_20.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "structs/gameplay_types.h"

/* localdecomp:start func_L20_003F2928 */
extern s32 D_001DF4A4_sda;
__asm__(".extern D_001DF4A4_sda, 4");
extern s32 D_001DF4A8_sda;
__asm__(".extern D_001DF4A8_sda, 4");
extern s32 D_001DF4AC_sda;
__asm__(".extern D_001DF4AC_sda, 4");
extern s32 D_001DF4B0_sda;
__asm__(".extern D_001DF4B0_sda, 4");
extern s32 D_001DF4B4_sda;
__asm__(".extern D_001DF4B4_sda, 4");
extern f32 D_001DF4B8_sda;
__asm__(".extern D_001DF4B8_sda, 4");
extern f32 D_001DF4BC_sda;
__asm__(".extern D_001DF4BC_sda, 4");
extern f32 D_001DF4C0_sda_003F2928;
__asm__(".extern D_001DF4C0_sda_003F2928, 4");
extern f32 D_001DF4C4_sda;
__asm__(".extern D_001DF4C4_sda, 4");
extern f32 D_001DF4C8_sda;
__asm__(".extern D_001DF4C8_sda, 4");
extern f32 D_001DF4CC_sda;
__asm__(".extern D_001DF4CC_sda, 4");
extern s32 D_001DF4D0_sda;
__asm__(".extern D_001DF4D0_sda, 4");
extern s32 D_001DF4D4_sda;
__asm__(".extern D_001DF4D4_sda, 4");
extern f32 D_001DF4D8_sda;
__asm__(".extern D_001DF4D8_sda, 4");
extern f32 D_001DF4DC_sda_003F2928;
__asm__(".extern D_001DF4DC_sda_003F2928, 4");
extern f32 D_001DF4E0_sda;
__asm__(".extern D_001DF4E0_sda, 4");
extern f32 D_001DF4E4_sda;
__asm__(".extern D_001DF4E4_sda, 4");
extern f32 D_001DF4E8_sda;
__asm__(".extern D_001DF4E8_sda, 4");
extern f32 D_001DF4EC_sda;
__asm__(".extern D_001DF4EC_sda, 4");
extern void eruption_patch_init(void *);
extern void moby_set_state(void *, s32, s32);
extern s32 rand_below_us(s32);
extern void eruption_rock_spawn(void *);
extern void sprite_burst_spawn_scattered(void *, s32, s32, s32, void *, f32, f32, f32, f32, f32, f32, f32);
extern s32 timer_tick_us(void *);
extern void moby_remove_us(void *);

/* Per-frame state machine of an effect spawner: state 0 initialises, state 1 randomly fires effects
 * from two slots, state 2 randomly spawns more, and state 4 removes the moby; timer expiry moves to
 * the next state. */
void eruption_patch_update_us(struct Moby *moby) {
    struct Moby *obj = moby;
    EruptionPatchUpdateEruptionPatchVars *vars = obj->pvar;
    s32 i;
    s32 j;
    f32 k;
    s32 *tm;

    switch (obj->state) {
    case 0:
        eruption_patch_init(obj);
        moby_set_state(obj, 1, -1);
        vars->timer = D_001DF4A4_sda;
        break;
    case 1:
        i = 0;
        tm = &vars->timer;
        for (; i < 2; i++) {
            if (i <= 0) {
                if (rand_below_us(D_001DF4AC_sda) == 0) {
                    eruption_rock_spawn(vars->slot[i]);
                }
            }
            if (rand_below_us(D_001DF4B0_sda) == 0) {
                sprite_burst_spawn_scattered(vars->slot[i], D_001DF4B4_sda, 2, 3, vars, D_001DF4B8_sda, D_001DF4BC_sda, D_001DF4C0_sda_003F2928, 2.0f, D_001DF4C4_sda, D_001DF4C8_sda, D_001DF4CC_sda);
            }
        }
        if (timer_tick_us(tm) != 0) {
            moby_set_state(obj, 2, -1);
            vars->timer = D_001DF4A8_sda;
        }
        break;
    case 2:
        k = 0.75f;
        tm = &vars->timer;
        for (j = 1; j >= 0; j--) {
            if (rand_below_us(D_001DF4D0_sda) == 0) {
                if (rand_below_us(2) != 0) {
                    sprite_burst_spawn_scattered(&obj->position, D_001DF4D4_sda, 2, 3, vars, D_001DF4D8_sda, D_001DF4DC_sda_003F2928, D_001DF4E0_sda, 0.25f, D_001DF4E4_sda, D_001DF4E8_sda, D_001DF4EC_sda);
                } else {
                    sprite_burst_spawn_scattered(&obj->position, D_001DF4D4_sda, 2, 3, vars, D_001DF4D8_sda, D_001DF4DC_sda_003F2928, D_001DF4E0_sda, 0.5f, D_001DF4E4_sda * k, D_001DF4E8_sda, D_001DF4EC_sda);
                }
            }
        }
        if (timer_tick_us(tm) != 0) {
            moby_set_state(obj, 4, -1);
        }
        break;
    case 3:
        break;
    case 4:
        moby_remove_us(obj);
        break;
    }
}
/* localdecomp:end func_L20_003F2928 */
