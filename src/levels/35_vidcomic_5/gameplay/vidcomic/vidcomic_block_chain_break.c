#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_35.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_35.h"
#include "names/levels/shared.h"

/* declared by functions of L35_003A29A8.c, which this file was cut from */
extern u8 hero[];

/* localdecomp:start func_L35_003A3498 */
extern u8 hero[];
extern void moby_remove(u8 *a);
extern void moby_set_state(u8 *moby, s32 a, s32 b);

/* Disposes of a broken block: drops the hero's references to it, then removes it, or moves it to
   state 3 when pvars+0x98 says it grows back. */
void vidcomic_block_dispose(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    u8 *ratchet = hero;
    s32 hidden_state;
    hidden_state = 3;
    if (*(u8 **)(ratchet + 0x538) == moby) {
        *(u8 **)(ratchet + 0x538) = 0;
    }
    if (*(u8 **)(ratchet + 0x3C0) == moby) {
        *(u8 **)(ratchet + 0x3C0) = 0;
    }
    if (*(u8 **)(ratchet + 0x35C) == moby) {
        *(u8 **)(ratchet + 0x35C) = 0;
    }
    if (*(s32 *)(pvars + 0x98) == 0) {
        moby_remove(moby);
    } else {
        moby_set_state(moby, hidden_state, -1);
    }
    hidden_state = 0;
}
/* localdecomp:end func_L35_003A3498 */

/* localdecomp:start func_L35_003A3500 */
extern s32 timer_tick(void *);
extern s32 hero_is_on_moby(void *);
extern s32 class_sound_play(s32, s32, s32, s32);
extern f32 lerp(f32, f32, f32);
extern void particle_emitter_update(void *, void *);
extern void moby_colour_pulse_update(void *, void *);
extern s32 damage_queue_get(void *, s32, s32);
extern void moby_hit_flash_start_front(void *, void *);
extern void moby_set_class(void *, s32);
extern void vidcomic_block_hit_sparks(u8 *, u8 *);
extern s32 hero_ground_frames __attribute__((section(".data")));
extern u8 vidcomic_block_emitter[] __attribute__((section(".sdata")));
__asm__(".extern D_L35_001E1D60, 16");
extern f32 vidcomic_block_hit_emitter_rate;
extern f32 vidcomic_block_stand_end_emitter_rate;
extern f32 vidcomic_block_particle_rate;
extern s32 vidcomic_block_stand_frames;
__asm__(".extern D_L35_001DE98C, 4");
__asm__(".extern D_L35_001DE994, 4");
__asm__(".extern D_L35_001DE998, 4");
__asm__(".extern D_L35_001DE9A0, 4");

/* Upkeep of an intact block: a timed one breaks after the hero has stood on it long enough; a
   hit takes health and changes the model to a more damaged class, breaking it (state 2) at zero. */
void vidcomic_block_intact_update(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    u8 *hit;
    u8 *attacker;
    u8 *ratchet;

    timer_tick(pvars + 0x9C);
    timer_tick(pvars + 0xA8);
    if (*(s32 *)(pvars + 0x98) != 0 && hero_is_on_moby(moby) != 0) {
        if (hero_ground_frames < 2) {
            class_sound_play(0, 0, (s32)moby, 0x1D67);
        }
        *(f32 *)(vidcomic_block_emitter + 4) =
            lerp(vidcomic_block_stand_end_emitter_rate, vidcomic_block_particle_rate, (f32)*(s32 *)(pvars + 0x90) / (f32)vidcomic_block_stand_frames);
        particle_emitter_update(vidcomic_block_emitter, moby);
        if (timer_tick(pvars + 0x90) != 0) {
            moby_set_state(moby, 2, -1);
        }
    }
    if (moby[0x20] != 4) {
        moby_colour_pulse_update(moby, pvars + 0x70);
    }
    hit = (u8 *)damage_queue_get(moby, 0x10000, 0);
    if (hit == 0) {
        return;
    }
    moby[0xA8] = 0xFF;
    if (!(0.0f < *(f32 *)(hit + 0x2C))) {
        return;
    }
    if (*(s32 *)(pvars + 0x9C) > 0) {
        return;
    }
    attacker = *(u8 **)(hit + 0x20);
    if (attacker != 0) {
        ratchet = hero;
        if (*(s16 *)(attacker + 0xAA) == *(s16 *)(*(u8 **)(ratchet + 0x25C0) + 0xAA)) {
            if (*(u8 **)(ratchet + 0x35C) == moby) {
                return;
            }
            if (!(*(f32 *)(ratchet + 0x88) < *(f32 *)(moby + 0x18))) {
                return;
            }
        }
    }
    pvars[0x77] = 0xFF;
    moby_hit_flash_start_front(moby, pvars + 0x70);
    *(f32 *)(vidcomic_block_emitter + 4) = vidcomic_block_hit_emitter_rate;
    vidcomic_block_hit_sparks(moby, hit);
    *(s32 *)(pvars + 0x9C) = 12;
    *(f32 *)(pvars + 0x94) -= *(f32 *)(hit + 0x2C);
    if (*(f32 *)(pvars + 0x94) <= 0.0f) {
        moby_set_state(moby, 2, -1);
        return;
    }
    if (*(s32 *)(pvars + 0x98) != 0) {
        return;
    }
    class_sound_play(0, 0, (s32)moby, 0x1D64);
    if (*(f32 *)(pvars + 0x94) == 2.0f) {
        moby_set_class(moby, 0x1D65);
    } else if (*(f32 *)(pvars + 0x94) == 1.0f) {
        moby_set_class(moby, 0x1D66);
    }
}
/* localdecomp:end func_L35_003A3500 */

/* localdecomp:start func_L35_003A3758 */
extern s32 vidcomic_block_stand_frames;
extern f32 vidcomic_block_health_permanent;
extern f32 vidcomic_block_health_regrowing;
extern u8 *vidcomic_moby_base_l35;
extern s32 vidcomic_block_emitter_ready;
extern s32 vidcomic_block_particle_max_life;
extern s32 vidcomic_block_particle_min_life;
extern f32 vidcomic_block_particle_rate;
extern s32 vidcomic_block_particle_texture;
extern u8 vidcomic_block_emitter[] __attribute__((section(".sdata")));
__asm__(".extern D_L35_001DE9A0, 4");
__asm__(".extern D_L35_001DE9BC, 4");
__asm__(".extern D_L35_001DE9B4, 4");
__asm__(".extern D_L35_001DE9B0, 4");
__asm__(".extern D_L35_001DE978, 4");
__asm__(".extern D_L35_001DE97C, 4");
__asm__(".extern D_L35_001DE998, 4");
__asm__(".extern D_L35_001DE99C, 4");

extern void moby_set_class(void *, s32);
extern s32 rand_int(s32, s32);
extern void particle_emitter_init(u8 *, s32, s32, f32, s32, void *);
extern void vidcomic_block_particle_update();

/* Sets up a block: stand timer, health and model by variant, its linked moby and, the first
   time, the shared particle emitter. */
void vidcomic_block_init(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    s32 linked_index;

    *(s32 *)(pvars + 0x90) = vidcomic_block_stand_frames;
    if (*(s32 *)(pvars + 0x98) == 0) {
        *(f32 *)(pvars + 0x94) = vidcomic_block_health_permanent;
        moby_set_class(moby, 0x1D64);
    } else {
        *(f32 *)(pvars + 0x94) = vidcomic_block_health_regrowing;
        moby_set_class(moby, rand_int(0x1D67, 0x1D68));
    }
    linked_index = *(s32 *)(pvars + 0xA0);
    if (linked_index != -1) {
        *(u8 **)(pvars + 0xA4) = vidcomic_moby_base_l35 + linked_index * 0x100;
    } else {
        *(u8 **)(pvars + 0xA4) = 0;
    }
    if (vidcomic_block_emitter_ready == 0) {
        vidcomic_block_emitter_ready = 1;
        particle_emitter_init(vidcomic_block_emitter, vidcomic_block_particle_max_life, vidcomic_block_particle_min_life, vidcomic_block_particle_rate, vidcomic_block_particle_texture, vidcomic_block_particle_update);
    }
}
/* localdecomp:end func_L35_003A3758 */

/* localdecomp:start func_L35_003A3828 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_003A3828;
typedef struct {
    u8 pad0[0x10];
    V_003A3828 pos;
    u8 b20;
    u8 pad21[0x89];
    u16 hAA;
} VidcomicBlockMoby;
extern f32 vidcomic_block_half_size;
__asm__(".extern D_L35_001DE9A4, 4");
extern VidcomicBlockMoby *coll_hit_moby __attribute__((section(".data")));
extern s32 coll_line(void *, void *, s32, void *, s32);

/* Probes a short line to each side of the block in +x, -x, +z and -z and breaks any intact block
   of class 0x1D64 to 0x1D66 found there. */
void vidcomic_block_chain_break(VidcomicBlockMoby *block) {
    V_003A3828 probe_end;
    VidcomicBlockMoby *neighbor;

    probe_end = block->pos;
    probe_end.x += vidcomic_block_half_size + vidcomic_block_half_size;
    if (coll_line(&block->pos, &probe_end, 2, block, 0) != 0) {
        neighbor = coll_hit_moby;
        if (neighbor != 0 && (u16)(neighbor->hAA - 0x1D64) < 3 && neighbor->b20 == 1) {
            moby_set_state((u8 *)neighbor, 2, -1);
        }
    }
    probe_end = block->pos;
    probe_end.x -= vidcomic_block_half_size + vidcomic_block_half_size;
    if (coll_line(&block->pos, &probe_end, 2, block, 0) != 0) {
        neighbor = coll_hit_moby;
        if (neighbor != 0 && (u16)(neighbor->hAA - 0x1D64) < 3 && neighbor->b20 == 1) {
            moby_set_state((u8 *)neighbor, 2, -1);
        }
    }
    probe_end = block->pos;
    probe_end.z += vidcomic_block_half_size + vidcomic_block_half_size;
    if (coll_line(&block->pos, &probe_end, 2, block, 0) != 0) {
        neighbor = coll_hit_moby;
        if (neighbor != 0 && (u16)(neighbor->hAA - 0x1D64) < 3 && neighbor->b20 == 1) {
            moby_set_state((u8 *)neighbor, 2, -1);
        }
    }
    probe_end = block->pos;
    probe_end.z -= vidcomic_block_half_size + vidcomic_block_half_size;
    if (coll_line(&block->pos, &probe_end, 2, block, 0) != 0) {
        neighbor = coll_hit_moby;
        if (neighbor != 0 && (u16)(neighbor->hAA - 0x1D64) < 3 && neighbor->b20 == 1) {
            moby_set_state((u8 *)neighbor, 2, -1);
        }
    }
}
/* localdecomp:end func_L35_003A3828 */

/* localdecomp:start func_L35_003A3A28 */
extern f32 vidcomic_rocket_shooter_explosion_scale;
extern f32 vidcomic_rocket_shooter_debris_speed_scale;
extern f32 vidcomic_rocket_shooter_joint_gain;
extern f32 vidcomic_rocket_shooter_joint_damping;
__asm__(".extern D_L35_001DEA00, 4");
__asm__(".extern D_L35_001DE9FC, 4");
__asm__(".extern D_L35_001DEA70, 4");
__asm__(".extern D_L35_001DEA6C, 4");
extern u8 vidcomic_zero_vector[8];
extern s32 moby_state_entered(u8 *);
extern void moby_sounds_stop(void *, s32);
extern s32 moby_play_sound(s32, s32, void *);
extern void moby_point_position(void *, s32, void *);
extern s32 explosion_spawn(u8 *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
    s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void vec_set_length(void *, void *, f32);
extern void func_L01_00451FE0(void *, s32, void *, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32);
extern void joint_layer_drive(void *, void *, s32, f32, f32);
extern void vidcomic_rocket_shooter_flinch(u8 *);
extern void vidcomic_shooter_wait(u8 *);
extern void vidcomic_rocket_shooter_init_attacks(u8 *);
extern void vidcomic_rocket_shooter_pick_attack(u8 *);
extern void vidcomic_shooter_walk(u8 *);
extern void vidcomic_shooter_set_state(u8 *, s32);
extern void vidcomic_shooter_attack_aimed(u8 *);
extern void vidcomic_shooter_attack_level(u8 *);
extern void vidcomic_shooter_turn(u8 *);
extern void vidcomic_rocket_shooter_upkeep(u8 *);

/* Update of a vid-comic enemy that cycles through up to four attacks: each state is run by its
   own handler, followed by the common hit and movement upkeep. State 0x42 explodes it and hides
   it. */
void vidcomic_rocket_shooter_update(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    f32 debris_velocity[4] __attribute__((aligned(16)));
    f32 burst_pos[4] __attribute__((aligned(16)));
    s32 attack;

    switch (moby[0x20]) {
    case 0x42:
        if (moby_state_entered(moby) == 0) {
            break;
        }
        *(s32 *)(moby + 0x98) = 0;
        *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) | 0x41) & 0xEFFF;
        moby_sounds_stop(moby, 1);
        moby_play_sound(1, 0, moby);
        moby_point_position(moby, 1, burst_pos);
        explosion_spawn((u8 *)burst_pos, 1, 0x19, 0x14, 0x14, 0x14, 0x2D, 2, vidcomic_rocket_shooter_explosion_scale, 0.0f, 0.0f, 2.0f,
                          1, 1, 1, 0, 1, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF,
                          0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
        vec_set_length(debris_velocity, pvars + 0xE0, vidcomic_rocket_shooter_debris_speed_scale);
        func_L01_00451FE0(moby, 0xFF, vidcomic_zero_vector, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
        break;
    case 1:
        vidcomic_rocket_shooter_flinch(moby);
        break;
    case 2:
        vidcomic_shooter_wait(moby);
        break;
    case 0:
        vidcomic_rocket_shooter_init_attacks(moby);
        vidcomic_rocket_shooter_pick_attack(moby);
        vidcomic_shooter_set_state(moby, 2);
        break;
    case 3:
        vidcomic_shooter_walk(moby);
        break;
    case 4:
        if (moby[0x60] & 2) {
            attack = *(s32 *)(pvars + 0x180);
            if (attack >= 0 && *(s32 *)(pvars + (attack << 5) + 0x11C) != 2) {
                vidcomic_shooter_set_state(moby, 6);
            } else {
                vidcomic_shooter_set_state(moby, 7);
            }
        }
        break;
    case 5:
        if (moby[0x60] & 2) {
            vidcomic_shooter_set_state(moby, 2);
        }
        break;
    case 6:
        vidcomic_shooter_attack_aimed(moby);
        break;
    case 7:
        vidcomic_shooter_attack_level(moby);
        break;
    case 8:
        vidcomic_shooter_turn(moby);
        break;
    }
    vidcomic_rocket_shooter_upkeep(moby);
    joint_layer_drive(moby, pvars + 0x50, 2, vidcomic_rocket_shooter_joint_gain, vidcomic_rocket_shooter_joint_damping);
}
/* localdecomp:end func_L35_003A3A28 */
