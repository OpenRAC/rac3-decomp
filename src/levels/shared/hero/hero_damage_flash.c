#include "common.h"
#include "structs/enemy.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001d6694.h"
#include "names/levels/single/d_l01_001d673c.h"
#include "names/levels/single/d_l01_001dfb40.h"
#include "names/levels/single/d_l01_001eaa00.h"
#include "names/levels/single/d_l01_001eaa18.h"
#include "names/variants/levels/shared/hero/hero_damage_flash.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/shared_hero_records.h"
#include "structs/globals_gameplay.h"
#include "structs/globals_hero.h"
#include "structs/hero_types.h"
#include "structs/weapon.h"

typedef struct {
    u8 unk_00[0x10];
    vu0_q point;
    u8 unk_20[0x98 - 0x20];
    s32 unk_98;
    u8 unk_9C[0xA8 - 0x9C];
    u8 unk_A8;
    u8 unk_A9[0xC0 - 0xA9];
    u8 unk_C0[0x30];
    vu0_q rot;
} HeroBodyMoby;
typedef struct {
    u8 unk_00[0x80];
    vu0_q point;
    vu0_q rot;
    u8 unk_A0[0x1F0 - 0xA0];
    s16 no_cap_timer;
    u8 unk_1F2[0x270 - 0x1F2];
    f32 capsule_top;
    f32 capsule_bottom;
    u8 unk_278[0x284 - 0x278];
    f32 radius;
    u8 unk_288[0x25C0 - 0x288];
    HeroBodyMoby *body_moby;
    s32 state;
    u8 unk_25C8[0x25E5 - 0x25C8];
    u8 look_cam_ready;
} HeroBodySync;
typedef unsigned long u64l;
typedef struct {
    u64l a;
    u64l b;
    u64l c;
    u64l d;
} AnimJointPose;
typedef struct {
    s16 unk_00;
    s16 unk_02;
    s16 unk_04;
    s16 unk_06;
    s16 rotation_bytes;
    s16 scale_count;
    s16 unk_0C;
    s16 offset_count;
    u64l unk_10;
    u64l data[1];
} AnimPoseFrame;


typedef struct {
    u8 unk_00[0x600];
    s32 rail_switching;
    u8 unk_604[0x650 - 0x604];
    f32 unk_650;
    u8 unk_654[0x65C - 0x654];
    s16 unk_65C;
    u8 unk_65E[0x25C0 - 0x65E];
    u8 *body_moby;
    s32 state;
} HeroSurfaceWobble;


typedef struct {
    u8 pad0[0x80];
    f32 x;
    f32 y;
    u8 pad88[0x110 - 0x88];
    f32 vx;
    f32 vy;
    u8 pad118[0x350 - 0x118];
    f32 z;
    u8 pad354[0x9C6 - 0x354];
    s16 counter;
    u8 pad9C8[0x2848 - 0x9C8];
    f32 water_depth;
} HeroWaterDrops;

/* declared by functions of L01_004DF428.c, which this file was cut from */
extern void copy_qwords(s32, HeroResetView *, s32);
extern struct Hero hero;
extern u8 item_weapon_rows[];
extern struct WeaponRow weapon_table_l01[];
extern s32 hero_item_in_slot(s32 slot);
extern s32 hero_moby[];
extern struct HeroJointSpring hero_joint_springs[];
extern void joint_layer_hook(struct Moby *moby, s32 joint, JointTurn *lid);
extern u8 cheat_big_clank;
extern s32 frame_counter;
extern f32 big_clank_scale __attribute__((section(".sdata")));
extern f32 approach_float(f32 *, f32, f32);
extern s32 timer_tick_short(void *);
extern f32 fast_sin(f32);
extern s32 rand_int(s32, s32);
extern void hero_queue_glow_draw(void);
extern void copy_memory_aligned(void *dst, void *src, s32 n);

/* localdecomp:start func_L01_004E2988 */
#include "vu0.h"
extern JointTurn big_clank_joint_layer[] __attribute__((section(".sdata")));
extern JointTurn big_clank_joint_layer_27d[] __attribute__((section(".sdata")));
__asm__(".extern D_L01_001DBD3C, 4");
extern s32 hero_pulse_frames;
__asm__(".extern D_L01_001DBFA8, 4");
extern s32 hero_pulse_red;
__asm__(".extern D_L01_001DBFAC, 4");
extern s32 hero_pulse_green;
__asm__(".extern D_L01_001DBFB0, 4");
extern s32 hero_pulse_blue;
__asm__(".extern D_L01_001DBFB4, 4");
extern s32 hero_pulse_alpha;
__asm__(".extern D_L01_001DBFB8, 4");
extern s32 hero_pulse_wave_red;
__asm__(".extern D_L01_001DBFBC, 4");
extern s32 hero_pulse_wave_green;
__asm__(".extern D_L01_001DBFC0, 4");
extern s32 hero_pulse_wave_blue;
__asm__(".extern D_L01_001DBFC4, 4");
/* Per-frame effects for one of the hero's mobys, by class: pulses its color toward
   red-green-blue targets (tuned values while the hero halfword +0x20E is set), queues a small
   glow at one of its points for some classes, and with the big Clank cheat on hooks a joint
   layer once and sets its scale. */
void hero_moby_effects(struct Moby *moby) {
    extern void moby_color_pulse(struct Moby *,s32,s32,s32,s32,s32,s32,s32,s32);
    extern void moby_point_position(struct Moby *,s32,vu0_q *);
    extern f32 angle_add(f32,f32);
    extern f32 fast_sin(f32);
    extern void hero_glow_queue_add(vu0_q *,s32,f32,f32);
    extern void joint_layer_hook(struct Moby *,s32,JointTurn *);
    union { vu0_q q; f32 f[4]; } point;
    JointTurn *layer;
    s32 class_id;
    moby->mode_flags |= 0x10;
    if ((*(HeroGlowPhase *)&(*(struct Hero *)&hero)).mode) {
        moby_color_pulse(moby,hero_pulse_red,hero_pulse_green,hero_pulse_blue,hero_pulse_alpha,hero_pulse_wave_red,hero_pulse_wave_green,hero_pulse_wave_blue,hero_pulse_frames);
    } else {
        moby_color_pulse(moby,0x38,0x88,0x40,0x80,0x18,0x3C,0x18,0x64);
    }
    if (moby->oclass==0x1159 || moby->oclass==0x19C9) {
        moby_point_position(moby,6,&point.q);
        if (fabs_asm(moby->position.z-point.f[2])>2.0f) {
            hero_glow_queue_add(&point.q,0x200000C0,0.25f,0.15f);
        }
    } else if (moby->oclass==0x57) {
        moby_point_position(moby,7,&point.q);
        hero.throw_glow_phase=angle_add(hero.throw_glow_phase,0.0802851543f);
        hero_glow_queue_add(&point.q,(((s32)((fast_sin(hero.throw_glow_phase)*0.5f+0.5f)*13.0f)+0x17)<<24)|0xC0,0.04f,0.07f);
    } else if (moby->oclass==10 || moby->oclass==0x1F6B) {
        moby_point_position(moby,1,&point.q);
        hero.throw_glow_phase=angle_add(hero.throw_glow_phase,0.0802851543f);
        hero_glow_queue_add(&point.q,(((s32)((fast_sin(hero.throw_glow_phase)*0.5f+0.5f)*13.0f)+0x17)<<24)|0xC0,0.04f,0.07f);
    }
    class_id=moby->oclass;
    layer=big_clank_joint_layer;
    if (class_id==0x27D) layer=big_clank_joint_layer_27d;
    if (cheat_big_clank && !layer->active) {
        if (class_id==0x27D) {
            joint_layer_hook(moby,1,layer);
        } else {
            joint_layer_hook(moby,class_id==0x57 ? 5:2,layer);
        }
        { f32 angle = big_clank_scale;
        ((vu0_v4 *) &layer->b)->x=angle;
        ((vu0_v4 *) &layer->b)->y=angle;
        ((vu0_v4 *) &layer->b)->z=angle; }
    }
}
/* localdecomp:end func_L01_004E2988 */

/* localdecomp:start func_L01_004E2C48 */

/* While in states 0x82, 0xB1 or 0x84, for the first 25 frames, flashes the hero's body moby
   black with a light blue tick every fourth frame and copies the color to the item mobys;
   afterwards restores the saved color. Then, if the held item's weapon row has a nonzero level,
   calls a hook that is empty here. */
void hero_damage_flash(void) {
    extern void get_moby_color(u8 *, s32 *, s32 *, s32 *);
    extern void moby_set_colour(u8 *, s32, s32, s32);
    extern void copy_hero_color_to_item_mobys(void);
    extern void moby_empty_update_18(u8 *, u8 *);
    s32 red, green, blue;
    s32 flash = 0;

    if (hero.state == 0x82 ||
        hero.state == 0xB1 ||
        hero.state == 0x84) {
        flash = hero.state_timer < 25;
    }
    if (flash) {
        if (!(*(HeroDamageFlash *)&(*(struct Hero *)&hero)).flashing) {
            (*(HeroDamageFlash *)&(*(struct Hero *)&hero)).saved_color =
                hero.body_moby->light;
            (*(HeroDamageFlash *)&(*(struct Hero *)&hero)).flashing = 1;
        }
        get_moby_color((u8 *)hero.body_moby, &red, &green, &blue);
        if (hero.state_timer % 4 < 3) {
            red = 0;
            green = 0;
            blue = 0;
        } else {
            red = 0x90;
            green = 0x90;
            blue = 0xF0;
        }
        moby_set_colour((u8 *)hero.body_moby, red, green, blue);
        copy_hero_color_to_item_mobys();
    } else if ((*(HeroDamageFlash *)&(*(struct Hero *)&hero)).flashing) {
        hero.body_moby->light =
            (*(HeroDamageFlash *)&(*(struct Hero *)&hero)).saved_color;
        (*(HeroDamageFlash *)&(*(struct Hero *)&hero)).flashing = 0;
    }
    if ((*(HeroDamageFlash *)&(*(struct Hero *)&hero)).weapon >= 0 &&
        ((struct WeaponRow *)weapon_table_l01)[item_weapon_rows[(*(HeroDamageFlash *)&(*(struct Hero *)&hero)).weapon]].level &&
        (*(HeroDamageFlash *)&(*(struct Hero *)&hero)).attachment) {
        moby_empty_update_18((*(HeroDamageFlash *)&(*(struct Hero *)&hero)).attachment,
                          (u8 *)hero.body_moby);
    }
}
/* localdecomp:end func_L01_004E2C48 */

/* localdecomp:start func_L01_004E2DC8 */
extern void moby_bob(void *, void *, void *, f32, f32, f32);

/*
 * In hero states 0x81 and 0x50 (the surface states entered on floor material 13), bobs the body
 * moby using the phase values.
 */
void hero_surface_bob(void) {
    struct Hero *ratchet = &hero;
    s32 state = ratchet->state;

    if (state != 0x81 && state != 0x50) {
        return;
    }
    moby_bob(ratchet->body_moby, &ratchet->unk_738[0], &ratchet->unk_738[4], 0.3f, 0.139626354f, -1.0f);
}
/* localdecomp:end func_L01_004E2DC8 */

/* localdecomp:start func_L01_004E2E30 */
extern void moby_wobble(u8 *, f32 *, f32 *, f32, f32, f32);

/*
 * In states 0x81 and 0x50 wobbles the body moby (phases). Then, if the halfword is set and the
 * word is 0, copies the value to the moby's pitch.
 */
void hero_surface_wobble(void) {
    if (hero.state == 0x81 || hero.state == 0x50) {
        moby_wobble((u8 *)hero.body_moby, (f32 *)&hero.unk_738[8],
                          (f32 *)&hero.unk_738[12], 0.1745329252f, 0.031415927f, 0.0418879053f);
    }
    if ((*(HeroSurfaceWobble *)&(*(struct Hero *)&hero)).unk_65C == 0) {
        return;
    }
    if ((*(HeroSurfaceWobble *)&(*(struct Hero *)&hero)).rail_switching != 0) {
        return;
    }
    hero.body_moby->rotation.y = (*(HeroSurfaceWobble *)&(*(struct Hero *)&hero)).unk_650;
}
/* localdecomp:end func_L01_004E2E30 */

/* localdecomp:start func_L01_004E2ED0 */
extern struct Hero hero_004E2ED0;
extern f32 hero_scale_sequence[];
extern void mat3_identity(void *);
extern void vec_set_length(void *, void *, f32);
extern void matrix_multiply(void *, void *, void *);
extern void vec_rotate_by_matrix(void *, void *, void *);

/* While +0x2888 is set, scales the hero's body moby by the hero's scale in his own frame and,
   when body kind is 0, moves and scales the attached item mobys about his position to match. A
   nonzero sequence index steps the scale through a table ending in -1; the scale is reset to 1
   every frame and the effect stops once it is 1 with no sequence. */
void hero_scale_update(void) {
    vu0_v4 scale_matrix[3], matrix[3], offset;
    s32 i, j;

    if (!hero_004E2ED0.unk_2888) {
        return;
    }
    if (hero_004E2ED0.scale_step) {
        f32 next_scale = hero_scale_sequence[++hero_004E2ED0.scale_step];
        if (next_scale == -1.0f) {
            hero_004E2ED0.unk_2888 = 0;
            hero_004E2ED0.scale_step = 0;
            return;
        }
        hero_004E2ED0.unk_22D0 = next_scale;
        hero_004E2ED0.unk_22D8 = 1.0f;
        hero_004E2ED0.hero_glow = next_scale;
    }
    mat3_identity(scale_matrix);
    vec_set_length(&scale_matrix[0], &scale_matrix[0], hero_004E2ED0.unk_22D0);
    vec_set_length(&scale_matrix[1], &scale_matrix[1], hero_004E2ED0.hero_glow);
    vec_set_length(&scale_matrix[2], &scale_matrix[2], hero_004E2ED0.unk_22D8);
    matrix_multiply(matrix, scale_matrix, &hero_004E2ED0.unk_10[48]);
    matrix_multiply(matrix, &hero_004E2ED0, matrix);
    matrix_multiply(hero_004E2ED0.body_moby->matrix, hero_004E2ED0.body_moby->matrix, scale_matrix);
    if (!hero_004E2ED0.body_kind) {
        for (i = 0; i < 7; i++) {
            for (j = 0; j < 3; j++) {
                struct HeroScaleSlotRow *slot_row = (u8 *)&hero_004E2ED0 + i * 80;
                u8 *item = slot_row->item_1200;
                if (j == 1) {
                    item = slot_row->item_1204;
                } else if (j == 2) {
                    item = slot_row->item_1208;
                }
                if (item) {
                    matrix_multiply(item + 0xC0, matrix, item + 0xC0);
                    vec_sub_ab(&offset, item + 0x10, &hero_004E2ED0.pos);
                    vec_rotate_by_matrix(&offset, &offset, matrix);
                    vec_add_ab(item + 0x10, &offset, &hero_004E2ED0.pos);
                }
            }
        }
    }
    if (!hero_004E2ED0.scale_step && hero_004E2ED0.unk_22D0 == 1.0f && hero_004E2ED0.hero_glow == 1.0f && hero_004E2ED0.unk_22D8 == 1.0f) {
        hero_004E2ED0.unk_2888 = 0;
    }
    hero_004E2ED0.unk_22D0 = 1.0f;
    hero_004E2ED0.hero_glow = 1.0f;
    hero_004E2ED0.unk_22D8 = 1.0f;
}
/* localdecomp:end func_L01_004E2ED0 */

/* localdecomp:start func_L01_004E3148 */
extern f32 screen_fade_level;
extern f32 screen_fade_pulse_speed[2];
extern s32 screen_fade_pulse_active[2];
extern s32 screen_fade_pulse_step[2];
__asm__(".extern D_L01_001DBD10, 8");
__asm__(".extern D_L01_001DBD18, 8");
__asm__(".extern D_L01_001DBD20, 8");
/* Runs a one-shot pulse on the value at `screen_fade_level` (read by the camera code): while its
   active flag is set it eases up to 1, holds for a frame, eases back to 0 and clears the flag. */
void camera_pulse_update(void) {
    extern f32 approach_float(f32 *,f32,f32);
    s32 i;
    for(i=0;i<1;i++) {
        if(screen_fade_pulse_active[i]) {
            if(screen_fade_pulse_step[i]==0) {
                approach_float((&screen_fade_level+i),1.0f,screen_fade_pulse_speed[i]);
                if((&screen_fade_level)[i]==1.0f) screen_fade_pulse_step[i]=1;
            } else if(screen_fade_pulse_step[i]==1) {
                screen_fade_pulse_step[i]=2;
            } else if(screen_fade_pulse_step[i]==2) {
                approach_float((&screen_fade_level+i),0.0f,screen_fade_pulse_speed[i]);
                if((&screen_fade_level)[i]==0.0f) screen_fade_pulse_active[i]=0;
            }
        }
    }
}
/* localdecomp:end func_L01_004E3148 */

/* localdecomp:start func_L01_004E3268 */
extern char hero_draw_glows_004E3268[];
extern void draw_callback2_add(char *, s32);
/*
 * Registers `hero_draw_glows` as a draw callback on the hero's body moby, once until the flag is
 * cleared.
 */
void hero_queue_glow_draw(void) {
    struct Hero *ratchet = ((u8 *)&hero);
    if (ratchet->glow_draw_queued == 0) {
        ratchet->glow_draw_queued = 1;
        draw_callback2_add(hero_draw_glows_004E3268, (s32)ratchet->body_moby);
    }
}
/* localdecomp:end func_L01_004E3268 */

/* localdecomp:start func_L01_004E32A8 */
extern s32 game_mode_current;
extern u8 D_001D5464_004E32A8[] __attribute__((section(".sdata")));
extern u8 hero_glow_point[];


extern void fx_billboard_draw(void *, s32, f32, f32);
static inline void flush(void) {
    s32 i;
    for (i = 0; i < ((HeroGlowQueue *)&(*(struct Hero *)&hero))->count; i++)
        fx_billboard_draw(&((HeroGlowQueue *)&(*(struct Hero *)&hero))->q[i], ((HeroGlowQueue *)&(*(struct Hero *)&hero))->i[i],
                      ((HeroGlowQueue *)&(*(struct Hero *)&hero))->a[i], ((HeroGlowQueue *)&(*(struct Hero *)&hero))->b[i]);
}
/*
 * Draw callback for the hero's glows. Outside game modes 2 and 6 it first draws a fading screen
 * overlay while the halfword runs, then a glow at the point +0x22C0 chosen by body kind (probably
 * Clank's antenna for kind 1); it always ends by drawing, or in kind 0 only there, the queued glow
 * quads.
 */
void hero_draw_glows(void) {
    extern void fx_billboard_draw(void *, s32, f32, f32);
    extern f32 fast_sin(f32);
    extern void fill_screen_rgba(s32, s32, s32, s32);
    extern void packet_set_gs_register(s32, unsigned long);
    extern s32 hero_item_in_slot(s32);
    extern s32 colour_lerp(s32, s32, f32);
    extern void landing_marker_draw(u8 *, u8 *, s32, s32, f32);
    extern f32 approach_float(f32 *, f32, f32);
    struct HeroDrawGlowsRatchet *ratchet;
    s32 i;
    f32 glow_scale;
    if (game_mode_current == 2 || game_mode_current == 6) {
        flush();
    } else {
        ratchet = (struct HeroDrawGlowsRatchet *)&(*(struct Hero *)&hero);
        if (ratchet->unk_21C) {
            fill_screen_rgba(170, 0, 0, (s32)((fast_sin(ratchet->unk_21C * 3.1415927f / 15.0f) * 0.5f + 0.5f) * 80.0f));
            packet_set_gs_register(71, 0x5360B);
        }
        if (ratchet->body_kind == 0) {
            if ((hero_item_in_slot(3) == 3 || hero_item_in_slot(3) == 2) && !ratchet->pack_moves_locked) {
                if (ratchet->unk_2888) {
                    glow_scale = 1.0f;
                    if (glow_scale < ratchet->glow_scale_22D0) glow_scale = ratchet->glow_scale_22D0;
                    if (glow_scale < ratchet->glow_scale_22D4) glow_scale = ratchet->glow_scale_22D4;
                    if (glow_scale < ratchet->glow_scale_22D8) glow_scale = ratchet->glow_scale_22D8;
                    colour_lerp(0xC0000028, 40, glow_scale);
                }
                fx_billboard_draw(hero_glow_point, 0xC0000028, 0.057f, 0.08f);
            }
            flush();
        } else if (ratchet->body_kind == 2) {
            fx_billboard_draw(ratchet->glow_pos, 0x300000C0, 0.25f, 0.08f);
        } else if (ratchet->body_kind == 1) {
            if (ratchet->unk_1A54)
                landing_marker_draw(ratchet->throw_landing, ratchet->unk_1A40, 0, 1, 0.5f);
            glow_scale = 0.07f;
            if (ratchet->unk_28A8) glow_scale = 0.101500005f;
            if (D_001D5464_004E32A8[12]) glow_scale *= 1.7f;
            approach_float(&ratchet->unk_1A2C, glow_scale, 0.00360000017f);
            fx_billboard_draw(ratchet->glow_pos, ratchet->unk_28AC, ratchet->unk_1A2C, 0.08f);
        }
    }
}
/* localdecomp:end func_L01_004E32A8 */

/* localdecomp:start func_L01_004E35D0 */


/* Queues a glow quad (position, color, size, pull towards the camera) for this frame, at most 8,
   and makes sure the hero's draw callback is registered. */
void hero_glow_queue_add(vu0_q *position, s32 color, f32 scale, f32 distance) {
    HeroGlowQueue *queue = &(*(HeroGlowQueue *)&hero);

    if (queue->count < 8) {
        queue->q[queue->count] = *position;
        queue->i[queue->count] = color;
        queue->a[queue->count] = scale;
        queue->b[queue->count] = distance;
        hero_queue_glow_draw();
        queue->count++;
    }
}
/* localdecomp:end func_L01_004E35D0 */

/* localdecomp:start func_L01_004E3650 */
#include "vu0.h"
typedef struct {
    u8 pad0[0x1200];
    u8 *attachment;
    u8 pad1204[0x1220 - 0x1204];
    s32 hand_timer;
    u8 pad1224[4];
    s32 weapon;
    f32 phase;
    u8 pad1230[0x25C4 - 0x1230];
    s32 state;
    u8 pad25C8[0x25E9 - 0x25C8];
    u8 firing;
} HeroHandGlow;
extern f32 angle_add(f32, f32);
extern s32 colour_lerp(s32, s32, f32);
extern u8 *particle_spawn_on_moby(void *, void *, s32, f32, s32, s32, f32, s32, s32, s32, f32, s32, s32);

/* inlined vector zero: the pointer parameter is the &v pseudo retail keeps in $s0 */
static __inline__ void vzero_004E3650(vu0_q *p) {
    qzero(p);
}

/* Once the hand item has been held for 19 frames, animates its glow color with a per-item pulse
   and for some items spawns glow particles on it; the choice depends on the item and its weapon
   level. The particles fade in with the frames held. */
void hero_hand_item_glow(void) {
    HandItemMoby *item_moby;
    s32 fade_mask;
    s32 visible;
    f32 *phase;
    union { vu0_q q; f32 f[4]; } offset;

    item_moby = (HandItemMoby *)(*(HeroHandGlow *)&(*(struct Hero *)&hero)).attachment;
    if (item_moby == 0) return;
    if (hero.state == 0x65) return;
    visible = !(item_moby->flags & 1);
    if (!visible) return;
    if ((*(HeroHandGlow *)&(*(struct Hero *)&hero)).hand_timer < 19) return;
    fade_mask = (*(HeroHandGlow *)&(*(struct Hero *)&hero)).hand_timer - 12;
    if (fade_mask > 64) fade_mask = 64;
    if (fade_mask < 0) fade_mask = 0;
    fade_mask = (fade_mask << 24) | 0xFFFFFF;
    phase = &hero.item_slots[0].glow_phase;
    switch ((*(HeroHandGlow *)&(*(struct Hero *)&hero)).weapon) {
    case 17:
        if (((struct WeaponRow *)weapon_table_l01)[item_weapon_rows[17]].level >= 4) {
            *phase = angle_add(*phase, 0.0488692224f);
            item_moby->color = colour_lerp(0xFFFF6060, 0xFF804020, fast_sin(*phase) * 0.5f + 0.5f);
            offset.q = 0;
            offset.f[0] = -0.07f;
            offset.f[1] = -0.67f;
            particle_spawn_on_moby(&offset, item_moby, item_moby->color & 0x30FFFFFF, 0.55f * 210000.0f, -1, 1, 0.15f, 2, 0, -1, 1.0f, 0, 0);
        } else {
            offset.q = 0;
            offset.f[0] = 0.06f;
            offset.f[1] = -0.509f;
            if (hero.firing) {
                s32 max_mask;
                *phase = angle_add(*phase, 0.129154369f);
                item_moby->color = colour_lerp(0xFF00FFFF, 0xFF104080, fast_sin(*phase) * 0.5f + 0.5f);
                max_mask = 0x28FFFFFF;
                if (fade_mask < max_mask) max_mask = fade_mask;
                particle_spawn_on_moby(&offset, item_moby, item_moby->color & max_mask, 0.275f * 210000.0f, -1, 1, 0.1f, 2, 0, -1, 1.0f, 0, 0);
            } else {
                s32 max_mask;
                *phase = angle_add(*phase, 0.069813177f);
                item_moby->color = colour_lerp(0xFF00FFFF, 0xFF104080, fast_sin(*phase) * 0.5f + 0.5f);
                max_mask = 0x30FFFFFF;
                if (fade_mask < max_mask) max_mask = fade_mask;
                particle_spawn_on_moby(&offset, item_moby, item_moby->color & max_mask, 0.35f * 210000.0f, -1, 1, 0.1f, 2, 0, -1, 1.0f, 0, 0);
            }
        }
        break;
    case 16:
        if (((struct WeaponRow *)weapon_table_l01)[item_weapon_rows[16]].level != 0) {
            *phase = angle_add(*phase, 0.0488692224f);
            item_moby->color = colour_lerp(0xFF202020, 0xFFEFEFEF, fast_sin(*phase) * 0.5f + 0.5f);
        } else {
            *phase = angle_add(*phase, 0.069813177f);
            item_moby->color = colour_lerp(0xFF202020, 0xFFEFEFEF, fast_sin(*phase) * 0.5f + 0.5f);
        }
        break;
    case 21:
        if (((struct WeaponRow *)weapon_table_l01)[item_weapon_rows[21]].level != 0) {
            *phase = angle_add(*phase, 0.0488692224f);
            item_moby->color = colour_lerp(0xFF505050, 0xFFEFEFEF, fast_sin(*phase) * 0.5f + 0.5f);
        } else {
            *phase = angle_add(*phase, 0.059341196f);
            item_moby->color = colour_lerp(0xFF505050, 0xFFEFEFEF, fast_sin(*phase) * 0.5f + 0.5f);
        }
        break;
    case 95:
        if (((struct WeaponRow *)weapon_table_l01)[item_weapon_rows[95]].level >= 4) {
            *phase = angle_add(*phase, 0.0558505394f);
            item_moby->color = colour_lerp(0xFF4F4F4F, 0xFFBFBFBF, fast_sin(*phase) * 0.5f + 0.5f);
            offset.q = 0;
            offset.f[1] = -0.5f;
            particle_spawn_on_moby(&offset, item_moby, item_moby->color & 0x1EFF0040, 0.7f * 210000.0f, -1, 1, 0.15f, 2, 0, -1, 1.0f, 0, 0);
        } else {
            *phase = angle_add(*phase, 0.0488692224f);
            item_moby->color = colour_lerp(0xFF2F2F2F, 0xFFAFAFAF, fast_sin(*phase) * 0.5f + 0.5f);
        }
        break;
    case 47:
        if (((struct WeaponRow *)weapon_table_l01)[item_weapon_rows[47]].level >= 4) {
            *phase = angle_add(*phase, 0.0453785658f);
            item_moby->color = colour_lerp(0xFF0028C8, 0xFF10B4B4, fast_sin(*phase) * 0.5f + 0.5f);
            offset.q = 0;
            offset.f[1] = -0.5f;
            particle_spawn_on_moby(&offset, item_moby, item_moby->color & 0x1AFFFFFF, 0.75f * 210000.0f, -1, 1, 0.15f, 2, 0, -1, 1.0f, 0, 0);
        } else {
            *phase = angle_add(*phase, 0.0663225204f);
            item_moby->color = colour_lerp(0xFF0028C8, 0xFF10B4B4, fast_sin(*phase) * 0.5f + 0.5f);
            offset.q = 0;
            offset.f[0] = 0.15f;
            offset.f[1] = -0.2f;
            particle_spawn_on_moby(&offset, item_moby, item_moby->color & 0x1AFFFFFF, 0.5f * 210000.0f, -1, 1, 0.15f, 2, 0, -1, 1.0f, 0, 0);
        }
        break;
    case 55:
        *phase = angle_add(*phase, 0.0558505394f);
        item_moby->color = colour_lerp(0xFF2F4F2F, 0xFF8FBF8F, fast_sin(*phase) * 0.5f + 0.5f);
        break;
    case 119:
        *phase = angle_add(*phase, 0.0488692224f);
        item_moby->color = colour_lerp(0xFF2F2F2F, 0xFFAFAFAF, fast_sin(*phase) * 0.5f + 0.5f);
        break;
    case 135:
        *phase = angle_add(*phase, 0.0488692224f);
        item_moby->color = colour_lerp(0xFF2F2F2F, 0xFFAFAFAF, fast_sin(*phase) * 0.5f + 0.5f);
        break;
    case 63:
        *phase = angle_add(*phase, 0.0488692224f);
        item_moby->color = colour_lerp(0xFF2F2F2F, 0xFFAFAFAF, fast_sin(*phase) * 0.5f + 0.5f);
        break;
    case 151:
        *phase = angle_add(*phase, 0.0488692224f);
        item_moby->color = colour_lerp(0xFF2F2F2F, 0xFFAFAFAF, fast_sin(*phase) * 0.5f + 0.5f);
        break;
    case 79:
        *phase = angle_add(*phase, 0.0488692224f);
        item_moby->color = colour_lerp(0xFF2F2F2F, 0xFFAFAFAF, fast_sin(*phase) * 0.5f + 0.5f);
        break;
    case 71:
        *phase = angle_add(*phase, 0.0488692224f);
        item_moby->color = colour_lerp(0xFF2F2F2F, 0xFFAFAFAF, fast_sin(*phase) * 0.5f + 0.5f);
        break;
    case 103:
        *phase = angle_add(*phase, 0.0488692224f);
        item_moby->color = colour_lerp(0xFF2F2F2F, 0xFFAFAFAF, fast_sin(*phase) * 0.5f + 0.5f);
        break;
    case 143:
        *phase = angle_add(*phase, 0.0488692224f);
        item_moby->color = colour_lerp(0xFF2F2F2F, 0xFFAFAFAF, fast_sin(*phase) * 0.5f + 0.5f);
        break;
    case 39:
        *phase = angle_add(*phase, 0.0558505394f);
        item_moby->color = colour_lerp(0xFF3F3F3F, -1, fast_sin(*phase) * 0.5f + 0.5f);
        vzero_004E3650(&offset.q);
        offset.f[0] = 0.31f;
        offset.f[1] = 0.12f;
        particle_spawn_on_moby(&offset, item_moby, 0x3F804020, 0.275f * 210000.0f, -1, 1, 0.2f, 2, 0, -1, 1.0f, 0, 0);
        if (((struct WeaponRow *)weapon_table_l01)[item_weapon_rows[39]].level != 0) {
            if (((struct WeaponRow *)weapon_table_l01)[item_weapon_rows[39]].level < 4) {
                vzero_004E3650(&offset.q);
                offset.f[0] = 0.27f;
                offset.f[1] = -1.1f;
                offset.f[2] = 0.2f;
                particle_spawn_on_moby(&offset, item_moby, 0x2F806020, 0.2f * 210000.0f, -1, 1, 0.2f, 2, 0, -1, 1.0f, 0, 0);
                offset.f[2] = -0.15f;
                particle_spawn_on_moby(&offset, item_moby, 0x2F806020, 0.2f * 210000.0f, -1, 1, 0.2f, 2, 0, -1, 1.0f, 0, 0);
            }
        }
        if (((struct WeaponRow *)weapon_table_l01)[item_weapon_rows[39]].level >= 2) {
            if (((struct WeaponRow *)weapon_table_l01)[item_weapon_rows[39]].level < 4) {
                vzero_004E3650(&offset.q);
                offset.f[0] = 0.5f;
                offset.f[1] = -0.4f;
                particle_spawn_on_moby(&offset, item_moby, 0x3F804020, 0.2f * 210000.0f, -1, 1, 0.2f, 2, 0, -1, 1.0f, 0, 0);
            }
        }
        if (((struct WeaponRow *)weapon_table_l01)[item_weapon_rows[39]].level >= 4) {
            offset.f[0] = 0.27f;
            offset.f[1] = -1.08f;
            offset.f[2] = 0.2f;
            particle_spawn_on_moby(&offset, item_moby, 0x3F806020, 0.2f * 210000.0f, -1, 1, 0.2f, 2, 0, -1, 1.0f, 0, 0);
            offset.f[2] = -0.15f;
            particle_spawn_on_moby(&offset, item_moby, 0x3F806020, 0.2f * 210000.0f, -1, 1, 0.2f, 2, 0, -1, 1.0f, 0, 0);
        }
        break;
    case 18:
        *phase = angle_add(*phase, 0.0558505394f);
        item_moby->color = colour_lerp(0xFF4F4F4F, 0xFFBFBFBF, fast_sin(*phase) * 0.5f + 0.5f);
        vzero_004E3650(&offset.q);
        offset.f[0] = -0.23f;
        offset.f[1] = -0.52f;
        particle_spawn_on_moby(&offset, item_moby, item_moby->color & 0x1E40FF40, 0.3f * 210000.0f, -1, 1, 0.2f, 2, 0, -1, 1.0f, 0, 0);
        offset.f[0] = 0.23f;
        offset.f[1] = -0.3f;
        offset.f[2] = 0.17f;
        particle_spawn_on_moby(&offset, item_moby, item_moby->color & 0x1E40FF40, 0.1f * 210000.0f, -1, 1, 0.1f, 2, 0, -1, 1.0f, 0, 0);
        offset.f[2] = -offset.f[2];
        particle_spawn_on_moby(&offset, item_moby, item_moby->color & 0x1E40FF40, 0.1f * 210000.0f, -1, 1, 0.1f, 2, 0, -1, 1.0f, 0, 0);
        break;
    case 35:
        *phase = angle_add(*phase, 0.0558505394f);
        item_moby->color = colour_lerp(0xFF4F4F4F, 0xFFBFBFBF, fast_sin(*phase) * 0.5f + 0.5f);
        offset.f[0] = 0.42f;
        offset.f[1] = -0.24f;
        offset.f[2] = -0.05f;
        particle_spawn_on_moby(&offset, item_moby, item_moby->color & 0x4F0000FF, 0.075f * 210000.0f, -1, 1, 0.2f, 2, 0, -1, 1.0f, 0, 0);
        break;
    case 31:
        *phase = angle_add(*phase, 0.0558505394f);
        item_moby->color = colour_lerp(0x4F4F4F4F, 0xFFBFBFBF, fast_sin(*phase) * 0.5f + 0.5f);
        break;
    }
}
/* localdecomp:end func_L01_004E3650 */

/* localdecomp:start func_L01_004E45C8 */


extern void hero_surface_bob(void);
extern void hero_surface_wobble(void);
extern void copy_memory_aligned(void *, void *, s32);
extern void moby_update_bounds(void *);
extern void hero_raise_along_up(vu0_q *, vu0_q *, f32);
extern void moby_set_coll_entry(void *, s32, vu0_q *, f32, f32);
extern s32 hero_hand_blocks_firing(void);

/*
 * Places the hero's body moby on the hero: position, rotation, surface bob and wobble, matrix and
 * bounds. Unless the timer runs, it also fits the moby's two collision shapes between the hero's
 * bottom and top, the second raised by the radius plus a margin (the first is used instead in
 * swimming states).
 */
void hero_body_moby_sync(void) {
    vu0_q point;
    struct Moby *moby;
    f32 height;
    f32 lift;

    hero.body_moby->hit = 255;
    hero.body_moby->position = hero.pos;
    hero_surface_bob();
    hero.body_moby->rotation = hero.rot;
    hero_surface_wobble();
    copy_memory_aligned(hero.body_moby->matrix, &(*(struct Hero *)&hero), 48);
    moby_update_bounds((u8 *)hero.body_moby);
    moby = (u8 *)hero.body_moby;
    if ((u8 *)moby->pclass != 0 && moby->pclass->metal_count != 0) {
        moby->metal_dist = 16;
    } else {
        hero.body_moby->metal_dist = 16;
    }
    if (hero.no_cap_timer != 0) {
        return;
    }
    if (hero.body_moby->collision == 0) {
        return;
    }
    point = *(vu0_q *)&hero.pos;
    hero_raise_along_up(&point, &point, hero.capsule_bottom);
    height = hero.capsule_top - hero.capsule_bottom;
    if (height < 0.05f) {
        height = 0.05f;
    }
    moby_set_coll_entry((u8 *)hero.body_moby, 0, &point, hero.radius, height);
    lift = hero.radius + 0.05f;
    if (hero.state_type == 4) {
        lift += 0.15f;
    }
    if (hero_hand_blocks_firing() != 0) {
        lift = hero.capsule_bottom;
    }
    point = *(vu0_q *)&hero.pos;
    hero_raise_along_up(&point, &point, lift);
    height = hero.capsule_top - lift;
    if (height < 0.05f) {
        height = 0.05f;
    }
    moby_set_coll_entry((u8 *)hero.body_moby, 1, &point, hero.radius, height);
}
/* localdecomp:end func_L01_004E45C8 */

/* localdecomp:start func_L01_004E4770 */
extern void set_hero_moby_flag_bit0(void);
extern void clear_hero_moby_flag_bit0(void);
/* The same as `hero_body_moby_sync` for the other body kinds: first sets or clears a flag bit on the
   body moby according to +0x25E5, then copies position, rotation and matrix and places its two
   collision shapes (state 163 moves the first one up as well). */
void hero_alt_body_moby_sync(void) {
    HeroBodySync *ratchet;
    vu0_q point;
    f32 lift;

    if (hero.look_cam_ready != 0) {
        set_hero_moby_flag_bit0();
    } else {
        clear_hero_moby_flag_bit0();
    }
    ratchet = &(*(HeroBodySync *)&hero);
    ratchet->body_moby->unk_A8 = 255;
    ratchet->body_moby->point = ratchet->point;
    ratchet->body_moby->rot = ratchet->rot;
    copy_memory_aligned(ratchet->body_moby->unk_C0, ratchet, 48);
    ((void (*)(HeroBodyMoby *))moby_update_bounds)(ratchet->body_moby);
    if (ratchet->no_cap_timer != 0) {
        return;
    }
    if (ratchet->body_moby->unk_98 == 0) {
        return;
    }
    point = ratchet->point;
    hero_raise_along_up(&point, &point, ratchet->capsule_bottom);
    ((void (*)(HeroBodyMoby *, s32, vu0_q *, f32, f32))moby_set_coll_entry)(ratchet->body_moby, 0, &point, ratchet->radius, ratchet->capsule_top - ratchet->capsule_bottom);
    lift = ratchet->radius + 0.05f;
    point = ratchet->point;
    hero_raise_along_up(&point, &point, lift);
    ((void (*)(HeroBodyMoby *, s32, vu0_q *, f32, f32))moby_set_coll_entry)(ratchet->body_moby, 1, &point, ratchet->radius, ratchet->capsule_top - lift);
    if (ratchet->state == 163) {
        ((void (*)(HeroBodyMoby *, s32, vu0_q *, f32, f32))moby_set_coll_entry)(ratchet->body_moby, 0, &point, ratchet->radius, ratchet->capsule_top - lift);
    }
}
/* localdecomp:end func_L01_004E4770 */

/* localdecomp:start func_L01_004E48C8 */
#include "vu0.h"



typedef struct {
    u8 pad0[0x80];
    vu0_v4 pos;
    u8 pad90[0x238];
    f32 unk_2C8;
    u8 pad2CC[0x6C];
    f32 ground_height;
    u8 pad33C[0x14];
    f32 water_height;
    f32 quicksand_height;
    u8 pad358[0x16];
    s16 air_frames;
    u8 pad370[0xB20];
    f32 light_pitch;
    f32 shadow_z;
    f32 shadow_range;
    u8 padE9C[0x1724];
    struct Moby *body_moby;
    s32 state;
    u8 pad25C8[4];
    s32 state_type;
} HeroShadow;


extern s32 level_custom_gravity;
extern struct CollResult coll_result;
extern vu0_q hero_shadow_light_dir;
extern f32 hero_shadow_probe_heights[] __attribute__((section(".sdata")));
extern f32 hero_shadow_probe_angles[] __attribute__((section(".sdata")));
__asm__(".extern D_L01_001DBFC8, 4");
__asm__(".extern D_L01_001DBFD8, 4");

extern int coll_line(char *, char *, int, int, int);
extern f32 vec3_dot(void *, void *);
extern f32 fast_cos(f32);
extern f32 fast_atan2(f32, f32);
extern f32 angle_sub(f32, f32);
extern void get_moby_light_direction(void *, void *);

/*
 * Updates the body moby's shadow. With level gravity that can turn, or a tilted up axis, it probes
 * straight along the up axis; otherwise it casts four probes along the light direction and eases
 * the shadow's center height and half-range towards the ground found. Clears the shadow flag in a
 * few states.
 */
void hero_shadow_update(void) {
    extern void vec_scale(void *, void *, f32);
    vu0_v4 light_dir, from, to;
    f32 target_pitch, pitch_step, f0, f1, f2, half_range, centre_z, bottom_z;
    f32 f20, f21, ground_z, lowest_z, highest_z, light_yaw;
#ifdef VERSION_KR
    f32 yaw_cos, yaw_sin;
#endif
    s32 i, overhead;

    if (hero.state_type == 0x12 || hero.state == 0x7F || hero.state == 0x31) {
        if (hero.state_type == 0x12) {
            (*(HeroShadow *)&(*(struct Hero *)&hero)).light_pitch = 1.56f;
        }
        hero.body_moby->mode_flags &= ~0x400;
        return;
    }

    hero.body_moby->mode_flags |= 0x400;
    if (level_custom_gravity != 0 || (hero.body_moby->matrix[2].z < 0.99f && hero.state_type != 0x11)) {
        hero.body_moby->shadow_dir = 0xFF;
        vec_scale(&light_dir, &hero.body_moby->bsphere, 0.0009765625f);
        vec_scale(&from, &hero.body_moby->matrix[2], -16.0f);
        vec_add_ab(&from, &light_dir, &from);
        if (coll_line((char *)&light_dir, (char *)&from, 0x22, 0, 0)) {
            vec_sub_ba(&to, &coll_result.pos, &hero.body_moby->position);
            hero.body_moby->ground_offset = vec3_dot(&to, &hero.body_moby->matrix[2]);
            hero.body_moby->shadow_depth = hero.body_moby->bsphere.w * 0.000244140625f;
        } else {
            hero.body_moby->ground_offset = 0.0f;
            hero.body_moby->shadow_depth = 0.0f;
        }
        (*(HeroShadow *)&(*(struct Hero *)&hero)).light_pitch = 1.56f;
        (*(HeroShadow *)&(*(struct Hero *)&hero)).shadow_z = hero.pos.z;
        (*(HeroShadow *)&(*(struct Hero *)&hero)).shadow_range = 0.12f;
        return;
    }

    hero.body_moby->shadow_dir = 1;
    target_pitch = 1.15f;
    if (hero.air_frames != 0 || hero.state_type == 4) {
        target_pitch = 1.56f;
    }
    pitch_step = angle_sub(target_pitch, (*(HeroShadow *)&(*(struct Hero *)&hero)).light_pitch);
    if (pitch_step > 0.052f) {
        pitch_step = 0.052f;
    } else if (pitch_step < -0.052f) {
        pitch_step = -0.052f;
    }
    (*(HeroShadow *)&(*(struct Hero *)&hero)).light_pitch = angle_add((*(HeroShadow *)&(*(struct Hero *)&hero)).light_pitch, pitch_step);
    get_moby_light_direction((struct Moby *)hero.body_moby, &light_dir);
    light_yaw = fast_atan2(light_dir.x, light_dir.y);
#ifdef VERSION_KR
    yaw_cos = fast_cos(light_yaw);
    yaw_sin = fast_sin(light_yaw);
    f0 = fast_cos((*(HeroShadow *)&(*(struct Hero *)&hero)).light_pitch);
    yaw_cos *= f0;
    yaw_sin *= f0;
    light_dir.y = yaw_sin;
    light_dir.x = yaw_cos;
#else
    f21 = fast_cos(light_yaw);
    f20 = fast_sin(light_yaw);
    f0 = fast_cos((*(HeroShadow *)&(*(struct Hero *)&hero)).light_pitch);
    f21 *= f0;
    f20 *= f0;
    light_dir.y = f20;
    light_dir.x = f21;
#endif
    light_dir.z = -fast_sin((*(HeroShadow *)&(*(struct Hero *)&hero)).light_pitch);
    *(vu0_v4 *)&hero_shadow_light_dir = light_dir;
    ground_z = hero.ground_z;
    if (ground_z < 1.0f) {
        if (hero.water_height >= 1.0f) {
            ground_z = hero.water_height;
        } else if (hero.quicksand_height > 1.0f) {
            ground_z = hero.quicksand_height;
        } else {
            hero.body_moby->ground_offset = 0.0f;
            hero.body_moby->shadow_depth = 0.0f;
            (*(HeroShadow *)&(*(struct Hero *)&hero)).shadow_range = 0.0f;
            (*(HeroShadow *)&(*(struct Hero *)&hero)).shadow_z = hero.pos.z;
            return;
        }
    }

    overhead = 0;
    if (fabs_asm((*(HeroShadow *)&(*(struct Hero *)&hero)).light_pitch - 1.56f) < 0.1f) {
        overhead = 1;
    }
    if (!overhead) {
        highest_z = ground_z;
        lowest_z = ground_z;
        for (i = 0; i < 4; i++) {
            f21 = hero.body_moby->bsphere.w;
            from = *(vu0_v4 *)&hero.pos;
            f21 *= 0.0009765625f;
            from.z += f21;
            f20 = angle_add(light_yaw, hero_shadow_probe_angles[i]);
            from.x += fast_cos(f20) * 0.35f * f21;
            from.y += fast_sin(f20) * 0.35f * f21;
            from.z += hero_shadow_probe_heights[i] * f21;
            vec_set_length(&to, &light_dir, (from.z - ground_z + 0.4f) / -light_dir.z);
            vec_add_ab(&to, &from, &to);
            if (coll_line((char *)&from, (char *)&to, 0x22, 0, 0)) {
                f0 = coll_result.pos.z;
                lowest_z = fmin_asm(lowest_z, f0);
                highest_z = fmax_asm(highest_z, f0);
            }
        }
        half_range = (highest_z - lowest_z) * 0.5f + 0.12f;
        centre_z = (lowest_z + highest_z) * 0.5f;
    } else {
        f2 = 1.0f - hero.ground_normal.z * hero.ground_normal.z;
        if (f2 > 1.0f) {
            f2 = 1.0f;
        } else if (f2 < 0.0f) {
            f2 = 0.0f;
        }
        centre_z = ground_z;
        half_range = f2 * 0.6f + 0.2f;
    }

    bottom_z = centre_z - half_range;
    (*(HeroShadow *)&(*(struct Hero *)&hero)).shadow_z += (centre_z - (*(HeroShadow *)&(*(struct Hero *)&hero)).shadow_z) * 0.125f;
    (*(HeroShadow *)&(*(struct Hero *)&hero)).shadow_range += (half_range - (*(HeroShadow *)&(*(struct Hero *)&hero)).shadow_range) * 0.125f;
    f2 = (*(HeroShadow *)&(*(struct Hero *)&hero)).shadow_z - (*(HeroShadow *)&(*(struct Hero *)&hero)).shadow_range;
    if (bottom_z < f2) {
        f2 = bottom_z;
    }
    f1 = (*(HeroShadow *)&(*(struct Hero *)&hero)).shadow_z + (*(HeroShadow *)&(*(struct Hero *)&hero)).shadow_range;
    if (f1 < centre_z + half_range) {
        f1 = centre_z + half_range;
    }
    hero.body_moby->ground_offset = (f1 + f2) * 0.5f - hero.body_moby->position.z;
    hero.body_moby->shadow_depth = (f1 - f2) * 0.5f;
    if (hero.body_moby->shadow_depth > 1.0f) {
        hero.body_moby->shadow_depth = 1.0f;
    }
}
/* localdecomp:end func_L01_004E48C8 */

/* localdecomp:start func_L01_004E4F30 */


/* Eases a two-axis stick value towards the negated left stick by at most step a frame, keeps it
   within -1 to 1 and writes it to out_axes. */
void hero_stick_ease(f32 *out_axes, f32 *state, f32 step) {
    f32 target[2];

    target[0] = -hero.stick_x;
    target[1] = -hero.stick_y;
    approach_float(&state[2], target[0], step);
    if (state[2] > 1.0f) {
        state[2] = 1.0f;
    }
    if (state[2] < -1.0f) {
        state[2] = -1.0f;
    }
    out_axes[0] = state[2];
    approach_float(&state[1], target[1], step);
    if (state[1] > 1.0f) {
        state[1] = 1.0f;
    }
    if (state[1] < -1.0f) {
        state[1] = -1.0f;
    }
    out_axes[1] = state[1];
}
/* localdecomp:end func_L01_004E4F30 */

/* localdecomp:start func_L01_004E5030 */
typedef struct {
    u8 pad0[0x10];
    u8 frames;
} MobyAnimSeq;
typedef struct {
    u8 pad0[0x48];
    MobyAnimSeq *seqs[1];
} MobyAnimClass;

/*
 * The animation rate that reaches `frame` in `ticks`: factor x frames left / (ticks x the
 * keyframe's rate), a frame passed counting round the sequence's end; with a step other than -1
 * the rate approaches it by that much a tick.
 */
void hero_anim_rate_to_frame(f32 frame, f32 ticks, f32 factor, f32 step) {
    f32 now = hero.anim_frame;
    f32 left;
    f32 key_rate;
    f32 rate;
    if (now < frame) {
        left = frame - now;
    } else {
        /* a frame passed: round the sequence's end, its keyframes in frames */
        f32 scale = 2.0f;
        if (hero.anim_changing == 0) {
            scale = 0.5f / hero.anim_key_rate;
        }
        left = frame + (scale * ((MobyAnimClass *)hero.body_moby->pclass)->seqs[hero.body_moby->cur_seq]->frames - now);
    }
    if (ticks > 0.0f) {
        key_rate = hero.anim_key_rate;
        if (hero.anim_changing != 0) {
            key_rate = *(f32 *)hero.body_moby->cur_keyframe;
        }
        rate = (factor * left) / (ticks * key_rate);
        if (step == -1.0f) {
            hero.anim_rate = rate;
        } else {
            approach_float(&hero.anim_rate, rate, step);
        }
    }
}
/* localdecomp:end func_L01_004E5030 */

/* localdecomp:start func_L01_004E5130 */
#include "vu0.h"
/*
 * Frac(frame) x table[frame] + (step - frac(frame)) x table[frame - 1], from the hero's animation
 * frame and last tick's step; frame - 1 wraps to the table's end, or is the last entry while
 * anim_flags has 2.
 */
f32 anim_table_over_step(f32 *table, s32 length) {
    struct Hero *ratchet = (struct Hero *)&hero;
    f32 frame = ratchet->anim_frame;
    f32 frac = frame - cvtsw_asm(cvtws_asm(frame));
    s32 key = (s32)frame;
    s32 last = length - 1;
    s32 prev = (key + last) % length;
    if (ratchet->anim_flags & 2) {
        prev = last;
    }
    return frac * table[key] + (ratchet->anim_step - frac) * table[prev];
}
/* localdecomp:end func_L01_004E5130 */

/* localdecomp:start func_L01_004E51A0 */
#include "vu0.h"
extern struct HeroRotation hero_rotation;
/* NOTE: file prototype at L01_004E2988.c:669 is void(void *); needs (void *, f32, f32, f32) */
void hero_rotate_about_point(void *pivot, f32 roll, f32 pitch, f32 yaw) {
    extern void matrix_from_angles(void *, void *);
    extern void vec4_transform(void *, void *, void *);
    extern void mat4_multiply(void *, void *, void *);
    extern void matrix_to_angles(void *, void *);
    struct HeroRotation local_pivot;
    struct HeroRotation pivot_before, pivot_after, shift;
    struct HeroRotation a[4], turn[4], angles;
    struct HeroRotation *matrix = a;
    *(vu0_q *)&local_pivot = *(vu0_q *)pivot;
    matrix_from_angles(matrix, &hero_rotation);
    vec4_transform(&pivot_before, &local_pivot, matrix);
    angles.unk_00=roll; angles.pitch=pitch; angles.unk_08=yaw;
    matrix_from_angles(turn, &angles);
    mat4_multiply(matrix, matrix, turn);
    vec4_transform(&pivot_after, &local_pivot, matrix);
    vec_sub_ab(&shift, &pivot_before, &pivot_after);
    vec_add_ab((u8 *)&hero_rotation - 16, (u8 *)&hero_rotation - 16, &shift);
    matrix_to_angles(matrix, &hero_rotation);
}
/* localdecomp:end func_L01_004E51A0 */

/* localdecomp:start func_L01_004E5290 */
#include "vu0.h"
extern u8 hero_body_kind[];
extern void hero_rotate_about_point_004E5290(void *);

/* Turns the hero about a point above his position (0.6 u, or 0.35 u as body kind 1), using the
   angles the caller left in the float registers. */
void hero_rotate_about_centre(void) {
    vu0_v4 pivot;
    f32 pivot_height = 0.6f;
    qzero(&pivot);
    if (hero_body_kind[0] == 1) {
        pivot_height = 0.35f;
    }
    pivot.z = pivot_height;
    hero_rotate_about_point_004E5290(&pivot);
}
/* localdecomp:end func_L01_004E5290 */

/* localdecomp:start func_L01_004E52E0 */
/* Ps2EeAs reaches the joint numbers through $gp only if it knows before the use that the
   symbol is small data (retail's own file defined it there); gcc gives no size for it. */
__asm__(".extern D_L01_001DBFE8, 0");
typedef struct {
    s32 count;
    u8 *joints[1];
} MobyJointList;
typedef struct {
    u8 pad0[8];
    u8 joint_count;
    u8 pad9[0x1C - 9];
    MobyJointList *joint_list;
} JointedMobyClass;
typedef struct {
    vu0_q rows[4];
} JointMatrix;
extern s32 hero_attach_matrix_ids[9] __attribute__((section(".sdata")));
extern s32 hero_attach_joint_ids[] __attribute__((section(".sdata")));
extern JointMatrix D_L01_00251420[];
extern vu0_q D_L01_002F4820[];
extern AnimJointPose anim_pose_rotations[];
extern JointMatrix hero_attach_mats[];
extern void vec4_set_ones(void *mtx);
extern void anim_moby_joints_to_scratch(struct Moby *moby);
extern void anim_joint_poses_pack(void *anim, void *out, s32 joint_count);
extern void anim_joint_poses_to_matrices(s32 joint_count, JointMatrix *world, f32 scale);
extern void vec_set_length(void *dst, void *src, f32 scale);
extern void mat4_from_mat3(void *dst, void *src);

/*
 * Poses the hero (his moby, or `moby`) into the scratchpad and copies nine of its joint matrices
 * (joints 56, 55, 99, 93, 7, 5, 54, 3, 5, from `hero_attach_joint_ids`) to hero_attach_mats
 * (`hero_attach_mats`), where his item mobys are placed.
 */
void hero_attach_matrices(struct Moby *moby) {
    vu0_q saved[2];
    JointMatrix world;
    s32 i;

    if (moby == 0) {
        moby = (struct Moby *)hero_moby[0];
    }
    /* the joints' matrix numbers, looked up once */
    if (hero_attach_matrix_ids[0] == 0) {
        u8 **joints = (*(JointedMobyClass **)&moby->pclass)->joint_list->joints;
        s32 j;
        for (j = 0; j < 9; j++) {
            u8 *joint = joints[hero_attach_joint_ids[j]];
            hero_attach_matrix_ids[j] = joint[joint[0] + 4];
        }
    }
    if (game_mode_current == 2 || game_mode_current == 6 || game_mode_current == 5) {
        vec4_set_ones(&D_L01_00251420[0]);
        vec4_set_ones(&D_L01_00251420[1]);
    } else {
        vu0_q *first = &D_L01_002F4820[0];
        vu0_q *second = &D_L01_002F4820[11];
        saved[0] = *first;
        saved[1] = *second;
        vec4_set_ones(first);
        vec4_set_ones(second);
    }
    anim_moby_joints_to_scratch(moby);
    /* his joint matrices, into the scratchpad */
    anim_joint_poses_pack(anim_pose_rotations, (void *)0x70000000, (*(JointedMobyClass **)&moby->pclass)->joint_count);
    if (game_mode_current == 2 || game_mode_current == 6 || game_mode_current == 5) {
        vec_set_length(&D_L01_00251420[0], &D_L01_00251420[0], 0.00999999978f);
        vec_set_length(&D_L01_00251420[1], &D_L01_00251420[1], 0.00999999978f);
    } else {
        D_L01_002F4820[0] = saved[0];
        D_L01_002F4820[11] = saved[1];
    }
    /* to the world: his rotation, his position, his scale (1/1024 units) */
    mat4_from_mat3(&world, moby->matrix);
    world.rows[3] = *(vu0_q *)&moby->position;
    anim_joint_poses_to_matrices((*(JointedMobyClass **)&moby->pclass)->joint_count, &world, *(f32 *)&moby->scale * 0.0009765625f);
    for (i = 0; i < 9; i++) {
        copy_qwords((s32)&hero_attach_mats[i], (HeroResetView *)((JointMatrix *)0x70000000 + hero_attach_matrix_ids[i]),
                      0x40);
    }
}
/* localdecomp:end func_L01_004E52E0 */

/* localdecomp:start func_L01_004E5520 */


extern AnimJointPose anim_pose_scales[];
extern AnimJointPose anim_pose_offsets[];
extern u64l pack_vector_s16(u8 *, f32);

/* Builds a one-frame animation pose from the joints named in a negative-terminated list:
   rotations first (with extra_rotations identity entries appended), then scales that are not 1,
   then translations that differ from the class's own, and fills in the header counts and
   offsets. Entry 0 of the list is skipped. */
void build_pose_frame(s32 *joint_list, AnimPoseFrame *frame, struct MobyClass *moby_class, s32 extra_rotations) {
    u64l *dst;
    u64l *q;
    s32 rotation_count, scale_count, offset_count, j, k, rotation_bytes, i, scaled_count;
    u64l offset;

    frame->unk_10 = 0x7FFF000000000000;
    dst = frame->data;
    for (rotation_count = 1; joint_list[rotation_count] >= 0; rotation_count++) {
        *dst++ = anim_pose_rotations[joint_list[rotation_count]].a;
    }
    for (i = 0; i < extra_rotations; i++, rotation_count++) {
        *dst++ = 0x7FFF000000000000;
    }
    scale_count = 0;
    k = 1;
    rotation_bytes = rotation_count * 8;
    for (; joint_list[k] >= 0; k++) {
        u64l scale = anim_pose_scales[joint_list[k]].a;
        if (scale != 0x100010001000) {
            *dst = scale;
            scale_count++;
            ((u16 *)dst)[3] = k | 0x8000;
            dst++;
        }
    }
    scaled_count = rotation_count + scale_count;
    offset_count = 0;
    for (j = 1; joint_list[j] >= 0; j++) {
        offset = anim_pose_offsets[joint_list[j]].a;
        if (offset != (pack_vector_s16((u8 *)moby_class->joint_offsets + j * 16, 1.0f) & 0xFFFFFFFFFFFF)) {
            *dst = offset;
            offset_count++;
            ((u16 *)dst)[3] = j;
            dst++;
        }
    }
    if ((s32)dst & 0xF) {
        *dst++ = 0;
    }
    frame->unk_00 = 0;
    frame->unk_02 = 0;
    frame->unk_04 = 0;
    q = dst - 2;
    frame->unk_06 = ((s32)q - (s32)frame) >> 4;
    frame->rotation_bytes = rotation_bytes;
    frame->scale_count = scale_count;
    frame->unk_0C = scaled_count * 8;
    frame->offset_count = offset_count;
}
/* localdecomp:end func_L01_004E5520 */

/* localdecomp:start func_L01_004E5748 */
/* Counts frames and, when the count passes the threshold, spawns a ripple on the water near the
   hero, then restarts the count at a random value below period. */
void hero_wading_ripples(s32 period, s32 threshold) {
 extern f32 rand_range(f32, f32);
 extern s32 rand_below(s32);
 extern void particle_spawn_ripple(f32 *, f32 *, s32, f32, f32);
 f32 position[4];
 f32 size;

 struct Hero *ratchet = (struct Hero *)&hero;
 ratchet->puff_count++;
 if (threshold < ratchet->puff_count) {
  f32 low = -0.05f;
  f32 high = 0.05f;
  position[0] = ratchet->pos.x + rand_range(low, high);
  position[1] = ratchet->pos.y + rand_range(low, high);
  position[2] = ratchet->water_height;
  size = rand_range(0.4f, 0.6f);
  particle_spawn_ripple(position, &ratchet->water_height, -1, size, 5250.0f);
  ratchet->puff_count = rand_below(period);
 }
}
/* localdecomp:end func_L01_004E5748 */

/* localdecomp:start func_L01_004E5840 */
extern f32 rand_range(f32, f32);
extern s32 rand_below(s32);
extern void particle_spawn_spinning_puff(f32 *, f32 *, f32 *, f32, f32);

/* Every time the frame count passes the threshold, spawns a particle on each side of the hero at
   the water surface, 45 degrees off his facing, drifting outward and back: probably a swimming
   wake. */
void hero_water_wake(char *period, int threshold)
{
    f32 velocity[4] __attribute__((aligned(16)));
    f32 position[4] __attribute__((aligned(16)));
    f32 side_angle;
    f32 size;
    f32 spin;
    int ticks;
    int i;

    ticks = (*(HeroWake *)&(*(struct Hero *)&hero)).counter + 1;
    (*(HeroWake *)&(*(struct Hero *)&hero)).counter = ticks;
    if (threshold < (s16)ticks) {
        for (i = 0; i < 2; i++) {
            if (i == 0)
                side_angle = angle_add(hero.rot.z, 0.785398006f);
            else
                side_angle = angle_sub(hero.rot.z, 0.785398006f);
            velocity[0] = fast_cos(side_angle) * 0.0120000007f;
            velocity[1] = fast_sin(side_angle) * 0.0120000007f;
            position[0] = hero.pos.x + velocity[0] * 18.0f;
            position[1] = hero.pos.y + velocity[1] * 18.0f;
            position[2] = hero.water_height;
            velocity[2] = 0.0f;
            velocity[0] = velocity[0] - fast_cos(hero.rot.z) * 0.0300000012f;
            velocity[1] = velocity[1] - fast_sin(hero.rot.z) * 0.0300000012f;
            size = rand_range(0.4f, 0.5f);
            spin = i == 0 ? 2.0f : -2.0f;
            particle_spawn_spinning_puff(position, velocity, &hero.water_height, size, spin);
            (*(HeroWake *)&(*(struct Hero *)&hero)).counter = period == 0 ? 0 : rand_below((int)period);
        }
    }
}
/* localdecomp:end func_L01_004E5840 */

/* localdecomp:start func_L01_004E5A20 */
extern struct Hero hero_004E5A20;
extern f32 rand_angle(void);
extern void particle_spawn_falling(f32 *, f32 *, s32, s32);

/* When the frame count passes the threshold, throws one falling drop up from just ahead of the
   hero with part of his velocity, then restarts the count at a random value below period. The
   drop's mode depends on whether the water is shallower than 0.25 u. */
void hero_water_drops(int period, int threshold)
{
    HeroWaterDrops *ratchet = &hero_004E5A20;
    f32 position[4];
    f32 velocity[4];
    f32 angle;
    f32 spread_speed;
    int lifetime;
    ratchet->counter++;
    if (threshold < ratchet->counter) {
        position[0] = ratchet->x + rand_range(-0.15f, 0.15f) + ratchet->vx * 8.0f;
        position[1] = ratchet->y + rand_range(-0.15f, 0.15f) + ratchet->vy * 8.0f;
        position[2] = ratchet->z + 0.1f;
        angle = rand_angle();
        spread_speed = rand_range(0.0f, 0.0600000024f);
        velocity[0] = fast_cos(angle) * spread_speed + ratchet->vx * 0.75f;
        velocity[1] = fast_sin(angle) * spread_speed + ratchet->vy * 0.75f;
        velocity[2] = rand_range(0.0600000024f,0.1300000101f);
        lifetime = rand_int(90, 120);
        if (ratchet->water_depth < 0.25f)
            particle_spawn_falling(position, velocity, 3, lifetime);
        else
            particle_spawn_falling(position, velocity, 1, lifetime);
        hero_004E5A20.spray_count = rand_below(period);
    }
}
/* localdecomp:end func_L01_004E5A20 */

/* localdecomp:start func_L01_004E5C08 */
/* Spawns count particles at the hero with a share of his velocity plus jitter: around his
   position (source 0), or alternately at two points of his moby (source 1 or 2). use_sparks
   picks a warm-tinted spark instead of a bubble. */
void hero_spawn_motion_particles(s32 count, s32 source, s32 use_sparks)
{
    extern f32 rand_range(f32, f32);
    extern void moby_point_position(struct Moby *, s32, vu0_q *);
    extern void vec_scale(f32 *, f32 *, f32);
    extern void particle_spawn_warm_spark(f32 *, void *, f32);
    extern void particle_spawn_bubble(f32 *, f32 *, f32, f32, s32);
    f32 position[4];
    f32 velocity[4];
    s32 i = 0;
    HeroMotionParticles *ratchet;
    f32 *velocity_ptr;
    for (; i < count; i++) {
        ratchet = (HeroMotionParticles *)&hero;
        if (source == 0) {
            position[0] = ratchet->pos[0] + rand_range(-0.1f, 0.1f);
            position[1] = ratchet->pos[1] + rand_range(-0.1f, 0.1f);
            position[2] = ratchet->pos[2] + rand_range(-0.5f, 0.1f);
        } else if (source == 1) {
            if ((i & 1) == 0) moby_point_position(ratchet->moby, 0, (vu0_q *)position);
            else moby_point_position(ratchet->moby, 14, (vu0_q *)position);
        } else if (source == 2) {
            if ((i & 1) == 0) moby_point_position(ratchet->moby, 23, (vu0_q *)position);
            else moby_point_position(ratchet->moby, 22, (vu0_q *)position);
        }
        *(vu0_q *)velocity = *(vu0_q *)&hero.vel;
        if (ratchet->state == 51) vec_scale(velocity, velocity, 1.15f);
        else vec_scale(velocity, velocity, 0.7f);
        velocity_ptr = velocity;
        velocity[0] += rand_range(-0.008f, 0.008f);
        velocity[1] += rand_range(-0.008f, 0.008f);
        velocity[2] += rand_range(-0.020000001f, 0.0f);
        if (use_sparks) {
            void *matrix = ratchet->moby + 0xC0;
            f32 speed = rand_range(0.7f, 1.1f);
            particle_spawn_warm_spark(position, matrix, ratchet->speed * speed);
        } else {
            f32 speed = rand_range(4200.0f, 7350.0f);
            particle_spawn_bubble(position, velocity_ptr, speed, -1.0f, 0x88A0A0A0);
        }
    }
}
/* localdecomp:end func_L01_004E5C08 */

/* localdecomp:start func_L01_004E5EB8 */
/* Water splash around the hero: optionally a ring at the water height, then ripples within 0.3 u
   of him and drops thrown upward at random angles. */
void hero_water_splash(s32 ripple_count, s32 drop_count, s32 ring) {
    extern void fx_ring_spawn_level(void *, s32, f32, f32);
    extern f32 rand_range(f32, f32);
    extern f32 rand_angle(void);
    extern f32 fast_cos(f32);
    extern f32 fast_sin(f32);
    extern s32 rand_below(s32);
    extern s32 rand_int(s32, s32);
    extern void particle_spawn_ripple(f32 *, f32 *, s32, f32, f32);
    extern void particle_spawn_falling(f32 *, f32 *, s32, s32);
    f32 v[4] __attribute__((aligned(16)));
    vu0_v4 position;
    f32 angle, radius, size;
    s32 mode, life;
    s32 n;
    if(ring) {
        f32 *hero_pos=&hero.pos.x;
        *(vu0_q *)v=*(vu0_q *)hero_pos;
        v[2]=hero_pos[0x2D0/4];
        fx_ring_spawn_level(v,3,2.25f,1.025f);
    }
    if(ripple_count>0) {
        HeroWake *ratchet=(HeroWake *)&hero;
        do {
            v[0]=ratchet->x+rand_range(-0.3f,0.3f);
            v[1]=ratchet->y+rand_range(-0.3f,0.3f);
            v[2]=ratchet->z;
            size=rand_range(0.3f,0.6f);
            particle_spawn_ripple(v,&ratchet->z,-1,size,5250.0f);
            ripple_count--;
        } while(ripple_count);
    }
    {
        for(n=0;n<drop_count;n++) {
            HeroWake *ratchet=(HeroWake *)&hero;
            angle=rand_angle();
            radius=rand_range(0.0f,0.0600000024f);
            v[0]=fast_cos(angle)*radius;
            v[1]=fast_sin(angle)*radius;
            v[2]=rand_range(0.0600000024f,0.1600000113f);
            position.x=ratchet->x+v[0]*8.0f;
            position.y=ratchet->y+v[0]*8.0f;
            position.z=ratchet->z-rand_range(0.0f,0.2f);
            mode=rand_below(2);
            life=rand_int(90,120);
            particle_spawn_falling((f32 *)&position,v,mode,life);
        }
    }
}
/* localdecomp:end func_L01_004E5EB8 */

/* localdecomp:start func_L01_004E60E8 */
typedef struct {
    /* 0x000 */ u8 unk_00[0x80];
    /* 0x080 */ vu0_q position;
    /* 0x090 */ f32 rotation[4];
    /* 0x0A0 */ u8 unk_A0[0x1B8-0xA0];
    /* 0x1B8 */ s32 timer;
    /* 0x1BC */ u8 unk_1BC[0x4EC-0x1BC];
    /* 0x4EC */ s16 puff_timer;
    /* 0x4EE */ s16 spark_timer;
} HeroBurn;
extern s16 hero_burn_spark_timer[];
/* Effects on two countdown timers: the first throws a falling spark sideways from the hero every
   2 or 3 frames; the second bursts 57 orange smoke puffs from him every 2 to 6 frames, fading
   over the first 33 frames of the state. Probably the burning effect. */
void hero_burn_particles(void) {
    extern s32 timer_tick_short(void *);
    extern f32 rand_range_signed(f32, f32);
    extern void particle_spawn_spark(f32 *, f32 *, s32, f32, f32);
    extern void dir_from_angles(f32 *, f32, f32, f32);
    extern void particle_spawn_smoke_puff(f32 *, f32 *, s32, s32, s32, s32, s32, s32);
    f32 position[4] __attribute__((aligned(16)));
    f32 velocity[4] __attribute__((aligned(16)));
    s16 *spark_timer = hero_burn_spark_timer;
    f32 angle, radius, fade, alpha, r1, r2;
    s32 color, a, b, i;
    s32 intensity;
    if (timer_tick_short(spark_timer)) {
        HeroBurn *ratchet = (HeroBurn *)((u8 *)spark_timer - 0x4EE);
        *(vu0_q *)position = *(vu0_q *)((u8 *)spark_timer - 0x46E);
        angle = angle_add(ratchet->rotation[2], 1.5707964f);
        radius = rand_range_signed(0.004f, 0.014f);
        velocity[0] = fast_cos(angle) * radius;
        velocity[1] = fast_sin(angle) * radius;
        velocity[2] = 0.0f;
        velocity[3] = -0.003200000152f;
        particle_spawn_spark(position, velocity, 0, -1.0f, velocity[2]);
        ratchet->spark_timer = rand_int(2, 3);
    }
    if (timer_tick_short(spark_timer - 1)) {
        vu0_q *hero_pos;
        f32 *puff_velocity;
        fade = (f32)(33 - *(s32 *)((u8 *)spark_timer - 0x336)) / 33.0f;
        if (fade > 1.0f) fade = 1.0f;
        if (fade < 0.0f) fade = 0.0f;
        intensity = (s32)(fade * 240.0f);
        if (intensity > 160) intensity = 160;
        if (intensity < 32) intensity = 32;
        color = (intensity << 24) | 0xC0F0;
        hero_pos = (vu0_q *)((u8 *)spark_timer - 0x46E);
        puff_velocity = velocity;
        for (i = 56; i >= 0; i--) {
            a = (s32)(rand_range(4200.0f, 7350.0f) / 1000.0f);
            b = (s32)(rand_range(21000.0f, 31500.001953125f) / 1000.0f);
            alpha = rand_range(0.003000000259f, 0.01140000112f);
            *(vu0_q *)position = *hero_pos;
            r1 = rand_angle();
            r2 = rand_angle();
            dir_from_angles(puff_velocity, alpha, r1, r2);
            particle_spawn_smoke_puff(position, puff_velocity, color, 0x70F0, 33, a, b, 1);
        }
        ((HeroBurn *)&(*(struct Hero *)&hero))->puff_timer = rand_int(2, 6);
    }
}
/* localdecomp:end func_L01_004E60E8 */

/* localdecomp:start func_L01_004E6390 */
/* Sets the gain and damping of the hero's root joint spring. */
void hero_root_spring_set_gains(f32 gain, f32 damping) {
    hero_joint_springs[0].gain = gain;
    hero_joint_springs[0].damping = damping;
}
/* localdecomp:end func_L01_004E6390 */

/* localdecomp:start func_L01_004E63A8 */
/* Sets the gain and damping of the hero's waist joint spring. */
void hero_waist_spring_set_gains(f32 gain, f32 damping) {
    hero_joint_springs[1].gain = gain;
    hero_joint_springs[1].damping = damping;
}
/* localdecomp:end func_L01_004E63A8 */

/* localdecomp:start func_L01_004E63C0 */
/* Sets the gain and damping of the hero's chest joint spring. */
void hero_chest_spring_set_gains(f32 gain, f32 damping) {
    hero_joint_springs[2].gain = gain;
    hero_joint_springs[2].damping = damping;
}
/* localdecomp:end func_L01_004E63C0 */

/* localdecomp:start func_L01_004E63D8 */
/* Sets the gain and damping of the hero's neck joint spring. */
void hero_neck_spring_set_gains(f32 gain, f32 damping) {
    hero_joint_springs[3].gain = gain;
    hero_joint_springs[3].damping = damping;
}
/* localdecomp:end func_L01_004E63D8 */

/* localdecomp:start func_L01_004E63F0 */
extern void hero_point_in_front(char *target, int mode, float value, float zero, float scale);
extern int coll_line(char *first, char *second, int mode, int flag, int extra);
extern float vec_distance(char *source, short *table);
extern short coll_hit_point_l01[];
extern float hero_radius __attribute__((section(".data")));

/* from rac2-decomp's func_L00_002AB108, renamed */
int hero_wall_probe(float *distance, float height, float reach)
{
    char line[32];
    hero_point_in_front(line, 1, hero_radius - 0.02f, 0.0f, height);
    hero_point_in_front(line + 16, 1, reach, 0.0f, height);
    if (coll_line(line, line + 16, 2, 0, 0)) {
        if (distance)
            *distance = vec_distance(line, coll_hit_point_l01);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_004E63F0 */

/* localdecomp:start func_L01_004E64C0 */
extern struct HeroPosition hero_position;
extern s32 coll_hit_moby[];
extern s32 moby_is_class_500_to_540(s32 moby);
extern int hero_wall_probe(float *out, float scale, float amount);

/*
 * With a gun in hand, a ray 0.57 u up (0.7 firing) to 1.3 u ahead; a hit raises the gun arm by -70
 * deg x 1.25 x (1.3 - d) / 1.3, clamped to -30..-70 deg, and sets gun_arm_raised. In lock-strafe
 * the arm follows the camera pitch (-80..45 deg) instead. Past 35 deg the waist bends back for the
 * rest; items 0x3F and 0x97 roll the arm too.
 */
void hero_gun_arm_raise(void) {
    f32 pitch;
    f32 roll;
    f32 height;
    s32 item;

    hero.gun_points_up = 0;
    if (hero.hold_type == 0 || hero.unk_222 != 0 ||
        hero.no_hold != 0) {
        return;
    }
    /* the ray: 0.57 u up, 0.7 firing, to 1.3 u ahead */
    height = hero.firing ? 0.699999988f : 0.569999993f;
    pitch = 0.0f;
    if (hero_wall_probe(0, height, 1.29999995f)) {
        /* firing with a target that passes `moby_is_class_500_to_540`, the arm stays level but raised */
        if (!hero.firing || coll_hit_moby[0] == 0 || !moby_is_class_500_to_540(coll_hit_moby[0])) {
            f32 d = vec_distance((char *)&hero_position, coll_hit_point_l01) - hero_position.radius;
            pitch = (1.29999995f - d) / 1.29999995f * 1.25f * -1.22173047f;
            if (pitch > -0.52359879f) {
                pitch = -0.52359879f;
            }
            if (pitch < -1.22173047f) {
                pitch = -1.22173047f;
            }
        }
        hero.gun_points_up = 1;
    }
    /* lock-strafe: the camera's pitch, where it raises the arm more */
    if (hero.look_cam_mode == 1) {
        f32 down = -1.39626336f;
        f32 up = 0.785398185f;
        f32 camera = hero.look_cam_pitch;
        if (hero.gun_points_up == 0 || camera < pitch) {
            pitch = camera;
            if (pitch > up) {
                pitch = up;
            } else if (pitch < down) {
                pitch = down;
            }
            hero.gun_points_up = 0;
        }
    }
    if (pitch == 0.0f) {
        return;
    }
    /* past 35 deg up the waist bends back for the rest */
    if (pitch < -0.610865235f) {
        (*(HeroDamageFlashSprings *)((u8 *)hero_joint_springs)).waist.gain = 0.0720000044f;
        (*(HeroDamageFlashSprings *)((u8 *)hero_joint_springs)).waist.damping = 0.432000041f;
        (*(HeroDamageFlashSprings *)((u8 *)hero_joint_springs)).waist.target_y = angle_sub(pitch, -0.610865235f);
        pitch = -0.610865235f;
    }
    (*(HeroDamageFlashSprings *)((u8 *)hero_joint_springs)).gun_clavicle.gain = 0.0720000044f;
    (*(HeroDamageFlashSprings *)((u8 *)hero_joint_springs)).gun_clavicle.damping = 0.432000041f;
    roll = 0.0f;
    item = hero_item_in_slot(0);
    /* items 0x3F and 0x97 roll the arm too */
    if (item == 0x3F || item == 0x97) {
        roll = pitch * 0.00997330993f;
        if (roll > 0.69813168f) {
            roll = 0.69813168f;
        }
    }
    (*(HeroDamageFlashSprings *)((u8 *)hero_joint_springs)).gun_clavicle.target_y = pitch;
    (*(HeroDamageFlashSprings *)((u8 *)hero_joint_springs)).gun_clavicle.target_x = roll;
    /* a gun in both hands: the other clavicle too */
    if (hero.hold_type == 2) {
        (*(HeroDamageFlashSprings *)((u8 *)hero_joint_springs)).other_clavicle.gain = (*(HeroDamageFlashSprings *)((u8 *)hero_joint_springs)).gun_clavicle.gain;
        (*(HeroDamageFlashSprings *)((u8 *)hero_joint_springs)).other_clavicle.damping = (*(HeroDamageFlashSprings *)((u8 *)hero_joint_springs)).gun_clavicle.damping;
        (*(HeroDamageFlashSprings *)((u8 *)hero_joint_springs)).other_clavicle.target_y = pitch;
        (*(HeroDamageFlashSprings *)((u8 *)hero_joint_springs)).other_clavicle.target_x = roll;
    }
}
/* localdecomp:end func_L01_004E64C0 */

/* localdecomp:start func_L01_004E67C0 */
/* Clears the hero's glance pitch and yaw and the four pairs of values. */
void hero_glance_reset(void) {
    struct Hero *ratchet = (u8 *)&hero;
    struct HeroGlanceResetPair *pair;
    s32 i;

    ratchet->idle_look_pitch = 0;
    ratchet->idle_look_yaw = 0;
    pair = (struct HeroGlanceResetPair *)ratchet;
    for (i = 3; i >= 0; i--) {
        pair->unk_1194 = 0;
        pair->unk_1198 = 0;
        pair = (struct HeroGlanceResetPair *)(pair->unk_10);
    }
}
/* localdecomp:end func_L01_004E67C0 */

/* localdecomp:start func_L01_004E67F8 */
typedef struct {
    u8 pad0[0x1E8];
    s32 idle_time;
    u8 pad1EC[0x208 - 0x1EC];
    s16 fidget_delay;
    u8 pad20A[0x298 - 0x20A];
    f32 wall_height;
    u8 pad29C[0x2A8 - 0x29C];
    f32 wall_distance;
    f32 wall_clearance;
    s32 wall_valid;
    u8 pad2B4[0xBD8 - 0x2B4];
    s32 aim_target;
    u8 padBDC[0x1174 - 0xBDC];
    f32 glance_pitch;
    f32 glance_yaw;
    u8 pad117C[0x1180 - 0x117C];
    s32 glance_timer;
    f32 glance_gain;
    f32 glance_damping;
    u8 pad118C[0x12F4 - 0x118C];
    s32 back_clank;
    u8 pad12F8[0x25C0 - 0x12F8];
    struct Moby *body_moby;
    s32 state;
    u8 pad25C8[0x25E9 - 0x25C8];
    u8 firing;
    u8 pad25EA[0x27FC - 0x25EA];
    s32 look_at;
} HeroIdleGlance;
extern u8 cheat_big_clank; /* a cheat: a big Clank */
extern u8 cheat_big_head; /* a cheat: a big head */
__asm__(".extern D_L01_001DBD38, 4");
extern f32 hero_head_scale __attribute__((section(".sdata"))); /* the head's scale */
extern f32 big_clank_scale __attribute__((section(".sdata"))); /* Clank's scale */
extern void hero_glance_reset(void);
extern void hero_waist_spring_set_gains(f32 a, f32 b);
extern void hero_neck_spring_set_gains(f32 a, f32 b);
extern s32 timer_tick(s32 *timer);
extern f32 rand_range_signed(f32 a, f32 b);
extern f32 lerp(f32 a, f32 b, f32 t);

/*
 * Idle glances on the neck and waist springs at random targets and times; firing or with a gun
 * target, zeroes them (gains 0.0432, 0.288); facing a wall close ahead, looks up at it.
 */
void hero_idle_glance(void) {
    s32 turn_waist;
    f32 pitch;
    f32 cap;
    f32 t;
    s32 timer;

    if (cheat_big_clank != 0 && (*(HeroIdleGlance *)&(*(struct Hero *)&hero)).back_clank != 0) {
        (*(HeroIdleGlanceHeroJointSprings *)((u8 *)hero_joint_springs)).clank.one = big_clank_scale;
    }
    (*(HeroIdleGlanceHeroJointSprings *)((u8 *)hero_joint_springs)).head.one = hero_head_scale;
    if (cheat_big_head != 0) {
        approach_float(&hero_head_scale, 1.57000005f, 0.0500000007f);
    } else {
        approach_float(&hero_head_scale, 0.875f, 0.0500000007f);
    }
    if ((*(HeroIdleGlance *)&(*(struct Hero *)&hero)).idle_time <= 16) {
        return;
    }
    if (hero.firing != 0 || (s32)hero.aimed_target != 0) {
        hero_glance_reset();
        hero_neck_spring_set_gains(0.0432000011f, 0.288000017f);
        hero_waist_spring_set_gains(0.0432000011f, 0.288000017f);
        (*(HeroIdleGlance *)&(*(struct Hero *)&hero)).glance_timer = rand_int(75, 100);
        hero.fidget_cooldown = rand_int(75, 100);
        return;
    }
    /* a wall close ahead: looks up at it */
    if ((*(HeroIdleGlance *)&(*(struct Hero *)&hero)).wall_valid != 0 && (*(HeroIdleGlance *)&(*(struct Hero *)&hero)).wall_distance > 1.39999998f &&
        (*(HeroIdleGlance *)&(*(struct Hero *)&hero)).wall_height > 1.0f) {
        hero_neck_spring_set_gains(0.0216000006f, 0.432000041f);
        /* 11 deg and 1.5 deg a unit away, at most 27 deg */
        pitch = (*(HeroIdleGlance *)&(*(struct Hero *)&hero)).wall_distance * 1.5f * 0.0174532924f + 0.191986218f;
        if (pitch > 0.471238881f) {
            pitch = 0.471238881f;
        }
        cap = (1.0f - (*(HeroIdleGlance *)&(*(struct Hero *)&hero)).wall_clearance) * 35.0f * 0.0174532924f;
        if (cap < pitch) {
            pitch = cap;
        }
        (*(HeroIdleGlanceHeroJointSprings *)((u8 *)hero_joint_springs)).neck.target_y = pitch;
        hero_waist_spring_set_gains(0.0115200011f, 0.432000041f);
        (*(HeroIdleGlanceHeroJointSprings *)((u8 *)hero_joint_springs)).waist.target_y = (*(HeroIdleGlanceHeroJointSprings *)((u8 *)hero_joint_springs)).neck.target_y * 0.699999988f;
        return;
    }
    turn_waist = hero_item_in_slot(0) != 0x2F;
    if (hero.state != 0) {
        return;
    }
    if (!(hero.body_moby->cur_seq < 3 || hero.body_moby->cur_seq == 0x35) ||
        hero.look_at_list != 0) {
        return;
    }
    if (hero.body_moby->cur_seq == 1 || hero.body_moby->cur_seq == 2) {
        (*(HeroIdleGlance *)&(*(struct Hero *)&hero)).glance_timer = rand_int(33, 58);
    }
    /* a new glance when the timer runs out */
    if (timer_tick(&hero.idle_timer) != 0) {
        (*(HeroIdleGlance *)&(*(struct Hero *)&hero)).glance_pitch = -rand_range(-0.157079637f, 0.436332315f);
        if ((*(HeroIdleGlance *)&(*(struct Hero *)&hero)).wall_height < 1.5f) {
            (*(HeroIdleGlance *)&(*(struct Hero *)&hero)).glance_yaw = rand_range_signed(0.872664630f, 1.22173047f);
        } else {
            (*(HeroIdleGlance *)&(*(struct Hero *)&hero)).glance_yaw = rand_range_signed(0.349065840f, 0.994837642f);
        }
        t = rand_range(0.0f, 1.0f);
        (*(HeroIdleGlance *)&(*(struct Hero *)&hero)).glance_gain = lerp(0.0149999997f, 0.00700000022f, t);
        (*(HeroIdleGlance *)&(*(struct Hero *)&hero)).glance_damping = lerp(0.289999992f, 0.300000012f, t);
        /* 75-167 frames to the next, and up to 67 more the longer it lasts */
        timer = rand_int(75, 167);
        t *= 67.0f;
        (*(HeroIdleGlance *)&(*(struct Hero *)&hero)).glance_timer = timer + (s32)t;
    }
    if (hero.body_moby->cur_seq == 1 || hero.body_moby->cur_seq == 2) {
        if ((*(HeroIdleGlance *)&(*(struct Hero *)&hero)).glance_yaw > 0.349065840f) {
            (*(HeroIdleGlance *)&(*(struct Hero *)&hero)).glance_yaw = 0.349065840f;
        } else if ((*(HeroIdleGlance *)&(*(struct Hero *)&hero)).glance_yaw < -0.349065840f) {
            (*(HeroIdleGlance *)&(*(struct Hero *)&hero)).glance_yaw = -0.349065840f;
        }
        if ((*(HeroIdleGlance *)&(*(struct Hero *)&hero)).glance_pitch > 0.261799395f) {
            (*(HeroIdleGlance *)&(*(struct Hero *)&hero)).glance_pitch = 0.261799395f;
        }
        if ((*(HeroIdleGlance *)&(*(struct Hero *)&hero)).glance_pitch < 0.0f) {
            (*(HeroIdleGlance *)&(*(struct Hero *)&hero)).glance_pitch = 0.0f;
        }
    }
    hero_neck_spring_set_gains((*(HeroIdleGlance *)&(*(struct Hero *)&hero)).glance_gain, (*(HeroIdleGlance *)&(*(struct Hero *)&hero)).glance_damping);
    (*(HeroIdleGlanceHeroJointSprings *)((u8 *)hero_joint_springs)).neck.target_z = (*(HeroIdleGlance *)&(*(struct Hero *)&hero)).glance_yaw;
    (*(HeroIdleGlanceHeroJointSprings *)((u8 *)hero_joint_springs)).neck.target_y = (*(HeroIdleGlance *)&(*(struct Hero *)&hero)).glance_pitch;
    if (turn_waist) {
        hero_waist_spring_set_gains(0.0115200011f, 0.432000041f);
        (*(HeroIdleGlanceHeroJointSprings *)((u8 *)hero_joint_springs)).waist.target_z = (*(HeroIdleGlanceHeroJointSprings *)((u8 *)hero_joint_springs)).neck.target_z * 0.519999981f;
        (*(HeroIdleGlanceHeroJointSprings *)((u8 *)hero_joint_springs)).waist.target_y = (*(HeroIdleGlanceHeroJointSprings *)((u8 *)hero_joint_springs)).neck.target_y * 0.550000012f;
    }
}
/* localdecomp:end func_L01_004E67F8 */

/* localdecomp:start func_L01_004E6D10 */
/* Does nothing. */
void moby_empty_update_19(void) {

}
/* localdecomp:end func_L01_004E6D10 */

/* localdecomp:start func_L01_004E6D18 */
/* The pitch's fabs is the game's fabs_asm (include/vu0.h): retail loads the 50 deg limit before
   the abs.s and keeps it out of the delay slot. */
#include "vu0.h"
extern s32 frame_counter; /* the frame counter */
extern LookTargetMoby *target_mobys[]; /* what he may look at, to a 0 */
extern struct DamageRecord *moby_damage_record(LookTargetMoby *moby);
extern f32 vec_distance_xy(void *a, void *b);
extern f32 fast_atan2(f32 x, f32 y);
extern f32 angle_between(f32 a, f32 b);
extern void hero_point_local(f32 forward, f32 left, f32 up, HeroHeadLookView *out, s32 add_position);
extern void hero_chest_spring_set_gains(f32 a, f32 b);

/*
 * In state types 0, 1, 2, 4 and 7, turns the upper chest and waist to the gun's target (yaw within
 * 59 deg, pitch from 25 deg up to 35 deg down), or the neck to the nearest thing on the look-at
 * list, picked every 7th frame.
 */
void hero_head_look(void) {
    s32 gun;
    s32 i;
    LookTargetMoby *moby;
    LookTargetMoby *best;
    struct DamageRecord *record;
    LookTargetMoby *aim;
    struct DamageRecord *aim_record;
    f32 best_score;
    f32 best_priority;
    f32 distance;
    f32 yaw;
    f32 pitch;
    f32 score;
    f32 turn;
    f32 tilt;
    f32 priority;
    HeroHeadLookView target;
    HeroHeadLookView eye;

    /* a gun target, unless locked on to something */
    gun = (*(struct Hero *)&(*(struct Hero *)&hero)).aimed_target != 0 && (*(struct Hero *)&(*(struct Hero *)&hero)).lockon_target == 0;
    if ((*(struct Hero *)&(*(struct Hero *)&hero)).state_type != 1 && (*(struct Hero *)&(*(struct Hero *)&hero)).state_type != 4 &&
        (*(struct Hero *)&(*(struct Hero *)&hero)).state_type != 2 && (*(struct Hero *)&(*(struct Hero *)&hero)).state_type != 7 &&
        (*(struct Hero *)&(*(struct Hero *)&hero)).state_type != 0) {
        (*(struct Hero *)&(*(struct Hero *)&hero)).aimed_target = 0;
        (*(struct Hero *)&(*(struct Hero *)&hero)).look_at_list = 0;
        return;
    }
    if ((*(struct Hero *)&(*(struct Hero *)&hero)).state == 0x2E) {
        return;
    }
    if ((*(struct Hero *)&(*(struct Hero *)&hero)).firing != 0) {
        (*(struct Hero *)&(*(struct Hero *)&hero)).look_at_list = 0;
    }
    if (!gun) {
        if (hero.body_moby->cur_seq == 0x4A) {
            return;
        }
        /* every 7th frame, the best thing to look at */
        if (frame_counter % 7 == 0) {
            best_score = 100000000.0f;
            best_priority = 0.0f;
            best = 0;
            for (i = 0; (moby = target_mobys[i]) != 0; i++) {
                record = moby_damage_record(moby);
                if (record == 0) {
                    continue;
                }
                distance = vec_distance_xy(&(*(struct Hero *)&(*(struct Hero *)&hero)).pos, &moby->pos);
                if (distance > record->look_distance) {
                    continue;
                }
                /* within 90 deg of where he faces */
                yaw = angle_between(fast_atan2(moby->pos.v.x - (*(struct Hero *)&(*(struct Hero *)&hero)).pos.x,
                                                  moby->pos.v.y - (*(struct Hero *)&(*(struct Hero *)&hero)).pos.y),
                                    (*(struct Hero *)&(*(struct Hero *)&hero)).rot.z);
                if (yaw > 1.57079637f) {
                    continue;
                }
                /* and 50 deg up or down */
                pitch = fast_atan2(vec_distance_xy(&moby->pos, &(*(struct Hero *)&(*(struct Hero *)&hero)).pos),
                                      (*(struct Hero *)&(*(struct Hero *)&hero)).pos.z - moby->pos.v.z);
                if (fabs_asm(pitch) > 0.872664630f) {
                    continue;
                }
                score = yaw * distance + distance;
                /* the one he looks at already is 1.5 u nearer */
                if (moby == (*(struct Hero *)&(*(struct Hero *)&hero)).look_at_list) {
                    score -= 1.5f;
                    if (score < 0.0f) {
                        score = 0.0f;
                    }
                }
                priority = record->look_priority;
                if (priority > best_priority || score < best_score) {
                    if (best_priority < priority) {
                        best_priority = priority;
                    }
                    best_score = score;
                    best = moby;
                }
            }
            (*(struct Hero *)&(*(struct Hero *)&hero)).look_at_list = best;
        }
        /* within 50 u, and nothing between */
        if ((*(struct Hero *)&(*(struct Hero *)&hero)).look_at_list != 0 &&
            vec_distance_xy(&(*(struct Hero *)&(*(struct Hero *)&hero)).pos, &((LookTargetMoby *)(*(struct Hero *)&(*(struct Hero *)&hero)).look_at_list)->pos) < 50.0f) {
            hero_point_local(0.0f, 0.0f, 1.20000005f, &target, 1);
            eye = ((LookTargetMoby *)(*(struct Hero *)&(*(struct Hero *)&hero)).look_at_list)->pos;
            hero_raise_along_up(&eye.height, &eye.height, 0.5f);
            if (coll_line((char *)&target, (char *)&eye, 2, 0, 0) != 0) {
                (*(struct Hero *)&(*(struct Hero *)&hero)).look_at_list = 0;
            }
        }
    }
    if ((*(struct Hero *)&(*(struct Hero *)&hero)).look_at_list != 0 || gun) {
        aim = (*(struct Hero *)&(*(struct Hero *)&hero)).look_at_list;
        if (gun) {
            aim = (*(struct Hero *)&(*(struct Hero *)&hero)).aimed_target;
        }
        target = aim->pos;
        /* raised by its damage record's height */
        aim_record = moby_damage_record(aim);
        if (aim_record != 0) {
            if (gun) {
                target.v.z += aim_record->aim_height;
            } else {
                target.v.z += aim_record->look_height * 0.125f;
            }
        }
        if (gun) {
            hero_point_local(0.5f, 0.0f, 0.550000012f, &eye, 1);
        } else {
            hero_point_local(0.300000012f, 0.0f, 0.850000024f, &eye, 1);
        }
        turn = angle_sub(fast_atan2(target.v.x - eye.v.x, target.v.y - eye.v.y), (*(struct Hero *)&(*(struct Hero *)&hero)).rot.z);
        tilt = fast_atan2(vec_distance_xy(&target, &eye), eye.v.z - target.v.z);
        if (turn > 1.02974427f) {
            turn = 1.02974427f; /* 59 deg */
        } else if (turn < -1.02974427f) {
            turn = -1.02974427f;
        }
        if (tilt > 0.610865235f) {
            tilt = 0.610865235f; /* 35 deg down */
        }
        if (tilt < -0.436332315f) {
            tilt = -0.436332315f; /* 25 deg up */
        }
        if ((*(struct Hero *)&(*(struct Hero *)&hero)).invulnerable_frames >= 23) {
            if (turn > 0.296705961f) {
                turn = 0.296705961f; /* 17 deg */
            } else if (turn < -0.296705961f) {
                turn = -0.296705961f;
            }
            tilt = 0.0f;
        }
        if (gun) {
            hero_chest_spring_set_gains(0.0532800034f, 0.432000041f);
            (*(HeroHeadLookSprings *)((u8 *)hero_joint_springs)).chest.target_z = turn;
            hero_waist_spring_set_gains(0.0532800034f, 0.432000041f);
            (*(HeroHeadLookSprings *)((u8 *)hero_joint_springs)).waist.target_y = tilt;
        } else {
            hero_neck_spring_set_gains(0.0302400012f, 0.388800025f);
            (*(HeroHeadLookSprings *)((u8 *)hero_joint_springs)).neck.target_y = tilt;
            (*(HeroHeadLookSprings *)((u8 *)hero_joint_springs)).neck.target_z = turn * 0.75f;
            hero_chest_spring_set_gains(0.0201600008f, 0.432000041f);
            (*(HeroHeadLookSprings *)((u8 *)hero_joint_springs)).chest.target_z = (*(HeroHeadLookSprings *)((u8 *)hero_joint_springs)).neck.target_z * 0.25f;
        }
    }
    (*(struct Hero *)&(*(struct Hero *)&hero)).aimed_target = 0;
}
/* localdecomp:end func_L01_004E6D18 */
