#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_save.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/save_types.h"

/* NTSC-U version of `slot_machine_explode`. Constants changed from PAL to NTSC-U: 0.12 -> 0.1. */
/* localdecomp:start func_L13_003C3820 */
extern s32 moby_play_sound_us(s32, s32, void *);
extern void vec_scale_us(void *, void *, f32);
extern void crate_debris_spawn_us(void *, s32, void *, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32);
extern void moby_point_local(void *, void *, f32, f32, f32);
extern void damage_info_fill_unpushed(void *, void *, s32, f32);
extern s32 ball_damage_us(void *, s32, f32, void *, void *);
extern void explosion_l04_spawn_us(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, s32, s32, s32, s32);
extern void moby_spawn_at_moby(void *, s32, s32);


/* Effects of the slot machine breaking: a sound and debris, and when the explode flag is set also
   a damaging blast and an explosion. Finally spawns moby class 0x1EF5 at the machine. */
void slot_machine_explode_us(struct Moby *self) {
    struct SlotMachineVars *p;
    vu0_v4 v;
    vu0_v4 pos;
    SlotMachineBlastDamage h;

    p = self->pvar;
    moby_play_sound_us(4, 0, self);
    vec_scale_us(&v, &self->matrix[2], 0.100000009f);
    crate_debris_spawn_us(self, 0x7FF, &v, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
    if (p->explode) {
        moby_point_local(self, &pos, 0.0f, 0.0f, 1.5f);
        damage_info_fill_unpushed(&h, self, 0x1010001, p->unk_254 ? 2.0f : 10.0f);
        h.a = 2;
        h.b = 1;
        h.oclass = self->oclass;
        ball_damage_us(&pos, 0x10, 3.0f, self, &h);
        explosion_l04_spawn_us(&self->position, 1, 0x19, 0x14, 0x14, 0x14, 0x2D, 0, 1.0f, 20.0f, 1, 1, 0, 0);
    }
    moby_spawn_at_moby(self, 0x1EF5, 0x20);
}
/* localdecomp:end func_L13_003C3820 */
