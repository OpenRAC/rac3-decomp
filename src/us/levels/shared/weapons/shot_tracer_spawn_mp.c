#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/weapons_types.h"

/* localdecomp:start func_L39_0054CCE0 */
#include "vu0.h"
typedef struct {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 pos;
    /* 0x20 */ u8 unk_20;
    /* 0x21 */ u8 unk_21[0x30 - 0x21];
    /* 0x30 */ u8 unk_30;
    /* 0x31 */ u8 unk_31;
    /* 0x32 */ s16 unk_32;
    /* 0x34 */ u16 unk_34;
    /* 0x36 */ u8 unk_36[0x68 - 0x36];
    /* 0x68 */ ShotTracerVars *unk_68;
    /* 0x6C */ u8 unk_6C[0xB8 - 0x6C];
    /* 0xB8 */ s32 weapon;
} O_0054D5F8;

extern u8 *moby_spawn_us(s32, s32);
extern void vec_set_length_us(void *, void *, f32);
extern void shot_impact_sparks_mp_us(void *, u8 *);

/* Spawns a shot tracer (class 0x1093) that runs from the muzzle to hit_pos along dir and fades
   over 20 frames, with impact sparks at hit_pos. */
void *shot_tracer_spawn_mp_us(vu0_v4 *arg0, vu0_v4 *arg1, vu0_v4 *arg2, s32 kind, s32 weapon, u8 *owner) {
    vu0_v4 tmp;
    O_0054D5F8 *obj;
    ShotTracerVars *p;
    vu0_v4 *pos;

    obj = (O_0054D5F8 *)moby_spawn_us(0x1093, 0x80);
    if (obj != 0) {
        p = obj->unk_68;
        obj->weapon = weapon;
        obj->unk_20 = 0;
        obj->unk_30 = 0xFF;
        obj->unk_32 = 0xFF;
        obj->unk_31 = 1;
        obj->unk_34 |= 0x41;
        pos = &obj->pos;
        vec_set_length_us(&p->unk_20, arg1, 0.13333334f);
        *(vu0_q *)pos = *(vu0_q *)arg2;
        vec_set_length_us(&tmp, &p->unk_20, -1.5f);
        vec_add_ab(&p->unk_50, arg0, &tmp);
        p->kind = kind;
        p->ratchet = owner;
        p->unk_3C = 0.05f;
        p->unk_38 = 20;
        shot_impact_sparks_mp_us(pos, owner);
    }
    return obj;
}
/* localdecomp:end func_L39_0054CCE0 */
