#include "common.h"
#include "names/us/levels/level_23.h"
#include "structs/gameplay_types.h"
typedef struct {
    u8 unk_00;
    u8 unk_01;
    u8 unk_02;
    u8 unk_03;
    s32 unk_04;
    u8 unk_08;
    u8 unk_09;
    s16 unk_0A;
    s32 unk_0C;
    PathMeasureLengthsView pos;
    PathMeasureLengthsView unk_20;
    void *target;
} Fx_449BD8;
typedef struct {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ PathMeasureLengthsView pos;
} Tgt_449BD8;

/* localdecomp:start func_U_L23_00446600 */
#include "vu0.h"
extern u8 *func_U_L23_0043FBA0(s32);
extern void func_U_L23_003EED68(void *, void *, f32);
extern u16 moby_link_particle_life_us;

/* Spawns a type 0x1F particle that starts a quarter of the way from the target's position to
   `pos`, keeps `pos` and the target, and takes `color` as its color. */
void particle_spawn_moby_link_holostar_us(s32 arg0, PathMeasureLengthsView *pos, Tgt_449BD8 *target) {
    Fx_449BD8 *o;
    PathMeasureLengthsView p;
    PathMeasureLengthsView v[2], temp;

    p = *pos;
    o = (Fx_449BD8 *)func_U_L23_0043FBA0(0x1F);
    if (o != 0) {
        vec_sub_ba(&temp, &p, &target->pos);
        v[0] = v[1] = temp;
        func_U_L23_003EED68(v, v, 0.25f);
        vec_add_ba(&temp, &target->pos, v);
        o->pos = v[1] = temp;
        o->unk_20 = p;
        o->unk_04 = arg0;
        o->unk_09 = 0x74;
        o->unk_03 = 0x44;
        o->unk_01 = 2;
        o->unk_0C = arg0 & 0xFFFFFF;
        o->unk_0A = moby_link_particle_life_us;
        o->target = target;
    }
}
/* localdecomp:end func_U_L23_00446600 */
