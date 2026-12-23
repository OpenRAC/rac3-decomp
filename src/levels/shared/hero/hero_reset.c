#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001d6694.h"
#include "names/levels/single/d_l01_001d673c.h"
#include "names/levels/single/d_l01_001dfb40.h"
#include "names/levels/single/d_l01_001e001c.h"
#include "names/variants/levels/shared/hero/hero_reset.h"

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
} HeroFootstepState;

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
    f32 amount;
} HeroWaterDrops;

/* localdecomp:start func_L01_004DF428 */
#include "vu0.h"
typedef struct { u8 a[0x10]; u128_t pos; u8 b[0x14]; u16 flags; u8 c[0x2c]; u8 flag62; u8 d[0x47]; s16 type; u8 e[0x14]; u128_t rot[4]; } HeroResetMoby;

typedef struct {
 u8 pad0[0x80];
 u128_t f80;
 u128_t f90;
 u8 padA0[0xB58];
 u8 * fBF8;
 u8 padBFC[0x294];
 f32 fE90;
 f32 fE94;
 f32 fE98;
 u8 padE9C[0x2E4];
 s32 f1180;
 f32 f1184;
 f32 f1188;
 u8 pad118C[0x9C];
 struct { s32 value; u8 pad[0x4c]; } saved[7];
 u8 pad1458[0x1168];
 HeroResetMoby * f25C0;
 u8 pad25C4[0x1C8];
 s32 reset[9];
 u8 pad27B0[0x5C];
 s32 f280C;
 u8 pad2810[0x14];
 f32 f2824;
 f32 f2828;
 u8 pad282C[0x24];
 s32 f2850;
 s32 f2854;
 s16 f2858;
 u8 pad285A[0x2A];
 s16 f2884;
 u8 tail[0x5A];
} Hero_004DF428;
extern HeroBlock hero;
typedef struct { u8 pad0[8]; s32 count; u8 padC[0x34]; s16 state; u8 pad42[0x36]; s32 next; } PlayerSaveState;
extern PlayerSaveState player_bolts;
typedef struct { u128_t pos; u8 pad10[0x2534]; u8 mode; } HeroGravityPoint;
extern HeroGravityPoint hero_gravity_center;
extern u128_t level_gravity_point[] __attribute__((section(".sdata")));
extern s32 level_custom_gravity;
extern u8 *moby_array, *moby_array_end;
typedef struct { u128_t pos, rot; } PosRotPair;
extern PosRotPair hero_spawn_transform;
extern short coll_hit_point_l01[];
extern s32 equipped_gun;
extern JointSpringBytes hero_joint_springs[];
typedef struct { u8 b0,active; u8 pad2[0x3E]; u128_t f40,f50,f60,f70,f80,f90; u8 padA0[0x10]; } Effect_004DF428;
typedef struct { u8 a,b,enabled; } Flag_004DF428;
extern Flag_004DF428 item_new[], item_owned[];
/* Resets the hero: restores kept armor, clears the hero block, finds the moby of class 0 and
   drops it onto the ground, then restores defaults (wrench in hand, full health of at least 10,
   empty joint springs and sound slots) and copies him into camera 0. */
void hero_reset(void) {
    extern void armor_change(s32);
    extern void fill_words(void *, s32, s32);
    extern void mat3_from_euler_vu0(void *,void *);
    extern void vec_set_length(void *, void *, f32);
    extern int coll_line(char *, char *, int, int, int);
    extern void hero_ground_probe(void);
    extern void hero_body_moby_sync(void);
    extern void hero_anim_cut(s32,s32);
    extern void xp_level_check(void);
    extern s32 rand_int(s32,s32);
    extern void objectives_refresh_all(void);
    extern s32 hero_camera_allowed(void);
    extern void camera_hero_copy(s32);
    extern void camera_reset_follow(s32,s32);
    s32 saved_values[7];
    /* vu0_v4 structs: their stack slots are fixed at the declaration (v1 at 0x20, v2 at 0x30),
     * so &v2 is formed on its own and hoisted out of the moby loop first, as retail has it. */
    vu0_v4 line_top, line_bottom;
    s32 i;
    HeroResetMoby *moby;

    if (player_bolts.state==4 && player_bolts.next!=4) {
        player_bolts.state=(s16)player_bolts.next;
        armor_change(player_bolts.next);
    }
    for(i=0;i<7;i++) saved_values[i]=((Hero_004DF428 *)&hero)->saved[i].value;
    fill_words(&hero,0,0x28e0);
    for(i=0;i<7;i++) saved_values[i]=((Hero_004DF428 *)&hero)->saved[i].value;
    if(level_custom_gravity) {
        hero_gravity_center.pos=level_gravity_point[0];
        hero_gravity_center.mode=2;
    }
    for(i=0;&((HeroResetMoby *)moby_array)[i]<(HeroResetMoby *)moby_array_end;i++) {
        moby=&((HeroResetMoby *)moby_array)[i];
        if(moby->type==0) {
            HeroResetMoby *ratchet_moby;
            ((Hero_004DF428 *)&hero)->f25C0=moby;
            mat3_from_euler_vu0(&moby->rot[0],&moby->rot[3]);
            ((Hero_004DF428 *)&hero)->f90=((Hero_004DF428 *)&hero)->f25C0->rot[3];
            vec_set_length(&line_bottom,&((Hero_004DF428 *)&hero)->f25C0->rot[2],-3.0f);
            vec_set_length(&line_top,&((Hero_004DF428 *)&hero)->f25C0->rot[2],1.0f);
            ratchet_moby=((Hero_004DF428 *)&hero)->f25C0;
            vec_add_ab(&line_top, &line_top, (vu0_v4 *)&ratchet_moby->pos);
            vec_add_ab(&line_bottom, &line_bottom, (vu0_v4 *)&ratchet_moby->pos);
            if(coll_line((char *)&line_top,(char *)&line_bottom,2,(s32)ratchet_moby,0))
                ((Hero_004DF428 *)&hero)->f25C0->pos=*(u128_t *)coll_hit_point_l01;
            ((Hero_004DF428 *)&hero)->f25C0->flags|=2;
            ((Hero_004DF428 *)&hero)->fBF8=(u8 *)((Hero_004DF428 *)&hero)->f25C0;
            ((Hero_004DF428 *)&hero)->f80=((Hero_004DF428 *)&hero)->f25C0->pos;
            hero_ground_probe();
            hero_body_moby_sync();
            hero_anim_cut(0,0);
            hero_spawn_transform.pos=((Hero_004DF428 *)&hero)->f80;
            hero_spawn_transform.rot=((Hero_004DF428 *)&hero)->f90;
            break;
        }
    }
    ((Hero_004DF428 *)&hero)->f25C0->flag62=255;
    if(!equipped_gun) equipped_gun=9;
    for(i=0;i<43;i++) {
        Effect_004DF428 *r=(Effect_004DF428 *)&hero_joint_springs[i];
        ((Effect_004DF428 *)hero_joint_springs)[i].active=0;
        qzero(&((Effect_004DF428 *)hero_joint_springs)[i].f60);qzero(&((Effect_004DF428 *)hero_joint_springs)[i].f40);qzero(&((Effect_004DF428 *)hero_joint_springs)[i].f50);
        qzero(&((Effect_004DF428 *)hero_joint_springs)[i].f90);qzero(&((Effect_004DF428 *)hero_joint_springs)[i].f70);qzero(&((Effect_004DF428 *)hero_joint_springs)[i].f80);
    }
    { s32 m1=-1; for(i=8;i>=0;i--) ((Hero_004DF428 *)&hero)->reset[i]=m1; }
    ((Hero_004DF428 *)&hero)->f2824=2.125f;
    ((Hero_004DF428 *)&hero)->f2828=1.25f;
    if(player_bolts.count<10) player_bolts.count=10;
    if(!player_bolts.count) xp_level_check();
    ((Hero_004DF428 *)&hero)->f2850=player_bolts.count;
    ((Hero_004DF428 *)&hero)->f2854=4;
    ((Hero_004DF428 *)&hero)->f2858=(s16)((Hero_004DF428 *)&hero)->f2850;
    ((Hero_004DF428 *)&hero)->f1180=rand_int(150,250);
    ((Hero_004DF428 *)&hero)->f1184=0.007f;
    ((Hero_004DF428 *)&hero)->f1188=0.3f;
    ((Hero_004DF428 *)&hero)->fE90=1.15f;
    ((Hero_004DF428 *)&hero)->fE94=*(f32 *)(((u8 *)&hero)+0x88);
    ((Hero_004DF428 *)&hero)->fE98=0.12f;
    item_owned[0].enabled=1;
    item_new[0].enabled=1;
    objectives_refresh_all();
    ((Hero_004DF428 *)&hero)->f2884=0;
    if(hero_camera_allowed() && ((Hero_004DF428 *)&hero)->f280C!=4 && ((Hero_004DF428 *)&hero)->f280C!=81)
        ((Hero_004DF428 *)&hero)->f280C=32;
    else if(((Hero_004DF428 *)&hero)->f280C==32) ((Hero_004DF428 *)&hero)->f280C=0;
    camera_hero_copy(0);
    camera_reset_follow(0,1);
}
/* localdecomp:end func_L01_004DF428 */

/* localdecomp:start func_L01_004DF840 */
#include "vu0.h"
typedef struct {
    u8 pad0[0x24];
    s32 fire_sequence;
    u8 pad28[0xF0 - 0x28];
} GunRow_4DF840;
typedef struct {
    u8 p0[0x20];
    u8 pos20[0x10];          /* 0x20 */
    u8 p30[0x80 - 0x30];
    u8 pos80[0x10];          /* 0x80 */
    u8 p90[0x98 - 0x90];
    f32 f98;                 /* 0x98 */
    u8 p9C[0x270 - 0x9C];
    f32 f270, f274, f278, f27C, f280, f284; /* 0x270 */
    u8 p288[0xC04 - 0x288];
    f32 fC04;                /* 0xC04 */
    u8 pC08[0x1480 - 0xC08];
    u8 f1480[0x30];          /* 0x1480 */
    u8 f14B0[0x1540 - 0x14B0]; /* 0x14B0 */
    u8 f1540[0x1600 - 0x1540]; /* 0x1540 */
    f32 f1600;               /* 0x1600 */
    u8 p1604[4];
    f32 f1608;               /* 0x1608 */
    u8 p160C[0x1628 - 0x160C];
    u8 *f1628;               /* 0x1628 */
    u8 *f162C;               /* 0x162C */
    u8 p1630[0x1664 - 0x1630];
    f32 f1664;               /* 0x1664 */
    u8 p1668[0x16CC - 0x1668];
    f32 f16CC;               /* 0x16CC */
    u8 p16D0[0x25C0 - 0x16D0];
    s32 f25C0;               /* 0x25C0 */
    s32 f25C4;               /* 0x25C4 */
    u8 p25C8[0x27D4 - 0x25C8];
    s32 f27D4, f27D8, f27DC; /* 0x27D4 */
    u8 p27E0[0x28C4 - 0x27E0];
    s32 f28C4;               /* 0x28C4 */
} HeroLevelStartState;
typedef struct { s32 value; u8 pad[28]; } CameraOptionRow;
extern HeroLevelStartState hero_004DF840;
extern s32 equipped_gun;
extern s32 D_001D4C40_sda;
extern s32 equipped_suit;
extern u8 item_weapon_rows[];
extern GunRow_4DF840 weapon_table_l01_004DF840[];
extern u8 display_is_50hz[];
extern CameraOptionRow camera_invert_v_options[], camera_invert_h_options[], camera_speed_options[];
extern u8 *swing_node_mobys[32], *swing_node_alt_mobys[32], *swing_target_mobys[32], *lock_candidate_mobys[32];
extern u8 *moby_array;
extern u8 *moby_list_last;
/* Sets the hero up at level start: eye height and first-person camera, the camera for the saved
   camera setting, copies of the camera option rows, and tables of up to 32 mobys each of classes
   0x323, 0x2F6 and 0x99D and of those whose class byte +0x46 is 23. */
void hero_level_start(void) {
    extern s32 item_quick_select_listed(s32);
    extern void recent_guns_push(s32);
    extern void hero_clear_queued_sequence(void);
    extern void hero_change_state(s32, s32);
    extern void camera_hero_copy(s32);
    extern void vec_set_length(void *, void *, f32);
    extern void fps_cam_init(void *, void *, f32, s32, f32);
    extern void hero_camera_set(s32);
    extern void (**class_vtable_get(s32, s32, s32))(void);
    vu0_v4 eye_pos;
    s32 gun;
    s32 k0, k1, k2, k3;
    u8 *moby;
    u8 *option_row;
    void (**callback)(void);
    gun = equipped_gun;
    hero_004DF840.f270 = 0.8f;
    hero_004DF840.f274 = 0.7f;
    hero_004DF840.f284 = 0.45f;
    hero_004DF840.f278 = 0.8f;
    hero_004DF840.f27C = 0.7f;
    (&equipped_gun)[2] = 0;
    if (gun != 9 && (((u8 *)&weapon_table_l01_004DF840[item_weapon_rows[gun]])[0] != 0 || item_quick_select_listed(gun))) {
        recent_guns_push(D_001D4C40_sda);
    }
    hero_004DF840.f25C4 = 0;
    hero_004DF840.fC04 = 1.0f;
    hero_clear_queued_sequence();
    hero_change_state(0, 1);
    camera_hero_copy(0);
    hero_004DF840.f27D4 = -1;
    hero_004DF840.f27D8 = -1;
    hero_004DF840.f27DC = -1;
    hero_004DF840.f16CC = 1.75f;
    vec_set_length(&eye_pos, hero_004DF840.pos20, 1.75f);
    vec_add_ab(&eye_pos, &eye_pos, hero_004DF840.pos80);
    fps_cam_init(hero_004DF840.f1540, &eye_pos, hero_004DF840.f98, hero_004DF840.f25C0, 0.0f);
    hero_004DF840.f1628 = hero_004DF840.f1480;
    hero_004DF840.f162C = hero_004DF840.f14B0;
    hero_camera_set(display_is_50hz[0xA4]);
    if (display_is_50hz[0xA4] == 1) {
        hero_004DF840.f1600 = -6.0f;
        hero_004DF840.f1608 = 0.0f;
        hero_004DF840.f1664 = 6.0f;
    }
    {
    s32 n;
    option_row = display_is_50hz + 0x74;
    for (n = 0; n < 3; n++) {
        camera_invert_v_options[n].value = *(s32 *)(option_row - 0x60);
        camera_invert_h_options[n].value = *(s32 *)(option_row - 0x30);
        camera_speed_options[n].value = *(s32 *)option_row;
        option_row += 0x10;
    }
    }
    hero_004DF840.f28C4 = 0;
    { s32 n; for (n = 31; n >= 0; n--) swing_node_mobys[n] = 0; }
    { s32 n; for (n = 31; n >= 0; n--) swing_node_alt_mobys[n] = 0; }
    { s32 n; for (n = 31; n >= 0; n--) swing_target_mobys[n] = 0; }
    { s32 n; for (n = 31; n >= 0; n--) lock_candidate_mobys[n] = 0; }
    for (moby = moby_array; moby < moby_list_last; moby += 0x100) {
        s32 class_id = *(s16 *)(moby + 0xAA);
        if (class_id == 0x323) {
            for (k0 = 0; k0 < 32; k0++) {
                if (!swing_node_mobys[k0]) { swing_node_mobys[k0] = moby; break; }
            }
        } else if (class_id == 0x2F6) {
            for (k1 = 0; k1 < 32; k1++) {
                if (!swing_node_alt_mobys[k1]) { swing_node_alt_mobys[k1] = moby; break; }
            }
        } else if (class_id == 0x99D) {
            for (k2 = 0; k2 < 32; k2++) {
                if (!swing_target_mobys[k2]) { swing_target_mobys[k2] = moby; break; }
            }
        } else if (moby && *(u8 **)(moby + 0x24) && (*(u8 **)(moby + 0x24))[0x46] == 23) {
            for (k3 = 0; k3 < 32; k3++) {
                if (!lock_candidate_mobys[k3]) { lock_candidate_mobys[k3] = moby; break; }
            }
        }
    }
    callback = class_vtable_get(0x1E6F, 0, 12);
    if (callback) (*callback)();
}
/* localdecomp:end func_L01_004DF840 */

/* localdecomp:start func_L01_004DFCC8 */




extern void anim_frame_unpack(S_4DBFE8_Ent **, S_4DBFE8_Ent *, s32, s32);
extern void copy_qwords(s32, S_4DBFE8_Ent *, s32);
extern void flush_cache_syscall(s32);

/* Writes keyframe `keyframe` of a moby's sequence to `out` and returns `out`: an uncompressed
   frame is copied, a compressed one (address with a high nibble set) is unpacked. */
s32 moby_anim_frame(S_4DBFE8_Obj *moby, s32 sequence, s32 keyframe, s32 out) {
    S_4DBFE8_Tbl *moby_class = moby->tbl;
    S_4DBFE8_Hdr *seq_header = moby_class->hdrs[sequence];
    S_4DBFE8_Ent *frame = seq_header->entries[keyframe];
    if ((u32)frame & 0xF0000000) {
        anim_frame_unpack(&seq_header->entries[seq_header->b10] + seq_header->b13, frame, out, moby_class->b8);
    } else {
        copy_qwords(out, frame, (frame->h6 + 1) << 4);
    }
    flush_cache_syscall(0);
    return out;
}
/* localdecomp:end func_L01_004DFCC8 */

/* localdecomp:start func_L01_004DFD60 */
extern s32 hero_health[];
extern s32 hero_max_health[];

/* hero_low_health: whether health (`hero_health`) over the most health (`hero_max_health`) is 0.2 or
   less: the idle then stands hurt. */
s32 hero_low_health(void) {
    return (f32)hero_health[0] / (f32)hero_max_health[0] <= 0.2f;
}
/* localdecomp:end func_L01_004DFD60 */

/* localdecomp:start func_L01_004DFDB0 */
typedef struct {
    u8 pad0[0x1474];
    u8 strafe;
    u8 pad1475[0x25E4 - 0x1475];
    u8 critter_mode;
    u8 pad25E5[0x25EB - 0x25E5];
    u8 firing_held;
    u8 pad25EC[0x2874 - 0x25EC];
    s16 arm_raised;
} HeroIdleState;
typedef struct {
    u8 pad0[0x24];
    s32 fire_sequence;
    u8 pad28[0xF0 - 0x28];
} HeroGunRow;
extern HeroBlock hero;
extern s32 hero_joint2_attachment_enabled;
extern u8 item_weapon_rows[];
extern HeroGunRow weapon_table_l01[];
extern s32 hero_item_in_slot(s32 slot);
extern s32 hero_low_health(void);

/* hero_idle_sequence: the idle's sequence: 20 or 29 in critter mode 1, 1 in mode 3; a held
   gun's whole-body firing sequence while firing; 74 at low health; 85 strafing, else 0. */
s32 hero_idle_sequence(s32 firing) {
    switch ((*(HeroIdleState *)&hero).critter_mode) {
    case 1:
        return hero_joint2_attachment_enabled == 0 ? 20 : 29;
    case 3:
        return 1;
    }
    if (firing && (*(HeroIdleState *)&hero).firing_held && (*(HeroIdleState *)&hero).arm_raised == 0) {
        s32 item = hero_item_in_slot(0);
        HeroGunRow *gun = weapon_table_l01 + item_weapon_rows[item];
        return gun->fire_sequence;
    }
    if (hero_low_health()) {
        return 74;
    }
    if ((*(HeroIdleState *)&hero).strafe) {
        return 85;
    }
    return 0;
}
/* localdecomp:end func_L01_004DFDB0 */

/* localdecomp:start func_L01_004DFE80 */
/* Returns the sequence number unchanged; the hero code passes moby sequence bytes through it
   before comparing them. */
s32 hero_sequence_passthrough(s32 sequence) {
    return sequence;
}
/* localdecomp:end func_L01_004DFE80 */

/* localdecomp:start func_L01_004DFE88 */
extern f32 armor_damage_factors[] __attribute__((section(".sdata")));
__asm__(".extern D_L01_001DBF90, 8");
/* Returns the damage factor for an armor level, from the table `armor_damage_factors`. */
f32 hero_armor_damage_factor(s32 armor) {
    return armor_damage_factors[armor];
}
/* localdecomp:end func_L01_004DFE88 */

/* localdecomp:start func_L01_004DFEA0 */
typedef struct {
    u8 pad0[0x25E4];
    u8 critter_mode;
    u8 pad25E5[0x25F7 - 0x25E5];
    u8 area;
    u8 pad25F8[0x2850 - 0x25F8];
    s32 health;
} HeroDamageState;
extern s16 armor_worn[]; /* the armor worn, 0-4 */
extern s32 level_current; /* the level */
extern u8 progress_flags[][16]; /* each level's areas' flags: 0x80 no help */
extern s32 area_deaths[][16]; /* each level's areas' deaths */
extern f32 hero_armor_damage_factor(s32 armor); /* the armor's damage factor */
extern s32 help_measure(s32 level, s32 area);
extern void hud_health_show(s32 frames);

/* hero_damage: health -= damage x the armor's factor x the help measure's, rounded, at least
   1; never below 0. */
void hero_damage(s32 damage) {
    s32 armor;
    f32 factor;
    s32 deaths;

    if (damage == 0) {
        return;
    }
    armor = armor_worn[0];
    if (armor >= 5) {
        armor = 4;
    }
    if (armor < 0) {
        armor = 0;
    }
    factor = hero_armor_damage_factor(armor);
    /* where he keeps dying: less over a measure of 250 and 6 deaths */
    if ((*(HeroDamageState *)&hero).critter_mode == 0 &&
        !(progress_flags[level_current][(*(HeroDamageState *)&hero).area & 0xF] & 0x80)) {
        deaths = area_deaths[level_current][(*(HeroDamageState *)&hero).area & 0xF];
        if (help_measure(level_current, (*(HeroDamageState *)&hero).area) > 250 && deaths > 6) {
            /* 0.07 less a death over 6, at most 0.5 less */
            f32 ease = (deaths - 6) * 0.0700000003f;
            if (ease > 0.5f) {
                ease = 0.5f;
            }
            ease = 1.0f - ease;
            factor *= ease;
        }
    }
    /* where he seldom dies: more under a measure of 50 with no deaths or one */
    if ((*(HeroDamageState *)&hero).critter_mode == 0 &&
        !(progress_flags[level_current][(*(HeroDamageState *)&hero).area & 0xF] & 0x80)) {
        deaths = area_deaths[level_current][(*(HeroDamageState *)&hero).area & 0xF];
        if (help_measure(level_current, (*(HeroDamageState *)&hero).area) < 50 && deaths < 2) {
            if (deaths == 0) {
                factor *= 1.20000005f; /* x 1.2 with no deaths */
            } else if (deaths == 1) {
                factor *= 1.10000002f; /* x 1.1 with one */
            }
        }
    }
    if ((*(HeroDamageState *)&hero).critter_mode == 0 && damage > 0) {
        damage = (s32)(damage * factor + 0.5f);
        if (damage < 1) {
            damage = 1;
        }
    }
    (*(HeroDamageState *)&hero).health -= damage;
    if ((*(HeroDamageState *)&hero).health < 0) {
        (*(HeroDamageState *)&hero).health = 0;
    }
    hud_health_show(300);
}
/* localdecomp:end func_L01_004DFEA0 */

/* localdecomp:start func_L01_004E0100 */
extern s32 hero_moby[];
extern s32 hero_back_clank[];
extern s32 hero_held_item_moby[];

/* Returns the moby a joint spring of this kind turns: the hero's body for kinds 0, 2, 3, 4 and
   6, the Clank on his back for 1, the item moby at +0x1200 for 7, else 0. */
s32 hero_spring_moby(s32 kind) {
    if (kind == 0 || kind == 2 || kind == 3 || kind == 4 || kind == 6) {
        return hero_moby[0];
    }
    if (kind == 1) {
        return hero_back_clank[0];
    }
    if (kind == 7) {
        return hero_held_item_moby[0];
    }
    return 0;
}
/* localdecomp:end func_L01_004E0100 */

/* localdecomp:start func_L01_004E0160 */
#include "vu0.h"
typedef int u128_4E0160 __attribute__((mode(TI)));
typedef struct {
    u8 joint;
    u8 active;
    u8 pad2;
    u8 set;
    u8 pad4[0xC - 4];
    f32 amount;
    u128_4E0160 a;
    u128_4E0160 b;
    u128_4E0160 c;
} Lid_4E0160;
typedef struct {
    u8 pad0[0x43];
    u8 seq;
} Moby_4E0160;
extern u8 hero_body_kind[];
/* Steps one joint spring: eases its three angles and scale toward their targets, hands the moby
   the resulting joint turn (removing the hook once everything has settled at rest), then zeroes
   the targets. */
void hero_joint_spring_step(JointSpringBytes *spring)
{
    extern s32 hero_spring_moby(s32);
    extern void moby_remove_joint_layer_004E0160(Moby_4E0160 *, Lid_4E0160 *);
    extern void joint_layer_hook_004E0160(Moby_4E0160 *, s32, Lid_4E0160 *);
    extern void angle_spring(f32 *, f32 *, f32, f32, f32, f32, s32);
    extern void game_spring(f32 *, f32 *, f32, f32, f32, f32);
    extern void matrix_from_angles_xyz(void *, void *);
    u8 *spring_bytes=(u8 *)spring;
    Moby_4E0160 *moby=(Moby_4E0160 *)hero_spring_moby(*(s16 *)(spring_bytes+0xA2));
    if (!moby) return;
    if (hero_body_kind[0] == 0) {
        s32 kind=*(s16 *)(spring_bytes+0xA2);
        if (kind==4 || kind==2 || kind==6 || kind==7 || kind==3) return;
    } else if (*(s16 *)(spring_bytes+0xA2)==0) return;
    if (*(f32 *)(spring_bytes+0x60)==0.0f && *(f32 *)(spring_bytes+0x64)==0.0f && *(f32 *)(spring_bytes+0x68)==0.0f &&
        *(f32 *)(spring_bytes+0x90)==0.0f && *(f32 *)(spring_bytes+0x94)==0.0f && *(f32 *)(spring_bytes+0x98)==0.0f &&
        fabs_asm(*(f32 *)(spring_bytes+0x70))<0.003f && fabs_asm(*(f32 *)(spring_bytes+0x74))<0.003f && fabs_asm(*(f32 *)(spring_bytes+0x78))<0.003f &&
        *(f32 *)(spring_bytes+0xAC)==1.0f &&
        fabs_asm(*(f32 *)(spring_bytes+0x40))<0.005f && fabs_asm(*(f32 *)(spring_bytes+0x44))<0.005f && fabs_asm(*(f32 *)(spring_bytes+0x48))<0.005f) {
        if (spring_bytes[1]) moby_remove_joint_layer_004E0160(moby,(Lid_4E0160 *)spring);
    } else {
        angle_spring((f32 *)(spring_bytes+0x40),(f32 *)(spring_bytes+0x50),*(f32 *)(spring_bytes+0x60),*(f32 *)(spring_bytes+0xA4)*1.44f,*(f32 *)(spring_bytes+0xA8)*1.44f,0.0f,2);
        angle_spring((f32 *)(spring_bytes+0x44),(f32 *)(spring_bytes+0x54),*(f32 *)(spring_bytes+0x64),*(f32 *)(spring_bytes+0xA4)*1.44f,*(f32 *)(spring_bytes+0xA8)*1.44f,0.0f,2);
        angle_spring((f32 *)(spring_bytes+0x48),(f32 *)(spring_bytes+0x58),*(f32 *)(spring_bytes+0x68),*(f32 *)(spring_bytes+0xA4)*1.44f,*(f32 *)(spring_bytes+0xA8)*1.44f,0.0f,2);
        game_spring((f32 *)(spring_bytes+0x70),(f32 *)(spring_bytes+0x80),*(f32 *)(spring_bytes+0x90),*(f32 *)(spring_bytes+0xA4),*(f32 *)(spring_bytes+0xA8),0.0f);
        game_spring((f32 *)(spring_bytes+0x74),(f32 *)(spring_bytes+0x84),*(f32 *)(spring_bytes+0x94),*(f32 *)(spring_bytes+0xA4),*(f32 *)(spring_bytes+0xA8),0.0f);
        game_spring((f32 *)(spring_bytes+0x78),(f32 *)(spring_bytes+0x88),*(f32 *)(spring_bytes+0x98),*(f32 *)(spring_bytes+0xA4),*(f32 *)(spring_bytes+0xA8),0.0f);
        if (!spring_bytes[1]) joint_layer_hook_004E0160(moby,*(s16 *)(spring_bytes+0xA0),(Lid_4E0160 *)spring);
        matrix_from_angles_xyz(spring_bytes+0x10,spring_bytes+0x40);
        *(u128_4E0160 *)(spring_bytes+0x30)=*(u128_4E0160 *)(spring_bytes+0x70);
        *(f32 *)(spring_bytes+0x20)=*(f32 *)(spring_bytes+0xAC);
        *(f32 *)(spring_bytes+0x24)=*(f32 *)(spring_bytes+0xAC);
        *(f32 *)(spring_bytes+0x28)=*(f32 *)(spring_bytes+0xAC);
    }
    qzero(spring_bytes+0x90);
    qzero(spring_bytes+0x60);
    *(f32 *)(spring_bytes+0xAC)=1.0f;
}
/* localdecomp:end func_L01_004E0160 */

/* localdecomp:start func_L01_004E04A0 */
extern JointSpringBytes hero_joint_springs[];
void hero_joint_spring_step(JointSpringBytes *);
/* Steps all 43 of the hero's joint springs. */
void hero_joint_springs_update(void) {
    s32 i;
    for (i = 0; i < 43; i++) hero_joint_spring_step(&hero_joint_springs[i]);
}
/* localdecomp:end func_L01_004E04A0 */

/* localdecomp:start func_L01_004E04E8 */
#include "vu0.h"
/* one of the hero's joint springs (43 of them at `hero_joint_springs`) */
typedef struct {
    u8 p0;
    u8 active;
    u8 p2[0x40 - 2];
    vu0_q v40;
    u8 p50[0x60 - 0x50];
    vu0_q v60;
    u8 p70[0x90 - 0x70];
    vu0_q v90;
    u8 pA0[2];
    s16 kind;
    u8 pA4[0xAC - 0xA4];
    f32 fAC;
} HeroJointSpring;
extern void moby_remove_joint_layer_004E04E8(void *moby, void *spring);

/* from rac2-decomp's func_L00_002A53B8 */
void hero_joint_springs_reset(void) {
    s32 i;
    s32 moby;

    /* Reset all 43 joint springs: unhook the active ones from their mobys, zero their angles and
       targets, set their scale to 1. */
    for (i = 0; i < 43; i++) {
        if (((HeroJointSpring *)hero_joint_springs)[i].active != 0) {
            moby = hero_spring_moby(((HeroJointSpring *)hero_joint_springs)[i].kind);
            if (moby != 0) {
                moby_remove_joint_layer_004E04E8((void *)moby, &((HeroJointSpring *)hero_joint_springs)[i]);
            }
        }
        qzero(&((HeroJointSpring *)hero_joint_springs)[i].v40);
        qzero(&((HeroJointSpring *)hero_joint_springs)[i].v60);
        qzero(&((HeroJointSpring *)hero_joint_springs)[i].v90);
        ((HeroJointSpring *)hero_joint_springs)[i].fAC = 1.0f;
    }
}
/* localdecomp:end func_L01_004E04E8 */

/* localdecomp:start func_L01_004E0580 */
typedef struct { u8 pad[0x1160]; s32 blink, next, range; } HeroBlinkTimer;
extern s32 frame_counter;
extern s32 frame_counter_004E0580;
__asm__(".extern D_L01_001DFB40_004E0580, 4");
/* Schedules the hero's blink: when not blinking and the scheduled frame has passed, starts one
   and sets the next 17 frames plus two random delays ahead (25 frames ahead when no delay range
   is set). */
void hero_blink_timer(void) {
    extern s32 rand_below(s32);
    s32 first_delay, second_delay;
    HeroBlinkTimer *ratchet=(HeroBlinkTimer *)&hero;
    if (ratchet->blink==0) {
        s32 range=ratchet->range;
        s32 now=frame_counter_004E0580;
        if (range==0) {
            ratchet->next=frame_counter+25;
        } else if (ratchet->next<now) {
            ratchet->blink=1;
            first_delay=rand_below(ratchet->range);
            second_delay=rand_below(ratchet->range);
            ratchet->next=(s32)((long)frame_counter + (s32)((u32)first_delay+17)) + second_delay;
        }
    }
}
/* localdecomp:end func_L01_004E0580 */

/* localdecomp:start func_L01_004E0618 */
/* Ps2EeAs reaches these tables through $gp only if it knows before the use that they are small
   data (retail's own file defined them there); gcc gives no size for them. */
__asm__(".extern D_L01_001DBE98, 0");
__asm__(".extern D_L01_001DBE68, 0");
typedef int u128_4E0618 __attribute__((mode(TI)));
typedef struct {
    u8 pad0[0x60];
    f32 target_x;
    f32 target_y;
    f32 target_z;
    u8 pad6C[0xB0 - 0x6C];
} Spring_4E0618;
/* the hero's joint springs (43, from `hero_joint_springs`) */
typedef struct {
    Spring_4E0618 others[3];
    Spring_4E0618 neck;
    Spring_4E0618 others2[8];
    Spring_4E0618 eyes;
} HeroSpringLayout;
/* a joint turn record (`joint_layer_hook`) on one of his eyelid joints */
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
} JointTurn;
typedef struct {
    u8 pad0[0x43];
    u8 seq;
} Moby_4E0618;
typedef struct {
    u8 pad0[0xEA0];
    JointTurn lids[7];
    u8 pad1060[0x1160 - 0x1060];
    s32 blink;
    u8 pad1164[0x25C0 - 0x1164];
    Moby_4E0618 *moby;
} HeroEyelidState;
extern JointSpringBytes hero_joint_springs[];
extern s32 hero_eyelid_joints[] __attribute__((section(".sdata")));
extern f32 hero_blink_amounts[] __attribute__((section(".sdata")));
extern u128_4E0618 hero_eyelid_rotations[];
extern u128_4E0618 hero_eyelid_scales[];
extern u128_4E0618 hero_eyelid_translations[];
extern void hero_blink_timer(void);
extern void joint_layer_hook(Moby_4E0618 *moby, s32 joint, JointTurn *lid);
extern void moby_remove_joint_layer(Moby_4E0618 *moby, JointTurn *lid);

/* hero_eyes_follow: spring 12 (the eyes' parent) takes the neck's targets: pitch / 2.8
   within -10..17 deg, yaw x 0.25 within +-8.5 deg (+-7 and +-2 deg in sequences 1 and 2);
   then the blink: its frames turn his eyelids, and they let go when it ends. */
void hero_eyes_follow(void) {
    f32 yaw;
    f32 pitch;
    s32 i;
    s32 j;
    s32 k;

    yaw = (*(HeroSpringLayout *)hero_joint_springs).neck.target_z * 0.25f;
    (*(HeroSpringLayout *)hero_joint_springs).eyes.target_z = yaw;
    if (yaw > 0.148352981f) {
        (*(HeroSpringLayout *)hero_joint_springs).eyes.target_z = 0.148352981f;
    } else if (yaw < -0.148352981f) {
        (*(HeroSpringLayout *)hero_joint_springs).eyes.target_z = -0.148352981f;
    }
    pitch = (*(HeroSpringLayout *)hero_joint_springs).neck.target_y / 2.79999995f;
    (*(HeroSpringLayout *)hero_joint_springs).eyes.target_y = pitch;
    if (pitch > 0.296705961f) {
        (*(HeroSpringLayout *)hero_joint_springs).eyes.target_y = 0.296705961f;
    }
    if ((*(HeroSpringLayout *)hero_joint_springs).eyes.target_y < -0.17453292f) {
        (*(HeroSpringLayout *)hero_joint_springs).eyes.target_y = -0.17453292f;
    }
    if ((u8)((*(HeroEyelidState *)&hero).moby->seq - 1) < 2) {
        if ((*(HeroSpringLayout *)hero_joint_springs).eyes.target_z > 0.0349065848f) {
            (*(HeroSpringLayout *)hero_joint_springs).eyes.target_z = 0.0349065848f;
        }
        if ((*(HeroSpringLayout *)hero_joint_springs).eyes.target_z < -0.0349065848f) {
            (*(HeroSpringLayout *)hero_joint_springs).eyes.target_z = -0.0349065848f;
        }
        if ((*(HeroSpringLayout *)hero_joint_springs).eyes.target_y > 0.122173049f) {
            (*(HeroSpringLayout *)hero_joint_springs).eyes.target_y = 0.122173049f;
        }
        if ((*(HeroSpringLayout *)hero_joint_springs).eyes.target_y < -0.122173049f) {
            (*(HeroSpringLayout *)hero_joint_springs).eyes.target_y = -0.122173049f;
        }
    }
    hero_blink_timer();
    if ((*(HeroEyelidState *)&hero).blink == 0) {
        return;
    }
    if (++(*(HeroEyelidState *)&hero).blink >= 12) {
        (*(HeroEyelidState *)&hero).blink = 0;
    }
    if ((*(HeroEyelidState *)&hero).blink == 0) {
        /* the blink is over: the lids let go */
        for (i = 0; i < 7; i++) {
            if ((*(HeroEyelidState *)&hero).lids[i].active) {
                moby_remove_joint_layer((*(HeroEyelidState *)&hero).moby, &(*(HeroEyelidState *)&hero).lids[i]);
            }
        }
        return;
    }
    for (j = 0; j < 7; j++) {
        if (!(*(HeroEyelidState *)&hero).lids[j].active) {
            joint_layer_hook((*(HeroEyelidState *)&hero).moby, hero_eyelid_joints[j], &(*(HeroEyelidState *)&hero).lids[j]);
            (*(HeroEyelidState *)&hero).lids[j].set = 1;
            (*(HeroEyelidState *)&hero).lids[j].a = hero_eyelid_rotations[j];
            (*(HeroEyelidState *)&hero).lids[j].b = hero_eyelid_scales[j];
            (*(HeroEyelidState *)&hero).lids[j].c = hero_eyelid_translations[j];
        }
    }
    for (k = 0; k < 7; k++) {
        (*(HeroEyelidState *)&hero).lids[k].amount = hero_blink_amounts[(*(HeroEyelidState *)&hero).blink];
    }
}
/* localdecomp:end func_L01_004E0618 */

/* localdecomp:start func_L01_004E0920 */
typedef struct {
    u8 p0[0x34];
    u16 flags;
    u8 p36[0x43 - 0x36];
    u8 seq;
    u8 p44[0x78 - 0x44];
    s32 color;
} HeroTintMoby;
typedef struct {
    u8 p0[0x20E];
    s16 fade;
    u8 p210[0x116C - 0x210];
    s16 timer;
    s16 flash;
    u8 p1170[0x12F4 - 0x1170];
    HeroTintMoby *other;
    u8 p12F8[0x25C0 - 0x12F8];
    HeroTintMoby *moby;
    s32 state;
    u8 p25C8[0x25E4 - 0x25C8];
    u8 critter;
    u8 p25E5[0x2884 - 0x25E5];
    s16 h2884;
} HeroGlowColorState;
extern u8 cheat_big_clank;
extern s32 frame_counter;
extern f32 big_clank_scale __attribute__((section(".sdata")));
__asm__(".extern D_L01_001DBD3C, 4");
extern f32 approach_float(f32 *, f32, f32);
extern s32 timer_tick_short(void *);
extern f32 fast_sin(f32);
extern s32 rand_int(s32, s32);
extern s32 hero_low_health(void);

/* hero_glow_color: the hero's moby colour, red 0x38 (0x88 at low health) and a green and blue that
   pulse with a 92-frame sine; while `fade` (0x20E) runs, the colour fades in over its first 17
   and out over its last 4 of 37 frames. Then the flash timer (0x116C/0x116E) in sequence 1. */
void func_L01_004E0920(void) {
    HeroTintMoby *moby;
    s32 period;
    s32 wave_r;
    s32 wave_g;
    s32 red;
    s32 green;
    s32 blue;
    s32 alpha;
    s32 dr;
    f32 s;
    f32 f;
    s32 fade;
    s32 len;
    s32 in;
    s32 out;

    if (cheat_big_clank) {
        approach_float(&big_clank_scale, 1.8f, 0.05f);
    } else {
        approach_float(&big_clank_scale, 1.0f, 0.05f);
    }
    if ((u8)((*(HeroGlowColorState *)&hero).critter - 1) < 2) {
        moby = (*(HeroGlowColorState *)&hero).moby;
    } else if ((*(HeroGlowColorState *)&hero).h2884 != 0) {
        return;
    } else {
        moby = (*(HeroGlowColorState *)&hero).other;
    }
    if (moby == 0) {
        return;
    }
    moby->flags |= 0x10;
    alpha = 0x80;
    red = 0x38;
    green = 0x88;
    if (hero_low_health()) {
        red = 0x88;
    }
    period = 92;
    s = fast_sin((f32)(frame_counter % period) / (f32)period * 2.0f * 3.14159274f + -3.14159274f);
    wave_r = (s32)(s * 24.0f) + 12;
    wave_g = (s32)(s * 48.0f) + 24;
    red += wave_r;
    blue = wave_r + 64;
    green += wave_g;
    fade = (*(HeroGlowColorState *)&hero).fade;
    if (fade != 0) {
        len = 37;
        in = 17;
        out = 4;
        f = 1.0f;
        if (fade > len - out) {
            f = (f32)(len - fade) / (f32)out;
        }
        if (fade < in) {
            f = (f32)fade / (f32)in;
        }
        dr = (s32)((f32)wave_r * f);
        red -= dr;
        green -= (s32)((f32)wave_g * f);
        blue -= dr;
        red += (s32)(f * 112.0f);
        green -= (s32)(f * 72.0f);
    }
    moby->color = (alpha << 24) | (blue << 16) | (green << 8) | red;
    if ((*(HeroGlowColorState *)&hero).critter != 0) {
        return;
    }
    if ((*(HeroGlowColorState *)&hero).state == 0x81) {
        return;
    }
    if (timer_tick_short(&(*(HeroGlowColorState *)&hero).timer)) {
        if (moby->seq == 1) {
            (*(HeroGlowColorState *)&hero).timer = rand_int(42, 167);
            (*(HeroGlowColorState *)&hero).flash = 1;
        }
    }
    if ((*(HeroGlowColorState *)&hero).flash != 0) {
        if (++(*(HeroGlowColorState *)&hero).flash >= 22) {
            (*(HeroGlowColorState *)&hero).flash = 0;
        }
    }
}
/* localdecomp:end func_L01_004E0920 */

/* localdecomp:start func_L01_004E0C18 */
typedef struct {
    u8 pad0[0x1A58];
    u8 *p1A58;
    u8 pad1A5C[0x25C0 - 0x1A5C];
    u8 *p25C0;
} HeroJoint2AttachmentState;

__asm__(".extern D_L01_001DBD54, 4");
extern u8 *moby_spawn(s32, s32);
extern void moby_follow_parent(u8 *, u8 *);
extern void moby_attach_to_joint(u8 *, u8 *, s32, s32);
extern void hero_anim_layers_update(void *, s32);
extern u8 D_001A65F0[];

/* While `hero_joint2_attachment_enabled` is set, keeps a moby of class 0x1AB5 (at +0x1A58) spawned and attached to
   joint 2 of the hero's moby, runs its update, then updates the entry at +0x1A10. */
void hero_joint2_attachment_update(void) {
    if (hero_joint2_attachment_enabled != 0) {
        if ((*(HeroJoint2AttachmentState *)&hero).p1A58 == 0) {
            (*(HeroJoint2AttachmentState *)&hero).p1A58 = moby_spawn(0x1AB5, 0x80);
            if ((*(HeroJoint2AttachmentState *)&hero).p1A58 == 0) {
                goto done;
            }
            moby_follow_parent((*(HeroJoint2AttachmentState *)&hero).p1A58, (*(HeroJoint2AttachmentState *)&hero).p25C0);
            if ((*(HeroJoint2AttachmentState *)&hero).p1A58 == 0) {
                goto done;
            }
        }
        moby_attach_to_joint((*(HeroJoint2AttachmentState *)&hero).p25C0, (*(HeroJoint2AttachmentState *)&hero).p1A58, 2, 0);
        (**(void (**)(u8 *))((*(HeroJoint2AttachmentState *)&hero).p1A58 + 0x64))((*(HeroJoint2AttachmentState *)&hero).p1A58);
done:
        hero_anim_layers_update(D_001A65F0, 1);
    }
}
/* localdecomp:end func_L01_004E0C18 */

/* localdecomp:start func_L01_004E0CB0 */
extern s32 hero_draw_callback_pending[];
extern void hero_queue_glow_draw(void);

/* If the word at hero +0x1A54 is set, queues the hero's draw callback through `hero_queue_glow_draw`. */
void hero_draw_callback_queue_if_set(void) {
    if (hero_draw_callback_pending[0]) {
        hero_queue_glow_draw();
    }
}
/* localdecomp:end func_L01_004E0CB0 */

/* localdecomp:start func_L01_004E0CD8 */
typedef struct {
    u8 pad0[0x80]; u128_t pos; u128_t rot;
    u8 padA0[0x1A24-0xA0]; u8 *effect; f32 phase;
    u8 pad1A2C[0x22C0-0x1A2C]; u128_t joint;
    u8 pad22D0[0x25C0-0x22D0]; u8 *moby;
    u8 pad25C4[0x28A8-0x25C4]; s16 timer; s16 type; s32 color;
} HeroGlowEffectState;
typedef struct { unsigned char active:1; } Flag_004E0CD8;
extern HeroBlock hero;
extern u8 cheat_big_clank;
/* Keeps a glow moby (class 0x4B4) on joint 7 of the hero's moby and eases its color toward a
   pulse; while the timer at +0x28A8 runs, the color follows the kind at +0x28AA (1-4) and a
   sound plays on alternate frames early on. */
void func_L01_004E0CD8(void) {
    extern u8 *moby_spawn(s32, s32);
    extern void moby_update_bounds(void *);
    extern void moby_point_position(u8 *, s32, void *);
    extern void moby_joint_matrix(u8 *, s32, void *);
    extern void copy_matrix_rows3(void *, void *);
    extern void hero_queue_glow_draw(void);
    extern f32 approach_float(f32 *, f32, f32);
    extern f32 angle_add(f32, f32);
    extern s32 timer_tick_short(void *);
    extern void moby_play_sound(s32, s32, u8 *);
    extern f32 fast_sin(f32);
    extern s32 colour_lerp(s32, s32, f32);
    struct { u128_t joint; u128_t matrix[4]; } work;
    s32 pulse_from, pulse_to, color;
    f32 scale;
    if ((*(HeroGlowEffectState *)&hero).effect == 0) {
        (*(HeroGlowEffectState *)&hero).effect = moby_spawn(0x4B4, 0x80);
        if ((*(HeroGlowEffectState *)&hero).effect) {
            *(s32 *)((*(HeroGlowEffectState *)&hero).effect + 0x78) = 0x801432D7;
            (*(HeroGlowEffectState *)&hero).color = 0x301432D7;
            *(u128_t *)((*(HeroGlowEffectState *)&hero).effect + 0x10) = (*(HeroGlowEffectState *)&hero).pos;
            *(u128_t *)((*(HeroGlowEffectState *)&hero).effect + 0xF0) = (*(HeroGlowEffectState *)&hero).rot;
            *(s16 *)((*(HeroGlowEffectState *)&hero).effect + 0x32) = 64;
            (*(HeroGlowEffectState *)&hero).effect[0x31] = 1;
            (*(HeroGlowEffectState *)&hero).effect[0x30] = 0;
            *(s16 *)((*(HeroGlowEffectState *)&hero).effect + 0x34) = 0;
            *(f32 *)((*(HeroGlowEffectState *)&hero).effect + 0x2C) *= 1.7f;
            *(u16 *)((*(HeroGlowEffectState *)&hero).effect + 0x34) |= 0x10;
            moby_update_bounds((*(HeroGlowEffectState *)&hero).effect);
        }
    }
    if (((*(HeroGlowEffectState *)&hero).moby[0x34] ^ 1) & 1) {
        moby_point_position((*(HeroGlowEffectState *)&hero).moby, 7, &work.joint);
        (*(HeroGlowEffectState *)&hero).joint = work.joint;
        hero_queue_glow_draw();
        if ((*(HeroGlowEffectState *)&hero).effect) {
            u128_t *mat = work.matrix;
            moby_joint_matrix((*(HeroGlowEffectState *)&hero).moby, 7, mat);
            *(u128_t *)((*(HeroGlowEffectState *)&hero).effect + 0x10) = work.matrix[3];
            copy_matrix_rows3((*(HeroGlowEffectState *)&hero).effect + 0xC0, mat);
            moby_update_bounds((*(HeroGlowEffectState *)&hero).effect);
            scale = 1.7f;
            if (cheat_big_clank) scale = 3.1f;
            if ((*(HeroGlowEffectState *)&hero).timer) scale *= 1.4f;
            approach_float((f32 *)((*(HeroGlowEffectState *)&hero).effect + 0x2C), *(f32 *)(*(u8 **)((*(HeroGlowEffectState *)&hero).effect + 0x24) + 0x24) * scale, 0.02f);
        }
    }
    (*(HeroGlowEffectState *)&hero).phase = angle_add((*(HeroGlowEffectState *)&hero).phase, 0.059341195f);
    pulse_from = 0x281414C8;
    pulse_to = 0x1E00004B;
    if (!timer_tick_short(&(*(HeroGlowEffectState *)&hero).timer)) {
        (*(HeroGlowEffectState *)&hero).phase = angle_add((*(HeroGlowEffectState *)&hero).phase, 0.2443461f);
        switch ((*(HeroGlowEffectState *)&hero).type) {
            case 1: pulse_from = 0x2814C814; pulse_to = 0x1E004B00; break;
            case 2: pulse_from = 0x2814C8C8; pulse_to = 0x1E004B4B; break;
            case 3: pulse_from = 0x323232FA; pulse_to = 0x1E000078; break;
            case 4: pulse_from = 0x28F01414; pulse_to = 0x1E4B0000; break;
        }
        if ((*(HeroGlowEffectState *)&hero).timer >= 41 && ((*(HeroGlowEffectState *)&hero).timer & 1)) {
            moby_play_sound((*(HeroGlowEffectState *)&hero).type + 16, 0, (*(HeroGlowEffectState *)&hero).moby);
        }
    }
    color = colour_lerp(pulse_from, pulse_to, fast_sin((*(HeroGlowEffectState *)&hero).phase) * 0.5f + 0.5f);
    if ((*(HeroGlowEffectState *)&hero).effect) {
        *(s32 *)((*(HeroGlowEffectState *)&hero).effect + 0x78) = colour_lerp(*(s32 *)((*(HeroGlowEffectState *)&hero).effect + 0x78), color, 0.12000000476837158f);
    }
    (*(HeroGlowEffectState *)&hero).color = colour_lerp((*(HeroGlowEffectState *)&hero).color, color, 0.12000000476837158f);
}
/* localdecomp:end func_L01_004E0CD8 */

/* localdecomp:start func_L01_004E1020 */
#include "vu0.h"
typedef struct {
    u8 pad0[0x80]; u128_t pos; u128_t rot;
    u8 padA0[0x1A20-0xA0]; u8 *effect;
    u8 pad1A24[0x25C0-0x1A24]; u8 *moby; s32 state;
} HeroJoint5AttachmentState;
extern HeroBlock hero;
/* Keeps a moby of class 0x47A (at +0x1A20) on joint 5 of the hero's moby, turned by the hero's
   yaw and lit like him; it plays sequence 1 in state 75 and sequence 0 otherwise. */
void hero_joint5_attachment_update(void) {
    extern u8 *moby_spawn(s32, s32);
    extern void moby_update_bounds(void *);
    extern void moby_joint_matrix(u8 *, s32, void *);
    extern void matrix_from_angles(void *, void *);
    extern void mat4_multiply(void *, void *, void *);
    extern void copy_matrix_rows3(void *, void *);
    extern void moby_anim_blend(u8 *, s32, s32, s32);
    u128_t matrix[4];
    union { u128_t q; f32 v[4]; } rotation;
    u128_t rotate_matrix[4];
    if ((*(HeroJoint5AttachmentState *)&hero).effect == 0) {
        (*(HeroJoint5AttachmentState *)&hero).effect = moby_spawn(0x47A, 0x80);
        if ((*(HeroJoint5AttachmentState *)&hero).effect == 0) return;
        *(u128_t *)((*(HeroJoint5AttachmentState *)&hero).effect+0x10) = (*(HeroJoint5AttachmentState *)&hero).pos;
        *(u128_t *)((*(HeroJoint5AttachmentState *)&hero).effect+0xF0) = (*(HeroJoint5AttachmentState *)&hero).rot;
        *(s16 *)((*(HeroJoint5AttachmentState *)&hero).effect+0x32) = 64;
        (*(HeroJoint5AttachmentState *)&hero).effect[0x31] = 1;
        (*(HeroJoint5AttachmentState *)&hero).effect[0x30] = 0;
        *(s16 *)((*(HeroJoint5AttachmentState *)&hero).effect+0x34) = 0;
        moby_update_bounds((*(HeroJoint5AttachmentState *)&hero).effect);
    }
    if ((*(HeroJoint5AttachmentState *)&hero).effect) {
        moby_joint_matrix((*(HeroJoint5AttachmentState *)&hero).moby, 5, matrix);
        *(u128_t *)((*(HeroJoint5AttachmentState *)&hero).effect+0x10) = matrix[3];
        moby_update_bounds((*(HeroJoint5AttachmentState *)&hero).effect);
        qzero(&rotation);
        rotation.v[2] = -((f32 *)&(*(HeroJoint5AttachmentState *)&hero).rot)[2];
        matrix_from_angles(rotate_matrix, &rotation);
        mat4_multiply(matrix, matrix, rotate_matrix);
        copy_matrix_rows3((*(HeroJoint5AttachmentState *)&hero).effect+0xC0, matrix);
        *(unsigned long *)((*(HeroJoint5AttachmentState *)&hero).effect+0x38) = *(unsigned long *)((*(HeroJoint5AttachmentState *)&hero).moby+0x38);
        if ((*(HeroJoint5AttachmentState *)&hero).state == 75) {
            if ((*(HeroJoint5AttachmentState *)&hero).effect[0x43] != 1) moby_anim_blend((*(HeroJoint5AttachmentState *)&hero).effect, 1, 0, 8);
        } else if ((*(HeroJoint5AttachmentState *)&hero).effect[0x43] != 0) moby_anim_blend((*(HeroJoint5AttachmentState *)&hero).effect, 0, 0, 14);
    }
}
/* localdecomp:end func_L01_004E1020 */

/* localdecomp:start func_L01_004E1180 */
extern u8 hero_footstep_sound_set[];
extern void hero_footstep_sound(s32, s32, s32, s32);
extern void hero_queue_sound(s32, s32, s32);

/* Plays the hero's footstep sound (foot 0, volume 50 of 30) and queues entry (0x1B, 6, 0) in his
   8-slot delayed list, probably a delayed sound. */
void hero_footstep_with_delayed_entry(void) {
    hero_footstep_sound(hero_footstep_sound_set[0], 0, 1, 0x32);
    hero_queue_sound(0x1B, 6, 0);
}
/* localdecomp:end func_L01_004E1180 */

/* localdecomp:start func_L01_004E11C0 */
extern HeroBlock hero;
extern void surface_sound_play(s32, s32, s32, s32, s32, s32);
/* When `play` is set, plays the footstep sound for the sound set and foot on the hero's moby,
   using the alternate variant when +0x1250 is set and +0x1278 is 13. `volume` is out of 30. */
void hero_footstep_sound(s32 sound_set, s32 foot, s32 play, s32 volume) {
    u8 buf[32];
    if (play != 0) {
        s32 variant = 0;
        if (hero.f1250 != 0) {
            variant = hero.f1278 == 13;
        }
        volume = (volume << 10) / 30;
        surface_sound_play(sound_set, foot, variant, 0, hero.f25C0, volume);
    }
}
/* localdecomp:end func_L01_004E11C0 */

/* localdecomp:start func_L01_004E1218 */
extern s32 anim_frame_crossed(f32);

/* Plays the footsteps for body sequences 3, 4 and 20 as the animation crosses the frame for each
   foot; skipped early in state 2 and while +0xC0C is set. */
void hero_footsteps_update(void) {
    s32 sound_set;

    if ((*(HeroFootstepState *)&hero).f25C4 == 2) {
        if ((*(HeroFootstepState *)&hero).f1B8 < 12)
            return;
    }

    sound_set = (*(HeroFootstepState *)&hero).b147F;

    switch ((*(HeroFootstepState *)&hero).f25C0[67]) {
    case 3:
        if ((*(HeroFootstepState *)&hero).fC0C != 0)
            return;
        if (anim_frame_crossed(49.5f) != 0)
            hero_footstep_sound(sound_set, 0, 1, 30);
        if (anim_frame_crossed(17.0f) != 0)
            hero_footstep_sound(sound_set, 1, 1, 30);
        return;
    case 4:
        if ((*(HeroFootstepState *)&hero).fC0C != 0)
            return;
        if (anim_frame_crossed(12.5f) != 0)
            hero_footstep_sound(sound_set, 0, 1, 30);
        if (anim_frame_crossed(1.0f) != 0)
            hero_footstep_sound(sound_set, 1, 1, 30);
        return;
    case 20:
        if ((*(HeroFootstepState *)&hero).fC0C != 0)
            return;
        if (anim_frame_crossed(8.0f) != 0)
            hero_footstep_sound(sound_set, 0, 1, 30);
        if (anim_frame_crossed(21.0f) != 0)
            hero_footstep_sound(sound_set, 1, 1, 30);
        return;
    }
}
/* localdecomp:end func_L01_004E1218 */

/* localdecomp:start func_L01_004E13A0 */
typedef struct {
    u8 p0[0x238]; s32 mode;
    u8 p23C[0x25C0-0x23C]; u8 *moby;
    u8 p25C4[0x25E4-0x25C4]; u8 critter;
    u8 p25E5[0x25F8-0x25E5]; s32 active;
    u8 p25FC[0x286C-0x25FC]; u8 *effect;
    u8 p2870[0x2888-0x2870]; s16 a, b, c;
    u8 p288E[0x28A8-0x288E]; s16 timer, type;
} HeroAltBodyState;
extern HeroBlock hero;
extern f32 big_clank_scale __attribute__((section(".sdata")));
extern f32 D_L01_002F571C __attribute__((section(".data")));
__asm__(".extern D_L01_001DBD3C, 4");
/* The hero's per-frame update while his body byte +0x25E4 is not 0 (1 is Clank): animation,
   movement, camera and effects, with some parts only for Clank or body 3. */
void hero_tick_other_body(void) {
    extern void hero_anim_update(void);
    extern void hero_update(void);
    extern void hero_floor_material(void);
    extern void hero_detect_ledge(void *, void *, void *);
    extern void hero_body_twist_clank(void);
    extern void hero_joint2_attachment_update(void);
    extern void hero_draw_callback_queue_if_set(void);
    extern void hero_transitions(void);
    extern void hero_enemy_roster_swap_004E13A0(void);
    extern void UpdateDelayedSounds(void);
    extern void hero_joint_springs_update(void);
    extern void hero_alt_body_moby_sync(void);
    extern void camera_pulse_update(void);
    extern void hero_camera_update(void);
    extern void hero_scale_update(void);
    extern void func_L01_004E0920(void);
    extern void func_L01_004E0CD8(void);
    extern void hero_joint5_attachment_update(void);
    extern void moby_play_sound(s32, s32, u8 *);
    extern void map_reveal_around(void *);
    extern void hero_shadow_update(void);
    extern void moby_env_transition_apply(u8 *);
    hero_anim_update();
    hero_update();
    hero_floor_material();
    if ((*(HeroAltBodyState *)&hero).critter == 1) {
        hero_detect_ledge((u8 *)&hero + 0x80, (u8 *)&hero + 0x90, (u8 *)&hero + 0x500);
        hero_body_twist_clank();
        if ((*(HeroAltBodyState *)&hero).critter == 1) {
            hero_joint2_attachment_update();
            hero_draw_callback_queue_if_set();
        }
    }
    (*(HeroAltBodyState *)&hero).mode = 3;
    hero_transitions();
    hero_enemy_roster_swap_004E13A0();
    if ((*(HeroAltBodyState *)&hero).critter == 0) return;
    UpdateDelayedSounds();
    hero_joint_springs_update();
    if ((*(HeroAltBodyState *)&hero).critter == 0) return;
    hero_alt_body_moby_sync();
    camera_pulse_update();
    hero_camera_update();
    hero_scale_update();
    if ((*(HeroAltBodyState *)&hero).critter == 1) {
        D_L01_002F571C = big_clank_scale;
        func_L01_004E0920();
        func_L01_004E0CD8();
        hero_joint5_attachment_update();
        if ((*(HeroAltBodyState *)&hero).effect) {
            moby_play_sound((s32)((*(HeroAltBodyState *)&hero).effect + 0x10), 0, (*(HeroAltBodyState *)&hero).moby);
            (*(HeroAltBodyState *)&hero).timer = 47;
            (*(HeroAltBodyState *)&hero).type = *(u16 *)&(*(HeroAltBodyState *)&hero).effect;
        }
        (*(HeroAltBodyState *)&hero).effect = 0;
    }
    map_reveal_around((u8 *)&hero + 0x80);
    if ((*(HeroAltBodyState *)&hero).critter == 3) {
        if ((*(HeroAltBodyState *)&hero).active == 0 || (*(HeroAltBodyState *)&hero).active == 30) {
            goto clear_active;
        } else if ((*(HeroAltBodyState *)&hero).c == 0) {
            (*(HeroAltBodyState *)&hero).a = 1;
            (*(HeroAltBodyState *)&hero).c = 18;
            (*(HeroAltBodyState *)&hero).b = 1;
        }
        goto after_active;
clear_active:
        (*(HeroAltBodyState *)&hero).active = 0;
    }
after_active:
    hero_shadow_update();
    moby_env_transition_apply((*(HeroAltBodyState *)&hero).moby);
}
/* localdecomp:end func_L01_004E13A0 */

/* localdecomp:start func_L01_004E1560 */
typedef struct { u8 pad[0xD0]; u8 active; u8 padD1[11]; s32 owner; } HeroSoundSlot;
typedef struct { u8 pad[0x25C0]; s32 moby; u8 pad25C4[0x278C-0x25C4]; s32 ids[9]; s32 owners[9]; } HeroSoundList;
extern u8 sound_slots_base[];
/* Stops the hero's sounds: stops each of the 9 sound slots at +0x278C that is still in use by
   its moby (the hero's when none is recorded), then marks every entry -1. */
void hero_sounds_stop(void) {
    extern void sound_stop(s32);
    HeroSoundList *ratchet = (HeroSoundList *)&hero;
    s32 *slot_ptr = ratchet->ids;
    s32 i;
    for (i = 8; i >= 0; i--, slot_ptr++) {
        s32 owner_moby = slot_ptr[9];
        s32 slot_to_stop;
        if (owner_moby != 0) {
            s32 slot = slot_ptr[0];
            HeroSoundSlot *sound;
            if (slot == -1) goto clear;
            sound = (HeroSoundSlot *)(sound_slots_base + (slot << 7));
            if (sound->owner != owner_moby || sound->active == 0) goto clear;
            slot_to_stop = slot;
        } else {
            s32 slot = slot_ptr[0];
            HeroSoundSlot *sound;
            if (slot == -1) goto clear;
            sound = (HeroSoundSlot *)(sound_slots_base + (slot << 7));
            if (sound->owner != ratchet->moby || sound->active == 0) goto clear;
            slot_to_stop = slot;
        }
        sound_stop(slot_to_stop);
clear:
        slot_ptr[0] = -1;
    }
}
/* localdecomp:end func_L01_004E1560 */

/* localdecomp:start func_L01_004E1638 */
#include "vu0.h"
extern s32 play_time_ticks;
extern s32 hero_pad;
extern s32 hero_record_last_state;
__asm__(".extern D_L01_001DBFA4, 4");
extern s32 frame_counter;
extern s32 level_current;
extern s32 hero_max_health[];

/* one stat record: u16 count (saturating), u32 time (rescaled frame counter), u32 mask of levels */
typedef struct { u16 count; u16 pad; u32 time; u32 mask; } UsageRecord;
extern UsageRecord usage_records[], help_slots[];
typedef struct {
    u8 p0[0x1BC]; s32 f1BC;
    u8 p1C0[0x220 - 0x1C0]; s16 f220;
    u8 p222[0x710 - 0x222]; s32 f710, f714, f718, f71C;
    u8 p720[0x1434 - 0x720]; s16 f1434;
    u8 p1436[0x16B0 - 0x1436]; s32 f16B0;
    u8 p16B4[0x25C4 - 0x16B4]; s32 f25C4;
    u8 p25C8[4]; s32 f25CC;
} HeroHelpState;
typedef struct { u8 p0[0x85]; u8 f85; u8 p86[0xD6 - 0x86]; u8 fD6; u8 pD7[0xDF - 0xD7]; u8 fDF; } StoryHelpFlags;
extern StoryHelpFlags story_flags;
typedef struct { u8 p0[8]; s32 f8; u8 pC[0xF0 - 0xC]; } HelpWeaponRow;
extern HelpWeaponRow weapon_table_l01_004E1638[];

/* Per-frame bookkeeping for help messages and records: counts entries into some states, watches
   for a quick left-right stick flick, and shows help messages for conditions such as the number
   of guns owned or maximum health. */
void hero_help_track(void) {
    extern s32 help_show(s32, s32);
    extern s32 challenge_mode_active(void);
    extern s32 item_can_quick_select(s32);
    extern void help_queue_update(void);
    extern s32 hero_camera_allowed(void);
    extern s32 pad_pressed_within(s32, s32, s32, s32);
    extern void objectives_refresh_all(void);
    s32 state, leftward, n, gun_count, i, now;
    f32 abs_x;
    vu0_v4 stick;

    state = (*(HeroHelpState *)&hero).f25C4;
    if (hero_record_last_state != state) {
        if (state == 0xD || state == 0xF) {
            {
                UsageRecord *records;
                s32 time_now;
                records = usage_records;
                if (records[5].count <= 0xFFFE) records[5].count++;
                time_now = play_time_ticks;
                time_now = (time_now * 5 + 2) / 6;
                if (records[5].time < time_now) records[5].time = time_now;
                records[5].mask = records[5].mask | (1 << level_current) | 0x80000000;
            }
        } else if (state == 0xA || state == 0x10) {
            {
                UsageRecord *records;
                s32 time_now;
                records = usage_records;
                if (records[4].count <= 0xFFFE) records[4].count++;
                time_now = play_time_ticks;
                time_now = (time_now * 5 + 2) / 6;
                if (records[4].time < time_now) records[4].time = time_now;
                records[4].mask = records[4].mask | (1 << level_current) | 0x80000000;
            }
        } else if (state == 8) {
            {
                UsageRecord *records;
                s32 time_now;
                records = usage_records;
                if (records[2].count <= 0xFFFE) records[2].count++;
                time_now = play_time_ticks;
                time_now = (time_now * 5 + 2) / 6;
                if (records[2].time < time_now) records[2].time = time_now;
                records[2].mask = records[2].mask | (1 << level_current) | 0x80000000;
            }
        }
        hero_record_last_state = (*(HeroHelpState *)&hero).f25C4;
    }
    if (help_slots[29].count == 0 && level_current < 5) {
        if (usage_records[39].count == 0 && (*(HeroHelpState *)&hero).f25C4 != 1 && (*(HeroHelpState *)&hero).f25C4 != 0x1D) {
            qzero(&stick);
            stick.x = *(f32 *)((u8 *)hero_pad + 0x100);
            stick.y = *(f32 *)((u8 *)hero_pad + 0x104);
            abs_x = fabs_asm(stick.x);
            leftward = stick.x < 0.0f;
            switch ((*(HeroHelpState *)&hero).f710) {
            case 0:
                if (0.8f < abs_x) {
                    (*(HeroHelpState *)&hero).f714 = leftward;
                    (*(HeroHelpState *)&hero).f710 = 1;
                    (*(HeroHelpState *)&hero).f718 = 0;
                    (*(HeroHelpState *)&hero).f71C = 0;
                }
                break;
            case 1:
                n = (*(HeroHelpState *)&hero).f718 + 1;
                (*(HeroHelpState *)&hero).f718 = n;
                if (abs_x < 0.2f) {
                    if (n > 8) {
                        (*(HeroHelpState *)&hero).f71C = 0;
                        (*(HeroHelpState *)&hero).f710 = 2;
                    } else {
                        (*(HeroHelpState *)&hero).f710 = 0;
                    }
                } else if ((*(HeroHelpState *)&hero).f714 != leftward) {
                    if (n > 8) {
                        (*(HeroHelpState *)&hero).f71C = 0;
                        (*(HeroHelpState *)&hero).f710 = 3;
                    } else {
                        (*(HeroHelpState *)&hero).f710 = 0;
                    }
                }
                break;
            case 2:
                (*(HeroHelpState *)&hero).f71C++;
                if (0.8f < abs_x && leftward != (*(HeroHelpState *)&hero).f714) {
                    (*(HeroHelpState *)&hero).f71C = 0;
                    (*(HeroHelpState *)&hero).f710 = 3;
                } else if ((*(HeroHelpState *)&hero).f71C > 100) {
                    (*(HeroHelpState *)&hero).f710 = 0;
                }
                break;
            case 3:
                n = (*(HeroHelpState *)&hero).f71C + 1;
                (*(HeroHelpState *)&hero).f71C = n;
                if (n > 0x21 && (*(HeroHelpState *)&hero).f718 + 0x11 < n) {
                    {
                        UsageRecord *records;
                        s32 time_now;
                        records = usage_records;
                        if (records[40].count <= 0xFFFE) records[40].count++;
                        time_now = play_time_ticks;
                        time_now = (time_now * 5 + 2) / 6;
                        if (records[40].time < time_now) records[40].time = time_now;
                        records[40].mask = records[40].mask | (1 << level_current) | 0x80000000;
                    }
                    if (usage_records[40].count > 1) help_show(0xB7A, 0x1D);
                    (*(HeroHelpState *)&hero).f710 = 0;
                } else if (abs_x < 0.2f || leftward == (*(HeroHelpState *)&hero).f714) {
                    (*(HeroHelpState *)&hero).f710 = 0;
                }
                break;
            }
        }
    }
    if (frame_counter < 0x78) {
        if (level_current == 2 || level_current == 4 || level_current == 7) {
            now = (play_time_ticks * 5 + 2) / 6;
            if ((u32)(now - usage_records[20].time) > 180000 && (u32)(now - help_slots[60].time) > 180000 &&
                !(help_slots[60].mask & 0x80000000)) {
                help_show(0xB99, 0x3C);
            }
        }
    }
    if (frame_counter > 0 && (frame_counter & 0x7F) == 0) {
        if (story_flags.fDF < 7) {
            gun_count = 0;
            for (i = 0; i < 0x9C; i++) {
                if ((weapon_table_l01_004E1638 + item_weapon_rows[i])->f8 == 0 && i != 9 && ((u8 *)item_owned)[i] != 0) {
                    if (item_can_quick_select(i)) gun_count++;
                }
                if (story_flags.f85 == 0 && (i == 0xB || i == 0x14)) {
                    if (((u8 *)item_owned)[i]) gun_count--;
                }
                if (story_flags.fD6 != 0 && story_flags.fD6 == i) {
                    if (((u8 *)item_owned)[i]) gun_count--;
                }
            }
            if (usage_records[21].count == 0) {
                if (gun_count >= 9 && help_slots[19].count == 0) {
                    if (help_show(0xB3E, 0x13)) {
                        story_flags.fDF |= 1;
                        objectives_refresh_all();
                    }
                } else if (gun_count > 0x10 && !(story_flags.fDF & 2)) {
                    if (help_show(0xB3E, 0x13)) {
                        story_flags.fDF |= 2;
                        objectives_refresh_all();
                    }
                }
            }
            if (gun_count >= 9 && !(story_flags.fDF & 4)) {
                if (hero_camera_allowed()) {
                    if (help_show(0x14FC, 0x11F)) {
                        story_flags.fDF |= 4;
                        objectives_refresh_all();
                    }
                } else {
                    if (help_show(0x14FB, 0x11E)) {
                        story_flags.fDF |= 4;
                        objectives_refresh_all();
                    }
                }
            }
        }
        /* rac2's voice line 0xa23 (rac2 src/pal/levels/shared/L00_002A6688-mode.c: f229c == 17 && f1bc > 250
         * && its history record 0x7a unseen), here help 0x14 between 0x13 and 0x15. Retail keeps only the first
         * two tests' lw/bne/lw/slti: the arm is a dead store (st is not read again), so flow deletes it, flow2's
         * one-pass tidy drops the third test's jump but not the slti's (its block still has two successors),
         * and jump2 deletes that jump once its arm is empty, leaving the compare. No live form exists: a live
         * arm emits code retail lacks, and an arm cse or jump can delete (empty, constant, fresh local) takes
         * the whole test with it (114) or leaves only lw/li (104). Precedent: rac2 src/pal/game/00335118-g8.c
         * (`if (missing > 0) played = vars->item + 1;`: flow deletes the arm and jump2 the emptied test). */
        if ((*(HeroHelpState *)&hero).f25CC == 0x11 && (*(HeroHelpState *)&hero).f1BC > 250 && help_slots[20].count == 0) state = (*(HeroHelpState *)&hero).f25C4;
        if (help_slots[21].count == 0) {
            if (challenge_mode_active()) {
                if (hero_max_health[0] == 200) help_show(0xB40, 0x15);
            } else {
                if (hero_max_health[0] == 100) help_show(0xB40, 0x15);
            }
        }
    }
    if ((*(HeroHelpState *)&hero).f1434 == 0 && ((*(HeroHelpState *)&hero).f16B0 != 1 || pad_pressed_within(0x28, 2, 0, 0) == 0)) {
        (*(HeroHelpState *)&hero).f220 = 0;
    } else if ((*(HeroHelpState *)&hero).f25C4 != 0) {
        (*(HeroHelpState *)&hero).f220++;
    }
    if ((*(HeroHelpState *)&hero).f220 > 0x32) {
        {
            UsageRecord *records;
            s32 time_now;
            records = usage_records;
            if (records[37].count <= 0xFFFE) records[37].count++;
            time_now = play_time_ticks;
            time_now = (time_now * 5 + 2) / 6;
            if (records[37].time < time_now) records[37].time = time_now;
            records[37].mask = records[37].mask | (1 << level_current) | 0x80000000;
        }
    }
    help_queue_update();
}
/* localdecomp:end func_L01_004E1638 */

/* localdecomp:start func_L01_004E1F00 */
typedef struct {
    u128_t matrix[4]; /* 0x0: his matrix rows */
    u8 pad_40[0x40];
    u128_t pos; /* 0x80: position */
    u128_t rot; /* 0x90: roll, pitch, yaw */
    u8 pad_A0[0x10];
    u128_t xB0; /* 0xB0 */
    u8 pad_C0[0x20];
    u128_t pickup_point; /* 0xE0: 0.7 u above his feet */
    u8 pad_F0[0x60];
    u128_t carried; /* 0x150: what the platform carry moved him */
    u8 pad_160[0x10];
    f32 speed_own_a; /* 0x170 */
    f32 speed_own_b; /* 0x174 */
    u8 pad_178[0xA2];
    s16 x21A; /* 0x21A */
    u8 pad_21C[0xC4];
    u128_t down; /* 0x2E0 */
    u8 pad_2F0[0x4C];
    f32 ground_clearance; /* 0x33C */
    u8 pad_340[0x10];
    f32 water_height; /* 0x350 */
    u8 pad_354[0x8];
    s32 ground_moby; /* 0x35C */
    s32 ground_frames; /* 0x360 */
    u8 pad_364[0x4];
    u16 x368; /* 0x368 */
    u8 pad_36A[0x2];
    u16 frames_off_any; /* 0x36C */
    u16 air_frames; /* 0x36E */
    u8 pad_370[0xFE];
    u8 past_apex; /* 0x46E */
    u8 pad_46F[0xF];
    u16 frames_to_land; /* 0x47E */
    u8 pad_480[0x70];
    u128_t x4F0; /* 0x4F0 */
    u8 pad_500[0x24];
    f32 ledge_wall_yaw; /* 0x524 */
    u8 pad_528[0x4FC];
    s32 xA24; /* 0xA24 */
    u8 pad_A28[0x2C];
    s32 xA54; /* 0xA54 */
    u8 pad_A58[0x8];
    f32 xA60; /* 0xA60 */
    u8 pad_A64[0x8];
    f32 xA6C; /* 0xA6C */
    u8 pad_A70[0x9C4];
    u16 lockon_strafing; /* 0x1434 */
    u8 pad_1436[0x40];
    u8 in_puddle; /* 0x1476 */
    u8 x1477; /* 0x1477 */
    u8 x1478; /* 0x1478 */
    u8 pad_1479[0x4];
    u8 x147D; /* 0x147D */
    u8 x147E; /* 0x147E */
    u8 pad_147F[0xC1];
    u128_t look_cam_matrix[3]; /* 0x1540: free-look camera matrix */
    u128_t look_cam_pos; /* 0x1570 */
    u8 pad_1580[0x130];
    u8 camera_mode; /* 0x16B0 */
    u8 pad_16B1[0x32F];
    s32 x19E0; /* 0x19E0 */
    u8 pad_19E4[0xBDC];
    s32 body_moby; /* 0x25C0 */
    s32 state; /* 0x25C4 */
    u8 pad_25C8[0x4];
    s32 state_type; /* 0x25CC */
    s32 prev_state; /* 0x25D0 */
    u8 pad_25D4[0x10];
    u8 critter_mode; /* 0x25E4 */
    u8 pad_25E5[0x227];
    s32 camera_request; /* 0x280C */
} HeroCameraSource;

typedef struct {
    u128_t matrix[4]; /* 0x0 */
    u128_t pos; /* 0x40 */
    u128_t rot; /* 0x50 */
    u128_t pickup_point; /* 0x60 */
    u128_t carried; /* 0x70 */
    u128_t down; /* 0x80 */
    u128_t x90; /* 0x90 */
    u128_t xA0; /* 0xA0 */
    u128_t look_cam_matrix[3]; /* 0xB0 */
    u128_t look_cam_pos; /* 0xE0 */
    s32 body_moby; /* 0xF0 */
    s32 xF4; /* 0xF4 */
    s32 ground_moby; /* 0xF8 */
    s32 camera_request; /* 0xFC */
    s32 state; /* 0x100 */
    s32 state_type; /* 0x104 */
    s32 prev_state; /* 0x108 */
    f32 speed_own_a; /* 0x10C */
    f32 speed_own_b; /* 0x110 */
    f32 ground_clearance; /* 0x114 */
    f32 water_height; /* 0x118 */
    s32 ground_frames; /* 0x11C */
    u16 frames_off_any; /* 0x120 */
    u16 air_frames; /* 0x122 */
    u16 x368; /* 0x124 */
    u16 lockon_strafing; /* 0x126 */
    u16 frames_to_land; /* 0x128 */
    u8 past_apex; /* 0x12A */
    u8 critter_mode; /* 0x12B */
    u8 x12C; /* 0x12C */
    u8 camera_mode; /* 0x12D */
    u8 x1477; /* 0x12E */
    u8 x147D; /* 0x12F */
    u8 x1478; /* 0x130 */
    u8 x147E; /* 0x131 */
    u8 in_puddle; /* 0x132 */
    u8 x133; /* 0x133 */
    s32 x134; /* 0x134 */
    s32 x138; /* 0x138 */
    f32 x13C; /* 0x13C */
    f32 x140; /* 0x140 */
    s32 x144; /* 0x144 */
    f32 ledge_wall_yaw; /* 0x148 */
    u8 pad_14C[0x460 - 0x14C];
} CameraHeroData;

extern HeroBlock hero;
extern CameraHeroData camera_hero_copies[];
extern s32 hero_pad;
extern void copy_memory_aligned(void *dst, void *src, s32 n);

/* camera_hero_copy: copies the hero into camera `camera`'s CameraHeroData */
void camera_hero_copy(s32 camera)
{
    CameraHeroData *copy = &camera_hero_copies[camera];

    copy->matrix[0] = ((HeroCameraSource *)&hero)->matrix[0];
    copy->matrix[1] = ((HeroCameraSource *)&hero)->matrix[1];
    copy->matrix[2] = ((HeroCameraSource *)&hero)->matrix[2];
    copy->matrix[3] = ((HeroCameraSource *)&hero)->matrix[3];
    copy->pos = ((HeroCameraSource *)&hero)->pos;
    copy->rot = ((HeroCameraSource *)&hero)->rot;
    copy->pickup_point = ((HeroCameraSource *)&hero)->pickup_point;
    copy->carried = ((HeroCameraSource *)&hero)->carried;
    copy->down = ((HeroCameraSource *)&hero)->down;
    copy->x90 = ((HeroCameraSource *)&hero)->x4F0;
    copy->xA0 = ((HeroCameraSource *)&hero)->xB0;
    copy->look_cam_pos = ((HeroCameraSource *)&hero)->look_cam_pos;
    copy_memory_aligned(copy->look_cam_matrix, ((HeroCameraSource *)&hero)->look_cam_matrix, 0x30);
    copy->body_moby = ((HeroCameraSource *)&hero)->body_moby;
    copy->xF4 = ((HeroCameraSource *)&hero)->x19E0;
    copy->ground_moby = ((HeroCameraSource *)&hero)->ground_moby;
    copy->camera_request = ((HeroCameraSource *)&hero)->camera_request;
    copy->state = ((HeroCameraSource *)&hero)->state;
    copy->state_type = ((HeroCameraSource *)&hero)->state_type;
    copy->prev_state = ((HeroCameraSource *)&hero)->prev_state;
    copy->speed_own_a = ((HeroCameraSource *)&hero)->speed_own_a;
    copy->speed_own_b = ((HeroCameraSource *)&hero)->speed_own_b;
    copy->ground_clearance = ((HeroCameraSource *)&hero)->ground_clearance;
    copy->water_height = ((HeroCameraSource *)&hero)->water_height;
    copy->ground_frames = ((HeroCameraSource *)&hero)->ground_frames;
    copy->frames_off_any = ((HeroCameraSource *)&hero)->frames_off_any;
    copy->air_frames = ((HeroCameraSource *)&hero)->air_frames;
    copy->x368 = ((HeroCameraSource *)&hero)->x368;
    copy->lockon_strafing = ((HeroCameraSource *)&hero)->lockon_strafing;
    copy->frames_to_land = ((HeroCameraSource *)&hero)->frames_to_land;
    copy->past_apex = ((HeroCameraSource *)&hero)->past_apex;
    copy->critter_mode = ((HeroCameraSource *)&hero)->critter_mode;
    copy->x12C = 0;
    copy->camera_mode = ((HeroCameraSource *)&hero)->camera_mode;
    copy->x1477 = ((HeroCameraSource *)&hero)->x1477;
    copy->x147D = ((HeroCameraSource *)&hero)->x147D;
    copy->x1478 = ((HeroCameraSource *)&hero)->x1478;
    copy->x147E = ((HeroCameraSource *)&hero)->x147E;
    copy->in_puddle = ((HeroCameraSource *)&hero)->in_puddle;
    copy->x133 = 0;
    copy->x134 = hero_pad;
    if (((HeroCameraSource *)&hero)->state_type == 14) {
        copy->x138 = ((HeroCameraSource *)&hero)->xA54;
        copy->x13C = ((HeroCameraSource *)&hero)->xA6C;
        copy->x140 = ((HeroCameraSource *)&hero)->xA60;
    } else if (((HeroCameraSource *)&hero)->state_type == 13) {
        copy->x138 = ((HeroCameraSource *)&hero)->xA24;
    }
    copy->x144 = ((HeroCameraSource *)&hero)->x21A;
    copy->ledge_wall_yaw = ((HeroCameraSource *)&hero)->ledge_wall_yaw;
}
/* localdecomp:end func_L01_004E1F00 */

/* localdecomp:start func_L01_004E20E8 */
#include "vu0.h"
extern s32 level_custom_gravity;
extern s32 game_mode_current;
extern u8 item_owned_11[];
typedef struct { u8 pad0[0x50]; u8 *object; u8 pad54[0x2A0-0x54]; s16 counter; } HeroCameraState;
extern HeroCameraState camera_transform;
typedef struct {
    u8 p0[0x80];
    vu0_v4 f80;
    vu0_v4 f90;
    u8 pA0[0x70];
    vu0_v4 f110;
    u8 p120[0x58];
    f32 f178;
    u8 p17C[0x18C];
    f32 f308;
    u8 p30C[0x2C];
    f32 f338;
    f32 f33C;
    u8 p340[0x1C0];
    vu0_v4 f500;
    u8 p510[0x518];
    s32 fA28;
    u8 pA2C[0x32];
    s16 fA5E;
    u8 pA60[0x64];
    s32 fAC4;
    u8 pAC8[0x760];
    s32 f1228;
    u8 p122C[0x24A];
    u8 f1476;
    u8 f1477;
    u8 f1478;
    u8 p1479[0x4];
    u8 f147D;
    u8 f147E;
    u8 p147F[0xF51];
    s16 f23D0;
    s16 f23D2;
    u8 p23D4[0x1EC];
    s32 f25C0;
    s32 f25C4;
    u8 p25C8[0x1C];
    u8 f25E4;
    u8 f25E5;
    u8 p25E6[0x1];
    u8 f25E7;
    u8 f25E8;
    u8 p25E9[0x7];
    u8 f25F0;
    u8 p25F1[0x21B];
    s32 f280C;
} HeroFrameState;
/* The hero's per-frame driver in normal play: input and movement, ledge and target searches,
   state transitions, animation, camera and effects. Bodies other than 0 take the shorter path
   through `hero_tick_other_body`. */
void hero_tick(void) {
    extern void vec_scale(void *,void *,f32);
    extern f32 vec_distance_xy(void *,void *);
    extern f32 fast_atan2(f32,f32);
    extern f32 angle_between(f32,f32);
    extern int coll_line(char *,char *,int,int,int);
    extern void map_reveal_around(void *);
    extern void moby_env_transition_apply(s32);
    extern s32 pad_pressed_within(s32,s32,s32,s32);
    extern void hero_joint_springs_update(void);
    extern void hero_eyes_follow(void);
    extern void func_L01_004E0920(void);
    extern void hero_footsteps_update(void);
    extern void hero_tick_other_body(void);
    extern void hero_help_track(void);
    extern void camera_hero_copy(s32);
    extern void hero_tick(void);
    extern s32 hero_in_level_vehicle(void);
    extern void hero_damage_flash(void);
    extern void hero_scale_update(void);
    extern void camera_pulse_update(void);
    extern void hero_body_moby_sync(void);
    extern void hero_shadow_update(void);
    extern void hero_attach_matrices();
    extern void hero_gun_arm_raise(void);
    extern void hero_idle_glance(void);
    extern void func_L01_004E6D10_004E20E8(void);
    extern void hero_head_look(void);
    extern void hero_joint_and_point_effects(void);
    extern void hero_floor_material(void);
    extern void hero_detect_ledge(void *,void *,void *);
    extern void hero_find_rail(void);
    extern void hero_find_zipline(void);
    extern void hero_enemy_roster_swap_004E20E8(void);
    extern void hero_hand_update(void);
    extern void hero_items_frame(void);
    extern void hero_update(void);
    extern void hero_slope_lean(void);
    extern void UpdateDelayedSounds(void);
    extern void hero_find_swingshot_node(void);
    extern void hero_find_active_swingshot_node(void);
    extern void hero_find_blue_swingshot_target(void);
    extern s32 hero_find_visible_target(void);
    extern void hero_transitions(void);
    extern void hero_anim_update(void);
    extern void set_hero_item_moby_flag_bit0(s32);
    extern void hero_update_item_visibility(void);
    extern void hero_model_color_pulse(s32);
    extern void hero_camera_update(void);
    extern void xp_level_check(void);
    extern s32 hero_camera_allowed(void);
    vu0_v4 point,top,bottom;
    s32 run_search;
    s32 in_search_area;
    (*(HeroFrameState *)&hero).f23D2=0;
    (*(HeroFrameState *)&hero).f23D0=0;
    if ((*(HeroFrameState *)&hero).f25E4) {
        hero_tick_other_body();
        camera_hero_copy(0);
        if ((*(HeroFrameState *)&hero).f25E4==5) hero_help_track();
        return;
    }
    run_search=0;
    hero_anim_update();
    hero_update();
    hero_floor_material();
    hero_detect_ledge(&(*(HeroFrameState *)&hero).f80,&(*(HeroFrameState *)&hero).f90,&(*(HeroFrameState *)&hero).f500);
    hero_find_rail();
    hero_find_zipline();
    if ((*(HeroFrameState *)&hero).f338==0.0f || (*(HeroFrameState *)&hero).f308-(*(HeroFrameState *)&hero).f338>2.0f || (*(HeroFrameState *)&hero).f147D || (*(HeroFrameState *)&hero).f1476 || (*(HeroFrameState *)&hero).f147E || (*(HeroFrameState *)&hero).f1477 || (*(HeroFrameState *)&hero).f1478) run_search=1;
    if (pad_pressed_within(0x20,0x11,0,0)) {
        if ((*(HeroFrameState *)&hero).f33C>0.7f && (*(HeroFrameState *)&hero).f178>0.10000000894069672f) {
            vec_scale(&point,&(*(HeroFrameState *)&hero).f110,20.0f);
            point.z=0.0f;
            {
                vu0_q a, b;
                __asm__("lqc2 %0, %1" : "=j"(a) : "m"((*(HeroFrameState *)&hero).f80));
                __asm__("lqc2 %0, %1" : "=j"(b) : "m"(point));
                __asm__("vadd.xyz %0, %1, %2" : "=j"(b) : "j"(b), "j"(a));
                __asm__("sqc2 %1, %0" : "=m"(point) : "j"(b));
            }
            *(vu0_q *)&top=*(vu0_q *)&point;
            *(vu0_q *)&bottom=*(vu0_q *)&point;
            top.z+=1.0f;
            bottom.z-=1.5f;
            if (!coll_line((char *)&top,(char *)&bottom,2,0,0)) run_search=1;
        }
    }
    if (level_custom_gravity) run_search=0;
    if (pad_pressed_within(0x20,4,0,0)) {
        if ((*(HeroFrameState *)&hero).f1228==11) goto update;
        in_search_area=level_current==5;
        if (level_current==17) {
            *(vu0_q *)&point=0;
            point.x=424.5f;
            point.y=455.70001220703125f;
            point.z=120.2699966430664f;
            if (vec_distance_xy(&(*(HeroFrameState *)&hero).f80,&point)<11.5f) {
                f32 angle=fast_atan2(point.x-(*(HeroFrameState *)&hero).f80.x,point.y-(*(HeroFrameState *)&hero).f80.y);
                if (angle_between((*(HeroFrameState *)&hero).f90.z,angle)<30.0f) in_search_area=1;
            }
        }
        if (in_search_area) {
            hero_find_visible_target();
            if ((*(HeroFrameState *)&hero).fAC4) run_search=1;
        }
    }
    if ((*(HeroFrameState *)&hero).f1228==11 || run_search) {
update:
        hero_find_swingshot_node();
        hero_find_active_swingshot_node();
        hero_find_blue_swingshot_target();
        hero_find_visible_target();
        if (((*(HeroFrameState *)&hero).fA28 || (*(HeroFrameState *)&hero).fA5E || (*(HeroFrameState *)&hero).fAC4) && run_search && (*(HeroFrameState *)&hero).f25E8==0 && (*(HeroFrameState *)&hero).f25F0==0 && item_owned_11[0]) (*(HeroFrameState *)&hero).f25E7=1;
    }
    hero_transitions();
    if (game_mode_current==2 || game_mode_current==6) {
        if ((*(HeroFrameState *)&hero).f25E5) set_hero_item_moby_flag_bit0(0);
        else hero_update_item_visibility();
        camera_hero_copy(0);
        return;
    }
    hero_model_color_pulse((*(HeroFrameState *)&hero).f25C0);
    hero_enemy_roster_swap_004E20E8();
    if ((*(HeroFrameState *)&hero).f25E4) {
        camera_hero_copy(0);
        return;
    }
    UpdateDelayedSounds();
    hero_joint_and_point_effects();
    hero_gun_arm_raise();
    hero_idle_glance();
    hero_head_look();
    func_L01_004E6D10_004E20E8();
    hero_eyes_follow();
    func_L01_004E0920();
    hero_slope_lean();
    hero_joint_springs_update();
    hero_body_moby_sync();
    hero_attach_matrices(0);
    hero_items_frame();
    hero_hand_update();
    if ((*(HeroFrameState *)&hero).f25E5 || hero_camera_allowed()==2) {
        if (hero_camera_allowed()==2 && (camera_transform.counter || (camera_transform.object && *(s16 *)(camera_transform.object+0x86)==0))) hero_update_item_visibility();
        else set_hero_item_moby_flag_bit0(0);
    } else hero_update_item_visibility();
    camera_pulse_update();
    hero_scale_update();
    hero_help_track();
    xp_level_check();
    hero_footsteps_update();
    hero_camera_update();
    if ((*(HeroFrameState *)&hero).f25C4!=0x31 || hero_in_level_vehicle()) map_reveal_around(&(*(HeroFrameState *)&hero).f80);
    moby_env_transition_apply((*(HeroFrameState *)&hero).f25C0);
    hero_damage_flash();
    hero_shadow_update();
    if (hero_camera_allowed() && (*(HeroFrameState *)&hero).f280C!=4 && (*(HeroFrameState *)&hero).f280C!=0x51) (*(HeroFrameState *)&hero).f280C=0x20;
    camera_hero_copy(0);
}
/* localdecomp:end func_L01_004E20E8 */

/* localdecomp:start func_L01_004E26A0 */
extern s32 level_current;
extern s32 hero_riding_vehicle_of_kind(s32);

/* Returns 1 when the hero's vehicle is one this level cares about: kind 4 in level 9, kind 1 or
   2 in level 19. */
s32 hero_in_level_vehicle(void) {
    s32 result = 0;

    switch (level_current) {
    case 9:
        result = hero_riding_vehicle_of_kind(4) != 0;
        break;
    case 19:
        if (hero_riding_vehicle_of_kind(1) || hero_riding_vehicle_of_kind(2)) {
            result = 1;
        }
        break;
    }
    return result;
}
/* localdecomp:end func_L01_004E26A0 */

/* localdecomp:start func_L01_004E2720 */
/* Copies the 8 bytes at +0x38 of the hero's body moby (its lighting) to each of the up to 21
   item mobys attached to him. */
void func_L01_004E2720(void)
{
    u8 *hero_bytes = (u8 *)&hero;
    s32 i;
    s32 j;

    for (i = 0; i < 7; i++) {
        for (j = 0; j < 3; j++) {
            u8 *item_moby = *(u8 **)(hero_bytes + 0x1200 + i * 80);

            if (j == 1)
                item_moby = *(u8 **)(hero_bytes + 0x1204 + i * 80);
            else if (j == 2)
                item_moby = *(u8 **)(hero_bytes + 0x1208 + i * 80);
            if (item_moby != 0)
                *(u64l *)(item_moby + 0x38) = *(u64l *)(*(u8 **)(hero_bytes + 0x25C0) + 0x38);
        }
    }
}
/* localdecomp:end func_L01_004E2720 */

/* localdecomp:start func_L01_004E27A0 */
/* Does nothing. */
void func_L01_004E27A0(void) {

}
/* localdecomp:end func_L01_004E27A0 */
