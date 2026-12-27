#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"

/* localdecomp:start func_L30_0034AF80 */
#include "vu0.h"
typedef struct VidcomicShotProbe {
    u8 pad0[0x10];
    vu0_q pos;
    u8 state;
    u8 pad21[0x68 - 0x21];
    u8 *vars;
    u8 pad6C[0xAA - 0x6C];
    u16 unk_AA;
    u8 padAC[0xF0 - 0xAC];
    f32 angle;
} VidcomicShotProbe;
typedef struct Vars_34BE60 {
    vu0_q unk_00;
    u8 pad10[4];
    u8 *unk_14;
    f32 damage;
    u8 pad1C[0x28 - 0x1C];
    s32 light_handle;
} Vars_34BE60;
typedef struct Hit_34BE60 {
    u8 pad0[0x1A];
    u16 unk_1A;
    u8 pad1C[0x30 - 0x1C];
} Hit_34BE60;
extern u8 *D_L30_001E9018_0034AF80[4];
__asm__(".extern D_L30_001E9018_0034AF80, 16");
extern void moby_set_state(void *, s32, s32);
extern f32 angle_add_us(f32, f32);
extern void damage_info_fill(void *, void *, s32, f32, void *);
extern s32 coll_line_us(void *, void *, s32, void *, void *);
extern s32 coll_sphere_push(void *, s32, void *, f32);
extern s32 timer_tick_us(void *);
extern void ball_damage_pushed(void *, f32, void *, s32, f32, f32, s32, s32, s32);
extern void light_release(void *);
extern void moby_remove_us(void *);
extern void vidcomic_shot_light_update(void *);
extern void vidcomic_shot_emit_particles_us(void *);

/* Steps a projectile moby: in state 1 it spins and moves along its velocity, hitting things with
 * coll_line and coll_sphere_push (applying ball_damage_pushed), and in state 2 it is removed; also
 * updates its particles. */
void vidcomic_shot_update_us(VidcomicShotProbe *obj) {
    Vars_34BE60 *vars = (Vars_34BE60 *)obj->vars;
    vu0_q npos[1];
    Hit_34BE60 hit;

    switch (obj->state) {
    case 0:
        vars->light_handle = -1;
        moby_set_state(obj, 1, -1);
        break;
    case 1:
        obj->angle = angle_add_us(obj->angle, 0.104719765f);
        vec_add_ba(npos, &obj->pos, &vars->unk_00);
        damage_info_fill(&hit, obj, 1, vars->damage, vars);
        hit.unk_1A = obj->unk_AA;
        if (coll_line_us((u8 *)obj + 0x10, npos, 0, obj, &hit) != 0
            || coll_sphere_push((u8 *)obj + 0x10, 0, obj, 0.3f) != 0
            || timer_tick_us((u8 *)vars + 0x10) != 0) {
            if (D_L30_001E9018_0034AF80[0] != 0) {
                if (D_L30_001E9018_0034AF80[0] == vars->unk_14 || ((struct Moby *)D_L30_001E9018_0034AF80[0])->oclass == 0x15F9) {
                    goto commit;
                }
                ball_damage_pushed(obj, 0.5f, (u8 *)obj + 0x10, 1, vars->damage, 1.0f, 0, 1, 0);
            }
            moby_set_state(obj, 2, -1);
            return;
        }
    commit:
        obj->pos = npos[0];
        break;
    case 2:
        light_release(&vars->light_handle);
        moby_remove_us(obj);
        return;
    }
    vidcomic_shot_light_update(obj);
    vidcomic_shot_emit_particles_us(obj);
}
/* localdecomp:end func_L30_0034AF80 */
