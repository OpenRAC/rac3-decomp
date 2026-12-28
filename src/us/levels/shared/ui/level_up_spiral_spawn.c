#include "common.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "structs/globals_ui.h"
#include "structs/hero_types.h"
#include "structs/moby.h"


/* localdecomp:start func_L01_00318428 */
#include "vu0.h"
extern struct Hero hero_us;
extern struct LevelUpSpirals level_up_spirals_us[];


/* Takes a free slot of the 12 rising spirals for the burst `owner`, giving it a random turn rate
   and an offset 0.3-0.4 u to the side of the hero. */
void level_up_spiral_spawn_us(s32 owner) {
    extern f32 func_L01_00440978(void);
    extern f32 rand_range_signed_us(f32, f32);
    extern f32 func_L01_004408C0(f32, f32);
    extern void gravity_up(void *, void *);
    extern void func_L01_0040BF20(f32 *, f32 *, f32 *);
    extern void func_L01_0040C0F0(f32 *, f32 *, f32);
    vu0_v4 offset, position, end;
    struct LevelUpSpirals *p;
    p = level_up_spirals_us;
    do {
        if (p->owner == 0) {
            p->owner = owner;
            p->angle = func_L01_00440978();
            p->unk_14 = rand_range_signed_us(1200.0f, 1400.0f) * DEG_TO_RAD(1.0f) * NTSC_FRAME_TIME;
            p->unk_18 = 37;
            p->unk_20 = func_L01_004408C0(0.3f, 0.4f);
            gravity_up((void *)((s32)hero_us.body_moby + 0x10), &offset);
            *(vu0_q *)&position = *(vu0_q *)&((struct Moby *)hero_us.body_moby)->position;
            vec_add_ab(&end, &position, &offset);
            func_L01_0040BF20((f32 *)&position, (f32 *)&position, (f32 *)&end);
            func_L01_0040C0F0((f32 *)p, (f32 *)&position, p->unk_20);
            break;
        }
        p++;
    } while ((s32)p < (s32)(level_up_spirals_us + 12));
}
/* localdecomp:end func_L01_00318428 */
