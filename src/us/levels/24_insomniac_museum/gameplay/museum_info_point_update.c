#include "common.h"
#include "version.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_24.h"
#include "names/us/levels/shared.h"
#include "pvars/insomniac_museum.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/pad.h"

/* localdecomp:start func_L24_00349C10 */


extern f32 D_001DD390_sda;
__asm__(".extern D_001DD390_sda, 4");
extern f32 D_001DD38C_sda;
__asm__(".extern D_001DD38C_sda, 4");
extern u32 D_001DD310_sda_00349C10[2];
__asm__(".extern D_001DD310_sda_00349C10, 8");
extern s32 D_L24_002B1000_00349C10[];
extern u32 D_L24_002B0FA0_00349C10[];
extern s32 D_L24_001DF0C0_00349C10;
__asm__(".extern D_L24_001DF0C0_00349C10, 16");
extern s32 hero_ground_moby_us[];
extern struct Hero hero_us;
extern struct Pad *hero_pad_us;
__asm__(".extern D_001D52FC, 16");
extern void museum_info_description_draw();
extern void museum_info_title_draw();
extern void museum_info_title_queue();

extern f32 raycast_down_height_us(void *, s32, s32, f32);
extern u8 *moby_spawn_us(s32, s32);
extern void moby_follow_parent(void *, void *);
extern f32 rand_range_us(f32, f32);
extern s32 rand_int_us(s32, s32);
extern void mat3_from_euler_vu0_us(void *, void *);
extern void rand_seed_set(s32);
extern s32 rand_below_us(s32);
extern void moby_set_state(void *, s32, s32);
extern void message_slot_show(s32, s32, s32, s32, s32, s32, s32);
extern void draw_callback_add(void *, void *);
extern void moby_bob(void *, void *, void *, f32, f32, f32);
extern f32 angle_add_us(f32, f32);
extern s32 PulseColor(f32, s32, s32);
extern void moby_update_bounds_us(void *);

/* Steps a collectible-like moby: state 0 picks a random colour and spawns a companion moby (class
 * 0x19E0), state 1 reacts to the hero's pad when the companion is targeted, state 2 holds the hero
 * briefly; also spins and tints it. */
void museum_info_point_update_us(struct Moby *obj) {
    struct MuseumInfoVars *sub = obj->pvar;
    struct Hero *hero;
    u8 *e;
    f32 ang;
    s32 r;
    s32 n;
    s32 c2;
    s32 w;
    s32 c1;
    s32 tA;
    s32 tB;
    s32 tC;
    s32 tD;

    switch (obj->state) {
    case 0:
        obj->position.z = raycast_down_height_us(&obj->position, 0, 0, 0.5f);
        if (sub->unk_1C != 0) {
            sub->child = moby_spawn_us(0x19E0, 0x80);
            if (&sub->child->bsphere != 0) {
                sub->child->mode_flags |= 0x10;
                moby_follow_parent(&sub->child->bsphere, obj);
                sub->child->group = obj->group;
            }
        }
        obj->position.z = obj->position.z + (rand_range_us(0.0f, 0.5f) * 2.0f + 3.0f);
        obj->rotation.z = obj->rotation.z + (f32)rand_int_us(0, 0x5A) * DEG_TO_RAD(1.0f);
        mat3_from_euler_vu0_us(obj->matrix, &obj->rotation);
        sub->base_z = obj->position.z;
        if ((u32)sub->variant >= 0x17) {
            rand_seed_set(*(volatile s32 *)0x10000800);
            sub->variant = rand_below_us(0x17);
            sub->unk_1C = 0;
        }
        obj->bangles = 1 << D_L24_002B1000_00349C10[sub->variant];
        sub->colour = D_001DD310_sda_00349C10[D_L24_002B1000_00349C10[sub->variant]];
        e = (u8 *)&D_001DD310_sda_00349C10[D_L24_002B1000_00349C10[sub->variant]];
        w = *(s32 *)e;
        c1 = e[1];
        c2 = e[2];
        tA = (u32)w >> 25;
        tA = tA << 24;
        tD = w & 0xFF;
        tD = tD >> 1;
        tB = c2 >> 1;
        tB = tB << 16;
        tC = c1 >> 1;
        tC = tC << 8;
        sub->half_colour = tA | tB | tC | tD;
        moby_set_state(obj, 1, -1);
        break;
    case 1:
        if (sub->unk_1C != 0 && &sub->child->bsphere != 0) {
            if (hero_ground_moby_us[0] != 0 && hero_ground_moby_us[0] == (s32)(u8 *)&sub->child->bsphere) {
                if (D_L24_002B0FA0_00349C10[sub->variant] != 0) {
                    message_slot_show(0, 0xD, 0x16FF, 1, 0, 0, 0);
                    if ((hero_pad_us->pressed & 0x10) != 0) {
                        moby_set_state(obj, 2, -1);
                    }
                }
                draw_callback_add(ASIA_OR(museum_info_title_queue, museum_info_title_draw), obj);
            }
        }
        break;
    case 2:
        hero = &hero_us;
        hero->no_firing = 1;
        hero->land_lockout = 5;
        draw_callback_add(museum_info_description_draw, obj);
        if ((hero_pad_us->pressed & 0x10) != 0 || obj->state_time >= 0x258) {
            moby_set_state(obj, 1, -1);
        }
        break;
    }
    moby_bob(obj, sub->phase, sub->offset, D_001DD38C_sda, D_001DD390_sda * DEG_TO_RAD(1.0f) * NTSC_FRAME_TIME, sub->base_z);
    obj->rotation.z = angle_add_us(obj->rotation.z, DEG_TO_RAD(1.0f));
    obj->state_time = 0;
    if (obj->in_view != 0) {
        n = 120;
        r = D_L24_001DF0C0_00349C10 % n;
        ang = (f32)r * 6.2831855f / (f32)n - 3.1415927f;
        obj->glow_color = PulseColor(ang, sub->colour, sub->half_colour);
        if ((u8 *)&sub->child->bsphere != 0) {
            sub->child->glow_color = obj->glow_color;
            moby_update_bounds_us(&sub->child->bsphere);
        }
    }
    obj->state_time = obj->state_time + 1;
}
/* localdecomp:end func_L24_00349C10 */
