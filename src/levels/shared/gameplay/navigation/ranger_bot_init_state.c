#include "common.h"
#include "names/levels/level_40.h"
#include "names/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "vu0.h"

typedef struct Moby Moby;

/* localdecomp:start func_L40_003F1388 */
extern f32 ranger_bot_walk_accel;
extern f32 ranger_bot_walk_top_speed;
__asm__(".extern D_L40_00246DF0, 4");
__asm__(".extern D_L40_00246DF4, 4");
extern s32 moby_get_colour_packed(void *);
extern void walker_set_params(void *, f32, f32, f32, f32);
extern void moby_set_state(void *, s32, s32);
extern void moby_anim_blend_if_changed(u8 *, s32);


/*
 * Sets a new computer-controlled unit up: stores its position and colour, walker limits (speed,
 * turning), health 5, hit flash colour 0x80 and puts it in state 1.
 * @return 0.
 */
s32 ranger_bot_init_state(struct Moby *moby) {
    struct SquadVars *vars = moby->pvar;

    vars->position3 = moby->position;
    vars->unk_294 = 0;
    vars->unk_298 = moby_get_colour_packed(moby);
    vars->unk_170 = 0x1C;
    vars->unk_1A8 = 3;
    vars->unk_190 = 0.5f;
    vars->unk_194 = 0.5f;
    vars->unk_19C = 0.15f;
    vars->unk_1D7 = 1;
    vars->unk_1DC = -1;
    if (vars->damage.max_health == 0) {
        vars->damage.max_health = 5;
        vars->damage.health = 5.0f;
    }
    vars->damage.life_state = 1;
    vars->damage.aim_height = 0.2f;
    vars->rotation2_z = moby->rotation.z;
    vars->unk_167 = 0x80;
    vars->unk_168 = 0;
    vars->unk_169 = 0;
    vars->unk_70 = 0.6f;
    vars->unk_74 = 0.3f;
    vars->unk_78 = 1.0f;
    vars->unk_7C = 1.0f;
    vars->unk_80 = 1.3962634f;
    vars->unk_A0 = 0.34906584f;
    vars->unk_9C = 0.00392f;
    vars->unk_A4 = 0.040000003f;
    vars->unk_AC = -1;
    vars->unk_16C = 4;
    vars->unk_16E = 0xF;
    walker_set_params(moby, ranger_bot_walk_accel * 0.00040000002f, ranger_bot_walk_top_speed * 0.020000001f, 0.010053097f, 0.25132743f);
    moby->update_dist = 0xFF;
    moby->draw_dist = 0xFF;
    vars->unk_288 = 0;
    vars->unk_284 = 0x10001;
    moby_set_state(moby, 1, 0);
    ((void (*)(u8 *, s32, s32, s32))moby_anim_blend_if_changed)(moby, 0, 0, 0);
    return 0;
}
/* localdecomp:end func_L40_003F1388 */
