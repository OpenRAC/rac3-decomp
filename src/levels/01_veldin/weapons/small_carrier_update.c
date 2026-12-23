#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001e001c.h"
#include "names/levels/single/d_l01_0021de20.h"
#include "names/levels/single/d_l01_0021f6c0.h"
#include "names/variants/levels/01_veldin/weapons/small_carrier_update.h"

typedef struct { char p0[0x18]; float f18; char p1[4]; unsigned char b20; char p2[0x47]; char *p68; char p3[0x29]; unsigned char b95; } A;

/* localdecomp:start func_L01_003BCDF8 */
#include "vu0.h"
typedef struct {
    u8 p0[0x10]; vu0_v4 pos; u8 b20; u8 p21[0x22]; u8 b43; u8 p44[0x1C]; u8 b60; u8 p61[7]; u8 *vars;
    u8 p6C[0x29]; u8 b95; u8 p96[2]; s32 w98; u8 p9C[0x34]; f32 fD0; f32 fD4; u8 pD8[0x1C]; f32 fF4;
    f32 fF8;
} SmallCarrierMoby;
typedef struct {
    u8 p0[0x30]; f32 f30; u8 p34[0x32]; s16 h66; u8 p68[0xBC]; u8 v124[4]; u8 p128[0x38]; u8 v160[0xC0];
    f32 f220; f32 f224; f32 f228; u8 p22C[8]; s16 h234; u8 p236[0x9E]; f32 f2D4; u8 p2D8[0x40]; f32 f318;
    u8 p31C[4]; s32 w320; u8 p324[8]; s16 h32C; u8 p32E[2]; f32 f330; f32 f334; f32 f338; u8 p33C[0]; s16 h33C; s16 h33E;
} SmallCarrierVars;
typedef struct { u8 p0[0x80]; } SmallCarrierSoundSlot;
extern SmallCarrierSoundSlot sound_slots_base[];
extern u8 *map_path_table_003BCDF8[];
__asm__(".extern D_L01_001DEA20, 8");
extern s32 small_carrier_smoke_joints[2];
extern int small_carrier_pre_update(A *);
extern void small_carrier_remove(A *, int);
extern void small_carrier_break_apart();
extern void small_carrier_update_visuals();
extern void small_carrier_fire_shot();
extern void moby_points_smoke_and_explode(void *, s32, void *, f32);
extern s32 moby_state_entered(void *);
extern s32 moby_substate_entered(void *);
extern s32 enemy_knockback_update(void *, void *);
extern void moby_set_state(void *, s32, s32);
extern void moby_change_state(void *, s32, s32);
extern void walker_move_by(void *, void *);
extern void angle_approach(void *, f32, f32, f32, f32, void *, s32);
extern void explosion_spawn(u8 *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void moby_anim_blend(void *, s32, s32, s32);
extern s32 moby_play_sound(s32, s32, void *);
extern void sound_stop(s32);
extern void moby_point_position(void *, s32, void *);
extern void approach_eased_speed(void *, f32, f32, f32, f32);
extern f32 fast_atan2(f32, f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern f32 vec_length(void *);
extern f32 vec_distance_xy(void *, void *);
extern f32 angle_sub(f32, f32);
extern void vec_set_length(void *, void *, f32);
extern s32 timer_tick_short(void *);
/* Update for a smaller path-bound carrier (probably a Tyhrranoid vehicle): drives along its
   path, turns towards the target and fires bursts, and on death throws debris and releases its
   passengers. */
void small_carrier_update(SmallCarrierMoby *moby) {
    SmallCarrierVars *pvars = (SmallCarrierVars *)moby->vars;
    s32 substate;
    s32 knockback;
    s32 engine_sound, fire_stop_sound, fire_start_sound, death_fire_sound, death_engine_sound;
    f32 f20, f21, f12;
    u8 *path;
    u8 *end_point;
    u8 *sound_slot;
    vu0_v4 sp90, spA0, spB0, spC0;

    if (small_carrier_pre_update((A *)moby)) {
        small_carrier_remove((A *)moby, 1);
        return;
    }
    engine_sound = pvars->h33C;
    if (engine_sound == -1 || *(void **)((sound_slot = (u8 *)&sound_slots_base[engine_sound]) + 0xDC) != moby || *(u8 *)(sound_slot + 0xD0) == 0) {
        pvars->h33C = moby_play_sound(1, 4, moby);
    }
    substate = moby->b95;
    switch (substate) {
    case 0:
        if (moby->b20 != 8) {
            if (moby_substate_entered(moby) != 0 || moby->b20 == 3) {
                moby_set_state(moby, 2, -1);
            }
            if (pvars->h234 == 1) {
                moby_set_state(moby, 1, 1);
            }
        }
        break;
    case 1:
        if (moby->b20 != 8) {
            moby_substate_entered(moby);
            if (pvars->h234 == substate) {
                moby_change_state(moby, 4, -1);
            } else {
                fire_stop_sound = pvars->h33E;
                if (fire_stop_sound != -1) {
                    sound_slot = (u8 *)&sound_slots_base[fire_stop_sound];
                    if (*(void **)(sound_slot + 0xDC) == moby && *(u8 *)(sound_slot + 0xD0) != 0) {
                        sound_stop(fire_stop_sound);
                    }
                    pvars->h33E = -1;
                }
                moby_set_state(moby, 1, 0);
            }
        }
        break;
    default:
        break;
    }
    switch (moby->b20) {
    case 2:
        if (moby->b43 != 1) {
            moby_anim_blend(moby, 1, 0, 8);
        }
        if (pvars->w320 != -1) {
            sp90.x = fast_cos(fast_atan2(pvars->f220 - moby->pos.x, pvars->f224 - moby->pos.y));
            sp90.y = fast_sin(fast_atan2(pvars->f220 - moby->pos.x, pvars->f224 - moby->pos.y));
            sp90.z = 0;
            *(vu0_q *)&spA0 = *(vu0_q *)(map_path_table_003BCDF8[pvars->w320] + 0x10);
            vec_sub_ab(&spA0, &spA0, &moby->pos);
            f12 = vec_length(&spA0);
            approach_eased_speed(&pvars->f330, f12, pvars->f338 * 0.00040000002f, pvars->f338 * 0.00040000002f, pvars->f334 * 0.020000002f);
            vec_set_length(&spA0, &spA0, pvars->f330);
            walker_move_by(moby, &spA0);
        }
        if (moby->b60 & 2) {
            moby_set_state(moby, 3, -1);
        }
        break;
    case 4:
        if (moby_state_entered(moby)) {
            if (moby->b43 != 0) {
                moby_anim_blend(moby, 0, 0, 8);
            }
            pvars->h32C = 5;
            fire_start_sound = pvars->h33E;
            if (fire_start_sound == -1 || *(void **)((sound_slot = (u8 *)&sound_slots_base[fire_start_sound]) + 0xDC) != moby || *(u8 *)(sound_slot + 0xD0) == 0) {
                pvars->h33E = moby_play_sound(0, 4, moby);
            }
        }
        if (pvars->w320 != -1) {
            sp90.x = fast_cos(fast_atan2(pvars->f220 - moby->pos.x, pvars->f224 - moby->pos.y));
            sp90.y = fast_sin(fast_atan2(pvars->f220 - moby->pos.x, pvars->f224 - moby->pos.y));
            sp90.z = 0;
            f20 = moby->fD0 * sp90.x + moby->fD4 * sp90.y;
            f21 = sp90.z;
            path = map_path_table_003BCDF8[pvars->w320];
            end_point = path + 0x10;
            if (!(f21 < f20)) {
                end_point = end_point + (*(s32 *)path - 1) * 16;
            }
            *(vu0_q *)&spA0 = *(vu0_q *)end_point;
            vec_sub_ab(&spA0, &spA0, &moby->pos);
            {
                f32 q = f20 / vec_length(&sp90);
                if (!(f21 < f20)) q = -q;
                approach_eased_speed(&pvars->f330, q, pvars->f338 * 0.00040000002f, pvars->f338 * 0.00040000002f, pvars->f334 * 0.020000002f);
            }
            vec_set_length(&spA0, &spA0, pvars->f330);
            walker_move_by(moby, &spA0);
        }
        angle_approach(&moby->fF8, pvars->f318, 0.040000003f, 0.040000003f, 2.0000002f, &pvars->v124, 0);
        moby_point_position(moby, 0, &sp90);
        f12 = angle_sub(fast_atan2(vec_distance_xy(&pvars->f220, &sp90), sp90.z - pvars->f228), moby->fF4);
        if (1.5707964f < f12) {
            f12 = 1.5707964f;
        } else if (f12 < 0.0f) {
            f12 = 0.0f;
        }
        pvars->f2D4 = f12;
        if (timer_tick_short(&pvars->h32C)) {
            moby_point_position(moby, 0xC, &spA0);
            moby_point_position(moby, 0xB, &spB0);
            vec_sub_ab(&spC0, &spB0, &spA0);
            vec_set_length(&spC0, &spC0, 0.70000005f);
            small_carrier_fire_shot(moby, 0);
            pvars->h32C = 5;
        }
        break;
    case 8:
        if (moby_state_entered(moby)) {
            if (pvars->h66 < 3) {
                pvars->h66++;
            }
        }
        knockback = enemy_knockback_update(moby, pvars->v160);
        death_fire_sound = pvars->h33E;
        if (death_fire_sound != -1) {
            sound_slot = (u8 *)&sound_slots_base[death_fire_sound];
            if (*(void **)(sound_slot + 0xDC) == moby && *(u8 *)(sound_slot + 0xD0) != 0) {
                sound_stop(death_fire_sound);
            }
            pvars->h33E = -1;
        }
        if ((knockback & 1) || pvars->f30 <= 0.0f) {
            death_engine_sound = pvars->h33C;
            if (death_engine_sound != -1) {
                sound_slot = (u8 *)&sound_slots_base[death_engine_sound];
                if (*(void **)(sound_slot + 0xDC) == moby && *(u8 *)(sound_slot + 0xD0) != 0) {
                    sound_stop(death_engine_sound);
                }
            }
            pvars->h33C = -1;
            moby_play_sound(2, 0, moby);
            moby->w98 = 0;
            small_carrier_break_apart(moby);
            explosion_spawn((u8 *)&moby->pos, 0, 0x19, 0x14, 0x14, 0x14, 0x14, 0, 1.25f, 0.0f, 0.0f, 2.0f, 0, 1, 0, 0, 0, 1, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            small_carrier_remove((A *)moby, 1);
            return;
        }
        if (knockback & 2) {
            moby_set_state(moby, 1, 0);
        }
        break;
    default:
        break;
    }
    if (moby->b95 != 0) {
        moby_points_smoke_and_explode(moby, pvars->h66, small_carrier_smoke_joints, 1.0f);
    }
    small_carrier_update_visuals(moby);
}
/* localdecomp:end func_L01_003BCDF8 */

/* localdecomp:start func_L01_003BD608 */
typedef struct { u8 p0[0x43]; u8 b43; u8 p44[0x54]; s32 f98; u8 p9C[0xE]; s16 hAA; } SmallCarrierRider;
typedef struct { u8 p0[0x324]; s32 f324; s32 f328; } SmallCarrierRiderLinks;
extern u8 *moby_array_a;
__asm__(".extern D_L01_001E001C_a, 16");
extern u8 *moby_array_b;
__asm__(".extern D_L01_001E001C_b, 16");
extern s32 moby_group_total;
__asm__(".extern D_001E0058_sda, 4");
extern s16 *moby_groups[];
extern void func_00444D90(void *, s32, s32, s32);
extern void moby_attach_to_joint(void *, void *, s32, s32);
/* Seats the carrier's passengers: keeps the pilot on joint 1 and the group members of classes
   0x16BD and 0x16E4 on joints 2 up, setting their animation and switching off their collision. */
void small_carrier_seat_riders(void *carrier, SmallCarrierRiderLinks *pvars) {
    SmallCarrierRider *passenger;
    s16 *member;
    s32 seat;
    if (pvars->f324 != -1) {
        passenger = (SmallCarrierRider *)(moby_array_a + (pvars->f324 << 8));
        if (passenger->b43 != 5) func_00444D90(passenger, 5, 0, 6);
        moby_attach_to_joint(carrier, passenger, 1, 0);
        passenger->f98 = 0;
    }
    if (pvars->f328 != -1) {
        seat = 0;
        member = moby_groups[pvars->f328];
        while ((pvars->f328 & 0xFF) != 0xFF && pvars->f328 <= moby_group_total && member != 0 && (member[-1] >= 0 || member == moby_groups[pvars->f328])) {
            passenger = (SmallCarrierRider *)(moby_array_b + ((*(u16 *)member & 0x7FFF) << 8));
            if (passenger == 0) break;
            switch (passenger->hAA) {
            case 0x16BD:
                if (passenger->b43 != 0) func_00444D90(passenger, 0, 0, 6);
                break;
            case 0x16E4:
                if (passenger->b43 != 5) func_00444D90(passenger, 5, 0, 6);
                break;
            }
            if (passenger->hAA == 0x16BD || passenger->hAA == 0x16E4) {
                moby_attach_to_joint(carrier, passenger, seat + 2, 0);
                seat++;
                passenger->f98 = 0;
            }
            member++;
        }
    }
}
/* localdecomp:end func_L01_003BD608 */

/* localdecomp:start func_L01_003BD7D8 */
typedef struct { char p0[0x18]; float f18; } B;
typedef struct S {
    char p0[0x30]; float f30; char p1[0xa]; unsigned char b3e; char p2[0x20]; unsigned char b5f; char p3[6]; short h66;
    char p4[0xf8]; char r160[0x190]; int w2f0; float f2f4; int w2f8; float f2fc; char p6[0x20]; int w320;
} S;
extern B *map_path_table[];
extern int small_carrier_init(void *);
extern int func_L01_00452FB0(A *, void *, int, int, int);
extern void small_carrier_seat_riders(void *, SmallCarrierRiderLinks *);
extern void small_carrier_remove(A *, int);
extern void enemy_roster_add(A *, int);
extern void enemy_find_target(A *, int, int, int, int, int, int, int, int, int, float, float, float);
/* Per-frame upkeep of the smaller carrier: initializes it, takes hits, seats passengers while it
   has health, follows its path's height, joins the enemy roster and searches for a target.
   Returns 1 only when initialisation asks the update to stop. */
int small_carrier_pre_update(A *moby) {
    S *pvars = (S *)moby->p68;
    if (moby->b20 == 0 && small_carrier_init(moby)) return 1;
    if (func_L01_00452FB0(moby, pvars->r160, 0, 0, 0)) {
        if (pvars->h66 < 3) pvars->h66++;
    }
    if (0.0f < pvars->f30) small_carrier_seat_riders(moby, pvars);
    if (pvars->b3e == 2) small_carrier_remove(moby, 1);
    if (pvars->b5f) enemy_roster_add(moby, 5); else enemy_roster_add(moby, 3);
    if (pvars->w320 != -1) moby->f18 = map_path_table[pvars->w320]->f18;
    if (pvars->b5f) {
        if (moby->b95 == 0) enemy_find_target(moby, pvars->w2f0, 0, 0, 0, 0, 3, 0, 0, 0, pvars->f2f4, 10.0f, 1.0f);
        else enemy_find_target(moby, pvars->w2f8, 0, 0, 0, 0, 3, 0, 0, 0, pvars->f2fc, 10.0f, 1.0f);
    } else {
        enemy_find_target(moby, pvars->w2f8, 0, 0, 0, 0, 1, 0, 0, 0, pvars->f2fc, 10.0f, 1.0f);
    }
    return 0;
}
/* localdecomp:end func_L01_003BD7D8 */

/* localdecomp:start func_L01_003BD9A8 */
#include "vu0.h"
typedef struct { u8 p0[0x24]; f32 f24; } SmallCarrierClass;
typedef struct {
    u8 p0[0x10]; vu0_v4 pos; u8 p20[4]; SmallCarrierClass *p24; u8 p28[4]; f32 f2C;
    u8 p30[0x13]; u8 b43; u8 p44[0x24]; u8 *p68; u8 p6C[0x10]; s16 h7C;
    u8 p7E[0x72]; vu0_v4 rot;
} SmallCarrierInitMoby;
typedef struct {
    u8 p0[0x30]; f32 f30; s16 h34; u8 p36[2]; u8 b38; u8 b39; u8 p3A[4]; u8 b3E; u8 b3F; f32 f40;
    u8 p44[0x14]; u8 b58; u8 p59; u8 b5A; u8 p5B[3]; u8 b5E; u8 b5F; u8 p60[4]; u8 b64;
    u8 p65[0xB]; f32 f70; f32 f74; f32 f78; f32 f7C; f32 f80; u8 p84[0x18]; f32 f9C; f32 fA0;
    u8 pA4[4]; s32 wA8; u8 pAC[0xC4]; u8 b170; u8 b171; u8 b172; u8 p173[0x1D];
    f32 f190; f32 f194; u8 p198[4]; f32 f19C; u8 p1A0[8]; u8 b1A8; u8 p1A9[0x2E];
    u8 b1D7; u8 b1D8; u8 b1D9; u8 b1DA; u8 b1DB; u8 p1DC[0x64]; s32 w240; u8 p244[0xA];
    u8 b24E; u8 b24F; u8 p250[0xB0]; f32 f300; u8 p304[0xC]; vu0_v4 v310; s32 w320;
    u8 p324[8]; s16 h32C; s16 h32E; s32 w330; f32 f334; f32 f338;
} SmallCarrierInitVars;
typedef struct { void (*f0)(void *); } SmallCarrierInitIface;
extern f32 rand_angle(void);
extern void walker_set_params(void *, f32, f32, f32, f32);
extern void vec3_cross(void *, void *, void *);
extern f32 fast_atan2(f32, f32);
extern void *class_vtable_get_kind0(s32, s32);
extern void moby_anim_blend(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
/* Initializes the smaller carrier: walker settings from its pvars, hit reaction and health, and,
   if it has a path, places it on the first point turned across the path. Returns 0. */
int small_carrier_init(void *arg) {
    SmallCarrierInitMoby *moby = arg;
    SmallCarrierInitVars *pvars = (SmallCarrierInitVars *)moby->p68;
    moby->f2C = moby->p24->f24;
    pvars->f300 = rand_angle();
    moby->h7C = 0x1F;
    pvars->f190 = 0.5f;
    pvars->b1D7 = 1;
    pvars->b171 = 2;
    pvars->b1A8 = 0xFF;
    pvars->b172 = 2;
    pvars->b1D8 = 2;
    pvars->b1D9 = 2;
    pvars->b1DA = 0;
    pvars->f194 = 0.5f;
    pvars->f7C = 1.0f;
    pvars->b170 = 8;
    pvars->f19C = 0.15f;
    pvars->b1DB = 0xFF;
    pvars->f70 = 0.9f;
    pvars->f74 = 0.05f;
    pvars->f78 = 0.5f;
    pvars->f80 = 0.7853982f;
    pvars->fA0 = 0.34906584f;
    pvars->wA8 |= 4;
    pvars->f9C = 0.00392f;
    walker_set_params(moby, pvars->f338 * 0.00040000002f, pvars->f334 * 0.020000001f,
                      pvars->f338 * 0.017453292f * 0.00040000002f, pvars->f334 * 0.017453292f * 0.020000001f);
    pvars->b58 = 0x14;
    pvars->b5A = 0xE;
    if (pvars->h34 == 0) {
        pvars->h34 = 4;
        pvars->f30 = 4.0f;
    }
    pvars->f40 = 0.75f;
    pvars->b38 = 2;
    pvars->b39 = 1;
    pvars->b3E = 1;
    pvars->b3F = 0;
    pvars->b64 = 0;
    if (pvars->w320 != -1) {
        vu0_v4 *path = (vu0_v4 *)map_path_table[pvars->w320];
        vu0_v4 up;
        vu0_v4 along;
        vu0_v4 across;
        moby->pos = path[1];
        *(vu0_q *)&up = 0;
        up.z = 1.0f;
        if (pvars->h32E == 0) vec_sub_ba(&along, &path[*(s32 *)path], &path[1]);
        else vec_sub_ab(&along, &path[1], &path[*(s32 *)path]);
        vec3_cross(&across, &along, &up);
        moby->rot.z = fast_atan2(across.x, across.y);
        pvars->v310 = moby->rot;
    }
    pvars->b5E = 0;
    pvars->b5F = 0;
    pvars->h32C = 0;
    pvars->w330 = 0;
    if (pvars->w240 > 0) {
        SmallCarrierInitIface *iface = class_vtable_get_kind0(0x19E1, 0x6C);
        pvars->w240 = -1;
        if (moby->b43 != 1) moby_anim_blend(moby, 1, 0, 0);
        pvars->b24E = 7;
        pvars->b24F = 2;
        iface->f0(moby);
    } else {
        moby_set_state(moby, 1, 0);
    }
    return 0;
}
/* localdecomp:end func_L01_003BD9A8 */

/* localdecomp:start func_L01_003BDC88 */
typedef struct { void (*f0)(void *); void (*f4)(void *); s32 p8, pC; void (*f10)(void *); } SmallCarrierRemoveIface;
typedef struct { char p0[0x240]; s32 f240; char p1[0xE0]; s32 f324; s32 f328; } SmallCarrierRemoveVars;
extern u8 *moby_array;
__asm__(".extern D_L01_001E001C, 16");
extern s16 *moby_groups[];
extern u8 *moby_array_sda;
__asm__(".extern D_001E001C_sda, 4");
extern s32 moby_group_total;
__asm__(".extern D_001E0058_sda, 4");
extern void *class_vtable_get_kind0(s32, s32);
extern s32 moby_group_is_empty(s32);
extern s32 moby_group_is_pooled(s32);
extern void func_L01_00439300(void *);
/* Releases the carrier with its pilot and group: through the class 0x19E1 interface when pvars
   +0x240 is set, otherwise by removing each moby. A non-zero flag calls the interface's second
   hook for the carrier. */
void small_carrier_remove(A *moby, int flag) {
    SmallCarrierRemoveVars *pvars = (SmallCarrierRemoveVars *)moby->p68;
    SmallCarrierRemoveIface *iface;
    s16 *member;
    if (pvars->f240) {
        iface = class_vtable_get_kind0(0x19E1, 0x6C);
        if (pvars->f324 != -1) {
            iface->f10(moby_array + (pvars->f324 << 8));
            pvars->f324 = -1;
        }
        if (pvars->f328 != -1) {
            if (moby_group_is_pooled(pvars->f328)) {
                while (!moby_group_is_empty(pvars->f328)) {
                    iface->f10(moby_array + ((*moby_groups[pvars->f328] & 0x7FFF) << 8));
                }
                pvars->f328 = -1;
            } else {
                member = moby_groups[pvars->f328];
                while ((pvars->f328 & 0xFF) != 0xFF && pvars->f328 <= moby_group_total && member && (member[-1] >= 0 || member == moby_groups[pvars->f328])) {
                    u8 *rider = moby_array + ((*(u16 *)member & 0x7FFF) << 8);
                    if (!rider) break;
                    iface->f10(rider);
                    member++;
                }
                pvars->f328 = -1;
            }
        }
        iface->f0(moby);
        if (flag) iface->f4(moby);
    } else {
        if (pvars->f324 != -1) func_L01_00439300(moby_array_sda + (pvars->f324 << 8));
        if (pvars->f328 != -1) {
            member = moby_groups[pvars->f328];
            while ((pvars->f328 & 0xFF) != 0xFF && pvars->f328 <= moby_group_total && member && (member[-1] >= 0 || member == moby_groups[pvars->f328])) {
                u8 *rider = moby_array + ((*(u16 *)member & 0x7FFF) << 8);
                if (!rider) break;
                func_L01_00439300(rider);
                member++;
            }
        }
        func_L01_00439300(moby);
    }
}
/* localdecomp:end func_L01_003BDC88 */
