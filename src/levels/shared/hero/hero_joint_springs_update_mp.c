#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "structs/mp_hero.h"

/* localdecomp:start func_L39_0063EC20 */
extern void hero_joint_spring_update_mp(struct MpHero *, u8 *);

/* Updates the hero's twelve joint springs and clears the reset flag. */
void hero_joint_springs_update_mp(struct MpHero *hero) {
    s32 i;
    u8 *spring = &hero->unk_758[8];

    hero->unk_24A2 = 0;
    for (i = 11; i >= 0; i--) {
        hero_joint_spring_update_mp(hero, spring);
        spring += 176;
    }
}
/* localdecomp:end func_L39_0063EC20 */

/* localdecomp:start func_L39_0063EC78 */
#include "vu0.h"

typedef struct JointSpringResetCursor {
    /* 0x00 */ u8 unk_00[0xB0];
    /* 0xB0 */ u8 unk_B0[0x6B0];
    /* 0x760 */ u8 unk_760;
    /* 0x761 */ u8 unk_761;
    /* 0x762 */ u8 pad762[0x7A0 - 0x762];
    /* 0x7A0 */ vu0_q unk_7A0;
    /* 0x7B0 */ u8 pad7B0[0x10];
    /* 0x7C0 */ vu0_q unk_7C0;
    /* 0x7D0 */ u8 pad7D0[0x802 - 0x7D0];
    /* 0x802 */ s16 unk_802;
    /* 0x804 */ u8 pad804[0x80C - 0x804];
    /* 0x80C */ f32 unk_80C;
} JointSpringResetCursor;


extern s32 hero_part_moby_mp(u8 *, s32);
extern void moby_remove_joint_layer(void *, void *);

/* Detaches any active joint spring and resets all twelve targets, once until the next update. */
void hero_joint_springs_reset_mp(struct MpHero *hero) {
    JointSpringResetCursor *spring;
    u8 *manip;
    u8 *end;

    if (hero->unk_24A2 == 0) {
        manip = hero->unk_760;
        spring = (JointSpringResetCursor *)hero;
        end = hero->unk_840;
        do {
            if (spring->unk_761 != 0) {
                s32 moby = hero_part_moby_mp((u8 *)hero, spring->unk_802);
                if (moby != 0) {
                    moby_remove_joint_layer((void *)moby, manip);
                }
            }
            qzero(&spring->unk_7A0);
            qzero(&spring->unk_7C0);
            spring->unk_80C = 1.0f;
            spring = (JointSpringResetCursor *)(spring->unk_B0);
            manip += 0xB0;
        } while ((s32)spring < (s32)end);
        hero->unk_24A2 = 1;
    }
}
/* localdecomp:end func_L39_0063EC78 */
