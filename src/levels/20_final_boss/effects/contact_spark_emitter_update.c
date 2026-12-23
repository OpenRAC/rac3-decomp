#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_20.h"
#include "names/levels/shared.h"
#include "names/variants/levels/20_final_boss/effects/contact_spark_emitter_update.h"

/* localdecomp:start func_L20_0035CA68 */
extern u8 sound_slots_base[];
extern u8 hero_position[];
extern s32 final_boss_emitters_stopped;
extern s32 final_boss_defeated;
extern f32 rand_range(f32, f32);
extern s32 rand_below(s32);
extern f32 rand_angle(void);
extern void dir_from_angles(void *, f32, f32, f32);
extern f32 rand_range_signed(f32, f32);
extern void particle_spawn_sparkle(void *, s32, f32, f32, s32, s32, s32, void *, f32, s32);
extern s32 moby_play_sound(s32, s32, void *);
extern void sound_stop(s32);
extern s32 coll_sphere_push(void *, s32, u8 *, f32);

typedef struct {
    f32 x, y, z, w;
} V_0035CA68 __attribute__((aligned(16)));

typedef struct {
    u8 pad0[0x18];
    u8 *moby;
    u8 pad1[4];
    V_0035CA68 pos;
} ContactSparkCollResult;

extern ContactSparkCollResult final_boss_coll_result;

typedef struct {
    u8 pad0[0xC];
    s32 sound_slot;
    f32 scroll_u;
    f32 scroll_u_speed;
    f32 scroll_v;
    f32 scroll_v_speed;
    s32 flag;
} ContactSparkEmitterVars;

/* Update for a moby that scrolls two texture offsets and, while the hero is touching a moby of
   class 0x10FB, sprays sparks from the contact point and keeps sound 1 playing. Two level flags
   switch it off for good and remove its collision. */
void contact_spark_emitter_update(u8 *moby)
{
    ContactSparkEmitterVars *pvars;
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

    pvars = *(ContactSparkEmitterVars **)(moby + 0x68);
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
    pvars->scroll_u_speed = rand_range(0.003f, 0.005f);
    pvars->scroll_v_speed = rand_range(0.001f, 0.0025f);

    if (final_boss_emitters_stopped != 0 && pvars->flag == 0) {
        *(s32 *)(moby + 0x98) = 0;
        moby[0x20] = 3;
    }
    if (final_boss_defeated != 0) {
        *(s32 *)(moby + 0x98) = 0;
        moby[0x20] = 3;
    }

    probe_pos = *(V_0035CA68 *)hero_position;
    probe_pos.z += 0.75f;
    if (coll_sphere_push(&probe_pos, 0, *(u8 **)(hero_position + 0x2540), 0.5f) != 0
        && (touched_moby = final_boss_coll_result.moby) != 0 && *(s16 *)(touched_moby + 0xAA) == 0x10FB) {
        spark_pos = final_boss_coll_result.pos;
        for (i = 0; i < 3; i++) {
            slot_index = pvars->sound_slot;
            if (slot_index == -1 || (sound_record = &sound_slots_base[slot_index * 128], *(u8 **)(sound_record + 0xDC) != moby) || sound_record[0xD0] == 0)
                pvars->sound_slot = moby_play_sound(1, 4, moby);
            size = rand_range(1.0f, 2.0f);
            roll_direction = rand_below(2);
            if (roll_direction == 0)
                roll_direction--;
            yaw = rand_angle();
            pitch = rand_range(0.34906584f, 1.5358897f);
            dir_from_angles(&velocity, rand_range(0.05f, 0.1f), yaw, pitch);
            old = spark_pos;
            spark_pos.x += rand_range_signed(0.0f, 0.15f);
            spark_pos.y += rand_range_signed(0.0f, 0.15f);
            spark_pos.z += rand_range_signed(0.0f, 0.15f);
            particle_spawn_sparkle(&spark_pos, 12, size * 0.1f, size, 0xFF803040, 0, roll_direction, &velocity, 0.006f, 0);
        }
    } else {
        slot = pvars->sound_slot;
        if (slot != -1) {
            u8 *playing_record;

            playing_record = sound_slots_base + slot * 128;
            if (*(u8 **)(playing_record + 0xDC) == moby && playing_record[0xD0] != 0)
                sound_stop(slot);
        }
        pvars->sound_slot = -1;
    }
}
/* localdecomp:end func_L20_0035CA68 */
