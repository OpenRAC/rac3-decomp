#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_0021de20.h"
#include "names/variants/levels/01_veldin/enemies/tyhrranoid_two_eyed_die.h"
#include "vu0.h"

/* localdecomp:start func_L01_00356588 */
void moby_killed(s32, s32, s32);
extern void moby_remove(s32 p);

/* Kills the Two-Eyed Tyhrranoid: removes its gun and reports the moby as killed. */
void tyhrranoid_two_eyed_die(char *moby) {
    char *pvars = *(char **)(moby + 0x68);
    if (*(s32 *)(pvars + 0x360)) {
        moby_remove(*(s32 *)(pvars + 0x360));
        *(s32 *)(pvars + 0x360) = 0;
        *(s32 *)(pvars + 0x240) = 0;
    }
    moby_killed((s32)moby, 0, 3);
}
/* localdecomp:end func_L01_00356588 */

/* localdecomp:start func_L01_003565E0 */
extern void timer_tick(void *);
extern void timer_tick_short(void *);
extern void joint_layer_target_scale_by_flag(u8 *, void *, s32, s32, f32);
extern void draw_callback2_add(void (*)(void), s32);
extern void tyhrranoid_gun_glow_draw(void);

/* End-of-update housekeeping for the Two-Eyed Tyhrranoid: ticks its timers and frame counter,
   scales a joint layer and queues the gun's glow to be drawn. */
void tyhrranoid_two_eyed_post_update(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 104);

    timer_tick(pvars + 752);
    timer_tick_short(pvars + 756);
    if (*(u16 *)(moby + 150) < 0xFFFF) {
        *(u16 *)(moby + 150) += 1;
    }
    joint_layer_target_scale_by_flag(moby, pvars + 608, 2, 1, 2.5f);
    if (*(s32 *)(pvars + 864) != 0) {
        draw_callback2_add(tyhrranoid_gun_glow_draw, *(s32 *)(pvars + 864));
    }
}
/* localdecomp:end func_L01_003565E0 */

/* localdecomp:start func_L01_00356668 */
extern u8 *moby_array_6668;
__asm__(".extern D_L01_001E001C_6668, 16");
extern s32 moby_group_total;
__asm__(".extern D_001E0058_sda, 4");
extern s16 *moby_groups[];

typedef struct { u8 p0[0x68]; u8 *f68; } R;
/* Alerts the Tyhrranoids in the moby's group: sets the alert flag in the pvars of those of its
   own class or class 0x16E5 (+0x2F8) and of class 0x16BD (+0x2E8). */
void tyhrranoid_group_alert(u8 *moby) {
    s16 *member;
    if (moby[0x21] != 0xFF) {
        member = moby_groups[moby[0x21]];
        while (moby[0x21] != 0xFF && moby[0x21] <= moby_group_total && member != 0 && (member[-1] >= 0 || member == moby_groups[moby[0x21]])) {
            R *other = (R *)(moby_array_6668 + ((*(u16 *)member & 0x7FFF) << 8));
            s16 other_class, own_class;
            if (other == 0) break;
            other_class = *(s16 *)((u8 *)other + 0xAA);
            own_class = *(s16 *)(moby + 0xAA);
            if (other_class == own_class || other_class == 0x16E5) {
                *(s32 *)(other->f68 + 0x2F8) = 1;
            } else if (other_class == 0x16BD) {
                *(s32 *)(other->f68 + 0x2E8) = 1;
            }
            member++;
        }
    }
}
/* localdecomp:end func_L01_00356668 */

/* localdecomp:start func_L01_00356748 */
typedef struct { u8 p0[0x20]; u8 b20; u8 p21[0x89]; s16 hAA; } R_6748;
extern u8 *moby_array_6748;
__asm__(".extern D_L01_001E001C_6748, 16");
extern s32 moby_group_total_6748;
/* Returns the first moby of the group that has class 0x16E4 (Two-Eyed Tyhrranoid) and is in
   state 0x18 (hidden), or 0 when there is none. */
R_6748 *find_hidden_two_eyed_tyhrranoid(s32 group) {
    s16 *member = moby_groups[group];
    if ((group & 0xFF) != 0xFF && group <= moby_group_total_6748 && member != 0) {
        do {
            R_6748 *other = (R_6748 *)(moby_array_6748 + ((*(u16 *)member & 0x7FFF) << 8));
            if (other == 0) break;
            if (other->hAA == 0x16E4 && other->b20 == 0x18) return other;
            member++;
            if (!((group & 0xFF) != 0xFF && group <= moby_group_total_6748 && member != 0)) break;
        } while (member[-1] >= 0 || member == moby_groups[group]);
    }
    return 0;
}
/* localdecomp:end func_L01_00356748 */

/* localdecomp:start func_L01_00356818 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) W4_356818;
typedef struct { char p0[0x10]; s32 f10; char p1[0x10]; f32 f24; char p2[0x1c]; u16 f44; } TyhrranoidClassView;
typedef struct TwoEyedTyhrranoidMoby { char p0[0x24]; TyhrranoidClassView *f24; char p28[4]; f32 f2c; char p30[4]; u16 f34; char p36[0x32]; struct TwoEyedTyhrranoidVars *f68; char p6c[0x2c]; s32 f98; } TwoEyedTyhrranoidMoby;
typedef struct { char p0[0x10]; W4_356818 f10; char p1[0xa0]; W4_356818 fC0; char p2[0x20]; W4_356818 fF0; } R_356818;
typedef struct TwoEyedTyhrranoidVars { char p0[0xF8]; s32 f0F8; s32 f0FC; s32 f100; char p1[0x14]; f32 f118; char p2[4]; f32 f120; char p3[0x24]; s32 f148; char p4[0x208]; s32 f354; f32 scale_factor; TwoEyedTyhrranoidMoby *f35C; TwoEyedTyhrranoidMoby *gun; } TwoEyedTyhrranoidVars;
extern f32 D_001DD5D0_sda; __asm__(".extern D_001DD5D0_sda, 4");
extern s32 D_001DD61C_sda; __asm__(".extern D_001DD61C_sda, 4");
extern f32 D_001DD5C0_sda; __asm__(".extern D_001DD5C0_sda, 4");
extern f32 D_001DD5C4_sda; __asm__(".extern D_001DD5C4_sda, 4");
extern f32 tyhrranoid_two_eyed_jump_takeoff_frame; __asm__(".extern D_001DD5B4_sda, 4");
extern s32 D_001DD5B0_sda; __asm__(".extern D_001DD5B0_sda, 4");
extern void func_0040EB68(void *a, void *b);
extern void func_0044FD88(void *o, void *c, s32 a, s32 b);
extern void func_0040E3C0(f32 f, void *a, void *b);
extern void moby_set_state(void *o, s32 a, s32 b);
extern void func_00444CB8(void *o, s32 a, s32 b);

/* Starts a Two-Eyed Tyhrranoid jumping out from a position with the given yaw: shows it and its
   gun, sets its scale and launch velocity, records the moby it was launched from, and enters
   state 0x19. */
void tyhrranoid_two_eyed_launch(TwoEyedTyhrranoidMoby *moby, W4_356818 *position, f32 yaw, s32 launched_from) {
    W4_356818 rotation;
    TwoEyedTyhrranoidVars *pvars;
    qzero(&rotation);
    pvars = moby->f68;
    rotation.z = yaw;
    ((R_356818 *)moby)->f10 = *position;
    ((R_356818 *)moby)->fF0 = rotation;
    func_0040EB68((char *)moby + 0xC0, &rotation);
    moby->f34 = (moby->f34 & 0xFFBE);
    moby->f34 |= moby->f24->f44 & 0x1000;
    moby->f98 = moby->f24->f10;
    pvars->scale_factor = D_001DD5D0_sda;
    moby->f2c = moby->f24->f24 * pvars->scale_factor;
    if (pvars->gun) {
        func_0044FD88(moby, pvars->gun, 1, D_001DD61C_sda);
        pvars->gun->f34 &= 0xFFBE;
        pvars->gun->f34 |= pvars->gun->f24->f44 & 0x1000;
        pvars->gun->f98 = pvars->gun->f24->f10;
        pvars->gun->f2c = pvars->gun->f24->f24 * pvars->scale_factor;
    }
    pvars->f354 = launched_from;
    func_0040E3C0(D_001DD5C0_sda, (char *)pvars + 0x110, (char *)moby + 0xC0);
    pvars->f120 = D_001DD5C0_sda;
    pvars->f118 = D_001DD5C4_sda;
    pvars->f148 = -1;
    pvars->f100 = 0;
    pvars->f0F8 = 0;
    pvars->f0FC = 0;
    qzero((char *)pvars + 0xC0);
    moby_set_state(moby, 0x19, 4);
    func_00444CB8(moby, D_001DD5B0_sda, (s32)tyhrranoid_two_eyed_jump_takeoff_frame);
}
/* localdecomp:end func_L01_00356818 */

/* localdecomp:start func_L01_00356990 */
/* Clears the launched-from moby (+0x354) in the moby's pvars. */
void tyhrranoid_two_eyed_forget_launcher(char *moby) {
    *(int *)(*(char **)(moby + 0x68) + 0x354) = 0;
}
/* localdecomp:end func_L01_00356990 */

/* localdecomp:start func_L01_003569A0 */
extern f32 tyhrranoid_two_eyed_jump_takeoff_frame; __asm__(".extern D_001DD5B4_sda, 4");
extern s32 D_001DD5B0_sda; __asm__(".extern D_001DD5B0_sda, 4");
extern f32 D_001DD5D8_sda; __asm__(".extern D_001DD5D8_sda, 4");
extern f32 D_001DD5C8_sda; __asm__(".extern D_001DD5C8_sda, 4");
extern f32 D_001DD5CC_sda; __asm__(".extern D_001DD5CC_sda, 4");

/* Starts a Two-Eyed Tyhrranoid's drop-in from a position with the given yaw: like
   `tyhrranoid_two_eyed_launch` but with its own scale and speed constants and no launching moby. */
void tyhrranoid_two_eyed_drop_in(TwoEyedTyhrranoidMoby *moby, W4_356818 *position, f32 yaw) {
    W4_356818 rotation;
    TwoEyedTyhrranoidVars *pvars;
    qzero(&rotation);
    pvars = moby->f68;
    rotation.z = yaw;
    ((R_356818 *)moby)->f10 = *position;
    ((R_356818 *)moby)->fF0 = rotation;
    func_0040EB68((char *)moby + 0xC0, &rotation);
    moby->f34 = (moby->f34 & 0xFFBE);
    moby->f34 |= moby->f24->f44 & 0x1000;
    moby->f98 = moby->f24->f10;
    pvars->scale_factor = D_001DD5D8_sda;
    moby->f2c = moby->f24->f24 * pvars->scale_factor;
    pvars->f354 = 0;
    func_0040E3C0(D_001DD5C8_sda, (char *)pvars + 0x110, (char *)moby + 0xC0);
    pvars->f100 = 0;
    pvars->f0F8 = 0;
    pvars->f0FC = 0;
    pvars->f148 = -1;
    pvars->f118 = D_001DD5CC_sda;
    qzero((char *)pvars + 0xC0);
    moby_set_state(moby, 0x19, 4);
    func_00444CB8(moby, D_001DD5B0_sda, (s32)tyhrranoid_two_eyed_jump_takeoff_frame);
}
/* localdecomp:end func_L01_003569A0 */

/* localdecomp:start func_L01_00356A98 */
typedef struct { s32 w0; f32 f4; s32 w8; f32 fc; s32 w10; s32 w14; s32 w18; } SrcData;
typedef struct {
    u8 pad0[0x2e0]; s32 w2e0; f32 f2e4; s32 w2e8; f32 f2ec;
    u8 pad2f0[0x344 - 0x2f0]; s32 w344; s32 w348; s32 w34c; s32 w350;
} DstData;
typedef struct { s32 id; u8 pad4[0x74]; s32 w78; u8 pad7c[0x118 - 0x7c]; s32 w118; } Inner;
typedef struct { u8 pad0[8]; Inner *pad8; } Mid;
typedef struct { u8 pad0[8]; Inner *f8; u8 pad[0x68 - 0xc]; void *d68; } Obj;
typedef struct { u8 pad0[0x43]; u8 b43; } X;
extern struct { u8 pad0[8]; struct { u8 pad0[0x68]; Inner *i68; } *w8; } *moby_pool_link(void *);
extern void moby_anim_blend(void *, s32, s32, s32);
/* Copies the spawn settings held in the spawner moby's pvars into the Tyhrranoid's:
   target-search values, path and shape group indices and the linked moby, then blends to
   animation 5. */
void tyhrranoid_two_eyed_copy_spawn_settings(void *moby, void *spawner) {
    DstData *pvars = *(DstData **)((u8 *)moby + 0x68);
    Inner *link_vars = moby_pool_link(moby)->w8->i68;
    SrcData *settings = *(SrcData **)((u8 *)spawner + 0x68);
    pvars->w2e0 = settings->w0;
    if (settings->f4 > 0.0f) pvars->f2e4 = settings->f4;
    pvars->w2e8 = settings->w8;
    if (settings->fc > 0.0f) pvars->f2ec = settings->fc;
    pvars->w348 = settings->w10;
    pvars->w34c = settings->w18;
    if (link_vars->id == 0x1ab4) pvars->w344 = link_vars->w118;
    else pvars->w344 = -1;
    pvars->w350 = link_vars->w78;
    if (((X *)moby)->b43 != 5) moby_anim_blend(moby, 5, 0, 0);
}
/* localdecomp:end func_L01_00356A98 */

/* localdecomp:start func_L01_00356B70 */
/* Returns the constant 0.45. */
f32 func_L01_00356B70(void) {
    return 0.45f;
}
/* localdecomp:end func_L01_00356B70 */
