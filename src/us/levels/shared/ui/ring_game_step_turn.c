#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "structs/sound.h"
#include "structs/ui_types.h"

/* localdecomp:start func_L03_003AB770 */

typedef struct A_003AB770 {
    /* 0x00 */ struct Moby *unk_00;
    /* 0x04 */ u8 pad4[0x14];
    /* 0x18 */ s32 sound;
    /* 0x1C */ s32 moby;
    /* 0x20 */ u8 pad20[0x48 - 0x20];
    /* 0x48 */ f32 angle;
    /* 0x4C */ u8 unk_4C[0xA4];
    /* 0xF0 */ u8 unk_F0[0x60];
    /* 0x150 */ f32 angle2;
    /* 0x154 */ u8 unk_154[0x1C];
    /* 0x170 */ u8 unk_170[0x60];
    /* 0x1D0 */ f32 angle3;
} A_003AB770;



extern u8 sound_slots_base_us[];
extern f32 D_001DE608_sda;
__asm__(".extern D_001DE608_sda, 4");
extern f32 angle_add_degrees(f32, f32);
extern f32 angle_add_us(f32, f32);
extern void joint_layer_drive(s32, void *, s32, f32, f32);
extern void mat3_from_euler_vu0_us(void *, void *);
extern s32 moby_play_sound_us(s32, s32, void *);

/* Steps a two-joint opening or closing motion by direction (cases 0 to 3): plays a sound if none is
 * playing, advances the joint angle and rotation through `angle_add_degrees`, and returns 1 and plays
 * a final sound when the target angle is reached. */
s32 ring_game_step_turn_us(struct Moby *o) {
    A_003AB770 *a = o->pvar;
    RingTurnState *c = a->unk_00->pvar;

    switch (c->state) {
    case 0:
        if (a->sound == -1 || ((struct SoundSlot *)(sound_slots_base_us + (a->sound << 7)))->owner != o || ((struct SoundSlot *)(sound_slots_base_us + (a->sound << 7)))->state == 0) {
            a->sound = moby_play_sound_us(1, 4, o);
        }
        a->angle = angle_add_degrees(a->angle, 10.0f) ;
        a->angle2 = angle_add_us(0.0f, a->angle * DEG_TO_RAD(1.0f));
        joint_layer_drive(a->moby, a->unk_F0, 0, 2.0f, 2.0f);
        a->angle3 = angle_add_us(0.0f, a->angle * DEG_TO_RAD(1.0f));
        joint_layer_drive(a->moby, a->unk_170, 1, 2.0f, 2.0f);
        c->angle = angle_add_degrees(c->angle, -D_001DE608_sda);
        break;
    case 1:
        if (a->sound == -1 || ((struct SoundSlot *)(sound_slots_base_us + (a->sound << 7)))->owner != o || ((struct SoundSlot *)(sound_slots_base_us + (a->sound << 7)))->state == 0) {
            a->sound = moby_play_sound_us(0, 4, o);
        }
        a->angle = angle_add_degrees(a->angle, -10.0f) ;
        a->angle2 = angle_add_us(0.0f, a->angle * DEG_TO_RAD(1.0f));
        joint_layer_drive(a->moby, a->unk_F0, 0, 2.0f, 2.0f);
        a->angle3 = angle_add_us(0.0f, a->angle * DEG_TO_RAD(1.0f));
        joint_layer_drive(a->moby, a->unk_170, 1, 2.0f, 2.0f);
        c->angle = angle_add_degrees(c->angle, D_001DE608_sda);
        break;
    case 2:
        if (a->sound == -1 || ((struct SoundSlot *)(sound_slots_base_us + (a->sound << 7)))->owner != o || ((struct SoundSlot *)(sound_slots_base_us + (a->sound << 7)))->state == 0) {
            a->sound = moby_play_sound_us(1, 4, o);
        }
        a->angle = angle_add_degrees(a->angle, 20.0f) ;
        a->angle2 = angle_add_us(0.0f, a->angle * DEG_TO_RAD(1.0f));
        joint_layer_drive(a->moby, a->unk_F0, 0, 2.0f, 2.0f);
        a->angle3 = angle_add_us(0.0f, a->angle * DEG_TO_RAD(1.0f));
        joint_layer_drive(a->moby, a->unk_170, 1, 2.0f, 2.0f);
        c->angle = angle_add_degrees(c->angle, -D_001DE608_sda * 2.0f);
        break;
    case 3:
        if (a->sound == -1 || ((struct SoundSlot *)(sound_slots_base_us + (a->sound << 7)))->owner != o || ((struct SoundSlot *)(sound_slots_base_us + (a->sound << 7)))->state == 0) {
            a->sound = moby_play_sound_us(0, 4, o);
        }
        a->angle = angle_add_degrees(a->angle, -20.0f) ;
        a->angle2 = angle_add_us(0.0f, a->angle * DEG_TO_RAD(1.0f));
        joint_layer_drive(a->moby, a->unk_F0, 0, 2.0f, 2.0f);
        a->angle3 = angle_add_us(0.0f, a->angle * DEG_TO_RAD(1.0f));
        joint_layer_drive(a->moby, a->unk_170, 1, 2.0f, 2.0f);
        c->angle = angle_add_degrees(c->angle, D_001DE608_sda * 2.0f);
        break;
    default:
        break;
    }
    a->unk_00->rotation.x = angle_add_us(0.0f, c->angle * DEG_TO_RAD(1.0f));
    mat3_from_euler_vu0_us(a->unk_00->matrix, &a->unk_00->rotation);
    if (c->angle == c->unk_00) {
        c->state = 4;
        moby_play_sound_us(2, 0, o);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L03_003AB770 */
