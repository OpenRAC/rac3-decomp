#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_09.h"
#include "names/us/levels/shared.h"
#include "pvars/tyhrranosis.h"
#include "structs/shared_gameplay_records.h"

#include "vu0.h"
#include "vu0.h"
#include "structs/moby.h"
extern u8 story_flags_us[];
extern u8 *moby_array_base_tyhrranosis_us;
extern void objectives_refresh_all_us(void);
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern void moby_set_phase(u8 *, u8);

/* localdecomp:start func_L09_003BA2E0 */
__asm__(".extern D_L09_001E011C, 16");
extern void fill_words_us(void *, s32, s32);
extern void joint_layer_hook(void *, s32, void *);

/* One-time set-up of the boss while its state is still 0: fills its enemy data, walker settings
   and joint layers, scales its health by a percentage (probably chosen by the attempt number) and
   attaches the weapon. Returns 1 if it ran, 0 if the boss was already set up. */
s32 boss_init_us(struct Moby *a0) {
    struct BossVars *p;
    u8 *e;
    struct StoryFlag *g;
    s32 i;
    if (a0->state != 0) {
        return 0;
    }
    p = a0->pvar;
    p->flags = 0;
    a0->collision = a0->pclass->collision;
    a0->mode_flags |= 0x2004;
    a0->update_dist = a0->draw_dist = 200;
    p->probe_range = 0.5f;
    p->probe_offset = 0.5f;
    p->repel = 0.15f;
    p->behavior = 0xFF;
    p->light_hit_sequence = 0xFF;
    p->heavy_hit_sequence = 4;
    p->state = 0x16;
    p->death_sequence = 4;
    p->finish_frame = 0xFF;
    p->death_stop_frame = 6;
    p->death_end_frame = 0x10;
    p->no_flinch = 1;
    p->heavy_hit_share = 0.05f;
    p->walker.clearance = 1.5f;
    p->unk_EC = 0;
    p->unk_F0 = 0;
    p->unk_F4 = 0;
    p->unk_F8 = 0;
    p->unk_FC = 0;
    p->light_hit_key = 0;
    p->heavy_hit_key = 0;
    p->death_key = 0;
    p->walker.radius = 1.0f;
    p->walker.step_up = 1.0f;
    p->walker.step_down = 1.0f;
    p->walker.max_slope = DEG_TO_RAD(75.0f);
    p->walker.turn_limit = DEG_TO_RAD(60.0f);
    p->walker.gravity = 0.0027222223579883575f;
    p->walker.stop_distance = 1.0f;
    p->walker.flags |= 2;
    p->damage.aim_height = 2.5f;
    p->damage.hit_sound = 1;
    p->damage.life_state = 3;
    p->damage.suckable = 0;
    p->damage.riftable = 0;
    if (p->damage.max_health == 0 || p->damage.health <= *(f32 *)&p->unk_EC) {
        p->damage.max_health = 500;
        p->damage.health = 500.0f;
    }
    g = story_flags_us;
    if (g->unk_3C == 0) {
        g->unk_3C |= 1;
        objectives_refresh_all_us();
    }
    for (i = 0; i < 8; i++) {
        if ((u32)i < 8 && ((story_flags_us[0x3C] >> i) & 1)) {
            p->damage.health = p->damage.health * ((f32)((u8 *)p + i)[0xD44] * 0.01f);
            p->damage.max_health = p->damage.health;
            break;
        }
    }
    if (p->damage.damage == 0) {
        p->damage.damage = 3;
    }
    if (p->damage.damage2 == 0) {
        p->damage.damage2 = 2;
    }
    if (p->damage.damage3 == 0) {
        p->damage.damage3 = 5;
    }
    p->damage.look_distance = 0x28;
    p->damage.look_height = 0x60;
    fill_words_us(p->unk_280, 0, 0x480);
    fill_words_us(&p->layer_B80, 0, 0x80);
    fill_words_us(&p->layer_C00, 0, 0x40);
    joint_layer_hook(a0, 0x33, &p->layer_C00);
    fill_words_us(&p->layer_C00.rotation, 0, 0x40);
    joint_layer_hook(a0, 0x32, &p->layer_C00.rotation);
    e = moby_array_base_tyhrranosis_us + (p->moby_index << 8);
    if (e != 0) {
        moby_anim_blend_us(e, 0, 0, 0);
        p->unk_D2C = 1;
    }
    p->unk_D40 = 1;
    p->timer = 7200;
    p->unk_D41 = 0;
    p->unk_D43 = p->damage.health / 250.0f - 1.0f;
    moby_anim_blend_us(a0, 8, 0, 0);
    moby_set_state(a0, 1, 0);
    moby_set_phase(a0, 0);
    return 1;
}
/* localdecomp:end func_L09_003BA2E0 */
