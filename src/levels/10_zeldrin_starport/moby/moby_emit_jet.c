#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_10.h"
#include "names/levels/shared.h"
#include "vu0.h"

/* localdecomp:start func_L10_00359EA0 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_359EA0;
typedef struct { u8 pad0[0x10]; u8 *f10; } ZeldrinParticleTextureTable;
__asm__(".extern D_L10_001DD760, 4");
__asm__(".extern D_L10_001DD768, 4");
__asm__(".extern D_L10_001DD76C, 4");
__asm__(".extern D_L10_001DD770, 4");
__asm__(".extern D_L10_001DD774, 4");
__asm__(".extern D_L10_001DD778, 4");
__asm__(".extern D_L10_001DD77C, 4");
__asm__(".extern D_L10_001DD780, 4");
__asm__(".extern D_L10_001DD784, 4");
__asm__(".extern D_L10_001DD788, 4");
__asm__(".extern D_L10_001DD78C, 4");
extern s32 vent_jet_sprite_count_zeldrin;
extern s32 vent_jet_sprite_life_zeldrin;
extern s32 vent_jet_glare_life_zeldrin;
extern s32 vent_jet_rare_start_colour_zeldrin;
extern s32 vent_jet_end_colour_zeldrin;
extern s32 vent_jet_main_start_colour_zeldrin;
extern f32 vent_jet_sprite_start_size_zeldrin;
extern f32 vent_jet_sprite_end_size_zeldrin;
extern f32 vent_jet_direction_jitter_zeldrin;
extern f32 vent_jet_sprite_speed_zeldrin;
extern f32 vent_jet_sprite_gravity_zeldrin;
extern ZeldrinParticleTextureTable particle_texture_lists_zeldrin;
extern void rand_direction(void *, f32, f32);
extern f32 rand_range(f32, f32);
extern void vec_set_length(void *, void *, f32);
extern s32 rand_below(s32);
extern s32 rand_int(s32, s32);
extern u8 *particle_spawn_spinning_sprite(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32);
extern void particle_spawn_glare(void *, void *, s32, f32);

/* Emits one frame of a jet from pos along direction, sized and sped by scale: several spinning
   sprites with randomized velocity and, one time in six, a glare streak. The sprites fade out
   over the last 50 frames of the moby's timer (pvars+0). */
void moby_emit_jet(u8 *moby, void *pos, void *direction, f32 scale) {
    V4_359EA0 origin;
    V4_359EA0 velocity;
    s32 frames_left;
    u8 alpha;
    s32 i;
    s32 color;
    s32 life;
    s32 spin;
    f32 start_size;
    f32 end_size;
    u8 *particle;

    {
        s32 *tp = *(s32 **)(moby + 0x68);
        origin = *(V4_359EA0 *)pos;
        frames_left = *tp;
    }
    if (frames_left < 50) {
        alpha = (s32)((f32)frames_left * 127.0f / 50.0f);
    } else {
        alpha = 0x7F;
    }
    for (i = 0; i < vent_jet_sprite_count_zeldrin; i++) {
        rand_direction(&velocity, vent_jet_direction_jitter_zeldrin * scale * 0.5f, vent_jet_direction_jitter_zeldrin * scale);
        vec_add_ab(&velocity, &velocity, direction);
        vec_set_length(&velocity, &velocity, rand_range(vent_jet_sprite_speed_zeldrin * 0.5f * scale, vent_jet_sprite_speed_zeldrin * scale) * 0.020000001f);
        if (rand_below(4) != 0) {
            color = vent_jet_main_start_colour_zeldrin;
        } else {
            color = vent_jet_rare_start_colour_zeldrin;
        }
        life = (vent_jet_sprite_life_zeldrin * 5 + 2) / 6;
        color |= alpha << 24;
        spin = rand_int(-2, 2);
        start_size = vent_jet_sprite_start_size_zeldrin * scale * 210000.0f;
        end_size = vent_jet_sprite_end_size_zeldrin * scale * 210000.0f;
        particle = particle_spawn_spinning_sprite(&origin, &velocity, life, spin, color, vent_jet_end_colour_zeldrin, 0, start_size, end_size,
                              rand_range(vent_jet_sprite_gravity_zeldrin * 0.3f, vent_jet_sprite_gravity_zeldrin));
        if (particle != 0) {
            particle[2] = *particle_texture_lists_zeldrin.f10;
            particle[3] = rand_below(2) ? 0x48 : 0x44;
        }
    }
    if (rand_below(6) == 0) {
        particle_spawn_glare(&origin, &velocity, (rand_int(vent_jet_glare_life_zeldrin - 5, vent_jet_glare_life_zeldrin) * 5 + 2) / 6, rand_range(40.0f, 80.0f) * 0.00040000002f);
    }
}
/* localdecomp:end func_L10_00359EA0 */

/* localdecomp:start func_L10_0035A158 */
typedef int u128_t_35A158 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_35A158;
__asm__(".extern D_L10_001DD764, 4");
extern s32 vent_jet_duration_zeldrin;
extern u8 sound_slots_base[];
extern u8 zero_vector_zeldrin[8];
extern void moby_emit_jet(u8 *, void *, void *, f32);
extern void moby_set_state(void *, s32, s32);
extern s32 damage_queue_get(void *, s32, s32);
extern s32 moby_play_sound(s32, s32, void *);
extern void sound_stop(s32);
extern void func_L01_00451FE0(void *, s32, void *, f32, s32, s32, s32, f32, f32, s32, f32, f32, f32, f32, f32, s32, s32, s32);
extern void func_L01_00451E78(void *, s32, f32);
extern void moby_remove(void *);
extern void vec_scale(void *, void *, f32);
extern s32 timer_tick(void *);

/* Update for a breakable object that vents when damaged: it throws debris, drops bolts, is
   probably hidden, and then emits jets from two points above and below it with a looping sound
   until its timer runs out, when it deletes itself. */
void breakable_vent_update(u8 *moby) {
    s32 *pvars = *(s32 **)(moby + 0x68);
    V4_35A158 down_direction;
    V4_35A158 up_direction;
    V4_35A158 upper_point;
    V4_35A158 lower_point;
    V4_35A158 offset;
    u128_t_35A158 zero;
    f32 scale_ratio;
    s32 sound_slot_index;
    u8 *slot;

    /* States: 0 set up, 1 waiting for damage, 2 venting, 3 finished. */
    switch (moby[0x20]) {
    case 0: {
        s32 t = (vent_jet_duration_zeldrin * 5 + 2) / 6;
        pvars[2] = -1;
        pvars[0] = t;
        moby_set_state(moby, 1, -1);
        break;
    }
    case 1:
        if (damage_queue_get(moby, -1, 0) != 0) {
            moby_play_sound(0, 0, moby);
            func_L01_00451FE0(moby, 0x7FF, zero_vector_zeldrin, 2.0f, 0xFF, 0xB4, 0, 3.5f, 2.0f, 0, 4.0f, -1.0f, -1.0f, 1.0f, 1.0f, 0x23, 0, 3);
            moby[0x31] = 0;
            *(s32 *)(moby + 0x98) = 0;
            *(u16 *)(moby + 0x34) |= 1;
            func_L01_00451E78(moby, 1, 0.0f);
            moby_set_state(moby, 2, -1);
        }
        break;
    case 2:
        {
            s32 playing_slot = pvars[2];
            if (playing_slot == -1 || *(u8 **)((slot = sound_slots_base + (playing_slot << 7)) + 0xDC) != moby || slot[0xD0] == 0) {
                pvars[2] = moby_play_sound(1, 4, moby);
            }
        }
        zero = 0;
        *(u128_t_35A158 *)&down_direction = zero;
        *(u128_t_35A158 *)&up_direction = zero;
        *(u128_t_35A158 *)&upper_point = zero;
        *(u128_t_35A158 *)&lower_point = zero;
        down_direction.z = -1.0f;
        up_direction.z = 1.0f;
        upper_point.z = 3.0f;
        lower_point.z = -4.15f;
        scale_ratio = *(f32 *)(moby + 0x2C) / *(f32 *)(*(u8 **)(moby + 0x24) + 0x24);
        vec_scale(&offset, &upper_point, scale_ratio);
        vec_add_ab(&upper_point, &offset, moby + 0x10);
        vec_scale(&offset, &lower_point, scale_ratio);
        vec_add_ab(&lower_point, &offset, moby + 0x10);
        moby_emit_jet(moby, &upper_point, &down_direction, scale_ratio);
        moby_emit_jet(moby, &lower_point, &up_direction, scale_ratio);
        if (timer_tick(pvars) != 0) {
            moby_set_state(moby, 3, -1);
        }
        break;
    case 3:
        sound_slot_index = pvars[2];
        if (sound_slot_index != -1) {
            slot = sound_slots_base + (sound_slot_index << 7);
            if (*(u8 **)(slot + 0xDC) == moby && slot[0xD0] != 0) {
                sound_stop(sound_slot_index);
            }
        }
        pvars[2] = -1;
        moby_remove(moby);
        return;
    }
    moby[0xA8] = 0xFF;
}
/* localdecomp:end func_L10_0035A158 */
