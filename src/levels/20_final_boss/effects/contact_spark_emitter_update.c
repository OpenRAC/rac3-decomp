#include "common.h"

/* localdecomp:start func_L20_0035CA68 */
extern u8 D_1A30B0[];
extern u8 D_1A4C60[];
extern s32 D_L20_001DEBF4;
extern s32 D_L20_001DEBF0;
extern f32 func_003824E0(f32, f32);
extern s32 func_00382468(s32);
extern f32 func_00382538(void);
extern void func_00382760(void *, f32, f32, f32);
extern f32 func_L01_00443A18(f32, f32);
extern void func_L01_0046B458(void *, s32, f32, f32, s32, s32, s32, void *, f32, s32);
extern s32 func_003A52A0(s32, s32, void *);
extern void func_003A4F28(s32);
extern s32 func_L01_003FB640(void *, s32, u8 *, f32);

typedef struct {
    f32 x, y, z, w;
} V_0035CA68 __attribute__((aligned(16)));

typedef struct {
    u8 pad0[0x18];
    u8 *moby;
    u8 pad1[4];
    V_0035CA68 pos;
} S_0035CA68;

extern S_0035CA68 D_L20_001E9BC0;

typedef struct {
    u8 pad0[0xC];
    s32 sound_slot;
    f32 scroll_u;
    f32 scroll_u_speed;
    f32 scroll_v;
    f32 scroll_v_speed;
    s32 flag;
} St_0035CA68;

/* Update for a moby that scrolls two texture offsets and, while the hero is touching a moby of
   class 0x10FB, sprays sparks from the contact point and keeps sound 1 playing. Two level flags
   switch it off for good and remove its collision. */
void func_L20_0035CA68(u8 *moby)
{
    St_0035CA68 *pvars;
    u8 *sound_record;
    u8 *touched_moby;
    s32 slot;
    s32 i;
    s32 roll_direction;
    s32 slot_index;
    f32 size;
    f32 yaw;
    f32 pitch;
    V_0035CA68 probe_pos;
    V_0035CA68 velocity;
    V_0035CA68 old;
    V_0035CA68 spark_pos;

    pvars = *(St_0035CA68 **)(moby + 0x68);
    if (moby[0x20] == 0) {
        moby[0x20] = 2;
        *(u16 *)(moby + 0x34) |= 0x41;
    }
    if (moby[0x20] != 2)
        return;

    pvars->scroll_u += pvars->scroll_u_speed * 1.2f;
    pvars->scroll_v += pvars->scroll_v_speed * 1.2f;
    if (pvars->scroll_u >= 8.0f)
        pvars->scroll_u -= 8.0f;
    if (pvars->scroll_v >= 8.0f)
        pvars->scroll_v -= 8.0f;
    pvars->scroll_u_speed = func_003824E0(0.003f, 0.005f);
    pvars->scroll_v_speed = func_003824E0(0.001f, 0.0025f);

    if (D_L20_001DEBF4 != 0 && pvars->flag == 0) {
        *(s32 *)(moby + 0x98) = 0;
        moby[0x20] = 3;
    }
    if (D_L20_001DEBF0 != 0) {
        *(s32 *)(moby + 0x98) = 0;
        moby[0x20] = 3;
    }

    probe_pos = *(V_0035CA68 *)D_1A4C60;
    probe_pos.z += 0.75f;
    if (func_L01_003FB640(&probe_pos, 0, *(u8 **)(D_1A4C60 + 0x2540), 0.5f) != 0
        && (touched_moby = D_L20_001E9BC0.moby) != 0 && *(s16 *)(touched_moby + 0xAA) == 0x10FB) {
        spark_pos = D_L20_001E9BC0.pos;
        for (i = 0; i < 3; i++) {
            slot_index = pvars->sound_slot;
            if (slot_index == -1 || (sound_record = &D_1A30B0[slot_index * 128], *(u8 **)(sound_record + 0xDC) != moby) || sound_record[0xD0] == 0)
                pvars->sound_slot = func_003A52A0(1, 4, moby);
            size = func_003824E0(1.0f, 2.0f);
            roll_direction = func_00382468(2);
            if (roll_direction == 0)
                roll_direction--;
            yaw = func_00382538();
            pitch = func_003824E0(0.34906584f, 1.5358897f);
            func_00382760(&velocity, func_003824E0(0.05f, 0.1f), yaw, pitch);
            old = spark_pos;
            spark_pos.x += func_L01_00443A18(0.0f, 0.15f);
            spark_pos.y += func_L01_00443A18(0.0f, 0.15f);
            spark_pos.z += func_L01_00443A18(0.0f, 0.15f);
            func_L01_0046B458(&spark_pos, 12, size * 0.1f, size, 0xFF803040, 0, roll_direction, &velocity, 0.006f, 0);
        }
    } else {
        slot = pvars->sound_slot;
        if (slot != -1) {
            u8 *playing_record;

            playing_record = D_1A30B0 + slot * 128;
            if (*(u8 **)(playing_record + 0xDC) == moby && playing_record[0xD0] != 0)
                func_003A4F28(slot);
        }
        pvars->sound_slot = -1;
    }
}
/* localdecomp:end func_L20_0035CA68 */
