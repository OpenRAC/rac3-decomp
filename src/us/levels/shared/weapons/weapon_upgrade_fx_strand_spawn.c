#include "common.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_effects.h"
#include "structs/moby.h"



/* localdecomp:start func_L01_00390508 */
#include "vu0.h"
typedef struct {
    /* 0x00 */ vu0_q direction;
    /* 0x10 */ f32 angle;
    /* 0x14 */ f32 speed;
    /* 0x18 */ s32 life;
    /* 0x1C */ void *owner;
    /* 0x20 */ f32 scale;
    /* 0x24 */ u8 pad[12];
} WeaponUpgradeStrand;
extern WeaponUpgradeStrand weapon_upgrade_fx_strands_us[];
/* Starts one new strand of the held-weapon effect in the first free of 12 slots, with a random
   angle, spin speed and radius. */
void weapon_upgrade_fx_strand_spawn_us(struct Moby *m) {
    extern f32 func_L01_00440978(void);
    extern f32 rand_range_signed_us(f32, f32);
    extern f32 func_L01_004408C0(f32, f32);
    extern void func_L01_0040C0F0(void *, void *, f32);
    extern void func_L01_0040BF20(f32 *, f32 *, f32 *);
    vu0_v4 forward, position, end;
    vu0_v4 *pos = &position;
    struct WeaponUpgradeFxVars *v = m->pvar;
    WeaponUpgradeStrand *p;
    p=weapon_upgrade_fx_strands_us;
    do {
        if(p->owner == 0) {
            p->owner=m;
            p->angle=func_L01_00440978();
            p->speed=rand_range_signed_us(1200.0f,1400.0f)*DEG_TO_RAD(1.0f)*NTSC_FRAME_TIME;
            p->life=37;
            p->scale=func_L01_004408C0(0.3f,0.4f);
            func_L01_0040C0F0(&forward,(u8 *)v->moby3+0xD0,1.0f);
            position=m->position;
            __asm__("lqc2 $vf1, %1\n\tlqc2 $vf2, %2\n\tvadd.xyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, %0" : "=m"(end) : "m"(position), "m"(forward) : "vf1", "vf2");
            func_L01_0040BF20((f32 *)pos,(f32 *)pos,(f32 *)&end);
            func_L01_0040C0F0(p,pos,p->scale);
            break;
        }
        p++;
    } while ((s32)p < (s32)(weapon_upgrade_fx_strands_us+12));
}
/* localdecomp:end func_L01_00390508 */
