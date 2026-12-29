#include "common.h"
#include "version.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_weapons.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/pad.h"
#include "structs/shared_weapons_records.h"
#include "structs/sound.h"
#include "structs/vehicles_types.h"

/* localdecomp:start func_L01_003619C8 */
typedef struct {
    /* 0x00 */ u8 unk_00[0x90];
    /* 0x90 */ vu0_v4 unk_90;
    /* 0xA0 */ u8 unk_A0[0x1170];
    /* 0x1210 */ s32 unk_1210;
    /* 0x1214 */ u8 pad1214[0xC];
    /* 0x1220 */ s32 unk_1220;
    /* 0x1224 */ u8 pad1224[0x3A8];
    /* 0x15CC */ s32 w15cc;
    /* 0x15D0 */ u8 pad15d0[0x20];
    /* 0x15F0 */ f32 f15f0;
    /* 0x15F4 */ u8 pad15f4[0xBC];
    /* 0x16B0 */ s32 w16b0;
    /* 0x16B4 */ u8 pad16b4[0x20];
    /* 0x16D4 */ s32 w16d4;
    /* 0x16D8 */ s32 w16d8;
    /* 0x16DC */ u8 pad16dc[0xEE4];
    /* 0x25C0 */ u8 *moby;
    /* 0x25C4 */ s32 st;
    /* 0x25C8 */ u8 pad25c8[0x20];
    /* 0x25E8 */ unsigned long fl;
} H_00362758;
typedef struct {
    /* 0x00 */ u8 unk_00;
    /* 0x01 */ u8 level;
    /* 0x02 */ u8 pad2[0x6A];
    /* 0x6C */ f32 kind;
    /* 0x70 */ u8 pad70[0x80];
} Row;
extern H_00362758 D_001A4BE0_003619C8;
#ifdef VERSION_KR
/* The compiler takes this table and D_001425C0 in an order that follows their names. */
#define D_L01_002C5640_003619C8 D_L01_002C5640
#endif
extern Row D_L01_002C5640_003619C8[];
extern u8 D_001425C0_003619C8[];
extern u8 *D_001D52FC_003619C8;
extern s32 D_L01_001D6694_003619C8;
extern u8 D_001A30B0_003619C8[];
extern vu0_v4 D_L01_0028E420_003619C8[10];
extern s16 D_L01_001E1B92_003619C8[9] __attribute__((section(".sdata")));
__asm__(".extern D_L01_001E1B92_003619C8, 18");
extern f32 D_L01_001E1BB4_003619C8[9] __attribute__((section(".sdata")));
__asm__(".extern D_L01_001E1BB4_003619C8, 36");
extern f32 D_L01_001E1B64_003619C8;
extern s32 D_L01_001E1BA8_003619C8;
extern s32 D_L01_001E1BA4_003619C8;
extern f32 D_L01_001E2A40_003619C8[];
extern f32 D_L01_001E2A60_003619C8[];
extern s32 D_L01_001DD7D0;
extern f32 D_L01_001DD7E4_003619C8;
extern s32 D_L01_001DD7D8[2];
extern f32 D_L01_001DD7E0;
extern f32 D_L01_001DD7E8;
extern s32 D_L01_001DFBC0_003619C8;


__asm__(".extern D_L01_001DD7D0, 4");
__asm__(".extern D_L01_001DD7D8, 4");
__asm__(".extern D_L01_001DD7E0, 4");
__asm__(".extern D_L01_001DD7E8, 4");
__asm__(".extern D_L01_001DFBC0_003619C8, 4");
__asm__(".extern D_001D52FC_003619C8, 16");
__asm__(".extern D_L01_001D6694_003619C8, 16");
__asm__(".extern D_L01_001E1BA8_003619C8, 16");
__asm__(".extern D_L01_001E1BA4_003619C8, 16");
__asm__(".extern D_L01_001E1B64_003619C8, 16");

/* Updates the Suck Cannon. While the fire button is held it sucks (vortex, sound, taking things
   in and reeling them); otherwise it aims, draws the reticle and fires what it holds, 30 frames
   apart. It also sets the capacity from the gun's level and updates the fill meter. */
void suck_cannon_update_us(struct Moby *o) {
    extern void vec_set_length_us(void *, void *, f32);
    extern void moby_set_state(void *, s32, s32);
    extern void moby_point_position_us(void *, s32, void *);
    extern void sound_stop_us(s32);
    extern void hero_fire_stop(void);
    extern void reticle_marker_add(s32, void *, u32, void *, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32);
    extern void suck_vortex_release(void *);
    extern s32 func_0039FE80_003619C8(s32, s32, void *);
    extern s32 timer_tick_us(void *);
    extern s32 hero_change_state_us(s32, s32);
    extern void hero_fire_anim_us(s32);
    extern u32 crosshair_colour_us(f32, f32);
    extern s32 target_mark_draw(vu0_v4 *, u8 *, s32);
    extern s32 game_mode_in_cutscene(void);
    extern s32 sound_slot_active_for_moby(void *, s32);
    extern void *entity_slot_data(s32, s32);
    extern s32 AcquireEntitySlot(struct Moby *, void (*)(void *), s32 *);
    extern s32 colour_pulse_step(f32 *, s32, s32, f32);
    extern u8 *gun_target(void *, void *, f32, f32, f32, f32, f32, s32);
    extern void moby_anim_blend_flags(void *, s32, s32, s32, s32);
    extern void screen_gauge_show(s32, s32, s32, s32, f32);
    extern void *agent_comet_spawn(void *, s32, void *, void *, s32, s32);
    extern void *suck_shot_spawn(void *, void *, void *, void *, s32, s32, f32);
    extern void suck_vortex_update_us(void *, void *);
    /* The same three queries receive o from the paired PAL caller. */
    extern s32 suck_cannon_reeling();
    extern s32 suck_held_empty();
    extern void suck_cannon_collect_bolt_coins(void *);
    extern void suck_cannon_reel_in_us(void *);
    extern void suck_take_in_sparkles_us(void *);
    extern void suck_crate_grab(void *);
    extern s32 suck_held_take(s32 *);
    extern s32 suck_held_count();
    extern f32 lerp_us(f32, f32, f32);
    extern void moby_anim_blend_us(void *, s32, s32, s32);
    extern f32 angle_add_us(f32, f32);
    extern f32 vec_distance_us(void *, void *);
    extern f32 rand_angle_us(void);
    vu0_v4 v00;
    vu0_v4 v10;
    vu0_v4 v20;
    s32 slot_reused;
    s32 queued_data;
    struct SuckCannonReelVars *s;
    Row *row;
    u8 *r;
    struct SoundSlot *q;
    f32 d, a;
    s32 b1, i, n, h;
    u32 color;

    s = o->pvar;
    if (o->state == 0) {
        s->unk_20 = 0.6f;
        o->state = 1;
        moby_point_position_us(o, 0, &s->muzzle);
        D_L01_0028E420_003619C8[0] = s->muzzle;
        v00 = ((struct Moby *)D_001A4BE0_003619C8.moby)->matrix[0];
        D_L01_001E1BA8_003619C8 = 20;
        for (i = 0; i < 9; i++) {
            vec_add_ab(&D_L01_0028E420_003619C8[i + 1], &D_L01_0028E420_003619C8[i], &v00);
            D_L01_001E1B92_003619C8[i] = 0;
            D_L01_001E1B64_003619C8 = 1.0f;
            D_L01_001E1BB4_003619C8[i] = rand_angle_us();
        }
        s->slot = AcquireEntitySlot(o, 0, &slot_reused);
        *(void * *)&s->model_data = entity_slot_data(o->oclass, s->slot);
    }
    b1 = D_L01_002C5640_003619C8[D_001425C0_003619C8[0x87]].level;
    if (b1 == 0) {
        D_L01_001DD7D0 = 10;
    } else if (b1 == 1) {
        D_L01_001DD7D0 = 12;
    } else if (b1 == 2) {
        D_L01_001DD7D0 = 15;
    } else if (b1 == 3) {
        D_L01_001DD7D0 = 20;
    } else if (b1 > 3) {
        D_L01_001DD7D0 = 20;
    }
    if (b1 == 2) {
        o->bangles = 3;
    } else if (b1 == 1) {
        o->bangles = 1;
    } else if (b1 >= 3) {
        o->bangles = 0x13;
    }
    if (o->prev_seq == o->cur_seq) {
        if (o->anim_flags & 2) {
            moby_anim_blend_flags(o, 1, 0, 2, 0);
        }
    }
    if ((((ShipSetPoseTyhrranosisData *)D_001D52FC_003619C8)->unk_1A0 & D_001A4BE0_003619C8.unk_1210) == 0) {
        if (D_001A4BE0_003619C8.st != 0x7D) {
            if (suck_held_empty(o) != 0 || suck_cannon_reeling(o) != 0) {
                moby_set_state(o, 1, -1);
            } else {
                n = s->sound_slot;
                if (n != -1) {
                    q = (struct SoundSlot *)(D_001A30B0_003619C8 + (n << 7));
                    if (q->owner == o && q->state != 0) {
                        sound_stop_us(n);
                    }
                }
                s->sound_slot = -1;
                hero_fire_stop();
                moby_set_state(o, 2, -1);
            }
        }
    }
    if (D_L01_001D6694_003619C8 == 6 || game_mode_in_cutscene() != 0 || D_001A4BE0_003619C8.st == 0x65 ||
        D_001A4BE0_003619C8.st == 0x74) {
        n = s->sound_slot;
        if (n != -1) {
            q = (struct SoundSlot *)(D_001A30B0_003619C8 + (n << 7));
            if (q->owner == o && q->state != 0) {
                sound_stop_us(n);
            }
        }
        s->sound_slot = -1;
    }
    if (o->state == 1) {
        if ((((ShipSetPoseTyhrranosisData *)D_001D52FC_003619C8)->unk_1A0 & D_001A4BE0_003619C8.unk_1210) == 0) {
            goto l474;
        }
        if (D_L01_001D6694_003619C8 != 0) {
            goto l474;
        }
        if (D_001A4BE0_003619C8.st == 0x74) {
            goto l474;
        }
        if ((D_001A4BE0_003619C8.fl & 0xFF00000000FFUL) != 0) {
            goto l474;
        }
        if (D_001A4BE0_003619C8.unk_1220 < 16) {
            goto l474;
        }
        if (D_001A4BE0_003619C8.st == 0x7D) {
            goto l474;
        }
        moby_point_position_us(o, 0, &s->muzzle);
        if (D_L01_001E1BA8_003619C8 == 0x13) {
            hero_fire_anim_us(-1);
        }
        suck_vortex_update_us(o, &s->muzzle);
        if (sound_slot_active_for_moby(o, s->sound_slot) == 0 && D_L01_001D6694_003619C8 == 0) {
            if (D_001A4BE0_003619C8.st != 0x74) {
                s->sound_slot = func_0039FE80_003619C8(0, 4, o);
            }
        }
        if (o->cur_seq != 2) {
            moby_anim_blend_us(o, 2, 0, 0);
        }
        if (timer_tick_us(&D_L01_001E1BA8_003619C8) != 0) {
            if ((D_L01_001DFBC0_003619C8 & 3) == 0) {
                suck_crate_grab(o);
            }
            suck_cannon_collect_bolt_coins(o);
        }
        goto l4cc;
    l474:
        n = s->sound_slot;
        if (n != -1) {
            q = (struct SoundSlot *)(D_001A30B0_003619C8 + (n << 7));
            if (q->owner == o && q->state != 0) {
                sound_stop_us(n);
            }
        }
        s->sound_slot = -1;
        hero_fire_stop();
        D_L01_001E1BA8_003619C8 = 20;
        suck_vortex_release(o);
    }
l4cc:
    timer_tick_us(&s->fire_cooldown);
    if (o->state == 2) {
        if (D_001A4BE0_003619C8.st == 1) {
            hero_change_state_us(0x1D, 1);
        }
        suck_vortex_release(o);
        moby_point_position_us(o, 0, &s->muzzle);
        vec_set_length_us(&v00, D_001A4BE0_003619C8.moby + 0xC0, 1.0f);
        r = gun_target(&s->muzzle, &v00, DEG_TO_RAD(7.0f), DEG_TO_RAD(8.0f), 35.0f, DEG_TO_RAD(45.0f), DEG_TO_RAD(35.0f), 0);
        if (r != 0) {
            D_L01_001E1BA4_003619C8 = (s32)r;
            target_mark_draw(&v10, r, 0);
            vec_sub_ba(&v00, &v10, &s->muzzle);
            vec_set_length_us(&v00, &v00, 20.0f);
            vec_add_ab(&s->unk_40, &v00, &s->muzzle);
            if (D_001A4BE0_003619C8.st != 0x1D && D_001A4BE0_003619C8.w16b0 == 0) {
                d = vec_distance_us(D_L01_001E2A40_003619C8, &v10) / 150.0f;
                a = angle_add_us(s->reticle_angle, DEG_TO_RAD(2.0f));
                s->reticle_angle = a;
                reticle_marker_add(0, o, 0x600FFF0F, &v10, 0x26, -1, 4, fabs_asm(0.9f - d * 0.65f), -a, 90.0f, 0.5f, 0.5f, 40.0f, 40.0f);
            }
        } else {
            D_L01_001E1BA4_003619C8 = 0;
        }
        if (D_001A4BE0_003619C8.st == 0x1D || D_001A4BE0_003619C8.w16b0 != 0) {
            vec_set_length_us(&v00, D_L01_001E2A60_003619C8, 20.0f);
            color = crosshair_colour_us(0.97f, 150.0f);
            if (0.98f < D_001A4BE0_003619C8.f15f0) {
                D_L01_001E1BA4_003619C8 = D_001A4BE0_003619C8.w15cc;
            } else {
                D_L01_001E1BA4_003619C8 = 0;
            }
            reticle_marker_add(0, o, color, 0, 0x44, -1, 4, 1.0f, 0.0f, 90.0f, 0.5f, 0.5f, 40.0f, 40.0f);
        } else {
            if (r == 0) {
                D_001A4BE0_003619C8.w16d4 = 0;
                D_001A4BE0_003619C8.w16d8 = 0;
                vec_set_length_us(&v00, D_001A4BE0_003619C8.moby + 0xC0, 20.0f);
            } else {
                D_001A4BE0_003619C8.w16d4 = 0;
                D_001A4BE0_003619C8.w16d8 = 0;
            }
        }
        vec_add_ab(&s->unk_40, &v00, &s->muzzle);
        if ((((ShipSetPoseTyhrranosisData *)D_001D52FC_003619C8)->unk_1A0 & D_001A4BE0_003619C8.unk_1210) != 0 && s->fire_cooldown <= 0 &&
            (D_001A4BE0_003619C8.fl & 0xFF00000000FFUL) == 0) {
            vec_set_length_us(&v10, &v00, 0.5f);
            vec_add_ba(&v20, &s->muzzle, &v10);
            vec_set_length_us(&v00, &v00, 0.666666687f);
            h = suck_held_take(&queued_data);
            if (h == -1) {
                moby_set_state(o, 1, -1);
            } else {
                suck_take_in_sparkles_us(o);
                func_0039FE80_003619C8(2, 0, o);
                row = (Row *)(D_001425C0_003619C8[0x87] * sizeof(Row) + (s32)D_L01_002C5640_003619C8);
                if (row->level >= 4) {
                    agent_comet_spawn(o, s->slot, &v20, &v00, 0, D_L01_001E1BA4_003619C8);
                    D_L01_001E1BA4_003619C8 = 0;
                } else {
                    suck_shot_spawn(o, &v00, &v20, &D_001A4BE0_003619C8.unk_90, h, D_L01_001E1BA4_003619C8, row->kind);
                    D_L01_001E1BA4_003619C8 = 0;
                }
            }
            s->fire_cooldown = 30;
        }
    }
    n = suck_held_count(o);
    D_L01_001DD7E8 = 1.0f - (f32)n / (f32)D_L01_001DD7D0;
    a = lerp_us(D_L01_001DD7E0, D_L01_001DD7E4_003619C8, D_L01_001DD7E8);
    n = colour_pulse_step(s->phase, D_L01_001DD7D8[0], D_L01_001DD7D8[1], a * DEG_TO_RAD(1.0f) * NTSC_FRAME_TIME);
    screen_gauge_show(1, n, 0, 0, D_L01_001DD7E8);
    suck_cannon_reel_in_us(o);
}
/* localdecomp:end func_L01_003619C8 */
