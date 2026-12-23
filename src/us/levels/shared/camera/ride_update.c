#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_003CFB08 (src/levels/shared/L01_003CFB08.c). */
#include "common.h"
/* localdecomp:start func_L01_003CE1F8 */
#include "vu0.h"

typedef struct {
    u8 pad0[0x10];
    vu0_v4 pos;              /* 0x10 */
    u8 state;                /* 0x20 */
    u8 pad21[0x30 - 0x21];
    u8 b30;                  /* 0x30 */
    u8 pad31[0xC0 - 0x31];
    vu0_v4 mtx[3];           /* 0xC0 */
    u8 padF0[0xF8 - 0xF0];
    f32 fF8;                 /* 0xF8 */
} RideMoby;

typedef struct {
    s32 i0;                  /* 0x00 */
    u8 pad4[0x24 - 0x4];
    s32 i24;                 /* 0x24 */
    s32 i28;                 /* 0x28 */
    s32 i2C;                 /* 0x2C */
    u8 pad30[0x38 - 0x30];
    s32 i38;                 /* 0x38 */
    u8 pad3C[0x40 - 0x3C];
    s32 i40;                 /* 0x40 */
    s32 i44;                 /* 0x44 */
    u8 pad48[0x4C - 0x48];
    s32 sound;               /* 0x4C */
    u8 pad50[0x54 - 0x50];
    f32 f54;                 /* 0x54 */
    u8 pad58[0x60 - 0x58];
    s32 i60;                 /* 0x60 */
    s32 i64;                 /* 0x64 */
    s32 i68;                 /* 0x68 */
    s32 i6C;                 /* 0x6C */
    u8 pad70[0xB0 - 0x70];
    u8 bB0;                  /* 0xB0 */
    u8 bB1;                  /* 0xB1 */
    u8 padB2[0xB4 - 0xB2];
    s32 iB4;                 /* 0xB4 */
    s32 iB8;                 /* 0xB8 */
    u8 padBC[0x130 - 0xBC];
    f32 f130;                /* 0x130 */
    f32 f134;                /* 0x134 */
    u8 pad138[0x140 - 0x138];
    vu0_v4 v140;             /* 0x140 */
    vu0_v4 v150;             /* 0x150 */
} RideVars;

typedef struct { u8 pad[0xAA]; u16 oClass; } RideHeroStandMoby;

typedef struct {
    u8 pad_0[0x80];
    vu0_v4 pos;                /* 0x80 */
    u8 pad_90[0x33C - 0x90];
    f32 f33C;                  /* 0x33C */
    u8 pad_340[0x35C - 0x340];
    RideHeroStandMoby *m35C;       /* 0x35C */
    s32 i360;                  /* 0x360 */
    u8 pad_364[0x36E - 0x364];
    s16 h36E;                  /* 0x36E */
    u8 pad_370[0x25C4 - 0x370];
    s32 state;                 /* 0x25C4 */
    u8 pad_25C8[0x2850 - 0x25C8];
    s32 i2850;                 /* 0x2850 */
} RideHeroView;

typedef struct { u8 pad[0x30]; vu0_v4 pos; u8 pad40[0x30]; vu0_v4 v70; } RideCuboid;
typedef struct { u8 pad[0x10]; vu0_v4 pos; u8 pad20[0x14]; u16 flags; u8 pad36[0x100 - 0x36]; } RideLinkedMoby;
typedef struct { u8 pad[0xD0]; u8 playing; u8 padD1[0xDC - 0xD1]; void *owner; } Chan_003CFB08;

extern RideHeroView hero_us;
extern u8 sound_slots_base_us[];
extern RideCuboid *level_cuboids_l01_us;
extern RideLinkedMoby *moby_array_base_veldin_us;
extern s32 D_L01_001DFBC0_003CE1F8;
extern f32 ride_camera_slow_speed_us, ride_start_distance_us, ride_exit_distance_us, ride_exit_distance_alt_us;
__asm__(".extern D_L01_001DF2E8, 4");
__asm__(".extern D_L01_001DF2FC, 4");
__asm__(".extern D_L01_001DF300, 4");
__asm__(".extern D_L01_001DF304, 4");

#define HERO D_001A4BE0
#define CHAN(h) ((Chan_003CFB08 *)(D_001A30B0 + (h) * 0x80))

/* Update of a Veldin-style interactive object: a 12-state machine (0 init, 1 wait for its trigger,
 * 2 arm and check the hero's zone, 3-9 activation and cool-down phases, 10 a looping sound while the
 * hero rides it, 11 wait for the linked spot, 12 shut down). Each state ends by setting the next one
 * (`moby_set_state`). */
void ride_update_us(RideMoby *self) {
    extern s32 ride_init();
    extern s32 ride_group_activate();
    extern void ride_group_launch();
    extern void ride_group_place_on_slots();
    extern void ride_camera_reset();
    extern void ride_camera_steer();
    extern void ride_camera_update();
    extern void ride_hero_and_group_update();
    extern void ride_update_progress();
    extern void ride_particles_tick();
    extern void ride_particles_emit();
    extern void ride_particles_prefill();
    extern void ride_held_moby_place();
    extern void ride_held_moby_layer_remove();
    extern void ride_block_look();
    extern void ride_attacks_update();
    extern s32 func_00388398(void *);
    extern void func_003886E8(void *, void *, f32);
    extern f32 func_00388730(void *, void *);
    extern void func_003BD360(void *);
    extern s32 func_0037E0F0(void *, s32, s32);
    extern void func_0039FB08(s32);
    extern void progress_flag_set(s32);
    extern void moby_set_state(void *, s32, s32);
    extern void message_slot_show(s32, s32, s32, s32, s32, s32, s32);
    extern s32 moby_state_entered(void *);
    extern s32 class_sound_play(s32, s32, void *, s32);
    extern void hero_teleport(void *, void *, s32, s32);
    extern s32 func_L01_004FC518_003CE1F8(s32, s32);
    extern void hero_move_to(void *, s32, f32);
    RideVars *obj = (RideVars *)*(void **)((u8 *)self + 0x68);
    vu0_v4 v;
    vu0_v4 *m;
    RideCuboid *ent;
    s32 t;
    s32 state;
    s32 h1, h2, h3;
    s32 idx;
    f32 d;

    if (self->state == 0) {
        ride_init(self, obj);
        return;
    }
    switch (self->state) {
    case 1:
        if ((obj->i2C == -1 && obj->i40 == -1) || ride_group_activate(self, obj)) {
            moby_set_state(self, 2, -1);
        }
        break;
    case 2:
        t = HERO.state;
        if (t == 0x74 || t == 0x31 || t == 0x65) {
            break;
        }
        if (obj->iB4 == D_L01_001DFBC0_003CE1F8 - 1) {
        if (obj->i6C != -1 && func_0037E0F0(&HERO.pos, obj->i6C, 0)) {
            ent = &level_cuboids_l01_us[obj->i68];
            if (obj->i60) {
                ride_held_moby_place(self, obj);
                hero_teleport(&ent->pos, &ent->v70, 0x74, 1);
                ride_update_progress(self, obj);
                ride_group_place_on_slots(self, obj);
                ride_particles_prefill(self, obj);
                ride_camera_reset(self, obj);
                ride_camera_steer(self, obj);
                moby_set_state(self, 6, -1);
                break;
            }
            if (obj->i64 != -1) {
                ride_held_moby_place(self, obj);
            }
            hero_teleport(&ent->pos, &ent->v70, 0xB0, 1);
            ride_update_progress(self, obj);
            ride_group_place_on_slots(self, obj);
            ride_camera_reset(self, obj);
            self->b30 = 0xFF;
            obj->i38 = 0;
            obj->v150 = obj->v140;
            obj->f134 = obj->f54;
            obj->i44 = 0;
            moby_set_state(self, 9, -1);
            break;
        }
        if (func_0037E0F0(&HERO.pos, obj->i0, 0)) {
            ride_update_progress(self, obj);
            ride_group_place_on_slots(self, obj);
            ride_particles_emit(self, obj);
            ride_camera_reset(self, obj);
            moby_set_state(self, 3, -1);
        }
        } else {
            if ((obj->i6C != -1 && func_0037E0F0(&HERO.pos, obj->i6C, 0)) || func_0037E0F0(&HERO.pos, obj->i0, 0)) {
                ride_block_look(self);
            }
            obj->iB4 = D_L01_001DFBC0_003CE1F8;
            obj->bB1 = 0;
        }
        break;
    case 3:
        t = moby_state_entered(self);
        m = self->mtx;
        if (t) {
            if (obj->i28 != -1) {
                obj->f130 = func_00388730(&moby_array_base_veldin_us[obj->i28].pos, m);
            } else {
                obj->f130 = func_00388730(&self->pos, m);
            }
        }
        ride_update_progress(self, obj);
        ride_camera_steer(self, obj);
        ride_group_place_on_slots(self, obj);
        ride_particles_tick(self, obj);
        d = func_00388730(&HERO.pos, m) - obj->f130;
        if (ride_start_distance_us < d) {
            func_003886E8(&v, m, 20.0f);
            vec_add_ab(&v, &v, &level_cuboids_l01_us[obj->i0].pos);
            hero_move_to(&v, 0, self->fF8);
            ride_group_launch(self, obj);
            moby_set_state(self, 4, -1);
        }
        break;
    case 4:
        ride_update_progress(self, obj);
        ride_camera_steer(self, obj);
        ride_particles_tick(self, obj);
        d = func_00388730(&HERO.pos, self->mtx) - obj->f130;
        if (ride_exit_distance_us < d || (obj->i60 && ride_exit_distance_alt_us < d)) {
            func_L01_004FC518_003CE1F8(0x69, 1);
            moby_set_state(self, 5, -1);
        }
        break;
    case 5:
        ride_update_progress(self, obj);
        ride_camera_steer(self, obj);
        ride_particles_tick(self, obj);
        if (HERO.pos.z < level_cuboids_l01_us[obj->i0].pos.z && 3.0f < HERO.f33C) {
            func_L01_004FC518_003CE1F8(0xB0, 1);
            self->b30 = 0xFF;
            moby_set_state(self, 10, -1);
            obj->v150 = obj->v140;
            obj->f134 = obj->f54;
            obj->i38 = 0;
            obj->i44 = 0;
        }
        break;
    case 6:
        if (moby_state_entered(self)) {
            if (obj->i28 != -1) {
                obj->f130 = func_00388730(&moby_array_base_veldin_us[obj->i28].pos, self->mtx);
            } else {
                obj->f130 = func_00388730(&self->pos, self->mtx);
            }
            obj->iB4 = 0x50;
        }
        ride_update_progress(self, obj);
        ride_camera_steer(self, obj);
        ride_group_place_on_slots(self, obj);
        ride_particles_tick(self, obj);
        if (func_00388398(&obj->iB4)) {
            func_003886E8(&v, self->mtx, 20.0f);
            vec_add_ab(&v, &v, &level_cuboids_l01_us[obj->i0].pos);
            hero_move_to(&v, 0, self->fF8);
            moby_set_state(self, 7, -1);
        }
        break;
    case 7:
        ride_update_progress(self, obj);
        ride_camera_steer(self, obj);
        ride_group_place_on_slots(self, obj);
        ride_particles_tick(self, obj);
        d = func_00388730(&HERO.pos, self->mtx) - obj->f130;
        if (ride_exit_distance_us < d || (obj->i60 && ride_exit_distance_alt_us < d)) {
            func_L01_004FC518_003CE1F8(0x69, 1);
            moby_set_state(self, 8, -1);
        }
        break;
    case 8:
        ride_update_progress(self, obj);
        ride_camera_steer(self, obj);
        ride_group_place_on_slots(self, obj);
        ride_particles_tick(self, obj);
        if (HERO.pos.z < level_cuboids_l01_us[obj->i0].pos.z && 3.0f < HERO.f33C) {
            ride_held_moby_layer_remove(self, obj);
            func_L01_004FC518_003CE1F8(0xB0, 1);
            self->b30 = 0xFF;
            moby_set_state(self, 9, -1);
            obj->v150 = obj->v140;
            obj->f134 = obj->f54;
            obj->i38 = 0;
            obj->i44 = 0;
        }
        break;
    case 9:
        ride_update_progress(self, obj);
        if (moby_state_entered(self)) {
            obj->iB4 = obj->iB8;
            ride_particles_emit(self, obj);
        }
        ride_group_place_on_slots(self, obj);
        ride_particles_tick(self, obj);
        ride_hero_and_group_update(self, obj);
        ride_camera_update(self, obj, 1);
        if (func_00388398(&obj->iB4)) {
            ride_group_launch(self, obj);
            moby_set_state(self, 10, -1);
        }
        break;
    case 10:
        message_slot_show(0, 5, 0, 1, 0, 0, 0);
        ride_update_progress(self, obj);
        state = HERO.state;
        if (state != 0xB0 && state != 0x16 && state != 0x39) {
            if (obj->i24 != -1 && HERO.i2850 > 0) {
                progress_flag_set(obj->i24);
            }
            ride_camera_update(self, obj, 0);
            h1 = obj->sound;
            if (h1 != -1 && CHAN(h1)->owner == self && CHAN(h1)->playing) {
                func_0039FB08(h1);
            }
            obj->sound = -1;
            moby_set_state(self, 12, -1);
            break;
        }
        ride_hero_and_group_update(self, obj);
        if (ride_camera_slow_speed_us < HERO.f33C ||
            (HERO.m35C != 0 && (u32)(HERO.m35C->oClass - 0x191F) < 2)) {
            ride_camera_update(self, obj, 1);
            h2 = obj->sound;
            if (h2 == -1 || CHAN(h2)->owner != self || !CHAN(h2)->playing) {
                obj->sound = class_sound_play(2, 4, self, 0x1D84);
            }
        } else {
            ride_camera_update(self, obj, 0);
            h3 = obj->sound;
            if (h3 != -1 && CHAN(h3)->owner == self && CHAN(h3)->playing) {
                func_0039FB08(h3);
            }
            obj->sound = -1;
        }
        ride_attacks_update(self, obj);
        ride_particles_tick(self, obj);
        break;
    case 11:
        idx = obj->i40;
        if (idx != -1) {
            if (((RideLinkedMoby *)((u8 *)moby_array_base_veldin_us + (idx << 8)))->flags & 2) {
                moby_set_state(self, 1, -1);
            }
        } else {
            moby_set_state(self, 1, -1);
        }
        break;
    case 12:
        if (HERO.i360 != 0 && HERO.h36E == 0) {
            if (obj->bB0 != 0 || obj->i40 != -1) {
                moby_set_state(self, 11, -1);
            } else {
                func_003BD360(self);
            }
        } else {
            message_slot_show(0, 5, 0, 1, 0, 0, 0);
        }
        break;
    }
}
/* localdecomp:end func_L01_003CE1F8 */
