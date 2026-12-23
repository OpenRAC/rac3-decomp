#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001d6694.h"
#include "names/levels/single/d_l01_001d673c.h"
#include "names/levels/single/d_l01_001df950.h"
#include "names/levels/single/d_l01_001dfb40.h"
#include "names/levels/single/d_l01_001eaa00.h"
#include "names/levels/single/d_l01_001eaa18.h"
#include "names/variants/levels/shared/hero/hero_damage_flash.h"

typedef struct {
    u8 pad0[6];
    s16 h6;
} S_4DBFE8_Ent;
typedef struct {
    u8 pad0[0x10];
    u8 b10;
    u8 pad11[2];
    u8 b13;
    u8 pad14[8];
    S_4DBFE8_Ent *entries[1];
} S_4DBFE8_Hdr;
typedef struct {
    u8 pad0[8];
    u8 b8;
    u8 pad9[0x3F];
    S_4DBFE8_Hdr *hdrs[1];
} S_4DBFE8_Tbl;
typedef struct {
    u8 pad0[0x24];
    S_4DBFE8_Tbl *tbl;
} S_4DBFE8_Obj;
typedef struct { u8 pad[0xB0]; } JointSpringBytes;
typedef struct {
    u8 pad0[4688];
    s32 f1250;
    u8 pad1254[36];
    s32 f1278;
    u8 pad127C[4932];
    s32 f25C0;
} HeroBlock;
typedef int u128_t __attribute__((mode(TI)));
typedef struct {
    u8 pad[8944];
    u128_t q[8];
    s32 i[8];
    f32 a[8];
    f32 b[8];
    s16 count;
} HeroGlowQueue;
typedef int s128 __attribute__((mode(TI)));
typedef struct {
    u8 pad0[128];
    s128 v128;
    s128 v144;
    u8 pad160[336];
    s16 h496;
    u8 pad498[126];
    f32 f624;
    f32 f628;
    u8 pad632[12];
    f32 f644;
    u8 pad648[9016];
    u8 *obj;
    u8 pad9668[8];
    s32 w9676;
} HeroHandFlags;
typedef struct {
    u8 p0[0x10];
    u128_t q10;
    u8 p20[0x98 - 0x20];
    s32 f98;
    u8 p9C[0xA8 - 0x9C];
    u8 bA8;
    u8 pA9[0xC0 - 0xA9];
    u8 fC0[0x30];
    u128_t qF0;
} HeroBodyMoby;
typedef struct {
    u8 p0[0x80];
    u128_t q80;
    u128_t q90;
    u8 pA0[0x1F0 - 0xA0];
    s16 h1F0;
    u8 p1F2[0x270 - 0x1F2];
    f32 f270;
    f32 f274;
    u8 p278[0x284 - 0x278];
    f32 f284;
    u8 p288[0x25C0 - 0x288];
    HeroBodyMoby *f25C0;
    s32 f25C4;
    u8 p25C8[0x25E5 - 0x25C8];
    u8 b25E5;
} HeroBodySync;
typedef struct {
    u8 pad0[8800];
    f32 x2260;
    f32 x2264;
} HeroStick;
typedef unsigned long u64l;
typedef struct {
    u64l a;
    u64l b;
    u64l c;
    u64l d;
} AnimJointPose;
typedef struct {
    s16 h0;
    s16 h2;
    s16 h4;
    s16 h6;
    s16 h8;
    s16 hA;
    s16 hC;
    s16 hE;
    u64l x10;
    u64l data[1];
} AnimPoseFrame;
typedef struct { u8 pad[164]; f32 a; f32 b; } HeroRootSpringGains;
typedef struct { u8 pad[340]; f32 a; f32 b; } HeroWaistSpringGains;
typedef struct { u8 pad[516]; f32 a; f32 b; } HeroChestSpringGains;
typedef struct { u8 pad[692]; f32 a; f32 b; } HeroNeckSpringGains;

typedef struct {
    u8 p0[0x1B8];
    s32 f1B8;
    u8 p1BC[0xC0C - 0x1BC];
    s32 fC0C;
    u8 pC10[0x147F - 0xC10];
    u8 b147F;
    u8 p1480[0x25C0 - 0x1480];
    u8 *f25C0;
    s32 f25C4;
} S_004E1218;

typedef struct {
    u8 p0[0x600];
    s32 f600;
    u8 p604[0x650 - 0x604];
    f32 f650;
    u8 p654[0x65C - 0x654];
    s16 h65C;
    u8 p65E[0x25C0 - 0x65E];
    u8 *f25C0;
    s32 f25C4;
} HeroSurfaceWobble;

typedef struct {
    u8 pad0[0x80];
    f32 x;
    f32 y;
    u8 pad88[0x10];
    f32 angle;
    u8 pad9C[0x350 - 0x9C];
    f32 z;
    u8 pad354[0x9C8 - 0x354];
    u16 counter;
} HeroWake;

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
extern void copy_qwords(s32, S_4DBFE8_Ent *, s32);
typedef struct {
    u8 pad0[0x24];
    s32 fire_sequence;
    u8 pad28[0xF0 - 0x28];
} WeaponRow;
extern HeroBlock hero;
extern u8 item_weapon_rows[];
extern WeaponRow weapon_table_l01[];
extern s32 hero_item_in_slot(s32 slot);
extern s32 hero_moby[];
extern JointSpringBytes hero_joint_springs[];
typedef int u128_4E0618 __attribute__((mode(TI)));
typedef struct {
    u8 joint;
    u8 active;
    u8 pad2;
    u8 set;
    u8 pad4[0xC - 4];
    f32 amount;
    u128_4E0618 a;
    u128_4E0618 b;
    u128_4E0618 c;
} JointLayer;
typedef struct {
    u8 pad0[0x43];
    u8 seq;
} Moby_4E0618;
extern void joint_layer_hook(Moby_4E0618 *moby, s32 joint, JointLayer *lid);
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
typedef struct { u8 pad[0x20E]; s16 mode; u8 pad210[0x1A28-0x210]; f32 phase; } HeroGlowPhase;
extern HeroBlock hero;
extern JointLayer big_clank_joint_layer[] __attribute__((section(".sdata")));
extern JointLayer big_clank_joint_layer_27d[] __attribute__((section(".sdata")));
extern u8 cheat_big_clank;
extern f32 big_clank_scale __attribute__((section(".sdata")));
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
void hero_moby_effects(u8 *moby) {
    extern void moby_color_pulse(u8 *,s32,s32,s32,s32,s32,s32,s32,s32);
    extern void moby_point_position(u8 *,s32,u128_t *);
    extern f32 angle_add(f32,f32);
    extern f32 fast_sin(f32);
    extern void hero_glow_queue_add(u128_t *,s32,f32,f32);
    extern void joint_layer_hook(Moby_4E0618 *,s32,JointLayer *);
    union { u128_t q; f32 f[4]; } point;
    JointLayer *layer;
    s32 class_id;
    *(u16 *)(moby+0x34) |= 0x10;
    if ((*(HeroGlowPhase *)&hero).mode) {
        moby_color_pulse(moby,hero_pulse_red,hero_pulse_green,hero_pulse_blue,hero_pulse_alpha,hero_pulse_wave_red,hero_pulse_wave_green,hero_pulse_wave_blue,hero_pulse_frames);
    } else {
        moby_color_pulse(moby,0x38,0x88,0x40,0x80,0x18,0x3C,0x18,0x64);
    }
    if (*(s16 *)(moby+0xAA)==0x1159 || *(s16 *)(moby+0xAA)==0x19C9) {
        moby_point_position(moby,6,&point.q);
        if (fabs_asm(*(f32 *)(moby+0x18)-point.f[2])>2.0f) {
            hero_glow_queue_add(&point.q,0x200000C0,0.25f,0.15f);
        }
    } else if (*(s16 *)(moby+0xAA)==0x57) {
        moby_point_position(moby,7,&point.q);
        (*(HeroGlowPhase *)&hero).phase=angle_add((*(HeroGlowPhase *)&hero).phase,0.0802851543f);
        hero_glow_queue_add(&point.q,(((s32)((fast_sin((*(HeroGlowPhase *)&hero).phase)*0.5f+0.5f)*13.0f)+0x17)<<24)|0xC0,0.04f,0.07f);
    } else if (*(s16 *)(moby+0xAA)==10 || *(s16 *)(moby+0xAA)==0x1F6B) {
        moby_point_position(moby,1,&point.q);
        (*(HeroGlowPhase *)&hero).phase=angle_add((*(HeroGlowPhase *)&hero).phase,0.0802851543f);
        hero_glow_queue_add(&point.q,(((s32)((fast_sin((*(HeroGlowPhase *)&hero).phase)*0.5f+0.5f)*13.0f)+0x17)<<24)|0xC0,0.04f,0.07f);
    }
    class_id=*(s16 *)(moby+0xAA);
    layer=big_clank_joint_layer;
    if (class_id==0x27D) layer=big_clank_joint_layer_27d;
    if (cheat_big_clank && !layer->active) {
        if (class_id==0x27D) {
            joint_layer_hook((Moby_4E0618 *)moby,1,layer);
        } else {
            joint_layer_hook((Moby_4E0618 *)moby,class_id==0x57 ? 5:2,layer);
        }
        { f32 angle = big_clank_scale;
        ((f32 *)&layer->b)[0]=angle;
        ((f32 *)&layer->b)[1]=angle;
        ((f32 *)&layer->b)[2]=angle; }
    }
}
/* localdecomp:end func_L01_004E2988 */

/* localdecomp:start func_L01_004E2C48 */
typedef struct {
    u8 pad0[0x1B8]; s32 timer;
    u8 pad1BC[0x1200 - 0x1BC]; u8 *attachment;
    u8 pad1204[0x1228 - 0x1204]; s32 weapon;
    u8 pad122C[0x25C0 - 0x122C]; u8 *moby; s32 state;
    u8 pad25C8[0x2818 - 0x25C8]; unsigned long saved_color; s32 flashing;
} HeroDamageFlash;
typedef struct {
    u8 b0; u8 level;
    u8 pad2[0xF0 - 2];
} Gun_004E2C48;
extern HeroBlock hero;

/* While in states 0x82, 0xB1 or 0x84, for the first 25 frames, flashes the hero's body moby
   black with a light blue tick every fourth frame and copies the color to the item mobys;
   afterwards restores the saved color. Then, if the held item's weapon row has a nonzero level,
   calls a hook that is empty here. */
void hero_damage_flash(void) {
    extern void get_moby_color(u8 *, s32 *, s32 *, s32 *);
    extern void moby_set_colour(u8 *, s32, s32, s32);
    extern void func_L01_004E2720(void);
    extern void func_L01_004E27A0_004E2C48(u8 *, u8 *);
    s32 red, green, blue;
    s32 flash = 0;

    if ((*(HeroDamageFlash *)&hero).state == 0x82 ||
        (*(HeroDamageFlash *)&hero).state == 0xB1 ||
        (*(HeroDamageFlash *)&hero).state == 0x84) {
        flash = (*(HeroDamageFlash *)&hero).timer < 25;
    }
    if (flash) {
        if (!(*(HeroDamageFlash *)&hero).flashing) {
            (*(HeroDamageFlash *)&hero).saved_color =
                *(unsigned long *)((*(HeroDamageFlash *)&hero).moby + 0x38);
            (*(HeroDamageFlash *)&hero).flashing = 1;
        }
        get_moby_color((*(HeroDamageFlash *)&hero).moby, &red, &green, &blue);
        if ((*(HeroDamageFlash *)&hero).timer % 4 < 3) {
            red = 0;
            green = 0;
            blue = 0;
        } else {
            red = 0x90;
            green = 0x90;
            blue = 0xF0;
        }
        moby_set_colour((*(HeroDamageFlash *)&hero).moby, red, green, blue);
        func_L01_004E2720();
    } else if ((*(HeroDamageFlash *)&hero).flashing) {
        *(unsigned long *)((*(HeroDamageFlash *)&hero).moby + 0x38) =
            (*(HeroDamageFlash *)&hero).saved_color;
        (*(HeroDamageFlash *)&hero).flashing = 0;
    }
    if ((*(HeroDamageFlash *)&hero).weapon >= 0 &&
        ((Gun_004E2C48 *)weapon_table_l01)[item_weapon_rows[(*(HeroDamageFlash *)&hero).weapon]].level &&
        (*(HeroDamageFlash *)&hero).attachment) {
        func_L01_004E27A0_004E2C48((*(HeroDamageFlash *)&hero).attachment,
                          (*(HeroDamageFlash *)&hero).moby);
    }
}
/* localdecomp:end func_L01_004E2C48 */

/* localdecomp:start func_L01_004E2DC8 */
extern void moby_bob(void *, void *, void *, f32, f32, f32);

/* In hero states 0x81 and 0x50 (the surface states entered on floor material 13), bobs the body
   moby using the phase values at +0x738 and +0x73C. */
void hero_surface_bob(void) {
    u8 *ratchet = (u8 *)&hero;
    s32 state = ((HeroBodySync *)ratchet)->f25C4;

    if (state != 0x81 && state != 0x50) {
        return;
    }
    moby_bob(((HeroBodySync *)ratchet)->f25C0, ratchet + 0x738, ratchet + 0x73C, 0.3f, 0.139626354f, -1.0f);
}
/* localdecomp:end func_L01_004E2DC8 */

/* localdecomp:start func_L01_004E2E30 */
extern void moby_wobble(u8 *, f32 *, f32 *, f32, f32, f32);

/* In states 0x81 and 0x50 wobbles the body moby (phases at +0x740 and +0x744). Then, if the
   halfword at +0x65C is set and the word at +0x600 is 0, copies the value at +0x650 to the
   moby's pitch (+0xF4). */
void hero_surface_wobble(void) {
    if ((*(HeroSurfaceWobble *)&hero).f25C4 == 0x81 || (*(HeroSurfaceWobble *)&hero).f25C4 == 0x50) {
        moby_wobble((*(HeroSurfaceWobble *)&hero).f25C0, (f32 *)((u8 *)&hero + 0x740),
                          (f32 *)((u8 *)&hero + 0x744), 0.1745329252f, 0.031415927f, 0.0418879053f);
    }
    if ((*(HeroSurfaceWobble *)&hero).h65C == 0) {
        return;
    }
    if ((*(HeroSurfaceWobble *)&hero).f600 != 0) {
        return;
    }
    *(f32 *)((*(HeroSurfaceWobble *)&hero).f25C0 + 0xF4) = (*(HeroSurfaceWobble *)&hero).f650;
}
/* localdecomp:end func_L01_004E2E30 */

/* localdecomp:start func_L01_004E2ED0 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_004E2ED0;
typedef struct {
    u8 p0[0x1200];
    u8 *parts[7][20];
    u8 p1430[0x22D0 - 0x1430];
    f32 sx, sy, sz;
    u8 p22DC[0x25C0 - 0x22DC];
    u8 *moby;
    u8 p25C4[0x25E4 - 0x25C4];
    u8 mode;
    u8 p25E5[0x2888 - 0x25E5];
    s16 active, index;
} HeroScaleView;
extern HeroScaleView hero_004E2ED0;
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
    V_004E2ED0 scale_matrix[3], matrix[3], offset;
    s32 i, j;

    if (!hero_004E2ED0.active) {
        return;
    }
    if (hero_004E2ED0.index) {
        f32 next_scale = hero_scale_sequence[++hero_004E2ED0.index];
        if (next_scale == -1.0f) {
            hero_004E2ED0.active = 0;
            hero_004E2ED0.index = 0;
            return;
        }
        hero_004E2ED0.sx = next_scale;
        hero_004E2ED0.sz = 1.0f;
        hero_004E2ED0.sy = next_scale;
    }
    mat3_identity(scale_matrix);
    vec_set_length(&scale_matrix[0], &scale_matrix[0], hero_004E2ED0.sx);
    vec_set_length(&scale_matrix[1], &scale_matrix[1], hero_004E2ED0.sy);
    vec_set_length(&scale_matrix[2], &scale_matrix[2], hero_004E2ED0.sz);
    matrix_multiply(matrix, scale_matrix, (u8 *)&hero_004E2ED0 + 0x40);
    matrix_multiply(matrix, &hero_004E2ED0, matrix);
    matrix_multiply(hero_004E2ED0.moby + 0xC0, hero_004E2ED0.moby + 0xC0, scale_matrix);
    if (!hero_004E2ED0.mode) {
        for (i = 0; i < 7; i++) {
            for (j = 0; j < 3; j++) {
                u8 *slot_row = (u8 *)&hero_004E2ED0 + i * 80;
                u8 *item = *(u8 **)(slot_row + 0x1200);
                if (j == 1) {
                    item = *(u8 **)(slot_row + 0x1204);
                } else if (j == 2) {
                    item = *(u8 **)(slot_row + 0x1208);
                }
                if (item) {
                    matrix_multiply(item + 0xC0, matrix, item + 0xC0);
                    vec_sub_ab(&offset, item + 0x10, (u8 *)&hero_004E2ED0 + 0x80);
                    vec_rotate_by_matrix(&offset, &offset, matrix);
                    vec_add_ab(item + 0x10, &offset, (u8 *)&hero_004E2ED0 + 0x80);
                }
            }
        }
    }
    if (!hero_004E2ED0.index && hero_004E2ED0.sx == 1.0f && hero_004E2ED0.sy == 1.0f && hero_004E2ED0.sz == 1.0f) {
        hero_004E2ED0.active = 0;
    }
    hero_004E2ED0.sx = 1.0f;
    hero_004E2ED0.sy = 1.0f;
    hero_004E2ED0.sz = 1.0f;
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
extern HeroBlock hero;
extern char hero_draw_glows_004E3268[];
extern void draw_callback2_add(char *, s32);
/* Registers `hero_draw_glows` as a draw callback on the hero's body moby, once until the flag at
   +0x23D2 is cleared. */
void hero_queue_glow_draw(void) {
    u8 *ratchet = ((u8 *)&hero);
    if (*(s16 *)(ratchet + 9170) == 0) {
        *(s16 *)(ratchet + 9170) = 1;
        draw_callback2_add(hero_draw_glows_004E3268, *(s32 *)(ratchet + 9664));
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
    for (i = 0; i < ((HeroGlowQueue *)&hero)->count; i++)
        fx_billboard_draw(&((HeroGlowQueue *)&hero)->q[i], ((HeroGlowQueue *)&hero)->i[i],
                      ((HeroGlowQueue *)&hero)->a[i], ((HeroGlowQueue *)&hero)->b[i]);
}
/* Draw callback for the hero's glows. Outside game modes 2 and 6 it first draws a fading screen
   overlay while the halfword at +0x21C runs, then a glow at the point +0x22C0 chosen by body
   kind (probably Clank's antenna for kind 1); it always ends by drawing, or in kind 0 only
   there, the queued glow quads. */
void hero_draw_glows(void) {
    extern void fx_billboard_draw(void *, s32, f32, f32);
    extern f32 fast_sin(f32);
    extern void fill_screen_rgba(s32, s32, s32, s32);
    extern void packet_set_gs_register(s32, unsigned long);
    extern s32 hero_item_in_slot(s32);
    extern s32 colour_lerp(s32, s32, f32);
    extern void landing_marker_draw(u8 *, u8 *, s32, s32, f32);
    extern f32 approach_float(f32 *, f32, f32);
    u8 *ratchet;
    s32 i;
    f32 glow_scale;
    if (game_mode_current == 2 || game_mode_current == 6) {
        flush();
    } else {
        ratchet = (u8 *)&hero;
        if (*(s16 *)(ratchet + 0x21C)) {
            fill_screen_rgba(170, 0, 0, (s32)((fast_sin(*(s16 *)(ratchet + 0x21C) * 3.1415927f / 15.0f) * 0.5f + 0.5f) * 80.0f));
            packet_set_gs_register(71, 0x5360B);
        }
        if (ratchet[0x25E4] == 0) {
            if ((hero_item_in_slot(3) == 3 || hero_item_in_slot(3) == 2) && !*(s16 *)(ratchet + 0x2884)) {
                if (*(s16 *)(ratchet + 0x2888)) {
                    glow_scale = 1.0f;
                    if (glow_scale < *(f32 *)(ratchet + 0x22D0)) glow_scale = *(f32 *)(ratchet + 0x22D0);
                    if (glow_scale < *(f32 *)(ratchet + 0x22D4)) glow_scale = *(f32 *)(ratchet + 0x22D4);
                    if (glow_scale < *(f32 *)(ratchet + 0x22D8)) glow_scale = *(f32 *)(ratchet + 0x22D8);
                    colour_lerp(0xC0000028, 40, glow_scale);
                }
                fx_billboard_draw(hero_glow_point, 0xC0000028, 0.057f, 0.08f);
            }
            flush();
        } else if (ratchet[0x25E4] == 2) {
            fx_billboard_draw(ratchet + 0x22C0, 0x300000C0, 0.25f, 0.08f);
        } else if (ratchet[0x25E4] == 1) {
            if (*(s32 *)(ratchet + 0x1A54))
                landing_marker_draw(ratchet + 0x1A30, ratchet + 0x1A40, 0, 1, 0.5f);
            glow_scale = 0.07f;
            if (*(s16 *)(ratchet + 0x28A8)) glow_scale = 0.101500005f;
            if (D_001D5464_004E32A8[12]) glow_scale *= 1.7f;
            approach_float((f32 *)(ratchet + 0x1A2C), glow_scale, 0.00360000017f);
            fx_billboard_draw(ratchet + 0x22C0, *(s32 *)(ratchet + 0x28AC), *(f32 *)(ratchet + 0x1A2C), 0.08f);
        }
    }
}
/* localdecomp:end func_L01_004E32A8 */

/* localdecomp:start func_L01_004E35D0 */
extern HeroBlock hero;


extern void hero_queue_glow_draw(void);

/* Queues a glow quad (position, color, size, pull towards the camera) for this frame, at most 8,
   and makes sure the hero's draw callback is registered. */
void hero_glow_queue_add(u128_t *position, s32 color, f32 scale, f32 distance) {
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
/* log (best: MATCH):
 * v1 plain draft, switch of 18 case bodies: 645 diff
 * phase pointer local before the switch: 508; !(flags & 1) as a value (store-flag xori/andi)
 * qzero in cases 39/18 (retail's sq $0) + nested ifs for the level tests (no && range fold): 986 -> 57
 *   with qzero behind an inline vector-zero helper (its pointer param makes the &v pseudo kept in $s0)
 * callee prototype order (void *, void *, s32, f32, s32, s32, f32, ...) fixes arg-move order: 40
 * one variable for alpha -> colour: 18; per-arm min temp (no global pseudo): 8
 * `particle_spawn_on_moby` returns u8 * (its epilogue sets $v0; level 05 declares it so): MATCH
 */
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
typedef struct {
    u8 b0;
    u8 level;
    u8 pad2[0xF0 - 2];
} Gun_004E3650;
typedef struct {
    u8 pad0[0x34];
    u8 flags;
    u8 pad35[0x78 - 0x35];
    s32 color;
} HandItemMoby;
extern f32 angle_add(f32, f32);
extern s32 colour_lerp(s32, s32, f32);
extern u8 *particle_spawn_on_moby(void *, void *, s32, f32, s32, s32, f32, s32, s32, s32, f32, s32, s32);

/* inlined vector zero: the pointer parameter is the &v pseudo retail keeps in $s0 */
static __inline__ void vzero_004E3650(u128_t *p) {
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
    union { u128_t q; f32 f[4]; } offset;

    item_moby = (HandItemMoby *)(*(HeroHandGlow *)&hero).attachment;
    if (item_moby == 0) return;
    if ((*(HeroHandGlow *)&hero).state == 0x65) return;
    visible = !(item_moby->flags & 1);
    if (!visible) return;
    if ((*(HeroHandGlow *)&hero).hand_timer < 19) return;
    fade_mask = (*(HeroHandGlow *)&hero).hand_timer - 12;
    if (fade_mask > 64) fade_mask = 64;
    if (fade_mask < 0) fade_mask = 0;
    fade_mask = (fade_mask << 24) | 0xFFFFFF;
    phase = &(*(HeroHandGlow *)&hero).phase;
    switch ((*(HeroHandGlow *)&hero).weapon) {
    case 17:
        if (((Gun_004E3650 *)weapon_table_l01)[item_weapon_rows[17]].level >= 4) {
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
            if ((*(HeroHandGlow *)&hero).firing) {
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
        if (((Gun_004E3650 *)weapon_table_l01)[item_weapon_rows[16]].level != 0) {
            *phase = angle_add(*phase, 0.0488692224f);
            item_moby->color = colour_lerp(0xFF202020, 0xFFEFEFEF, fast_sin(*phase) * 0.5f + 0.5f);
        } else {
            *phase = angle_add(*phase, 0.069813177f);
            item_moby->color = colour_lerp(0xFF202020, 0xFFEFEFEF, fast_sin(*phase) * 0.5f + 0.5f);
        }
        break;
    case 21:
        if (((Gun_004E3650 *)weapon_table_l01)[item_weapon_rows[21]].level != 0) {
            *phase = angle_add(*phase, 0.0488692224f);
            item_moby->color = colour_lerp(0xFF505050, 0xFFEFEFEF, fast_sin(*phase) * 0.5f + 0.5f);
        } else {
            *phase = angle_add(*phase, 0.059341196f);
            item_moby->color = colour_lerp(0xFF505050, 0xFFEFEFEF, fast_sin(*phase) * 0.5f + 0.5f);
        }
        break;
    case 95:
        if (((Gun_004E3650 *)weapon_table_l01)[item_weapon_rows[95]].level >= 4) {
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
        if (((Gun_004E3650 *)weapon_table_l01)[item_weapon_rows[47]].level >= 4) {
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
        if (((Gun_004E3650 *)weapon_table_l01)[item_weapon_rows[39]].level != 0) {
            if (((Gun_004E3650 *)weapon_table_l01)[item_weapon_rows[39]].level < 4) {
                vzero_004E3650(&offset.q);
                offset.f[0] = 0.27f;
                offset.f[1] = -1.1f;
                offset.f[2] = 0.2f;
                particle_spawn_on_moby(&offset, item_moby, 0x2F806020, 0.2f * 210000.0f, -1, 1, 0.2f, 2, 0, -1, 1.0f, 0, 0);
                offset.f[2] = -0.15f;
                particle_spawn_on_moby(&offset, item_moby, 0x2F806020, 0.2f * 210000.0f, -1, 1, 0.2f, 2, 0, -1, 1.0f, 0, 0);
            }
        }
        if (((Gun_004E3650 *)weapon_table_l01)[item_weapon_rows[39]].level >= 2) {
            if (((Gun_004E3650 *)weapon_table_l01)[item_weapon_rows[39]].level < 4) {
                vzero_004E3650(&offset.q);
                offset.f[0] = 0.5f;
                offset.f[1] = -0.4f;
                particle_spawn_on_moby(&offset, item_moby, 0x3F804020, 0.2f * 210000.0f, -1, 1, 0.2f, 2, 0, -1, 1.0f, 0, 0);
            }
        }
        if (((Gun_004E3650 *)weapon_table_l01)[item_weapon_rows[39]].level >= 4) {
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
extern HeroBlock hero;


extern void hero_surface_bob(void);
extern void hero_surface_wobble(void);
extern void copy_memory_aligned(void *, void *, s32);
extern void moby_update_bounds(void *);
extern void hero_raise_along_up(s128 *, s128 *, f32);
extern void moby_set_coll_entry(void *, s32, s128 *, f32, f32);
extern s32 hero_hand_blocks_firing(void);

/* Places the hero's body moby on the hero: position, rotation, surface bob and wobble, matrix
   and bounds. Unless the timer at +0x1F0 runs, it also fits the moby's two collision shapes
   between the hero's bottom and top, the second raised by the radius plus a margin (the first is
   used instead in swimming states). */
void hero_body_moby_sync(void) {
    s128 point;
    u8 *moby;
    f32 height;
    f32 lift;

    (*(HeroHandFlags *)&hero).obj[168] = 255;
    *(s128 *)((*(HeroHandFlags *)&hero).obj + 16) = (*(HeroHandFlags *)&hero).v128;
    hero_surface_bob();
    *(s128 *)((*(HeroHandFlags *)&hero).obj + 240) = (*(HeroHandFlags *)&hero).v144;
    hero_surface_wobble();
    copy_memory_aligned((*(HeroHandFlags *)&hero).obj + 192, &(*(HeroHandFlags *)&hero), 48);
    moby_update_bounds((*(HeroHandFlags *)&hero).obj);
    moby = (*(HeroHandFlags *)&hero).obj;
    if (*(u8 **)(moby + 36) != 0 && (*(u8 **)(moby + 36))[6] != 0) {
        moby[99] = 16;
    } else {
        (*(HeroHandFlags *)&hero).obj[99] = 16;
    }
    if ((*(HeroHandFlags *)&hero).h496 != 0) {
        return;
    }
    if (*(s32 *)((*(HeroHandFlags *)&hero).obj + 152) == 0) {
        return;
    }
    point = (*(HeroHandFlags *)&hero).v128;
    hero_raise_along_up(&point, &point, (*(HeroHandFlags *)&hero).f628);
    height = (*(HeroHandFlags *)&hero).f624 - (*(HeroHandFlags *)&hero).f628;
    if (height < 0.05f) {
        height = 0.05f;
    }
    moby_set_coll_entry((*(HeroHandFlags *)&hero).obj, 0, &point, (*(HeroHandFlags *)&hero).f644, height);
    lift = (*(HeroHandFlags *)&hero).f644 + 0.05f;
    if ((*(HeroHandFlags *)&hero).w9676 == 4) {
        lift += 0.15f;
    }
    if (hero_hand_blocks_firing() != 0) {
        lift = (*(HeroHandFlags *)&hero).f628;
    }
    point = (*(HeroHandFlags *)&hero).v128;
    hero_raise_along_up(&point, &point, lift);
    height = (*(HeroHandFlags *)&hero).f624 - lift;
    if (height < 0.05f) {
        height = 0.05f;
    }
    moby_set_coll_entry((*(HeroHandFlags *)&hero).obj, 1, &point, (*(HeroHandFlags *)&hero).f644, height);
}
/* localdecomp:end func_L01_004E45C8 */

/* localdecomp:start func_L01_004E4770 */
extern void moby_set_coll_entry(void *, s32, s128 *, f32, f32);
extern void moby_update_bounds(void *);
extern HeroBlock hero;
extern void set_hero_moby_flag_bit0(void);
extern void clear_hero_moby_flag_bit0(void);
extern void copy_memory_aligned(void *, void *, s32);
extern void hero_raise_along_up(u128_t *, u128_t *, f32);
/* The same as `hero_body_moby_sync` for the other body kinds: first sets or clears a flag bit on the
   body moby according to +0x25E5, then copies position, rotation and matrix and places its two
   collision shapes (state 163 moves the first one up as well). */
void hero_alt_body_moby_sync(void) {
    HeroBodySync *ratchet;
    u128_t point;
    f32 lift;

    if ((*(HeroBodySync *)&hero).b25E5 != 0) {
        set_hero_moby_flag_bit0();
    } else {
        clear_hero_moby_flag_bit0();
    }
    ratchet = &(*(HeroBodySync *)&hero);
    ratchet->f25C0->bA8 = 255;
    ratchet->f25C0->q10 = ratchet->q80;
    ratchet->f25C0->qF0 = ratchet->q90;
    copy_memory_aligned(ratchet->f25C0->fC0, ratchet, 48);
    ((void (*)(HeroBodyMoby *))moby_update_bounds)(ratchet->f25C0);
    if (ratchet->h1F0 != 0) {
        return;
    }
    if (ratchet->f25C0->f98 == 0) {
        return;
    }
    point = ratchet->q80;
    hero_raise_along_up(&point, &point, ratchet->f274);
    ((void (*)(HeroBodyMoby *, s32, u128_t *, f32, f32))moby_set_coll_entry)(ratchet->f25C0, 0, &point, ratchet->f284, ratchet->f270 - ratchet->f274);
    lift = ratchet->f284 + 0.05f;
    point = ratchet->q80;
    hero_raise_along_up(&point, &point, lift);
    ((void (*)(HeroBodyMoby *, s32, u128_t *, f32, f32))moby_set_coll_entry)(ratchet->f25C0, 1, &point, ratchet->f284, ratchet->f270 - lift);
    if (ratchet->f25C4 == 163) {
        ((void (*)(HeroBodyMoby *, s32, u128_t *, f32, f32))moby_set_coll_entry)(ratchet->f25C0, 0, &point, ratchet->f284, ratchet->f270 - lift);
    }
}
/* localdecomp:end func_L01_004E4770 */

/* localdecomp:start func_L01_004E48C8 */
#include "vu0.h"

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_4E48C8;

typedef struct {
    V4_4E48C8 f00;
    V4_4E48C8 f10;
    u8 pad20[0x14];
    u16 f34;
    u8 pad36[0x3A];
    f32 f70;
    f32 f74;
    u8 pad78[0x45];
    u8 fBD;
    u8 padBE[0x22];
    V4_4E48C8 fE0;
} M_4E48C8;

typedef struct {
    u8 pad0[0x80];
    V4_4E48C8 pos;
    u8 pad90[0x238];
    f32 f2C8;
    u8 pad2CC[0x6C];
    f32 ground_height;
    u8 pad33C[0x14];
    f32 f350;
    f32 f354;
    u8 pad358[0x16];
    s16 f36E;
    u8 pad370[0xB20];
    f32 light_pitch;
    f32 shadow_z;
    f32 shadow_range;
    u8 padE9C[0x1724];
    M_4E48C8 *f25C0;
    s32 f25C4;
    u8 pad25C8[4];
    s32 state_type;
} HeroShadow;

typedef struct {
    u8 pad0[0x20];
    V4_4E48C8 f20;
} CollResultPoint;

extern s32 level_custom_gravity;
extern CollResultPoint coll_result;
extern u128_t hero_shadow_light_dir;
extern f32 hero_shadow_probe_heights[] __attribute__((section(".sdata")));
extern f32 hero_shadow_probe_angles[] __attribute__((section(".sdata")));
__asm__(".extern D_L01_001DBFC8, 4");
__asm__(".extern D_L01_001DBFD8, 4");

extern int coll_line(char *, char *, int, int, int);
extern f32 vec3_dot(void *, void *);
extern void vec_set_length(void *, void *, f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern f32 fast_atan2(f32, f32);
extern f32 angle_add(f32, f32);
extern f32 angle_sub(f32, f32);
extern void get_moby_light_direction(void *, void *);

/* Updates the body moby's shadow. With level gravity that can turn, or a tilted up axis, it
   probes straight along the up axis; otherwise it casts four probes along the light direction
   and eases the shadow's center height and half-range (+0x70, +0x74) towards the ground found.
   Clears the shadow flag in a few states. */
void hero_shadow_update(void) {
    extern void vec_scale(void *, void *, f32);
    V4_4E48C8 light_dir, from, to;
    f32 target_pitch, pitch_step, f0, f1, f2, half_range, centre_z, bottom_z;
    f32 f20, f21, ground_z, lowest_z, highest_z, light_yaw;
    s32 i, overhead;

    if ((*(HeroShadow *)&hero).state_type == 0x12 || (*(HeroShadow *)&hero).f25C4 == 0x7F || (*(HeroShadow *)&hero).f25C4 == 0x31) {
        if ((*(HeroShadow *)&hero).state_type == 0x12) {
            (*(HeroShadow *)&hero).light_pitch = 1.56f;
        }
        (*(HeroShadow *)&hero).f25C0->f34 &= ~0x400;
        return;
    }

    (*(HeroShadow *)&hero).f25C0->f34 |= 0x400;
    if (level_custom_gravity != 0 || ((*(HeroShadow *)&hero).f25C0->fE0.z < 0.99f && (*(HeroShadow *)&hero).state_type != 0x11)) {
        (*(HeroShadow *)&hero).f25C0->fBD = 0xFF;
        vec_scale(&light_dir, &(*(HeroShadow *)&hero).f25C0->f00, 0.0009765625f);
        vec_scale(&from, &(*(HeroShadow *)&hero).f25C0->fE0, -16.0f);
        vec_add_ab(&from, &light_dir, &from);
        if (coll_line((char *)&light_dir, (char *)&from, 0x22, 0, 0)) {
            vec_sub_ba(&to, &coll_result.f20, &(*(HeroShadow *)&hero).f25C0->f10);
            (*(HeroShadow *)&hero).f25C0->f70 = vec3_dot(&to, &(*(HeroShadow *)&hero).f25C0->fE0);
            (*(HeroShadow *)&hero).f25C0->f74 = (*(HeroShadow *)&hero).f25C0->f00.w * 0.000244140625f;
        } else {
            (*(HeroShadow *)&hero).f25C0->f70 = 0.0f;
            (*(HeroShadow *)&hero).f25C0->f74 = 0.0f;
        }
        (*(HeroShadow *)&hero).light_pitch = 1.56f;
        (*(HeroShadow *)&hero).shadow_z = (*(HeroShadow *)&hero).pos.z;
        (*(HeroShadow *)&hero).shadow_range = 0.12f;
        return;
    }

    (*(HeroShadow *)&hero).f25C0->fBD = 1;
    target_pitch = 1.15f;
    if ((*(HeroShadow *)&hero).f36E != 0 || (*(HeroShadow *)&hero).state_type == 4) {
        target_pitch = 1.56f;
    }
    pitch_step = angle_sub(target_pitch, (*(HeroShadow *)&hero).light_pitch);
    if (pitch_step > 0.052f) {
        pitch_step = 0.052f;
    } else if (pitch_step < -0.052f) {
        pitch_step = -0.052f;
    }
    (*(HeroShadow *)&hero).light_pitch = angle_add((*(HeroShadow *)&hero).light_pitch, pitch_step);
    get_moby_light_direction((*(HeroShadow *)&hero).f25C0, &light_dir);
    light_yaw = fast_atan2(light_dir.x, light_dir.y);
    f21 = fast_cos(light_yaw);
    f20 = fast_sin(light_yaw);
    f0 = fast_cos((*(HeroShadow *)&hero).light_pitch);
    f21 *= f0;
    f20 *= f0;
    light_dir.y = f20;
    light_dir.x = f21;
    light_dir.z = -fast_sin((*(HeroShadow *)&hero).light_pitch);
    *(V4_4E48C8 *)&hero_shadow_light_dir = light_dir;
    ground_z = (*(HeroShadow *)&hero).ground_height;
    if (ground_z < 1.0f) {
        if ((*(HeroShadow *)&hero).f350 >= 1.0f) {
            ground_z = (*(HeroShadow *)&hero).f350;
        } else if ((*(HeroShadow *)&hero).f354 > 1.0f) {
            ground_z = (*(HeroShadow *)&hero).f354;
        } else {
            (*(HeroShadow *)&hero).f25C0->f70 = 0.0f;
            (*(HeroShadow *)&hero).f25C0->f74 = 0.0f;
            (*(HeroShadow *)&hero).shadow_range = 0.0f;
            (*(HeroShadow *)&hero).shadow_z = (*(HeroShadow *)&hero).pos.z;
            return;
        }
    }

    overhead = 0;
    if (fabs_asm((*(HeroShadow *)&hero).light_pitch - 1.56f) < 0.1f) {
        overhead = 1;
    }
    if (!overhead) {
        highest_z = ground_z;
        lowest_z = ground_z;
        for (i = 0; i < 4; i++) {
            f21 = (*(HeroShadow *)&hero).f25C0->f00.w;
            from = (*(HeroShadow *)&hero).pos;
            f21 *= 0.0009765625f;
            from.z += f21;
            f20 = angle_add(light_yaw, hero_shadow_probe_angles[i]);
            from.x += fast_cos(f20) * 0.35f * f21;
            from.y += fast_sin(f20) * 0.35f * f21;
            from.z += hero_shadow_probe_heights[i] * f21;
            vec_set_length(&to, &light_dir, (from.z - ground_z + 0.4f) / -light_dir.z);
            vec_add_ab(&to, &from, &to);
            if (coll_line((char *)&from, (char *)&to, 0x22, 0, 0)) {
                f0 = coll_result.f20.z;
                lowest_z = fmin_asm(lowest_z, f0);
                highest_z = fmax_asm(highest_z, f0);
            }
        }
        half_range = (highest_z - lowest_z) * 0.5f + 0.12f;
        centre_z = (lowest_z + highest_z) * 0.5f;
    } else {
        f2 = 1.0f - (*(HeroShadow *)&hero).f2C8 * (*(HeroShadow *)&hero).f2C8;
        if (f2 > 1.0f) {
            f2 = 1.0f;
        } else if (f2 < 0.0f) {
            f2 = 0.0f;
        }
        centre_z = ground_z;
        half_range = f2 * 0.6f + 0.2f;
    }

    bottom_z = centre_z - half_range;
    (*(HeroShadow *)&hero).shadow_z += (centre_z - (*(HeroShadow *)&hero).shadow_z) * 0.125f;
    (*(HeroShadow *)&hero).shadow_range += (half_range - (*(HeroShadow *)&hero).shadow_range) * 0.125f;
    f2 = (*(HeroShadow *)&hero).shadow_z - (*(HeroShadow *)&hero).shadow_range;
    if (bottom_z < f2) {
        f2 = bottom_z;
    }
    f1 = (*(HeroShadow *)&hero).shadow_z + (*(HeroShadow *)&hero).shadow_range;
    if (f1 < centre_z + half_range) {
        f1 = centre_z + half_range;
    }
    (*(HeroShadow *)&hero).f25C0->f70 = (f1 + f2) * 0.5f - (*(HeroShadow *)&hero).f25C0->f10.z;
    (*(HeroShadow *)&hero).f25C0->f74 = (f1 - f2) * 0.5f;
    if ((*(HeroShadow *)&hero).f25C0->f74 > 1.0f) {
        (*(HeroShadow *)&hero).f25C0->f74 = 1.0f;
    }
}
/* localdecomp:end func_L01_004E48C8 */

/* localdecomp:start func_L01_004E4F30 */
extern HeroBlock hero;


extern f32 approach_float(f32 *, f32, f32);

/* Eases a two-axis stick value towards the negated left stick by at most step a frame, keeps it
   within -1 to 1 and writes it to out_axes. */
void hero_stick_ease(f32 *out_axes, f32 *state, f32 step) {
    f32 target[2];

    target[0] = -(*(HeroStick *)&hero).x2260;
    target[1] = -(*(HeroStick *)&hero).x2264;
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
typedef struct {
    u8 pad0[0x24];
    MobyAnimClass *cls;
    u8 pad28[0x43 - 0x28];
    u8 seq;
    u8 pad44[0x5C - 0x44];
    f32 *blend_rate;
} AnimatedMoby;
typedef struct {
    u8 pad0[0xC00];
    f32 anim_rate;
    f32 anim_key_rate;
    s32 anim_flags;
    s32 anim_blending;
    u8 padC10[0xC18 - 0xC10];
    f32 anim_frame;
    u8 padC1C[0x25C0 - 0xC1C];
    AnimatedMoby *moby;
} HeroAnimRate;
extern f32 approach_float(f32 *, f32, f32);

/* hero_anim_rate_to_frame: the animation rate that reaches `frame` in `ticks`: factor x
   frames left / (ticks x the keyframe's rate), a frame passed counting round the sequence's
   end; with a step other than -1 the rate approaches it by that much a tick. */
void hero_anim_rate_to_frame(f32 frame, f32 ticks, f32 factor, f32 step) {
    f32 now = (*(HeroAnimRate *)&hero).anim_frame;
    f32 left;
    f32 key_rate;
    f32 rate;
    if (now < frame) {
        left = frame - now;
    } else {
        /* a frame passed: round the sequence's end, its keyframes in frames */
        f32 scale = 2.0f;
        if ((*(HeroAnimRate *)&hero).anim_blending == 0) {
            scale = 0.5f / (*(HeroAnimRate *)&hero).anim_key_rate;
        }
        left = frame + (scale * (*(HeroAnimRate *)&hero).moby->cls->seqs[(*(HeroAnimRate *)&hero).moby->seq]->frames - now);
    }
    if (ticks > 0.0f) {
        key_rate = (*(HeroAnimRate *)&hero).anim_key_rate;
        if ((*(HeroAnimRate *)&hero).anim_blending != 0) {
            key_rate = *(*(HeroAnimRate *)&hero).moby->blend_rate;
        }
        rate = (factor * left) / (ticks * key_rate);
        if (step == -1.0f) {
            (*(HeroAnimRate *)&hero).anim_rate = rate;
        } else {
            approach_float(&(*(HeroAnimRate *)&hero).anim_rate, rate, step);
        }
    }
}
/* localdecomp:end func_L01_004E5030 */

/* localdecomp:start func_L01_004E5130 */
#include "vu0.h"
/* The hero's animation fields (include/structs/hero.h; this file declares `hero` as G_4DD4B0). */
typedef struct {
    u8 pad_0[0xC08];
    s32 anim_flags;                /* 0xC08: & 2 probably the sequence's end (structs/hero.h) */
    u8 pad_C0C[0xC18 - 0xC0C];
    f32 anim_frame;                /* 0xC18 */
    f32 anim_step;                 /* 0xC1C: last tick's step */
} HeroAnimStep;
extern HeroBlock hero;
/* anim_table_over_step: frac(frame) x table[frame] + (step - frac(frame)) x table[frame - 1], from
   the hero's animation frame and last tick's step; frame - 1 wraps to the table's end, or is the
   last entry while anim_flags has 2. */
f32 anim_table_over_step(f32 *table, s32 length) {
    HeroAnimStep *ratchet = (HeroAnimStep *)&hero;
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
typedef struct { f32 v[4]; } __attribute__((aligned(16))) Vec_004E51A0;
extern Vec_004E51A0 hero_rotation;
/* NOTE: file prototype at L01_004E2988.c:669 is void(void *); needs (void *, f32, f32, f32) */
void hero_rotate_about_point(void *pivot, f32 roll, f32 pitch, f32 yaw) {
    extern void matrix_from_angles(void *, void *);
    extern void vec4_transform(void *, void *, void *);
    extern void mat4_multiply(void *, void *, void *);
    extern void matrix_to_angles(void *, void *);
    Vec_004E51A0 local_pivot;
    Vec_004E51A0 pivot_before, pivot_after, shift;
    Vec_004E51A0 a[4], turn[4], angles;
    Vec_004E51A0 *matrix = a;
    *(u128_t *)&local_pivot = *(u128_t *)pivot;
    matrix_from_angles(matrix, &hero_rotation);
    vec4_transform(&pivot_before, &local_pivot, matrix);
    angles.v[0]=roll; angles.v[1]=pitch; angles.v[2]=yaw;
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
typedef int u128_4E52E0 __attribute__((mode(TI)));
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
    u8 pad0[0x10];
    u128_4E52E0 pos;
    u8 pad20[0x24 - 0x20];
    JointedMobyClass *cls;
    u8 pad28[0x2C - 0x28];
    f32 scale;
    u8 pad30[0xC0 - 0x30];
    u8 rotation[0x30];
} PosedMoby;
typedef struct {
    u128_4E52E0 rows[4];
} JointMatrix;
extern s32 hero_moby[];
extern s32 hero_attach_matrix_ids[9] __attribute__((section(".sdata")));
extern s32 hero_attach_joint_ids[] __attribute__((section(".sdata")));
extern s32 game_mode_current;
extern JointMatrix D_L01_00251420[];
extern u128_4E52E0 D_L01_002F4820[];
extern AnimJointPose anim_pose_rotations[];
extern JointMatrix hero_attach_mats[];
extern void vec4_set_ones(void *mtx);
extern void anim_moby_joints_to_scratch(PosedMoby *moby);
extern void anim_joint_poses_pack(void *anim, void *out, s32 joint_count);
extern void anim_joint_poses_to_matrices(s32 joint_count, JointMatrix *world, f32 scale);
extern void vec_set_length(void *dst, void *src, f32 scale);
extern void mat4_from_mat3(void *dst, void *src);

/* hero_attach_matrices: poses the hero (his moby, or `moby`) into the scratchpad and copies
   nine of its joint matrices (joints 56, 55, 99, 93, 7, 5, 54, 3, 5, from `hero_attach_joint_ids`) to
   hero_attach_mats (`hero_attach_mats`), where his item mobys are placed. */
void hero_attach_matrices(PosedMoby *moby) {
    u128_4E52E0 saved[2];
    JointMatrix world;
    s32 i;

    if (moby == 0) {
        moby = (PosedMoby *)hero_moby[0];
    }
    /* the joints' matrix numbers, looked up once */
    if (hero_attach_matrix_ids[0] == 0) {
        u8 **joints = moby->cls->joint_list->joints;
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
        u128_4E52E0 *first = &D_L01_002F4820[0];
        u128_4E52E0 *second = &D_L01_002F4820[11];
        saved[0] = *first;
        saved[1] = *second;
        vec4_set_ones(first);
        vec4_set_ones(second);
    }
    anim_moby_joints_to_scratch(moby);
    /* his joint matrices, into the scratchpad */
    anim_joint_poses_pack(anim_pose_rotations, (void *)0x70000000, moby->cls->joint_count);
    if (game_mode_current == 2 || game_mode_current == 6 || game_mode_current == 5) {
        vec_set_length(&D_L01_00251420[0], &D_L01_00251420[0], 0.00999999978f);
        vec_set_length(&D_L01_00251420[1], &D_L01_00251420[1], 0.00999999978f);
    } else {
        D_L01_002F4820[0] = saved[0];
        D_L01_002F4820[11] = saved[1];
    }
    /* to the world: his rotation, his position, his scale (1/1024 units) */
    mat4_from_mat3(&world, moby->rotation);
    world.rows[3] = moby->pos;
    anim_joint_poses_to_matrices(moby->cls->joint_count, &world, moby->scale * 0.0009765625f);
    for (i = 0; i < 9; i++) {
        copy_qwords((s32)&hero_attach_mats[i], (S_4DBFE8_Ent *)((JointMatrix *)0x70000000 + hero_attach_matrix_ids[i]),
                      0x40);
    }
}
/* localdecomp:end func_L01_004E52E0 */

/* localdecomp:start func_L01_004E5520 */



extern AnimJointPose anim_pose_rotations[];
extern AnimJointPose anim_pose_scales[];
extern AnimJointPose anim_pose_offsets[];
extern u64l pack_vector_s16(u8 *, f32);

/* Builds a one-frame animation pose from the joints named in a negative-terminated list:
   rotations first (with extra_rotations identity entries appended), then scales that are not 1,
   then translations that differ from the class's own, and fills in the header counts and
   offsets. Entry 0 of the list is skipped. */
void build_pose_frame(s32 *joint_list, AnimPoseFrame *frame, u8 *moby_class, s32 extra_rotations) {
    u64l *dst;
    u64l *q;
    s32 rotation_count, scale_count, offset_count, j, k, rotation_bytes, i, scaled_count;
    u64l offset;

    frame->x10 = 0x7FFF000000000000;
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
        if (offset != (pack_vector_s16(*(u8 **)(moby_class + 24) + j * 16, 1.0f) & 0xFFFFFFFFFFFF)) {
            *dst = offset;
            offset_count++;
            ((u16 *)dst)[3] = j;
            dst++;
        }
    }
    if ((s32)dst & 0xF) {
        *dst++ = 0;
    }
    frame->h0 = 0;
    frame->h2 = 0;
    frame->h4 = 0;
    q = dst - 2;
    frame->h6 = ((s32)q - (s32)frame) >> 4;
    frame->h8 = rotation_bytes;
    frame->hA = scale_count;
    frame->hC = scaled_count * 8;
    frame->hE = offset_count;
}
/* localdecomp:end func_L01_004E5520 */

/* localdecomp:start func_L01_004E5748 */
typedef struct {
 u8 pad0[0x80]; f32 x; f32 y;
 u8 pad88[0x350-0x88]; f32 z;
 u8 pad354[0x9C4-0x354]; s16 counter;
} HeroWadingRipples;
extern HeroBlock hero;
/* Counts frames and, when the count passes the threshold, spawns a ripple on the water near the
   hero, then restarts the count at a random value below period. */
void hero_wading_ripples(s32 period, s32 threshold) {
 extern f32 rand_range(f32, f32);
 extern s32 rand_below(s32);
 extern void particle_spawn_ripple(f32 *, f32 *, s32, f32, f32);
 f32 position[4];
 f32 size;

 HeroWadingRipples *ratchet = (HeroWadingRipples *)&hero;
 ratchet->counter++;
 if (threshold < ratchet->counter) {
  f32 low = -0.05f;
  f32 high = 0.05f;
  position[0] = ratchet->x + rand_range(low, high);
  position[1] = ratchet->y + rand_range(low, high);
  position[2] = ratchet->z;
  size = rand_range(0.4f, 0.6f);
  particle_spawn_ripple(position, &ratchet->z, -1, size, 5250.0f);
  ratchet->counter = rand_below(period);
 }
}
/* localdecomp:end func_L01_004E5748 */

/* localdecomp:start func_L01_004E5840 */
extern HeroBlock hero;
extern f32 angle_add(f32, f32);
extern f32 angle_sub(f32, f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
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

    ticks = (*(HeroWake *)&hero).counter + 1;
    (*(HeroWake *)&hero).counter = ticks;
    if (threshold < (s16)ticks) {
        for (i = 0; i < 2; i++) {
            if (i == 0)
                side_angle = angle_add((*(HeroWake *)&hero).angle, 0.785398006f);
            else
                side_angle = angle_sub((*(HeroWake *)&hero).angle, 0.785398006f);
            velocity[0] = fast_cos(side_angle) * 0.0120000007f;
            velocity[1] = fast_sin(side_angle) * 0.0120000007f;
            position[0] = (*(HeroWake *)&hero).x + velocity[0] * 18.0f;
            position[1] = (*(HeroWake *)&hero).y + velocity[1] * 18.0f;
            position[2] = (*(HeroWake *)&hero).z;
            velocity[2] = 0.0f;
            velocity[0] = velocity[0] - fast_cos((*(HeroWake *)&hero).angle) * 0.0300000012f;
            velocity[1] = velocity[1] - fast_sin((*(HeroWake *)&hero).angle) * 0.0300000012f;
            size = rand_range(0.4f, 0.5f);
            spin = i == 0 ? 2.0f : -2.0f;
            particle_spawn_spinning_puff(position, velocity, &(*(HeroWake *)&hero).z, size, spin);
            (*(HeroWake *)&hero).counter = period == 0 ? 0 : rand_below((int)period);
        }
    }
}
/* localdecomp:end func_L01_004E5840 */

/* localdecomp:start func_L01_004E5A20 */
extern HeroWaterDrops hero_004E5A20;
extern f32 rand_range(f32, f32);
extern f32 rand_angle(void);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern s32 rand_int(s32, s32);
extern s32 rand_below(s32);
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
        hero_004E5A20.counter = rand_below(period);
    }
}
/* localdecomp:end func_L01_004E5A20 */

/* localdecomp:start func_L01_004E5C08 */
typedef struct {
    u8 pad0[0x80]; f32 pos[4];
    u8 pad90[0x110-0x90]; f32 velocity[4];
    u8 pad120[0x170-0x120]; f32 speed;
    u8 pad174[0x25C0-0x174]; u8 *moby; s32 state;
} HeroMotionParticles;
/* Spawns count particles at the hero with a share of his velocity plus jitter: around his
   position (source 0), or alternately at two points of his moby (source 1 or 2). use_sparks
   picks a warm-tinted spark instead of a bubble. */
void hero_spawn_motion_particles(s32 count, s32 source, s32 use_sparks)
{
    extern f32 rand_range(f32, f32);
    extern void moby_point_position(u8 *, s32, u128_t *);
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
            if ((i & 1) == 0) moby_point_position(ratchet->moby, 0, (u128_t *)position);
            else moby_point_position(ratchet->moby, 14, (u128_t *)position);
        } else if (source == 2) {
            if ((i & 1) == 0) moby_point_position(ratchet->moby, 23, (u128_t *)position);
            else moby_point_position(ratchet->moby, 22, (u128_t *)position);
        }
        *(u128_t *)velocity = *(u128_t *)((u8 *)&hero + 0x110);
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
typedef struct { f32 x,y,z,w; } __attribute__((aligned(16))) Vec_004E5EB8;
extern HeroBlock hero;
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
    Vec_004E5EB8 position;
    f32 angle, radius, size;
    s32 mode, life;
    s32 n;
    if(ring) {
        f32 *hero_pos=(f32 *)((u8 *)&hero+0x80);
        *(u128_t *)v=*(u128_t *)hero_pos;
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
    u8 p0[0x80]; s128 position; f32 rotation[4];
    u8 pA0[0x1B8-0xA0]; s32 timer;
    u8 p1BC[0x4EC-0x1BC]; s16 puff_timer; s16 spark_timer;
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
        *(s128 *)position = *(s128 *)((u8 *)spark_timer - 0x46E);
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
        s128 *hero_pos;
        f32 *puff_velocity;
        fade = (f32)(33 - *(s32 *)((u8 *)spark_timer - 0x336)) / 33.0f;
        if (fade > 1.0f) fade = 1.0f;
        if (fade < 0.0f) fade = 0.0f;
        intensity = (s32)(fade * 240.0f);
        if (intensity > 160) intensity = 160;
        if (intensity < 32) intensity = 32;
        color = (intensity << 24) | 0xC0F0;
        hero_pos = (s128 *)((u8 *)spark_timer - 0x46E);
        puff_velocity = velocity;
        for (i = 56; i >= 0; i--) {
            a = (s32)(rand_range(4200.0f, 7350.0f) / 1000.0f);
            b = (s32)(rand_range(21000.0f, 31500.001953125f) / 1000.0f);
            alpha = rand_range(0.003000000259f, 0.01140000112f);
            *(s128 *)position = *hero_pos;
            r1 = rand_angle();
            r2 = rand_angle();
            dir_from_angles(puff_velocity, alpha, r1, r2);
            particle_spawn_smoke_puff(position, puff_velocity, color, 0x70F0, 33, a, b, 1);
        }
        ((HeroBurn *)&hero)->puff_timer = rand_int(2, 6);
    }
}
/* localdecomp:end func_L01_004E60E8 */

/* localdecomp:start func_L01_004E6390 */
extern JointSpringBytes hero_joint_springs[];
/* Sets the gain and damping of the hero's root joint spring. */
void hero_root_spring_set_gains(f32 gain, f32 damping) {
    (*(HeroRootSpringGains *)&hero_joint_springs).a = gain;
    (*(HeroRootSpringGains *)&hero_joint_springs).b = damping;
}
/* localdecomp:end func_L01_004E6390 */

/* localdecomp:start func_L01_004E63A8 */
extern JointSpringBytes hero_joint_springs[];
/* Sets the gain and damping of the hero's waist joint spring. */
void hero_waist_spring_set_gains(f32 gain, f32 damping) {
    (*(HeroWaistSpringGains *)&hero_joint_springs).a = gain;
    (*(HeroWaistSpringGains *)&hero_joint_springs).b = damping;
}
/* localdecomp:end func_L01_004E63A8 */

/* localdecomp:start func_L01_004E63C0 */
extern JointSpringBytes hero_joint_springs[];
/* Sets the gain and damping of the hero's chest joint spring. */
void hero_chest_spring_set_gains(f32 gain, f32 damping) {
    (*(HeroChestSpringGains *)&hero_joint_springs).a = gain;
    (*(HeroChestSpringGains *)&hero_joint_springs).b = damping;
}
/* localdecomp:end func_L01_004E63C0 */

/* localdecomp:start func_L01_004E63D8 */
extern JointSpringBytes hero_joint_springs[];
/* Sets the gain and damping of the hero's neck joint spring. */
void hero_neck_spring_set_gains(f32 gain, f32 damping) {
    (*(HeroNeckSpringGains *)&hero_joint_springs).a = gain;
    (*(HeroNeckSpringGains *)&hero_joint_springs).b = damping;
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
typedef struct {
    u8 pad0[0x60];
    f32 target_x;
    f32 target_y;
    f32 target_z;
    u8 pad6C[0xA4 - 0x6C];
    f32 gain;
    f32 damping;
    f32 one;
} Spring_4E64C0;
/* the hero's joint springs (43, from `hero_joint_springs`) */
typedef struct {
    Spring_4E64C0 root;
    Spring_4E64C0 waist;
    Spring_4E64C0 others[6];
    Spring_4E64C0 other_clavicle;
    Spring_4E64C0 gun_clavicle;
} Springs_4E64C0;
typedef struct {
    u8 pad0[0x204];
    f32 radius;
} HeroCylinder;
typedef struct {
    u8 pad0[0x222];
    s16 no_gun_raise;
    u8 pad224[0x15A0 - 0x224];
    f32 look_cam_pitch;
    u8 pad15A4[0x16B0 - 0x15A4];
    s32 camera_mode;
    u8 pad16B4[0x25E9 - 0x16B4];
    u8 firing;
    u8 pad25EA[0x25EC - 0x25EA];
    u8 hold_type; /* 0 none, 1 one hand, 2 both */
    u8 pad25ED[0x25F0 - 0x25ED];
    u8 no_hold; /* on ledges */
    u8 pad25F1[0x2874 - 0x25F1];
    s16 arm_raised;
} HeroGunArm;
extern HeroCylinder hero_position;
extern s32 coll_hit_moby[];
extern s32 moby_is_class_500_to_540(s32 moby);
extern int hero_wall_probe(float *out, float scale, float amount);

/* hero_gun_arm_raise: with a gun in hand, a ray 0.57 u up (0.7 firing) to 1.3 u ahead; a hit
   raises the gun arm by -70 deg x 1.25 x (1.3 - d) / 1.3, clamped to -30..-70 deg, and sets
   gun_arm_raised. In lock-strafe the arm follows the camera pitch (-80..45 deg) instead. Past
   35 deg the waist bends back for the rest; items 0x3F and 0x97 roll the arm too. */
void hero_gun_arm_raise(void) {
    f32 pitch;
    f32 roll;
    f32 height;
    s32 item;

    (*(HeroGunArm *)&hero).arm_raised = 0;
    if ((*(HeroGunArm *)&hero).hold_type == 0 || (*(HeroGunArm *)&hero).no_gun_raise != 0 ||
        (*(HeroGunArm *)&hero).no_hold != 0) {
        return;
    }
    /* the ray: 0.57 u up, 0.7 firing, to 1.3 u ahead */
    height = (*(HeroGunArm *)&hero).firing ? 0.699999988f : 0.569999993f;
    pitch = 0.0f;
    if (hero_wall_probe(0, height, 1.29999995f)) {
        /* firing with a target that passes `moby_is_class_500_to_540`, the arm stays level but raised */
        if (!(*(HeroGunArm *)&hero).firing || coll_hit_moby[0] == 0 || !moby_is_class_500_to_540(coll_hit_moby[0])) {
            f32 d = vec_distance((char *)&hero_position, coll_hit_point_l01) - hero_position.radius;
            pitch = (1.29999995f - d) / 1.29999995f * 1.25f * -1.22173047f;
            if (pitch > -0.52359879f) {
                pitch = -0.52359879f;
            }
            if (pitch < -1.22173047f) {
                pitch = -1.22173047f;
            }
        }
        (*(HeroGunArm *)&hero).arm_raised = 1;
    }
    /* lock-strafe: the camera's pitch, where it raises the arm more */
    if ((*(HeroGunArm *)&hero).camera_mode == 1) {
        f32 down = -1.39626336f;
        f32 up = 0.785398185f;
        f32 camera = (*(HeroGunArm *)&hero).look_cam_pitch;
        if ((*(HeroGunArm *)&hero).arm_raised == 0 || camera < pitch) {
            pitch = camera;
            if (pitch > up) {
                pitch = up;
            } else if (pitch < down) {
                pitch = down;
            }
            (*(HeroGunArm *)&hero).arm_raised = 0;
        }
    }
    if (pitch == 0.0f) {
        return;
    }
    /* past 35 deg up the waist bends back for the rest */
    if (pitch < -0.610865235f) {
        (*(Springs_4E64C0 *)hero_joint_springs).waist.gain = 0.0720000044f;
        (*(Springs_4E64C0 *)hero_joint_springs).waist.damping = 0.432000041f;
        (*(Springs_4E64C0 *)hero_joint_springs).waist.target_y = angle_sub(pitch, -0.610865235f);
        pitch = -0.610865235f;
    }
    (*(Springs_4E64C0 *)hero_joint_springs).gun_clavicle.gain = 0.0720000044f;
    (*(Springs_4E64C0 *)hero_joint_springs).gun_clavicle.damping = 0.432000041f;
    roll = 0.0f;
    item = hero_item_in_slot(0);
    /* items 0x3F and 0x97 roll the arm too */
    if (item == 0x3F || item == 0x97) {
        roll = pitch * 0.00997330993f;
        if (roll > 0.69813168f) {
            roll = 0.69813168f;
        }
    }
    (*(Springs_4E64C0 *)hero_joint_springs).gun_clavicle.target_y = pitch;
    (*(Springs_4E64C0 *)hero_joint_springs).gun_clavicle.target_x = roll;
    /* a gun in both hands: the other clavicle too */
    if ((*(HeroGunArm *)&hero).hold_type == 2) {
        (*(Springs_4E64C0 *)hero_joint_springs).other_clavicle.gain = (*(Springs_4E64C0 *)hero_joint_springs).gun_clavicle.gain;
        (*(Springs_4E64C0 *)hero_joint_springs).other_clavicle.damping = (*(Springs_4E64C0 *)hero_joint_springs).gun_clavicle.damping;
        (*(Springs_4E64C0 *)hero_joint_springs).other_clavicle.target_y = pitch;
        (*(Springs_4E64C0 *)hero_joint_springs).other_clavicle.target_x = roll;
    }
}
/* localdecomp:end func_L01_004E64C0 */

/* localdecomp:start func_L01_004E67C0 */
/* Clears the hero's glance pitch and yaw and the four pairs of values at +0x1194. */
void hero_glance_reset(void) {
    u8 *ratchet = (u8 *)&hero;
    u8 *pair;
    s32 i;

    *(s32 *)(ratchet + 0x1174) = 0;
    *(s32 *)(ratchet + 0x1178) = 0;
    pair = ratchet;
    for (i = 3; i >= 0; i--) {
        *(s32 *)(pair + 0x1194) = 0;
        *(s32 *)(pair + 0x1198) = 0;
        pair += 0x10;
    }
}
/* localdecomp:end func_L01_004E67C0 */

/* localdecomp:start func_L01_004E67F8 */
typedef struct {
    u8 pad0[0x60];
    f32 target_x;
    f32 target_y;
    f32 target_z;
    u8 pad6C[0xA4 - 0x6C];
    f32 gain;
    f32 damping;
    f32 one; /* the joint's scale */
} JointSpring;
/* the hero's joint springs (43, from `hero_joint_springs`) */
typedef struct {
    JointSpring root;
    JointSpring waist;
    JointSpring chest;
    JointSpring neck;
    JointSpring others[13];
    JointSpring head;
    JointSpring clank;
} HeroJointSprings;
typedef struct {
    u8 pad0[0x43];
    u8 sequence;
} Moby_4E67F8;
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
    Moby_4E67F8 *body_moby;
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
extern f32 approach_float(f32 *, f32, f32);
extern void hero_glance_reset(void);
extern void hero_waist_spring_set_gains(f32 a, f32 b);
extern void hero_neck_spring_set_gains(f32 a, f32 b);
extern s32 rand_int(s32, s32);
extern s32 hero_item_in_slot(s32 slot);
extern s32 timer_tick(s32 *timer);
extern f32 rand_range(f32, f32);
extern f32 rand_range_signed(f32 a, f32 b);
extern f32 lerp(f32 a, f32 b, f32 t);

/* hero_idle_glance: idle glances on the neck and waist springs at random targets and times;
   firing or with a gun target, zeroes them (gains 0.0432, 0.288); facing a wall close ahead,
   looks up at it. */
void hero_idle_glance(void) {
    s32 turn_waist;
    f32 pitch;
    f32 cap;
    f32 t;
    s32 timer;

    if (cheat_big_clank != 0 && (*(HeroIdleGlance *)&hero).back_clank != 0) {
        (*(HeroJointSprings *)hero_joint_springs).clank.one = big_clank_scale;
    }
    (*(HeroJointSprings *)hero_joint_springs).head.one = hero_head_scale;
    if (cheat_big_head != 0) {
        approach_float(&hero_head_scale, 1.57000005f, 0.0500000007f);
    } else {
        approach_float(&hero_head_scale, 0.875f, 0.0500000007f);
    }
    if ((*(HeroIdleGlance *)&hero).idle_time <= 16) {
        return;
    }
    if ((*(HeroIdleGlance *)&hero).firing != 0 || (*(HeroIdleGlance *)&hero).aim_target != 0) {
        hero_glance_reset();
        hero_neck_spring_set_gains(0.0432000011f, 0.288000017f);
        hero_waist_spring_set_gains(0.0432000011f, 0.288000017f);
        (*(HeroIdleGlance *)&hero).glance_timer = rand_int(75, 100);
        (*(HeroIdleGlance *)&hero).fidget_delay = rand_int(75, 100);
        return;
    }
    /* a wall close ahead: looks up at it */
    if ((*(HeroIdleGlance *)&hero).wall_valid != 0 && (*(HeroIdleGlance *)&hero).wall_distance > 1.39999998f &&
        (*(HeroIdleGlance *)&hero).wall_height > 1.0f) {
        hero_neck_spring_set_gains(0.0216000006f, 0.432000041f);
        /* 11 deg and 1.5 deg a unit away, at most 27 deg */
        pitch = (*(HeroIdleGlance *)&hero).wall_distance * 1.5f * 0.0174532924f + 0.191986218f;
        if (pitch > 0.471238881f) {
            pitch = 0.471238881f;
        }
        cap = (1.0f - (*(HeroIdleGlance *)&hero).wall_clearance) * 35.0f * 0.0174532924f;
        if (cap < pitch) {
            pitch = cap;
        }
        (*(HeroJointSprings *)hero_joint_springs).neck.target_y = pitch;
        hero_waist_spring_set_gains(0.0115200011f, 0.432000041f);
        (*(HeroJointSprings *)hero_joint_springs).waist.target_y = (*(HeroJointSprings *)hero_joint_springs).neck.target_y * 0.699999988f;
        return;
    }
    turn_waist = hero_item_in_slot(0) != 0x2F;
    if ((*(HeroIdleGlance *)&hero).state != 0) {
        return;
    }
    if (!((*(HeroIdleGlance *)&hero).body_moby->sequence < 3 || (*(HeroIdleGlance *)&hero).body_moby->sequence == 0x35) ||
        (*(HeroIdleGlance *)&hero).look_at != 0) {
        return;
    }
    if ((*(HeroIdleGlance *)&hero).body_moby->sequence == 1 || (*(HeroIdleGlance *)&hero).body_moby->sequence == 2) {
        (*(HeroIdleGlance *)&hero).glance_timer = rand_int(33, 58);
    }
    /* a new glance when the timer runs out */
    if (timer_tick(&(*(HeroIdleGlance *)&hero).glance_timer) != 0) {
        (*(HeroIdleGlance *)&hero).glance_pitch = -rand_range(-0.157079637f, 0.436332315f);
        if ((*(HeroIdleGlance *)&hero).wall_height < 1.5f) {
            (*(HeroIdleGlance *)&hero).glance_yaw = rand_range_signed(0.872664630f, 1.22173047f);
        } else {
            (*(HeroIdleGlance *)&hero).glance_yaw = rand_range_signed(0.349065840f, 0.994837642f);
        }
        t = rand_range(0.0f, 1.0f);
        (*(HeroIdleGlance *)&hero).glance_gain = lerp(0.0149999997f, 0.00700000022f, t);
        (*(HeroIdleGlance *)&hero).glance_damping = lerp(0.289999992f, 0.300000012f, t);
        /* 75-167 frames to the next, and up to 67 more the longer it lasts */
        timer = rand_int(75, 167);
        t *= 67.0f;
        (*(HeroIdleGlance *)&hero).glance_timer = timer + (s32)t;
    }
    if ((*(HeroIdleGlance *)&hero).body_moby->sequence == 1 || (*(HeroIdleGlance *)&hero).body_moby->sequence == 2) {
        if ((*(HeroIdleGlance *)&hero).glance_yaw > 0.349065840f) {
            (*(HeroIdleGlance *)&hero).glance_yaw = 0.349065840f;
        } else if ((*(HeroIdleGlance *)&hero).glance_yaw < -0.349065840f) {
            (*(HeroIdleGlance *)&hero).glance_yaw = -0.349065840f;
        }
        if ((*(HeroIdleGlance *)&hero).glance_pitch > 0.261799395f) {
            (*(HeroIdleGlance *)&hero).glance_pitch = 0.261799395f;
        }
        if ((*(HeroIdleGlance *)&hero).glance_pitch < 0.0f) {
            (*(HeroIdleGlance *)&hero).glance_pitch = 0.0f;
        }
    }
    hero_neck_spring_set_gains((*(HeroIdleGlance *)&hero).glance_gain, (*(HeroIdleGlance *)&hero).glance_damping);
    (*(HeroJointSprings *)hero_joint_springs).neck.target_z = (*(HeroIdleGlance *)&hero).glance_yaw;
    (*(HeroJointSprings *)hero_joint_springs).neck.target_y = (*(HeroIdleGlance *)&hero).glance_pitch;
    if (turn_waist) {
        hero_waist_spring_set_gains(0.0115200011f, 0.432000041f);
        (*(HeroJointSprings *)hero_joint_springs).waist.target_z = (*(HeroJointSprings *)hero_joint_springs).neck.target_z * 0.519999981f;
        (*(HeroJointSprings *)hero_joint_springs).waist.target_y = (*(HeroJointSprings *)hero_joint_springs).neck.target_y * 0.550000012f;
    }
}
/* localdecomp:end func_L01_004E67F8 */

/* localdecomp:start func_L01_004E6D10 */
/* Does nothing. */
void func_L01_004E6D10(void) {

}
/* localdecomp:end func_L01_004E6D10 */

/* localdecomp:start func_L01_004E6D18 */
/* The pitch's fabs is the game's fabs_asm (include/vu0.h): retail loads the 50 deg limit before
   the abs.s and keeps it out of the delay slot. */
#include "vu0.h"
typedef union {
    s128 q;
    struct {
        f32 x;
        f32 y;
        f32 z;
        f32 w;
    } v;
} V_4E6D18;
typedef struct {
    u8 pad0[0x60];
    f32 target_x;
    f32 target_y;
    f32 target_z;
    u8 pad6C[0xB0 - 0x6C];
} Spring_4E6D18;
/* the hero's joint springs (43, from `hero_joint_springs`) */
typedef struct {
    Spring_4E6D18 root;
    Spring_4E6D18 waist;
    Spring_4E6D18 chest;
    Spring_4E6D18 neck;
} Springs_4E6D18;
/* a moby's damage record (`moby_damage_record`) */
typedef struct {
    u8 pad0[0x10];
    f32 height;
    u8 pad14[0x28 - 0x14];
    u8 range;
    u8 priority;
    u8 height8; /* in eighths of a unit */
} MobyDamageRecord;
typedef struct {
    u8 pad0[0x10];
    V_4E6D18 pos;
    u8 pad20[0x43 - 0x20];
    u8 sequence;
} LookTargetMoby;
typedef struct {
    u8 pad0[0x80];
    V_4E6D18 pos;
    V_4E6D18 rot;
    u8 padA0[0x1DC - 0xA0];
    s16 timer_1fc;
    u8 pad1DE[0xBD8 - 0x1DE];
    LookTargetMoby *aim_target;
    u8 padBDC[0x1430 - 0xBDC];
    LookTargetMoby *lockon_target;
    u8 pad1434[0x25C0 - 0x1434];
    LookTargetMoby *body_moby;
    s32 state;
    u8 pad25C8[0x25CC - 0x25C8];
    s32 state_type;
    u8 pad25D0[0x25E9 - 0x25D0];
    u8 firing;
    u8 pad25EA[0x27FC - 0x25EA];
    LookTargetMoby *look_at;
} HeroHeadLook;
extern s32 frame_counter; /* the frame counter */
extern LookTargetMoby *target_mobys[]; /* what he may look at, to a 0 */
extern MobyDamageRecord *moby_damage_record(LookTargetMoby *moby);
extern f32 vec_distance_xy(void *a, void *b);
extern f32 fast_atan2(f32 x, f32 y);
extern f32 angle_between(f32 a, f32 b);
extern f32 angle_sub(f32, f32);
extern void hero_point_local(f32 forward, f32 left, f32 up, V_4E6D18 *out, s32 add_position);
extern void hero_raise_along_up(s128 *, s128 *, f32);
extern int coll_line(char *first, char *second, int mode, int flag, int extra);
extern void hero_waist_spring_set_gains(f32 a, f32 b);
extern void hero_chest_spring_set_gains(f32 a, f32 b);
extern void hero_neck_spring_set_gains(f32 a, f32 b);

/* hero_head_look: in state types 0, 1, 2, 4 and 7, turns the upper chest and waist to the
   gun's target (yaw within 59 deg, pitch from 25 deg up to 35 deg down), or the neck to the
   nearest thing on the look-at list, picked every 7th frame. */
void hero_head_look(void) {
    s32 gun;
    s32 i;
    LookTargetMoby *moby;
    LookTargetMoby *best;
    MobyDamageRecord *record;
    LookTargetMoby *aim;
    MobyDamageRecord *aim_record;
    f32 best_score;
    f32 best_priority;
    f32 distance;
    f32 yaw;
    f32 pitch;
    f32 score;
    f32 turn;
    f32 tilt;
    f32 priority;
    V_4E6D18 target;
    V_4E6D18 eye;

    /* a gun target, unless locked on to something */
    gun = (*(HeroHeadLook *)&hero).aim_target != 0 && (*(HeroHeadLook *)&hero).lockon_target == 0;
    if ((*(HeroHeadLook *)&hero).state_type != 1 && (*(HeroHeadLook *)&hero).state_type != 4 &&
        (*(HeroHeadLook *)&hero).state_type != 2 && (*(HeroHeadLook *)&hero).state_type != 7 &&
        (*(HeroHeadLook *)&hero).state_type != 0) {
        (*(HeroHeadLook *)&hero).aim_target = 0;
        (*(HeroHeadLook *)&hero).look_at = 0;
        return;
    }
    if ((*(HeroHeadLook *)&hero).state == 0x2E) {
        return;
    }
    if ((*(HeroHeadLook *)&hero).firing != 0) {
        (*(HeroHeadLook *)&hero).look_at = 0;
    }
    if (!gun) {
        if ((*(HeroHeadLook *)&hero).body_moby->sequence == 0x4A) {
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
                distance = vec_distance_xy(&(*(HeroHeadLook *)&hero).pos, &moby->pos);
                if (distance > record->range) {
                    continue;
                }
                /* within 90 deg of where he faces */
                yaw = angle_between(fast_atan2(moby->pos.v.x - (*(HeroHeadLook *)&hero).pos.v.x,
                                                  moby->pos.v.y - (*(HeroHeadLook *)&hero).pos.v.y),
                                    (*(HeroHeadLook *)&hero).rot.v.z);
                if (yaw > 1.57079637f) {
                    continue;
                }
                /* and 50 deg up or down */
                pitch = fast_atan2(vec_distance_xy(&moby->pos, &(*(HeroHeadLook *)&hero).pos),
                                      (*(HeroHeadLook *)&hero).pos.v.z - moby->pos.v.z);
                if (fabs_asm(pitch) > 0.872664630f) {
                    continue;
                }
                score = yaw * distance + distance;
                /* the one he looks at already is 1.5 u nearer */
                if (moby == (*(HeroHeadLook *)&hero).look_at) {
                    score -= 1.5f;
                    if (score < 0.0f) {
                        score = 0.0f;
                    }
                }
                priority = record->priority;
                if (priority > best_priority || score < best_score) {
                    if (best_priority < priority) {
                        best_priority = priority;
                    }
                    best_score = score;
                    best = moby;
                }
            }
            (*(HeroHeadLook *)&hero).look_at = best;
        }
        /* within 50 u, and nothing between */
        if ((*(HeroHeadLook *)&hero).look_at != 0 &&
            vec_distance_xy(&(*(HeroHeadLook *)&hero).pos, &(*(HeroHeadLook *)&hero).look_at->pos) < 50.0f) {
            hero_point_local(0.0f, 0.0f, 1.20000005f, &target, 1);
            eye = (*(HeroHeadLook *)&hero).look_at->pos;
            hero_raise_along_up(&eye.q, &eye.q, 0.5f);
            if (coll_line((char *)&target, (char *)&eye, 2, 0, 0) != 0) {
                (*(HeroHeadLook *)&hero).look_at = 0;
            }
        }
    }
    if ((*(HeroHeadLook *)&hero).look_at != 0 || gun) {
        aim = (*(HeroHeadLook *)&hero).look_at;
        if (gun) {
            aim = (*(HeroHeadLook *)&hero).aim_target;
        }
        target = aim->pos;
        /* raised by its damage record's height */
        aim_record = moby_damage_record(aim);
        if (aim_record != 0) {
            if (gun) {
                target.v.z += aim_record->height;
            } else {
                target.v.z += aim_record->height8 * 0.125f;
            }
        }
        if (gun) {
            hero_point_local(0.5f, 0.0f, 0.550000012f, &eye, 1);
        } else {
            hero_point_local(0.300000012f, 0.0f, 0.850000024f, &eye, 1);
        }
        turn = angle_sub(fast_atan2(target.v.x - eye.v.x, target.v.y - eye.v.y), (*(HeroHeadLook *)&hero).rot.v.z);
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
        if ((*(HeroHeadLook *)&hero).timer_1fc >= 23) {
            if (turn > 0.296705961f) {
                turn = 0.296705961f; /* 17 deg */
            } else if (turn < -0.296705961f) {
                turn = -0.296705961f;
            }
            tilt = 0.0f;
        }
        if (gun) {
            hero_chest_spring_set_gains(0.0532800034f, 0.432000041f);
            (*(Springs_4E6D18 *)hero_joint_springs).chest.target_z = turn;
            hero_waist_spring_set_gains(0.0532800034f, 0.432000041f);
            (*(Springs_4E6D18 *)hero_joint_springs).waist.target_y = tilt;
        } else {
            hero_neck_spring_set_gains(0.0302400012f, 0.388800025f);
            (*(Springs_4E6D18 *)hero_joint_springs).neck.target_y = tilt;
            (*(Springs_4E6D18 *)hero_joint_springs).neck.target_z = turn * 0.75f;
            hero_chest_spring_set_gains(0.0201600008f, 0.432000041f);
            (*(Springs_4E6D18 *)hero_joint_springs).chest.target_z = (*(Springs_4E6D18 *)hero_joint_springs).neck.target_z * 0.25f;
        }
    }
    (*(HeroHeadLook *)&hero).aim_target = 0;
}
/* localdecomp:end func_L01_004E6D18 */
