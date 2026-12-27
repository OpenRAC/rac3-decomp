#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "structs/shared_gameplay_records.h"
#include "vu0.h"
#include "structs/globals_gameplay.h"

/*
 * NTSC-U version of `coil_arc_add` in src/levels/shared/gameplay/lava_pools_update.c: the slot at
 * +0x88 is set to 20, not 17.
 */
/* localdecomp:start func_L01_0030A148 */
extern struct StormArcs storm_arcs_us[30];
extern f32 rand_range_us(f32, f32);
extern f32 rand_range_signed_us(f32, f32);
extern u8 *moby_damage_record_us(void *);
extern void moby_gravity_up(u8 *, f32 *, s32);
extern void vec_scale_us(f32 *, f32 *, f32);

typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ f32 unk_10;
} CoilArcAddInfo;

/* Takes a free slot among the 30 storm arcs and sends an arc from ball to target, reaching it in
   duration frames; the end point is raised along the target's up axis by the height in its damage
   record. */
void coil_arc_add_us(struct Moby *m, struct Moby *target, s32 value) {
    struct StormVars *vars=m->pvar;
    struct CoilArcAddRecord *r;
    u8 *base=(u8 *)storm_arcs_us;
    CoilArcAddInfo *info;
    f32 tmp[4];
    s32 i;
    for(i=0;i<30;i++) {
        r=(struct CoilArcAddRecord *)(i*0xa0+base);
        if (r->ball) continue;
        r->ball=m;
        ++vars->timer2;
        r->position=m->position;
        r->unk_40=rand_range_us(-3.1415927f,3.1415927f);
        r->unk_44=rand_range_us(-3.1415927f,3.1415927f);
        r->unk_48=rand_range_us(-3.1415927f,3.1415927f);
        r->unk_64=rand_range_us(-3.1415927f,3.1415927f);
        r->unk_68=rand_range_us(-3.1415927f,3.1415927f);
        r->unk_6C=rand_range_us(-3.1415927f,3.1415927f);
        r->unk_4C=rand_range_signed_us(0.001f,0.005f);
        r->unk_50=rand_range_signed_us(0.001f,0.005f);
        r->unk_54=rand_range_signed_us(0.001f,0.005f);
        r->unk_70=rand_range_signed_us(0.001f,0.005f);
        r->unk_74=rand_range_signed_us(0.001f,0.005f);
        r->unk_78=rand_range_signed_us(0.001f,0.005f);
        r->unk_58=rand_range_us(3.25f,4.75f);
        r->unk_5C=rand_range_us(3.25f,4.75f);
        r->unk_60=rand_range_us(3.25f,4.75f);
        r->unk_7C=rand_range_us(3.25f,4.75f);
        r->unk_80=rand_range_us(3.25f,4.75f);
        r->unk_84=rand_range_us(3.25f,4.75f);
        r->duration_94=value;
        r->duration_98=value;
        qzero(r);
        qzero(&r->unk_10);
        r->unk_88=20;
        r->target=target;
        r->unk_9C=0;
        info=moby_damage_record_us(target);
        if (info) {
            moby_gravity_up((u8 *)target,tmp,1);
            vec_scale_us(tmp,tmp,info->unk_10);
            vec_add_ba(&r->position2,tmp,(u8 *)target+0x10);
        } else {
            r->position2=target->position;
        }
        break;
    }
}
/* localdecomp:end func_L01_0030A148 */
