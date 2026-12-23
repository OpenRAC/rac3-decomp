#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_31.h"
#include "names/levels/shared.h"

typedef struct {
    f32 f0;
    f32 f4;
    f32 f8;
    f32 fC;
    f32 f10;
    f32 f14;
    f32 f18;
    f32 f1C;
    f32 f20;
    f32 f24;
} Vec_00349D18;
typedef struct {
    u8 pad[0x68];
    Vec_00349D18 *w68;
} Obj_00349D18;

/* localdecomp:start func_L31_00348FE8 */
typedef struct {
    u8 pad0[0x20];
    u8 unk20;
    u8 pad21[0x43 - 0x21];
    u8 unk43;
    f32 unk44;
    f32 unk48;
    f32 unk4C;
} VidcomicEnemySetStateMoby;

extern f32 vidcomic_enemy_attack_anim_speed;
extern s32 vidcomic_enemy_death_anim_blend_frames;
extern f32 vidcomic_enemy_death_anim_frame;
extern s32 vidcomic_enemy_anim_blend_frames;
extern s32 vidcomic_enemy_hurt_anim_blend_frames;
extern f32 vidcomic_enemy_hurt_anim_frame;
extern void moby_set_state(void *, s32, s32);
extern void moby_anim_blend(void *, s32, s32, s32);
extern void moby_play_sound(s32, s32, void *);

/* Puts a vid-comic enemy into state a1 and starts the matching animation, speed and sound. */
void vidcomic_l31_enemy_set_state(void *moby, s32 state) {
    VidcomicEnemySetStateMoby *m = moby;

    moby_set_state(m, state, -1);
    switch (m->unk20) {
    case 0:
        break;
    case 1:
        if (m->unk43 != 3) {
            moby_anim_blend(m, 3, 7, 2);
        }
        m->unk48 = vidcomic_enemy_attack_anim_speed;
        break;
    case 2:
        if (m->unk43 != 10) {
            moby_anim_blend(m, 10, vidcomic_enemy_death_anim_frame, (vidcomic_enemy_death_anim_blend_frames * 5 + 2) / 6);
        }
        moby_play_sound(2, 0, m);
        m->unk48 = 1.0f;
        m->unk44 += m->unk4C;
        break;
    case 3:
        if (m->unk43 != 4) {
            moby_anim_blend(m, 4, 0, (vidcomic_enemy_anim_blend_frames * 5 + 2) / 6);
        }
        m->unk48 = 1.0f;
        break;
    case 4:
        if (m->unk43 != 7) {
            moby_anim_blend(m, 7, 0, (vidcomic_enemy_anim_blend_frames * 5 + 2) / 6);
        }
        m->unk48 = 1.0f;
        break;
    case 5:
        if (m->unk43 != 2) {
            moby_anim_blend(m, 2, 0, vidcomic_enemy_anim_blend_frames);
        }
        break;
    case 7:
        if (m->unk43 != 5) {
            moby_anim_blend(m, 5, 3, 2);
        }
        m->unk48 = 1.0f;
        break;
    case 6:
    case 8:
        if (m->unk43 != 6) {
            moby_anim_blend(m, 6, 0, (vidcomic_enemy_anim_blend_frames * 5 + 2) / 6);
        }
        break;
    case 9:
        if (m->unk43 != 8) {
            moby_anim_blend(m, 8, vidcomic_enemy_hurt_anim_frame, (vidcomic_enemy_hurt_anim_blend_frames * 5 + 2) / 6);
        }
        m->unk48 = 1.0f;
        moby_play_sound(2, 0, m);
        m->unk44 += m->unk4C;
        break;
    case 10:
        if (m->unk43 != 1) {
            moby_anim_blend(m, 1, 0, vidcomic_enemy_anim_blend_frames);
        }
        break;
    case 0x42:
        break;
    }
}
/* localdecomp:end func_L31_00348FE8 */
