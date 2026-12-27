#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "pvars/shared_save.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/save_types.h"

/* localdecomp:start func_L13_003C59E8 */
extern s32 moby_play_sound(s32, s32, void *);
extern void vec_scale(void *, void *, f32);
extern void crate_debris_spawn(void *, s32, void *, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32);
extern void moby_point_local(void *, void *, f32, f32, f32);
extern void damage_info_fill_unpushed(void *, void *, s32, f32);
extern s32 ball_damage(void *, s32, f32, void *, void *);
extern void *explosion_l04_spawn(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, s32, s32, s32, s32);
extern u8 *moby_spawn_at_moby(void *, s32, s32);


/* Effects of the slot machine breaking: a sound and debris, and when the explode flag is set
   also a damaging blast and an explosion. Finally spawns moby class 0x1EF5 at the machine. */
void slot_machine_explode(struct Moby *moby) {
    struct SlotMachineVars *pvars;
    vu0_v4 debris_velocity;
    vu0_v4 blast_pos;
    SlotMachineBlastDamage damage_info;

    pvars = moby->pvar;
    moby_play_sound(4, 0, moby);
    vec_scale(&debris_velocity, &moby->matrix[2], 0.120000005f);
    crate_debris_spawn(moby, 0x7FF, &debris_velocity, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
    if (pvars->explode) {
        moby_point_local(moby, &blast_pos, 0.0f, 0.0f, 1.5f);
        damage_info_fill_unpushed(&damage_info, moby, 0x1010001, pvars->unk_254 ? 2.0f : 10.0f);
        damage_info.a = 2;
        damage_info.b = 1;
        damage_info.oclass = moby->oclass;
        ball_damage(&blast_pos, 0x10, 3.0f, moby, &damage_info);
        explosion_l04_spawn(&moby->position, 1, 0x19, 0x14, 0x14, 0x14, 0x2D, 0, 1.0f, 20.0f, 1, 1, 0, 0);
    }
    moby_spawn_at_moby(moby, 0x1EF5, 0x20);
}
/* localdecomp:end func_L13_003C59E8 */
