#include "common.h"
#include "names/us/levels/level_02.h"
#include "names/us/levels/shared.h"
#include "vu0.h"

/* localdecomp:start func_L02_0034BB78 */
typedef union Vec_34CB58 {
    struct { f32 x, y, z, w; };
    f32 f[4];
} __attribute__((aligned(16))) Vec_34CB58;

typedef struct FloranaThrowerMoby FloranaThrowerMoby;

struct FloranaThrowerMoby {
    /* 0x000 */ u8 pad0[0x10];
    /* 0x010 */ Vec_34CB58 pos;
    /* 0x020 */ u8 b020;
    /* 0x021 */ u8 pad21[3];
    /* 0x024 */ u8 *p024;
    /* 0x028 */ u8 pad28[0x34 - 0x28];
    /* 0x034 */ u16 h034;
    /* 0x036 */ u8 pad36[0x42 - 0x36];
    /* 0x042 */ u8 b042;
    /* 0x043 */ u8 b043;
    /* 0x044 */ u8 pad44[4];
    /* 0x048 */ f32 f048;
    /* 0x04C */ u8 pad4C[0x60 - 0x4C];
    /* 0x060 */ u8 b060;
    /* 0x061 */ u8 pad61[0x68 - 0x61];
    /* 0x068 */ u8 *pv;
    /* 0x06C */ u8 pad6C[0x94 - 0x6C];
    /* 0x094 */ u8 b094;
    /* 0x095 */ u8 b095;
    /* 0x096 */ u16 h096;
    /* 0x098 */ s32 i098;
    /* 0x09C */ u8 pad9C[0xB0 - 0x9C];
    /* 0x0B0 */ u8 bB0;
    /* 0x0B1 */ u8 padB1;
    /* 0x0B2 */ u16 hB2;
    /* 0x0B4 */ u8 padB4[0xBC - 0xB4];
    /* 0x0BC */ u8 bBC;
    /* 0x0BD */ u8 padBD[3];
    /* 0x0C0 */ Vec_34CB58 vC0;
    /* 0x0D0 */ Vec_34CB58 vD0;
    /* 0x0E0 */ u8 padE0[0xF8 - 0xE0];
    /* 0x0F8 */ f32 fF8;
};

typedef struct FloranaThrowerVars {
    u8 pad0[0x30];
    /* 0x030 */ f32 f030;
    /* 0x034 */ s16 h034;
    u8 pad36[0xE];
    /* 0x044 */ u8 b044;
    u8 pad45[0x5F];
    /* 0x0A4 */ f32 f0A4;
    u8 padA8[0x68];
    /* 0x110 */ Vec_34CB58 v110;
    /* 0x120 */ s32 i120;
    u8 pad124[0x3C];
    /* 0x160 */ u8 x160[0xC0];
    /* 0x220 */ Vec_34CB58 v220;
    /* 0x230 */ s32 i230;
    /* 0x234 */ s16 h234;
    u8 pad236[0x6E];
    /* 0x2A4 */ f32 f2A4;
    /* 0x2A8 */ f32 f2A8;
    u8 pad2AC[0x20];
    /* 0x2CC */ f32 f2CC;
    /* 0x2D0 */ s32 i2D0;
    u8 pad2D4[0x2];
    /* 0x2D6 */ s16 h2D6;
    /* 0x2D8 */ s32 i2D8;
    u8 pad2DC[0xC];
    /* 0x2E8 */ s32 i2E8;
    /* 0x2EC */ FloranaThrowerMoby* p2EC;
    /* 0x2F0 */ Vec_34CB58 v2F0;
    /* 0x300 */ Vec_34CB58 v300;
    u8 pad310[0x60C];
    /* 0x91C */ s32 i91C;
    /* 0x920 */ s32 i920;
    u8 pad924[0x4];
    /* 0x928 */ s32 i928;
    /* 0x92C */ s32 i92C;
    u8 pad930[0x4];
    /* 0x934 */ s32 i934;
    u8 pad938[0x4];
    /* 0x93C */ s32 i93C;
    /* 0x940 */ u8 x940[0x68];
    /* 0x9A8 */ f32 f9A8;
    u8 pad9AC[0x14];
    /* 0x9C0 */ Vec_34CB58 v9C0;
    u8 pad9D0[0x4];
    /* 0x9D4 */ s32 i9D4;
    /* 0x9D8 */ s32 i9D8;
    u8 pad9DC[0x60];
    /* 0xA3C */ s32 iA3C;
} FloranaThrowerVars;

typedef struct FloranaThrowerHero {
    /* 0x0000 */ u8 pad0[0x80];
    /* 0x0080 */ Vec_34CB58 v80;
    /* 0x0090 */ u8 pad90[0xE0 - 0x90];
    /* 0x00E0 */ f32 fE0;
    /* 0x00E4 */ f32 fE4;
    /* 0x00E8 */ u8 padE8[0x1B8 - 0xE8];
    /* 0x01B8 */ s32 i1B8;
    /* 0x01BC */ u8 pad1BC[0x1DC - 0x1BC];
    /* 0x01DC */ s16 h1DC;
    /* 0x01DE */ u8 pad1DE[0xBDC - 0x1DE];
    /* 0x0BDC */ s16 hBDC;
    /* 0x0BDE */ u8 padBDE[0xC18 - 0xBDE];
    /* 0x0C18 */ f32 fC18;
    /* 0x0C1C */ u8 padC1C[0x1228 - 0xC1C];
    /* 0x1228 */ s32 held;
    /* 0x122C */ u8 pad122C[0x25C0 - 0x122C];
    /* 0x25C0 */ FloranaThrowerMoby *moby;
    /* 0x25C4 */ s32 state;
    /* 0x25C8 */ u8 pad25C8[0x2808 - 0x25C8];
    /* 0x2808 */ FloranaThrowerMoby *m2808;
    /* 0x280C */ u8 pad280C[0x2824 - 0x280C];
    /* 0x2824 */ f32 pickup;
    /* 0x2828 */ u8 pad2828[0x2850 - 0x2828];
    /* 0x2850 */ s32 health;
} FloranaThrowerHero;

typedef struct Ent_34CB58 {
    u8 pad0[4];
    s32 i4;
    u8 pad8[0x2C - 8];
} Ent_34CB58;

typedef struct FloranaCuboid {
    u8 pad0[0x30];
    Vec_34CB58 v30;
    u8 pad40[0x30];
    Vec_34CB58 v70;
} FloranaCuboid;

typedef struct ThrowerProjectileVars {
    Vec_34CB58 v00;
    u8 pad10[4];
    f32 f14;
    u8 pad18[8];
    s32 i20;
    u8 pad24[0x30 - 0x24];
    Vec_34CB58 v30;
} ThrowerProjectileVars;

typedef struct Cell_34CB58 {
    u8 pad0[0x144];
    FloranaThrowerMoby *m144;
    FloranaThrowerMoby *m148;
} Cell_34CB58;

typedef struct SoundStreamState {
    u8 pad0[0x24];
    s32 i24;
    u8 pad28[0x6C - 0x28];
    s32 i6C;
    u8 pad70[6];
    s16 h76;
    u8 pad78[0x94 - 0x78];
    s32 i94;
    s16 h98;
    u8 pad9A[4];
    s16 h9E;
} SoundStreamState;

extern FloranaThrowerHero hero_us;
extern u8 hero_position_us[];
extern Vec_34CB58 hero_pickup_point_us;
extern Ent_34CB58 D_L02_002F3D90[];
extern u8 popup_seen_bits_us[];
extern s32 hero_max_health_us[];
extern u8 D_001426E5[];
extern u8 D_001426E6[];
extern u8 D_001426E7[];
extern u8 moby_kill_counts_us[];
extern s32 D_001D545C_sda;
__asm__(".extern D_001D545C_sda, 4");
extern s32 D_L02_001D6690;
extern s32 game_mode_current_splitters_us;
extern s32 florana_thrower_hero_deaths_us;
extern s32 florana_thrower_hinted_deaths_us;
extern SoundStreamState sound_stream_state_us;
extern s32 level_frame_count_florana_us_l02[];
extern s32 D_L02_001DE540_m;
__asm__(".extern D_L02_001DE540_m, 16");
extern s32 D_L02_001DE540_sda;
__asm__(".extern D_L02_001DE540_sda, 4");
extern s32 florana_thrower_held_item_frames_us;
__asm__(".extern D_L02_001DE644, 16");
extern s32 D_L02_001DE644_sda;
__asm__(".extern D_L02_001DE644_sda, 4");
extern s32 florana_thrower_fight_death_base_us;
__asm__(".extern D_L02_001DCFB8, 4");
extern f32 screen_fade_level_florana_us;
extern f32 D_001DE2D0_sda;
__asm__(".extern D_001DE2D0_sda, 4");
extern FloranaCuboid *cuboids_florana_us;
extern u8 fog_red_florana_us;
__asm__(".extern D_L02_001DE3E4, 16");
extern u8 fog_green_florana_us;
__asm__(".extern D_L02_001DE3E5, 16");
extern u8 fog_blue_florana_us;
__asm__(".extern D_L02_001DE3E6, 16");
extern u8 D_L02_001DE3E6_sda;
__asm__(".extern D_L02_001DE3E6_sda, 1");
extern u8 popup_queue_florana_us[];
extern u8 camera_transform_florana_us[];

extern s32 func_0037E208(s32, s32);
extern s32 func_0037E1D8(s32);
extern void func_003BD9A0(void *, s32, void *);
extern s32 ball_damage_pushed(void *owner, f32 *start, f32 radius, s32 queryMode,
                             f32 distance, f32 scale, s32 first, s32 second, s32 mode);
extern s32 func_00388398(void *);
extern s32 func_003883C8(void *);
extern f32 func_00388800(void *, void *);
extern s32 func_0038E2E8(void *, s32);
extern s32 func_0038E440(void *);
extern s32 func_00399F90(void);
extern s32 func_00399C90(s32, s32);
extern s32 func_0039BEC0(s32, s32, s32, s32, u8 *);
extern void func_003BD360(void *);
extern void func_003BE4F0(void *, s32, s32, s32);
extern f32 func_003BEBF8(f32 *, f32, f32);
extern s32 help_show(s32, s32);
extern void progress_flag_set(s32);
extern void hero_item_grant(s32);
extern void joint_layer_drive(void *, void *, s32, f32, f32);
extern void moby_set_state(void *, s32, s32);
extern void message_show(s32, s32, s32);
extern s32 point_in_shape_group(void *, s32);
extern s32 moby_substate_entered(void *);
extern void moby_sounds_stop(void *, s32);
extern s32 game_mode_in_cutscene(void);
extern void hero_teleport(void *, void *, s32, s32);
extern s32 hero_camera_allowed(void);
extern void help_show_throttled_us(s32, s32);
extern s32 florana_thrower_pre_update_us(u8 *);
extern f32 func_0037E250(f32, f32);
extern void func_0037E4B8(void *, f32, f32, f32);
extern f32 func_00388770(void *);
extern f32 func_003887A0(void *);
extern void func_00388830(void *, void *, f32);
extern f32 func_00388A28(f32, f32);
extern f32 func_00389380(f32, f32);
extern f32 func_003893C8(f32, f32);
extern f32 func_00389468(f32, f32);
extern f32 func_003BE7F0(void *, s32, f32, void *);
extern void moby_killed_us(s32, s32, s32);
extern f32 moby_anim_frame_number(void *);
extern s32 enemy_knockback_update(void *, void *);
extern s32 moby_state_entered(void *);
extern s32 walker_step_facing_point(void *, void *);
extern void walker_set_params(void *, f32, f32, f32, f32);
extern void florana_thrower_die(void *);
extern void florana_thrower_post_update(u8 *);
extern void thrower_projectile_trail_draw(FloranaThrowerMoby *);
extern void thrower_projectile_trail_record(void *);
extern void florana_thrower_projectile_trail_clear(void *);
extern void draw_callback2_add(void (*)(FloranaThrowerMoby *), FloranaThrowerMoby *);
extern void moby_attach_to_joint(void *, s32, s32, s32);
extern void florana_thrower_group_show(void *, s32);
extern s32 walker_move_by(void *, void *);
extern s32 walker_turn_towards(void *, f32);
extern f32 func_003BEC60(f32 *, f32, void *, f32, f32, f32);
extern s32 anim_frame_reached_us(void *, f32);
extern s32 moby_group_count(s32, s32, s32);

void florana_thrower_update_us(FloranaThrowerMoby *s) {
    s32 dead;
    FloranaThrowerVars *v;
    /* The bone transform fills all four rows. */
    struct { Vec_34CB58 a, b, c, d; } jointMatrix;
    u8 *p;
    u8 *fl;
    u8 r, g, bl;
    Vec_34CB58 e;
    Vec_34CB58 f;

    v = (FloranaThrowerVars *)s->pv;
    if (florana_thrower_pre_update_us((u8 *)s)) {
        func_003BD360(v->p2EC);
        v->p2EC = 0;
        func_003BD360(s);
        return;
    }
    if (v->f030 <= 0.0f) {
        hero_us.h1DC = 3;
    }
    fl = popup_seen_bits_us;
    if ((*(s32 *)(fl + 0x6C) & 0x2000) && D_L02_001DE540_sda < 5) {
        func_003BD360(v->p2EC);
        v->p2EC = 0;
        func_003BD360(s);
        return;
    }
    if (hero_us.held == 9) {
        florana_thrower_held_item_frames_us++;
    } else {
        D_L02_001DE644_sda = 0;
    }
    if (s->b095 == 2 && florana_thrower_held_item_frames_us >= 0x709) {
        help_show(0x13D7, 0x104);
        florana_thrower_held_item_frames_us = 0;
    }
    switch (s->b095) {
    case 0:
        if (moby_substate_entered(s)) {
            v->h2D6 = func_0037E208(0, 30);
        }
        if (v->f2CC == 0.0f) {
            s->i098 = 0;
            s->h034 = (s->h034 | 0x41) & 0xEFFF;
            moby_sounds_stop(s, 1);
            v->p2EC->h034 |= 0x41;
            v->p2EC->h034 &= 0xEFFF;
            v->p2EC->i098 = 0;
            moby_sounds_stop(v->p2EC, 1);
            if (!(func_00388800(&s->pos, &hero_us.moby->pos) < 10.0f) && !point_in_shape_group(&hero_us.v80, v->i93C)) {
            } else if (func_0038E2E8(popup_queue_florana_us, 0x6B)) {
                func_0038E440(popup_queue_florana_us);
                moby_set_state(s, 3, 5);
                s->i098 = 0;
                s->h034 = (s->h034 | 0x41) & 0xEFFF;
                moby_sounds_stop(s, 1);
                v->p2EC->h034 |= 0x41;
                v->p2EC->h034 &= 0xEFFF;
                v->p2EC->i098 = 0;
                moby_sounds_stop(v->p2EC, 1);
            }
        }
        if (v->h234 == 1 && func_003883C8(&v->h2D6)) {
            moby_set_state(s, 0x11, 2);
            if (s->b043 != 0x10) {
                func_003BE4F0(s, 0x10, 0, 10);
            }
            break;
        }
        if (v->i2D8 != 0) {
            if (func_003883C8(&v->h2D6)) {
                moby_set_state(s, 4, 1);
                v->i2D8 = 0;
                if (v->i2D0 < 300) {
                    v->i2D0 = func_0037E208(0x1E0, 0x258);
                }
            }
        }
        break;
    case 4:
        s->i098 = 0;
        s->h034 = (s->h034 | 0x41) & 0xEFFF;
        moby_sounds_stop(s, 1);
        if (!game_mode_in_cutscene()) {
            jointMatrix.a.z = 315.0f;
            jointMatrix.a.x = 423.0f;
            jointMatrix.a.y = 571.366f;
            jointMatrix.b.z = 2.5307274f;
            jointMatrix.b.x = 0.0f;
            jointMatrix.b.y = 0.0f;
            hero_teleport(&jointMatrix.a, &jointMatrix.b, 0, 1);
            if (v->p2EC) {
                func_003BD360(v->p2EC);
                v->p2EC = 0;
            }
            D_001426E7[0] = 1;
            func_00399F90();
            hero_item_grant(3);
            func_00399F90();
            hero_us.pickup = 2.125f;
            if (s->hB2 & 1) {
                if (((moby_kill_counts_us[((s16)s->hB2 >> 1) + (D_001D545C_sda << 10)] >> 4) & 7) != 7) {
                    moby_kill_counts_us[((s16)s->hB2 >> 1) + (D_001D545C_sda << 10)] += 0x10;
                }
            } else {
                if ((moby_kill_counts_us[((s16)s->hB2 >> 1) + (D_001D545C_sda << 10)] & 7) != 7) {
                    moby_kill_counts_us[((s16)s->hB2 >> 1) + (D_001D545C_sda << 10)] += 1;
                }
            }
            progress_flag_set(s->bB0);
            game_mode_current_splitters_us = 3;
            D_L02_001D6690 = -2;
            func_0039BEC0(6, 2, 1, 3, 0);
            func_003BD360(s);
            return;
        }
        break;
    case 5:
        if (!game_mode_in_cutscene()) {
            FloranaCuboid *rec = (FloranaCuboid *)((u8 *)cuboids_florana_us + (v->i934 << 7));
            r = fog_red_florana_us;
            g = fog_green_florana_us;
            bl = fog_blue_florana_us;
            hero_teleport(&rec->v30, &rec->v70, 0, 1);
            D_001426E5[0] = 1;
            fog_red_florana_us = r;
            fog_green_florana_us = g;
            D_L02_001DE3E6_sda = bl;
            func_00399F90();
            message_show(0xC7A, -1, 0);
            if (v->p2EC) {
                func_003BD360(v->p2EC);
                v->p2EC = 0;
            }
            if (s->hB2 & 1) {
                if (((moby_kill_counts_us[((s16)s->hB2 >> 1) + (D_001D545C_sda << 10)] >> 4) & 7) != 7) {
                    moby_kill_counts_us[((s16)s->hB2 >> 1) + (D_001D545C_sda << 10)] += 0x10;
                }
            } else {
                if ((moby_kill_counts_us[((s16)s->hB2 >> 1) + (D_001D545C_sda << 10)] & 7) != 7) {
                    moby_kill_counts_us[((s16)s->hB2 >> 1) + (D_001D545C_sda << 10)] += 1;
                }
            }
            progress_flag_set(s->bB0);
            func_003BD360(s);
            return;
        }
        break;
    case 1:
        if (v->h234 == 1) {
            moby_set_state(s, 0xD, 2);
        } else if (v->i2D0 == 0) {
            moby_set_state(s, 3, 0);
        }
        break;
    case 2:
        joint_layer_drive(s, v->x940, 3, 0.02999999933f, 0.3000000119f);
        func_003BEBF8(&screen_fade_level_florana_us, 0.0f, 0.05000000447f);
        if (florana_thrower_fight_death_base_us == florana_thrower_hero_deaths_us && hero_us.health <= 0) {
            florana_thrower_hero_deaths_us = florana_thrower_fight_death_base_us + 1;
        }
        if (v->iA3C != 0 && sound_stream_state_us.h76 == 0 && sound_stream_state_us.h9E == 3 && sound_stream_state_us.h98 < 0x1B58) {
            v->iA3C = 0;
        }
        if (((Cell_34CB58 *)camera_transform_florana_us)->m144 == 0) {
            ((Cell_34CB58 *)camera_transform_florana_us)->m144 = s;
            ((Cell_34CB58 *)camera_transform_florana_us)->m148 = 0;
        }
        if (v->i920 == 0) {
            if (v->f030 < (f32)v->h034 * 0.6666f) {
                if (s->b020 != 15) {
                    if (s->b020 != 16 && s->b020 != 8 && s->b020 != 5 && s->b020 != 6 && s->b020 != 9 && s->b020 != 7) {
                        v->i920 = 1;
                        moby_set_state(s, 5, -1);
                        if (s->b043 != 8) {
                            func_003BE4F0(s, 8, 0, 10);
                        }
                    }
                }
            }
        }
        if (v->i920 == 1) {
            if (v->f030 < (f32)v->h034 * 0.3333f) {
                if (s->b020 != 15) {
                    if (s->b020 != 16 && s->b020 != 8 && s->b020 != 5 && s->b020 != 6 && s->b020 != 9 && s->b020 != 7) {
                        v->i920 = 2;
                        moby_set_state(s, 5, -1);
                        if (s->b043 != 8) {
                            func_003BE4F0(s, 8, 0, 10);
                        }
                    }
                }
            }
        }
        break;
    case 7:
        if (D_L02_001DE540_m >= 11) {
            florana_thrower_fight_death_base_us = florana_thrower_hero_deaths_us;
            if (florana_thrower_hero_deaths_us == 1 && florana_thrower_hinted_deaths_us == 0) {
                if (!hero_camera_allowed()) {
                    help_show_throttled_us(0xB76, 0xE10);
                    florana_thrower_hinted_deaths_us = florana_thrower_hero_deaths_us;
                }
            } else if (florana_thrower_hero_deaths_us - florana_thrower_hinted_deaths_us >= 2) {
                if (!hero_camera_allowed()) {
                    help_show_throttled_us(0xB76, 0xE10);
                    florana_thrower_hinted_deaths_us = florana_thrower_hero_deaths_us;
                }
            }
        }
        if (v->h234 == 1) {
            u8 *fl2 = popup_seen_bits_us;
            if (!(*(s32 *)(fl2 + 0x6C) & 0x1000) && func_0038E2E8(popup_queue_florana_us, 0x6C)) {
                func_0038E440(popup_queue_florana_us);
                hero_us.health = hero_max_health_us[0];
                moby_set_state(s, 3, 8);
                func_00399C90(0, -1);
            } else {
                moby_set_state(s, 3, 6);
            }
        }
        break;
    case 8:
        if (!game_mode_in_cutscene()) {
            {
                FloranaCuboid *rec = (FloranaCuboid *)((u8 *)cuboids_florana_us + (v->i934 << 7));
                hero_teleport(&rec->v30, &rec->v70, 0, 1);
            }
            s->h034 &= 0xFFBE;
            s->h034 |= *(u16 *)(s->p024 + 0x44) & 0x1000;
            s->i098 = *(s32 *)(s->p024 + 0x10);
            D_001426E6[0] = 1;
            func_00399F90();
            moby_set_state(s, 0x11, 2);
            if (s->b043 != 0x10) {
                func_003BE4F0(s, 0x10, 0, 10);
            }
        }
        break;
    case 6: {
        f32 one = 1.0f;
        func_003BEBF8(&screen_fade_level_florana_us, one, 0.03333333507f);
        if (screen_fade_level_florana_us == one) {
            screen_fade_level_florana_us = 1.5f;
        }
        if (one <= screen_fade_level_florana_us) {
            {
                FloranaCuboid *rec = (FloranaCuboid *)((u8 *)cuboids_florana_us + (v->i934 << 7));
                hero_teleport(&rec->v30, &rec->v70, 0, 1);
            }
            s->h034 &= 0xFFBE;
            s->h034 |= *(u16 *)(s->p024 + 0x44) & 0x1000;
            s->i098 = *(s32 *)(s->p024 + 0x10);
            D_001426E6[0] = 1;
            func_00399F90();
            moby_set_state(s, 0x11, 2);
            if (s->b043 != 0x10) {
                func_003BE4F0(s, 0x10, 0, 10);
            }
        }
        break;
    }
    case 3: {
        s32 flags;
        f32 h;
        if (v->f030 <= 0.0f) {
            moby_substate_entered(s);
            if (sound_stream_state_us.h76 == 0 && sound_stream_state_us.h9E == 3 && sound_stream_state_us.h98 < 0x1B58) {
                dead = 1;
            } else {
                dead = 2;
            }
        }
        if (sound_stream_state_us.h76 == 0 && sound_stream_state_us.h9E == 3 && sound_stream_state_us.h98 < 0x1B58) {
            v->iA3C = 0;
        }
        flags = enemy_knockback_update(s, v->x160);
        h = func_003BE7F0(&s->pos, 2, 0.5f, 0);
        if (s->pos.z != h) {
            s->pos.z = s->pos.z - 0.1633333415f;
            if (s->pos.z < h) {
                s->pos.z = h;
            }
        }
        if (v->f030 <= 0.0f) {
            hero_us.pickup = 50.0f;
        }
        if (v->f030 <= 0.0f && (s->b060 & 2) && hero_us.health > 0 && hero_us.state != 0x6A && hero_us.state != 0x7D && hero_us.state != 0x7E) {
            if (func_0038E2E8(popup_queue_florana_us, 0x6D)) {
                func_0038E2E8(popup_queue_florana_us, 0x6E);
                func_0038E440(popup_queue_florana_us);
                moby_killed_us((s32)s, 0, 3);
                moby_set_state(s, 3, 4);
                s->f048 = 0.0f;
            }
            florana_thrower_die(s);
            return;
        }
        if (flags & 2) {
            if (0.0f < v->f030) {
                moby_set_state(s, 0x11, 2);
                if (s->b043 != 0x10) {
                    func_003BE4F0(s, 0x10, 0, 10);
                }
            }
        }
        break;
    }
    }
    switch (s->b020) {
    case 2:
        if (moby_state_entered(s)) {
            walker_set_params(s, 0.05833333731f, 0.05833333731f, 0.00698131742f, 0.209439531f);
        }
        {
            f32 f = moby_anim_frame_number(s);
            if (18.0f < f) {
                if (f < 28.0f) {
                    jointMatrix.a = s->vC0;
                    func_00388830(&jointMatrix.a, &jointMatrix.a, 3.0f);
                    vec_add_ab(&jointMatrix.a, &jointMatrix.a, &s->pos);
                    walker_step_facing_point(s, &jointMatrix.a);
                }
            }
        }
        if (s->b060 & 2) {
            s->pos = v->v300;
        }
        break;
    case 3: {
        f32 k1 = 0.02f;
        f32 k2 = 0.3f;
        f32 ang, pit;
        u8 *hp;
        s32 on = 0;
        if (s->b043 == 12) {
            on = 1;
            hp = hero_position_us;
            if (func_00388800(&s->pos, hp) < 8.0f) {
                FloranaThrowerHero *hr = (FloranaThrowerHero *)(hp - 0x80);
                ang = func_00389468(s->fF8, func_00388A28(hr->fE0 - s->pos.x, hr->fE4 - s->pos.y));
                if (ang < 1.5707964f) {
                    if (0.01f < func_00388770(hp + 0x90)) {
                        v->i9D4 = 120;
                    } else {
                        func_00388398(&v->i9D4);
                    }
                } else if (v->i9D4 != 0) {
                    v->i9D4 = 0;
                    v->v9C0 = hero_pickup_point_us;
                }
            } else if (v->i9D4 != 0) {
                v->i9D4 = 0;
                v->v9C0 = hero_pickup_point_us;
            }
            if (func_00388398(&v->i9D8)) {
                v->i9D8 = (s32)(func_0037E250(90.0f, 120.0f));
                ang = func_00389380(s->fF8, func_0037E250(-90.0f, 90.0f) * 0.017453292f);
                pit = func_0037E250(0.0f, 30.0f) * 0.017453292f;
                func_0037E4B8(&v->v9C0, 6.0f, ang, pit);
                vec_add_ab(&v->v9C0, &v->v9C0, &s->pos);
            }
            if (v->i9D4 != 0) {
                k1 = 0.04f;
                k2 = 0.3f;
                jointMatrix.a = hero_pickup_point_us;
            } else {
                jointMatrix.a = v->v9C0;
            }
        }
        if (on) {
            jointMatrix.b = s->pos;
            jointMatrix.b.z += 2.0f;
            vec_sub_ab(&jointMatrix.c, &jointMatrix.a, &jointMatrix.b);
            ang = func_003893C8(func_00388A28(jointMatrix.c.x, jointMatrix.c.y), s->fF8);
            pit = -func_00388A28(func_003887A0(&jointMatrix.c), jointMatrix.c.z);
            if (1.5707964f < ang) {
                ang = 1.5707964f;
            } else if (ang < -1.5707964f) {
                ang = -1.5707964f;
            }
            if (0.5235988f < pit) {
                pit = 0.5235988f;
            } else if (pit < -0.5235988f) {
                pit = -0.5235988f;
            }
            v->f2A4 = pit;
            v->f2A8 = ang * 0.6f;
            v->f9A8 = ang * 0.4f;
            joint_layer_drive(s, v->x940, 3, k1, k2);
        }
        break;
    }
    case 5: {
        FloranaCuboid *rec;
        if (moby_state_entered(s)) {
            v->f0A4 = 0.1f;
            walker_set_params(s, 0.004444444552f, 0.1000000089f, 0.00698131742f, 0.209439531f);
        }
        rec = (FloranaCuboid *)((u8 *)cuboids_florana_us + (v->i91C << 7));
        walker_step_facing_point(s, &rec->v30);
        if (func_00388800(&s->pos, &rec->v30) <= v->f0A4) {
            v->f0A4 = 0.5f;
            florana_thrower_group_show(s, v->i920);
            moby_set_state(s, 6, -1);
            if (s->b043 != 2) {
                func_003BE4F0(s, 2, 0, 10);
            }
            walker_set_params(s, 0.004444444552f, 0.1000000089f, 0.02152572758f, 0.7912159562f);
        }
        break;
    }
    case 6:
        if (moby_state_entered(s)) {
            v->v2F0 = s->pos;
        }
        if (s->b042 == 2) {
            f32 distance = moby_anim_frame_number(s);
            jointMatrix.a = s->pos;
            if (6.0f < distance && distance < 15.0f) {
                func_003BEC60(&jointMatrix.a.z, v->v2F0.z + 2.5f, &v->i2E8, 0.8333334f, 0.8333334f, 1.1111112f);
                vec_sub_ab(&jointMatrix.b, &jointMatrix.a, &s->pos);
                walker_move_by(s, &jointMatrix.b);
                walker_turn_towards(s, ((FloranaCuboid *)((u8 *)cuboids_florana_us + (v->i91C << 7)))->v70.z);
            }
            if (anim_frame_reached_us(s, 22.0f)) {
                v->i2E8 = 0;
                if (s->b043 != 4) {
                    func_003BE4F0(s, 4, 5, 6);
                }
                moby_set_state(s, 7, -1);
            }
        }
        break;
    case 7:
        if (s->b060 & 2) {
            moby_set_state(s, 8, -1);
            if (s->b043 != 3) {
                func_003BE4F0(s, 3, 0, 3);
            }
        }
        break;
    case 8:
        if (!moby_group_count(v->i92C, -1, 0) || s->h096 >= 0x169) {
            moby_set_state(s, 9, -1);
            if (s->b043 != 5) {
                func_003BE4F0(s, 5, 0, 3);
            }
        }
        break;
    case 9:
        if (s->b042 == 5) {
            f32 distance = moby_anim_frame_number(s);
            f32 t;
            Vec_34CB58 *pp = &s->pos;
            jointMatrix.a = *pp;
            if (0.0f < distance && distance < 5.0f) {
                f32 *pz = &jointMatrix.a.z;
                t = func_003BE7F0(pp, 0, 0.5f, 0);
                func_003BEC60(pz, t, &v->i2E8, 0.125f, 0.25f, 0.5f);
                vec_sub_ab(&jointMatrix.b, &jointMatrix.a, &s->pos);
                walker_move_by(s, &jointMatrix.b);
            }
            if (s->b060 & 2) {
                moby_set_state(s, 0xD, -1);
                if (s->b043 != 8) {
                    func_003BE4F0(s, 8, 0, 10);
                }
            }
        }
        break;
    case 10:
        if (s->b042 == 10) {
            f32 dist = moby_anim_frame_number(s);
            jointMatrix.a = s->pos;
            if (5.0f < dist && dist < 14.0f) {
                jointMatrix.b = hero_us.moby->vD0;
                func_00388830(&jointMatrix.b, &jointMatrix.b, 0.19444445f);
                vec_add_ba(&jointMatrix.a, &jointMatrix.a, &jointMatrix.b);
                func_00388830(&jointMatrix.c, &hero_us.moby->vC0, 0.13888889f);
                vec_add_ba(&jointMatrix.a, &jointMatrix.a, &jointMatrix.c);
                vec_sub_ba(&jointMatrix.d, &jointMatrix.a, &s->pos);
                walker_move_by(s, &jointMatrix.d);
            }
            if (anim_frame_reached_us(s, 16.0f)) {
                if (s->b043 != 9) {
                    func_003BE4F0(s, 9, 0, 10);
                }
                moby_set_state(s, 0xE, -1);
            }
        }
        break;
    case 11:
        if (s->b042 == 11) {
            f32 dist = moby_anim_frame_number(s);
            jointMatrix.a = s->pos;
            if (5.0f < dist && dist < 14.0f) {
                jointMatrix.b = hero_us.moby->vD0;
                func_00388830(&jointMatrix.b, &jointMatrix.b, -0.16666667f);
                vec_add_ba(&jointMatrix.a, &jointMatrix.a, &jointMatrix.b);
                func_00388830(&jointMatrix.c, &hero_us.moby->vC0, 0.13888889f);
                vec_add_ba(&jointMatrix.a, &jointMatrix.a, &jointMatrix.c);
                vec_sub_ba(&jointMatrix.d, &jointMatrix.a, &s->pos);
                walker_move_by(s, &jointMatrix.d);
            }
            if (anim_frame_reached_us(s, 15.0f)) {
                if (s->b043 != 9) {
                    func_003BE4F0(s, 9, 0, 10);
                }
                moby_set_state(s, 0xE, -1);
            }
        }
        break;
    case 12:
        if (s->b042 == 11) {
            f32 dist = moby_anim_frame_number(s);
            jointMatrix.a = s->pos;
            if (5.0f < dist && dist < 14.0f) {
                jointMatrix.b = hero_us.moby->vD0;
                func_00388830(&jointMatrix.b, &jointMatrix.b, -0.16666667f);
                vec_add_ba(&jointMatrix.a, &jointMatrix.a, &jointMatrix.b);
                func_00388830(&jointMatrix.c, &hero_us.moby->vC0, 0.13888889f);
                vec_add_ba(&jointMatrix.a, &jointMatrix.a, &jointMatrix.c);
                vec_sub_ba(&jointMatrix.d, &jointMatrix.a, &s->pos);
                walker_move_by(s, &jointMatrix.d);
                walker_turn_towards(s, func_00388A28(v->v220.x - s->pos.x, v->v220.y - s->pos.y));
            }
            if (anim_frame_reached_us(s, 15.0f)) {
                if (s->b043 != 9) {
                    func_003BE4F0(s, 9, 0, 10);
                }
                moby_set_state(s, 0xE, -1);
            }
        }
        break;
    case 20:
        if (moby_state_entered(s)) {
            v->v2F0 = s->pos;
        }
        if (s->b042 == 2) {
            f32 distance = moby_anim_frame_number(s);
            jointMatrix.a = s->pos;
            if (6.0f < distance && distance < 15.0f) {
                func_003BEC60(&jointMatrix.a.z, v->v2F0.z + 2.5f, &v->i2E8, 0.8333334f, 0.8333334f, 1.1111112f);
                vec_sub_ab(&jointMatrix.b, &jointMatrix.a, &s->pos);
                walker_move_by(s, &jointMatrix.b);
            }
            if (anim_frame_reached_us(s, 15.0f)) {
                v->i2E8 = 0;
                if (s->b043 != 5) {
                    func_003BE4F0(s, 5, 0, 0);
                }
                moby_set_state(s, 9, -1);
            }
        }
        break;
    case 13:
        if (moby_state_entered(s)) {
            v->i120 = 0;
            qzero(&v->v110);
            walker_set_params(s, 0.004444444552f, 0.1000000089f, 0.00698131742f, 0.209439531f);
        }
        walker_step_facing_point(s, &v->v220);
        if (func_00388800(&s->pos, &v->v220) < 4.0f) {
            if (func_00389468(s->fF8, func_00388A28(v->v220.x - s->pos.x, v->v220.y - s->pos.y)) < 0.17453292f) {
                moby_set_state(s, 0xF, -1);
                if (s->b043 != 0xE) {
                    func_003BE4F0(s, 0xE, 3, 6);
                }
            }
        }
        if (fabs_asm((f32)v->i928 - v->f030) > 6.0f && v->i920 != 0) {
            if (func_00389468(s->fF8, func_00388A28(v->v220.x - s->pos.x, v->v220.y - s->pos.y)) < 0.43633232f) {
                moby_set_state(s, 0x11, -1);
                if (s->b043 != 0x10) {
                    func_003BE4F0(s, 0x10, 0, 6);
                }
            }
        }
        if (v->i920 == 2) {
            if (func_00388800(&s->pos, &v->v220) < 13.0f) {
                if (func_00389468(s->fF8, func_00388A28(v->v220.x - s->pos.x, v->v220.y - s->pos.y)) < 0.43633232f) {
                    moby_set_state(s, 0x11, -1);
                    if (s->b043 != 0x10) {
                        func_003BE4F0(s, 0x10, 0, 6);
                    }
                }
            }
        }
        break;
    case 14:
        if (moby_state_entered(s)) {
            qzero(&v->v110);
            v->i120 = 0;
            v->i928 = (s32)v->f030;
            walker_set_params(s, 0.002222222276f, 0.05000000447f, 0.00698131742f, 0.209439531f);
        }
        if (4.25f <= func_00388800(&s->pos, &v->v220)) {
            walker_step_facing_point(s, &v->v220);
        } else {
            walker_turn_towards(s, func_00388A28(v->v220.x - s->pos.x, v->v220.y - s->pos.y));
        }
        if (func_00388800(&s->pos, &v->v220) < 4.25f) {
            if (func_00389468(s->fF8, func_00388A28(v->v220.x - s->pos.x, v->v220.y - s->pos.y)) < 0.17453292f) {
                moby_set_state(s, 0xF, -1);
                if (s->b043 != 0xE) {
                    func_003BE4F0(s, 0xE, 3, 6);
                }
            }
        }
        if (8.0f < func_00388800(&s->pos, &v->v220)) {
            moby_set_state(s, 0xD, -1);
            if (s->b043 != 8) {
                func_003BE4F0(s, 8, 0, 10);
            }
        }
        if (3.0f < fabs_asm((f32)v->i928 - v->f030)) {
            moby_set_state(s, 0xD, -1);
            if (s->b043 != 8) {
                func_003BE4F0(s, 8, 0, 6);
            }
        }
        if (s->b094 >= 0xA && s->b094 <= 0xC) {
            if (v->i920 == 2) {
                if (hero_us.state != 0x13 || 4.5f < func_00388800(&s->pos, &v->v220) ||
                    func_00389468(hero_us.moby->fF8, func_00388A28(s->pos.x - hero_us.moby->pos.x, s->pos.y - hero_us.moby->pos.y)) < 0.43633232f) {
                    moby_set_state(s, 0x11, -1);
                    if (s->b043 != 0x10) {
                        func_003BE4F0(s, 0x10, 0, 6);
                    }
                }
            }
        }
        if (v->i920 != 0) {
            if (hero_us.state == 0x13) {
                if (func_00388800(&s->pos, &v->v220) < 4.5f) {
                    if (func_00389468(hero_us.moby->fF8, func_00388A28(s->pos.x - hero_us.moby->pos.x, s->pos.y - hero_us.moby->pos.y)) < 0.43633232f) {
                        Ent_34CB58 *e = &D_L02_002F3D90[hero_us.hBDC];
                        if (e->i4 == 0 && s->b094 != 0xB) {
                            if (s->b043 != 0xB) {
                                func_003BE4F0(s, 0xB, 4, 3);
                            }
                            moby_set_state(s, 0xB, -1);
                        } else if (e->i4 == 1 && hero_us.fC18 < 13.0f) {
                            if (s->b043 != 0xA) {
                                func_003BE4F0(s, 0xA, 4, 3);
                            }
                            moby_set_state(s, 0xA, -1);
                        } else if (e->i4 == 2 && hero_us.fC18 < 8.0f) {
                            if (s->b043 != 0xB) {
                                func_003BE4F0(s, 0xB, 4, 3);
                            }
                            moby_set_state(s, 0xC, -1);
                        }
                    }
                }
            }
            if ((hero_us.state == 0x14 && func_00388800(&s->pos, &v->v220) < 4.5f) || hero_us.state == 0x15) {
                if (func_00389468(hero_us.moby->fF8, func_00388A28(s->pos.x - hero_us.moby->pos.x, s->pos.y - hero_us.moby->pos.y)) < 0.43633232f) {
                    if (hero_us.i1B8 >= 11) {
                        if (hero_us.i1B8 < 30) {
                            if (s->b043 != 0xB) {
                                func_003BE4F0(s, 0xB, 4, 3);
                            }
                            moby_set_state(s, 0xB, -1);
                        }
                    }
                }
            }
        }
        break;
    case 15: {
        f32 dist;
        if (moby_state_entered(s)) {
            walker_set_params(s, 0.05000000447f, 0.05000000447f, 0.00698131742f, 0.209439531f);
        }
        dist = moby_anim_frame_number(s);
        if (18.0f < dist && dist < 40.0f) {
            jointMatrix.a = s->vC0;
            func_00388830(&jointMatrix.a, &jointMatrix.a, 3.0f);
            vec_add_ab(&jointMatrix.a, &jointMatrix.a, &s->pos);
            walker_step_facing_point(s, &jointMatrix.a);
        }
        if ((21.0f < dist && dist < 28.0f) || (42.0f < dist && dist < 50.0f)) {
            func_003BD9A0(s, 0, &jointMatrix);
            ball_damage_pushed(s, jointMatrix.d.f, 0.5f, 1, (f32)v->b044, 2.5f, 0, 1, 0);
            f = jointMatrix.a;
            vec_add_ab(&e, &f, &jointMatrix.d);
            ball_damage_pushed(s, e.f, 0.5f, 1, (f32)v->b044, 2.5f, 0, 1, 0);
        }
        if (v->i920 != 0) {
            if (hero_us.state == 0x13 && (dist < 20.0f || s->b042 != 0xE) &&
                func_00388800(&s->pos, &hero_us.v80) < 4.5f &&
                func_00389468(hero_us.moby->fF8, func_00388A28(s->pos.x - hero_us.moby->pos.x, s->pos.y - hero_us.moby->pos.y)) < 0.43633232f) {
                Ent_34CB58 *en = &D_L02_002F3D90[hero_us.hBDC];
                if (en->i4 != 1 && en->i4 != 2) {
                    if (s->b043 != 0xB) {
                        func_003BE4F0(s, 0xB, 5, 2);
                    }
                    moby_set_state(s, 0xB, -1);
                }
            } else if ((dist < 20.0f || s->b042 != 0xE) &&
                       ((hero_us.state == 0x14 && func_00388800(&s->pos, &v->v220) < 4.5f) || hero_us.state == 0x15)) {
                if (func_00389468(hero_us.moby->fF8, func_00388A28(s->pos.x - hero_us.moby->pos.x, s->pos.y - hero_us.moby->pos.y)) < 0.43633232f) {
                    if (hero_us.i1B8 >= 11) {
                        if (hero_us.i1B8 < 30) {
                            if (s->b043 != 0xB) {
                                func_003BE4F0(s, 0xB, 4, 3);
                            }
                            moby_set_state(s, 0xB, -1);
                        }
                    }
                }
            }
        }
        if (anim_frame_reached_us(s, 50.0f)) {
            s32 r;
            if (s->b043 != 9) {
                func_003BE4F0(s, 9, 0, 10);
            }
            moby_set_state(s, 0xE, -1);
            if (hero_us.m2808 == s || func_0037E1D8(3) == 0) {
                moby_set_state(s, 0x15, -1);
                if (s->b043 != 0xD) {
                    func_003BE4F0(s, 0xD, 0, 10);
                }
            }
            if (hero_us.m2808 == s) {
                r = func_0037E1D8(6);
                if (sound_stream_state_us.i6C == 0 && sound_stream_state_us.i24 == -1 && sound_stream_state_us.i94 == 0) {
                    if (r == 0) {
                        v->iA3C = 1;
                    } else {
                        v->iA3C = 1;
                    }
                }
            }
        }
        break;
    }
    case 16: {
        f32 dist;
        if (moby_state_entered(s)) {
            walker_set_params(s, 0.05833333731f, 0.05833333731f, 0.00698131742f, 0.209439531f);
        }
        dist = moby_anim_frame_number(s);
        if (18.0f < dist && dist < 28.0f) {
            jointMatrix.a = s->vC0;
            func_00388830(&jointMatrix.a, &jointMatrix.a, 3.0f);
            vec_add_ab(&jointMatrix.a, &jointMatrix.a, &s->pos);
            walker_step_facing_point(s, &jointMatrix.a);
        }
        if (21.0f < dist && dist < 28.0f) {
            func_003BD9A0(s, 0, &jointMatrix);
            ball_damage_pushed(s, jointMatrix.d.f, 0.5f, 1, (f32)v->b044, 2.0f, 0, 1, 0);
            f = jointMatrix.a;
            vec_add_ab(&e, &f, &jointMatrix.d);
            ball_damage_pushed(s, e.f, 0.5f, 1, (f32)v->b044, 2.0f, 0, 1, 0);
        }
        if (s->b060 & 2) {
            if (s->b043 != 9) {
                func_003BE4F0(s, 9, 0, 10);
            }
            moby_set_state(s, 0xE, -1);
            if (hero_us.m2808 == s || func_0037E1D8(3) == 0) {
                moby_set_state(s, 0x15, -1);
                if (s->b043 != 0xD) {
                    func_003BE4F0(s, 0xD, 0, 10);
                }
            }
        }
        break;
    }
    case 21:
        if (s->b060 & 2) {
            moby_set_state(s, 0xE, -1);
            if (s->b043 != 9) {
                func_003BE4F0(s, 9, 0, 10);
            }
        }
        if (v->i920 != 0) {
            if (hero_us.state == 0x13) {
                if (func_00388800(&s->pos, &v->v220) < 4.5f) {
                    if (func_00389468(hero_us.moby->fF8, func_00388A28(s->pos.x - hero_us.moby->pos.x, s->pos.y - hero_us.moby->pos.y)) < 0.43633232f) {
                        Ent_34CB58 *e = &D_L02_002F3D90[hero_us.hBDC];
                        if (e->i4 == 0 && s->b094 != 0xB) {
                            if (s->b043 != 0xB) {
                                func_003BE4F0(s, 0xB, 4, 3);
                            }
                            moby_set_state(s, 0xB, -1);
                        } else if (e->i4 == 1 && hero_us.fC18 < 13.0f) {
                            if (s->b043 != 0xA) {
                                func_003BE4F0(s, 0xA, 4, 3);
                            }
                            moby_set_state(s, 0xA, -1);
                        } else if (e->i4 == 2 && hero_us.fC18 < 8.0f) {
                            if (s->b043 != 0xB) {
                                func_003BE4F0(s, 0xB, 4, 3);
                            }
                            moby_set_state(s, 0xC, -1);
                        }
                    }
                }
            }
            if ((hero_us.state == 0x14 && func_00388800(&s->pos, &v->v220) < 4.5f) || hero_us.state == 0x15) {
                if (func_00389468(hero_us.moby->fF8, func_00388A28(s->pos.x - hero_us.moby->pos.x, s->pos.y - hero_us.moby->pos.y)) < 0.43633232f) {
                    if (hero_us.i1B8 >= 11) {
                        if (hero_us.i1B8 < 30) {
                            if (s->b043 != 0xB) {
                                func_003BE4F0(s, 0xB, 4, 3);
                            }
                            moby_set_state(s, 0xB, -1);
                        }
                    }
                }
            }
        }
        break;
    case 17:
        if (anim_frame_reached_us(s, 16.0f)) {
            if (s->b042 == 0x10) {
                ThrowerProjectileVars *ch = (ThrowerProjectileVars *)v->p2EC->pv;
                s->bBC = 1;
                v->p2EC->b020 = 0;
                func_003BD9A0(s, 0, &jointMatrix);
                ch->f14 = 0.06f;
                if (func_00388800(&s->pos, &v->v220) < 6.0f) {
                    ch->f14 = 0.32f;
                }
                ch->v00 = jointMatrix.a;
                ch->v30 = v->v220;
                ch->i20 = v->i230;
                func_00388830(ch, ch, -1.0f);
                func_00388830(ch, ch, 0.5833333731f);
                v->p2EC->h034 &= 0xFFFD;
                v->p2EC->h034 &= 0xFFFB;
            }
        }
        if (anim_frame_reached_us(s, 23.0f)) {
            if (s->b043 != 0x11) {
                func_003BE4F0(s, 0x11, 0, 10);
            }
            moby_set_state(s, 0x12, -1);
        }
        if (moby_state_entered(s)) {
            if (sound_stream_state_us.h76 == 0 && sound_stream_state_us.h9E == 3 && sound_stream_state_us.h98 < 0x1B58) {
                dead = 1;
            } else {
                dead = 2;
            }
        }
        if (sound_stream_state_us.h76 == 0 && sound_stream_state_us.h9E == 3 && sound_stream_state_us.h98 < 0x1B58) {
            break;
        }
        break;
    case 18:
        if (s->bBC == 0) {
            moby_set_state(s, 0x13, -1);
            if (s->b043 != 0x12) {
                func_003BE4F0(s, 0x12, 0, 2);
            }
            v->p2EC->h034 |= 2;
        }
        break;
    case 19:
        thrower_projectile_trail_record(v->p2EC);
        draw_callback2_add(thrower_projectile_trail_draw, v->p2EC);
        moby_attach_to_joint(s, (s32)v->p2EC, 0, 0);
        if (s->b060 & 2) {
            moby_set_state(s, 0xE, -1);
            if (s->b043 != 9) {
                func_003BE4F0(s, 9, 0, 8);
            }
            florana_thrower_projectile_trail_clear(v->p2EC);
        }
        break;
    }
    florana_thrower_post_update((u8 *)s);
}
/* localdecomp:end func_L02_0034BB78 */
