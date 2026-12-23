#include "common.h"
#include "names/us/levels/level_31.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L31_00348FE8 (src/levels/shared/L31_00348FE8.c) */
/* localdecomp:start func_L31_00348488 */
typedef struct {
    u8 pad0[0x20];
    u8 unk20;
    u8 pad21[0x43 - 0x21];
    u8 unk43;
    f32 unk44;
    f32 unk48;
    f32 unk4C;
} VidcomicEnemySetStateMoby;

extern f32 D_L31_001DD048_00348488;
extern s32 vidcomic_enemy_death_anim_blend_frames_us;
extern f32 D_L31_001DD074_00348488;
extern s32 vidcomic_enemy_anim_blend_frames_us;
extern s32 D_L31_001DD05C_00348488;
extern f32 vidcomic_enemy_hurt_anim_frame_us;
extern void moby_set_state(void *, s32, s32);
extern void func_003BE4F0(void *, s32, s32, s32);
extern void func_0039FE80(s32, s32, void *);

/* Calls moby_set_state with the given state, then for the moby's current state 1-10 plays the
 * matching animation with moby_anim_blend (only if not already playing) and sets its speed fields,
 * playing a sound in two of them. */
void vidcomic_l31_enemy_set_state_us(void *arg0, s32 a1) {
    VidcomicEnemySetStateMoby *m = arg0;

    moby_set_state(m, a1, -1);
    switch (m->unk20) {
    case 0:
        break;
    case 1:
        if (m->unk43 != 3) {
            func_003BE4F0(m, 3, 7, 2);
        }
        m->unk48 = D_L31_001DD048_00348488;
        break;
    case 2:
        if (m->unk43 != 10) {
            func_003BE4F0(m, 10, D_L31_001DD074_00348488, vidcomic_enemy_death_anim_blend_frames_us);
        }
        func_0039FE80(2, 0, m);
        m->unk48 = 1.0f;
        m->unk44 += m->unk4C;
        break;
    case 3:
        if (m->unk43 != 4) {
            func_003BE4F0(m, 4, 0, vidcomic_enemy_anim_blend_frames_us);
        }
        m->unk48 = 1.0f;
        break;
    case 4:
        if (m->unk43 != 7) {
            func_003BE4F0(m, 7, 0, vidcomic_enemy_anim_blend_frames_us);
        }
        m->unk48 = 1.0f;
        break;
    case 5:
        if (m->unk43 != 2) {
            func_003BE4F0(m, 2, 0, vidcomic_enemy_anim_blend_frames_us);
        }
        break;
    case 7:
        if (m->unk43 != 5) {
            func_003BE4F0(m, 5, 3, 3);
        }
        m->unk48 = 1.0f;
        break;
    case 6:
    case 8:
        if (m->unk43 != 6) {
            func_003BE4F0(m, 6, 0, vidcomic_enemy_anim_blend_frames_us);
        }
        break;
    case 9:
        if (m->unk43 != 8) {
            func_003BE4F0(m, 8, vidcomic_enemy_hurt_anim_frame_us, D_L31_001DD05C_00348488);
        }
        m->unk48 = 1.0f;
        func_0039FE80(2, 0, m);
        m->unk44 += m->unk4C;
        break;
    case 10:
        if (m->unk43 != 1) {
            func_003BE4F0(m, 1, 0, vidcomic_enemy_anim_blend_frames_us);
        }
        break;
    case 0x42:
        break;
    }
}
/* localdecomp:end func_L31_00348488 */
