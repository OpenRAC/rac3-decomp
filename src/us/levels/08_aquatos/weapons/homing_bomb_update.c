#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_08.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/aquatos_records.h"
#include "structs/sound.h"

/* localdecomp:start func_L08_003B22F0 */
#include "vu0.h"

typedef struct {
    f32 speed;
    f32 trigger_range;
    long light;
    f32 angle;
    f32 offset_x;
    s32 sound;
} HomingBombVars;


extern u8 sound_slots_base_us[];
extern struct Hero hero_us;
extern u8 hero_position_us[];
extern s32 D_L08_001E8A98_003B22F0 __attribute__((section(".data")));
extern f32 homing_bomb_bob_amplitude_us __attribute__((section(".sdata")));
extern f32 homing_bomb_bob_degrees_per_second_us __attribute__((section(".sdata")));
__asm__(".extern D_L08_001DE610, 4");
__asm__(".extern D_L08_001DE614, 4");
extern f32 rand_angle_us(void);
extern s32 moby_play_sound_us(s32, s32, void *);
extern f32 vec_distance_us(void *, void *);
extern void moby_set_state(void *, s32, s32);
extern void vec_set_length_us(void *, void *, f32);
extern s32 coll_sphere_push(void *, s32, u8 *, f32);
extern f32 rand_range_us(f32, f32);
extern void moby_set_colour(void *, s32, s32, s32);
extern s32 func_L01_0032FE90_003B22F0(u8 *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
    s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void moby_remove_us(void *);
extern void moby_bob(void *, void *, void *, f32, f32, f32);

/* Updates a homing bomb: it hums until the hero comes within range, then flies at him with a fuse
   that blinks red and beeps, and explodes when the fuse runs out. Touching the hero cuts the fuse
   short. */
void homing_bomb_update_us(void *arg) {
    struct Moby *m = arg;
    HomingBombVars *p = m->pvar;

    switch (m->state) {
    case 0:
        p->angle = rand_angle_us();
        moby_set_state(m, 1, -1);
        break;
    case 1: {
        s32 idx = p->sound;
        struct SoundSlot *e;
        if (idx == -1 || (e = sound_slots_base_us + (idx << 7), e->owner != m) || e->state == 0) {
            p->sound = moby_play_sound_us(2, 4, m);
        }
        if (vec_distance_us(&m->position, hero_position_us) <= p->trigger_range) {
            moby_set_state(m, 2, -1);
        }
        break;
    }
    case 2: {
        vu0_v4 v __attribute__((aligned(16)));
        s32 flag;
        vec_sub_ba(&v, &hero_us.body_center, &m->position);
        vec_set_length_us(&v, &v, p->speed * 0.01666666753590107f);
        vec_add_ba(&m->position, &v, &m->position);
        flag = 0;
        if (coll_sphere_push(&m->position, 1, (u8 *)m, 1.5f) != 0 && D_L08_001E8A98_003B22F0 == (s32)hero_us.body_moby) {
            flag = 1;
        }
        if (m->class_byte == 0) {
            m->class_byte = 0xB3;
            p->light = m->light;
            *(s32 *)&p->light = *(s32 *)&m->light;
        } else if (m->class_byte > 0xF && flag) {
            f32 r = 5.0f;
            m->class_byte = (s32)rand_range_us(r, 15.0f);
        }
        if (m->class_byte % 60 == 0x39 || m->class_byte == 0xD) {
            moby_play_sound_us(0, 0x20, m);
        }
        if (m->class_byte % 60 >= 0x29 || m->class_byte < 0xF) {
            moby_set_colour(m, 0xC8, 0x40, 0x40);
        } else {
            m->light = p->light;
        }
        if (m->class_byte == 1) {
            m->light = p->light;
            moby_set_state(m, 3, -1);
        }
        m->hit = 0xFF;
        m->class_byte--;
        break;
    }
    case 3:
        moby_play_sound_us(1, 0x20, m);
        func_L01_0032FE90_003B22F0((u8 *)&m->position, 0, 0x19, 0x14, 0x14, 0x14, 0x14, 2, 1.0f, 0.0f, 4.0f, 2.0f,
            0, 1, 0, 0, 0, 1, 1, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF,
            0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
        moby_remove_us(m);
        return;
    }
    moby_bob(m, &p->angle, &p->offset_x, homing_bomb_bob_amplitude_us, homing_bomb_bob_degrees_per_second_us * 0.017453292f * 0.01666666753590107f, -1.0f);
}
/* localdecomp:end func_L08_003B22F0 */
