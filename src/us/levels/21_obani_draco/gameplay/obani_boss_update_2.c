#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_21.h"
#include "names/us/levels/shared.h"
#include "pvars/obani_draco.h"

#include "vu0.h"
#include "structs/moby.h"
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern s32 obani_boss_init_us(struct Moby *arg0);

/* localdecomp:start func_L21_003A7D98 */
extern u8 story_flags_us[];
extern void objectives_refresh_all_us(void);
void moby_set_state(void *, s32, s32);

/* On the first frame (state 0) sets up the boss's movement and combat pvars, scales its health by
   the percentage for the current fight phase and enters state 1. Returns 1 if it did so. */
s32 obani_boss_init_us(struct Moby *moby) {
    struct ObaniBossVars *v;
    s32 i;
    u8 *arr;

    if (moby->state != 0) {
        return 0;
    }
    v = moby->pvar;
    v->unk_108 = 0;
    moby->collision = moby->pclass->collision;
    v->unk_E0 = 0x18;
    v->unk_118 = 0xFF;
    v->unk_E1 = 0x15;
    v->unk_E2 = 0x17;
    v->unk_E6 = 0x18;
    v->unk_10C = 0.15f;
    v->unk_147 = 1;
    v->unk_EC = 0.25f;
    v->unk_F0 = 0.0166666675359f;
    v->unk_F4 = 0.00694444449618f;
    v->unk_F8 = 0.00972222257406f;
    v->unk_FC = 0.000555555569008f;
    v->unk_14B = 0xFF;
    v->unk_100 = 0.5f;
    v->unk_104 = 0.5f;
    v->unk_148 = 0;
    v->unk_149 = 0;
    v->unk_14A = 0;
    v->unk_142 = 0;
    v->unk_143 = 0;
    v->unk_110 = moby->position.z - 10.0f;
    v->unk_180 = 1.0f;
    v->unk_190 = 0.1f;
    v->unk_12C = 0.2f;
    v->unk_194 = 0.2f;
    v->unk_128 = 0.01f;
    v->unk_17C = 0.5f;
    v->unk_198 = 2.0f;
    v->unk_19C = 2.0f;
    v->unk_1A0 = 1.30899692f;
    v->unk_1C0 = 3.14159274f;
    v->unk_1BC = 0.00272222235799f;
    v->unk_1C4 = 0.5f;
    v->damage.aim_height = 1.2f;
    v->damage.life_state = 3;
    v->damage.unk_09 = 0;
    v->damage.unk_0F = 0;
    v->damage.unk_34 = 0;

    if (story_flags_us[0xD5] == 0) {
        story_flags_us[0xD5] |= 1;
        objectives_refresh_all_us();
    }
    i = 0;
    arr = (u8 *)v + 0x310;
    for (; i < 8; i++) {
        if ((u32)i < 8 && ((story_flags_us[0xD5] >> i) & 1)) {
            v->damage.health = v->damage.health * ((f32)arr[i] * 0.01f);
            v->damage.max_health = v->damage.health;
            break;
        }
    }
    if (v->damage.max_health == 0 || v->damage.health <= 0.0f) {
        v->damage.max_health = 300;
        v->damage.health = 300.0f;
    }
    if (v->damage.damage == 0) {
        v->damage.damage = 2;
    }
    if (v->damage.damage2 == 0) {
        v->damage.damage2 = 3;
    }
    if (v->damage.unk_16 == 0) {
        v->damage.unk_16 = 5;
    }
    v->damage.unk_28 = 0x28;
    v->damage.unk_2A = 0x60;
    v->unk_300 = 3;
    if (moby->cur_seq != 0) {
        moby_anim_blend_us(moby, 0, 0, 0);
    }
    moby_set_state(moby, 1, 0);
    return 1;
}
/* localdecomp:end func_L21_003A7D98 */
