#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_31.h"
#include "names/levels/shared.h"

typedef struct {
    f32 f0;
    f32 f4;
    f32 f8;
    f32 fC;
    f32 f10;
    f32 f14;
    f32 f18;
    f32 f1C;
    f32 f20;
    f32 f24;
} VidcomicArcPath;
typedef struct {
    u8 pad[0x68];
    VidcomicArcPath *w68;
} VidcomicArcPathMoby;

/* localdecomp:start func_L31_003494B0 */
typedef int u128_003494B0 __attribute__((mode(TI)));

typedef struct {
    u8 pad0[0x24];
    f32 unk24;
} VidcomicEnemySpawnClass;

typedef struct {
    u8 pad0[0xA0];
    s32 unkA0;
    u8 padA4[0xB8 - 0xA4];
    s32 unkB8;
    s32 unkBC;
    s32 unkC0;
} VidcomicEnemySpawnVars;

typedef struct {
    u8 pad0[0x10];
    u128_003494B0 pos;
    u8 pad20[0x24 - 0x20];
    VidcomicEnemySpawnClass *cls;
    u8 pad28[0x2C - 0x28];
    f32 scale;
    u8 unk30;
    u8 pad31;
    s16 unk32;
    u8 pad34[0x68 - 0x34];
    VidcomicEnemySpawnVars *vars;
} VidcomicEnemySpawnMoby;

extern VidcomicEnemySpawnMoby *moby_spawn(s32, s32);
extern void vidcomic_l31_enemy_set_state(void *, s32);

/* Spawns a vid-comic enemy (class 0x1644, 1.5 times size) at pos with cuboid a1 and returns it,
   or 0 if no moby slot is free. */
VidcomicEnemySpawnMoby *vidcomic_enemy_spawn(u128_003494B0 *pos, s32 cuboid) {
    VidcomicEnemySpawnMoby *moby = moby_spawn(0x1644, 0xD0);
    VidcomicEnemySpawnVars *vars;

    if (moby == 0) {
        return 0;
    }
    moby->unk30 = 0xFF;
    moby->unk32 = 0x40;
    moby->scale = moby->cls->unk24 * 1.5f;
    vars = moby->vars;
    moby->pos = *pos;
    vars->unkA0 = 3;
    vars->unkC0 = cuboid;
    vars->unkBC = -1;
    vars->unkB8 = 0;
    vidcomic_l31_enemy_set_state(moby, 0);
    return moby;
}
/* localdecomp:end func_L31_003494B0 */

/* localdecomp:start func_L31_00349560 */
typedef struct {
    u8 pad0[0x28];
    s32 unk28;
    s32 unk2C;
    f32 unk30;
    u8 pad34[0x40 - 0x34];
    u8 unk40[4];
    s32 unk44;
} VidcomicArcHazardVars;

typedef struct {
    u8 pad0[0x10];
    f32 unk10[4];
    u8 unk20;
    u8 pad21[0x48 - 0x21];
    f32 unk48;
    u8 pad4C[0x68 - 0x4C];
    VidcomicArcHazardVars *vars;
    u8 pad6C[0xF0 - 0x6C];
    f32 unkF0[4];
} VidcomicArcHazard;

extern s32 vidcomic_spawner_frame_counter __attribute__((section(".data")));
extern s32 vidcomic_arc_history_period;
extern f32 vidcomic_arc_hazard_anim_speed;
__asm__(".extern D_L31_001DD0D4, 4");
__asm__(".extern D_L31_001DD098, 4");
extern void vidcomic_arc_hazard_init(void);
extern void vidcomic_arc_hazard_cycle(void *);
extern void vidcomic_arc_point(VidcomicArcPathMoby *o, f32 *out1, f32 *out2, f32 t);
extern void vidcomic_arc_history_push(void *, f32);
extern void vidcomic_arc_hazard_trail(u8 *);
extern void light_release(void *);
extern void vidcomic_arc_hazard_damage(s32);
extern void vidcomic_arc_hazard_light(u8 *);

/* Update of a swinging vid-comic hazard: advances its travel cycle, flies along its arc (leaving
   a trail of segments), damages the hero and keeps its glow light. */
void vidcomic_arc_hazard_update(VidcomicArcHazard *moby) {
    VidcomicArcHazardVars *vars = moby->vars;

    if (vars->unk44 != 0) {
        return;
    }
    if (moby->unk20 == 0) {
        vidcomic_arc_hazard_init();
    }
    vidcomic_arc_hazard_cycle(moby);
    switch (moby->unk20) {
    case 1:
        vidcomic_arc_point((VidcomicArcPathMoby *)moby, moby->unk10, moby->unkF0,
                          vars->unk28 ? (vars->unk2C ? 1.0f - vars->unk30 : vars->unk30) : vars->unk30);
        if (vidcomic_spawner_frame_counter % vidcomic_arc_history_period == 0) {
            vidcomic_arc_history_push(moby, vars->unk28 ? (vars->unk2C ? 1.0f - vars->unk30 : vars->unk30) : vars->unk30);
        }
        vidcomic_arc_hazard_trail((u8 *)moby);
        break;
    case 2:
        if (vidcomic_spawner_frame_counter % vidcomic_arc_history_period == 0) {
            vidcomic_arc_history_push(moby, vars->unk28 ? (vars->unk2C ? 1.0f - vars->unk30 : vars->unk30) : vars->unk30);
        }
        vidcomic_arc_hazard_trail((u8 *)moby);
        break;
    case 0x42:
        light_release(vars->unk40);
        break;
    }
    vidcomic_arc_hazard_damage((s32)moby);
    vidcomic_arc_hazard_light((u8 *)moby);
    moby->unk48 = vidcomic_arc_hazard_anim_speed;
}
/* localdecomp:end func_L31_00349560 */

/* localdecomp:start func_L31_003496E8 */
/* `vidcomic_arc_hazard_cycle`: matches except the two nops retail has before its one div.s
 * (needs ``vidcomic_arc_hazard_cycle` 2` in config/levels/divs_nops.txt). */
typedef int Q_003496E8 __attribute__((mode(TI)));
extern void moby_set_state(void *, s32, s32);

/* Sets the hazard's place in its repeating cycle from the frame counter: fly out, wait, fly
   back, wait. Stores the progress and return flag, switches between moving and waiting states
   and snaps the position when a wait begins. */
void vidcomic_arc_hazard_cycle(void *moby) {
    u8 *m = moby;
    u8 *vars = *(u8 **)(m + 0x68);
    s32 travel_frames = *(s32 *)(vars + 0x38);
    s32 wait_frames = *(s32 *)(vars + 0x3C);
    s32 phase = (vidcomic_spawner_frame_counter + *(s32 *)(vars + 0x34)) % ((travel_frames + wait_frames) * 2);
    if (phase < travel_frames) {
        *(s32 *)(vars + 0x2C) = 0;
        *(f32 *)(vars + 0x30) = (f32)phase / (f32)travel_frames;
        if (m[0x20] != 1) {
            moby_set_state(m, 1, -1);
        }
        return;
    }
    phase -= travel_frames;
    if (phase < wait_frames) {
        *(s32 *)(vars + 0x2C) = 0;
        *(f32 *)(vars + 0x30) = 1.0f;
        if (m[0x20] != 2) {
            *(Q_003496E8 *)(m + 0x10) = *(Q_003496E8 *)(vars + 0x0);
            moby_set_state(m, 2, -1);
        }
        return;
    }
    phase -= wait_frames;
    if (phase < travel_frames) {
        *(s32 *)(vars + 0x2C) = 1;
        *(f32 *)(vars + 0x30) = (f32)phase / (f32)travel_frames;
        if (m[0x20] != 1) {
            moby_set_state(m, 1, -1);
        }
        return;
    }
    *(f32 *)(vars + 0x30) = 0.0f;
    *(s32 *)(vars + 0x2C) = 1;
    if (m[0x20] != 2) {
        *(Q_003496E8 *)(m + 0x10) = *(Q_003496E8 *)(vars + 0x10);
        moby_set_state(m, 2, -1);
    }
}
/* localdecomp:end func_L31_003496E8 */

/* localdecomp:start func_L31_00349830 */
extern float vidcomic_hazard_damage;
extern float vidcomic_hazard_radius;
extern u8 zero_vector_vidcomic_boss[];
extern void vidcomic_ball_damage(s32, u8 *, s32, s32, s32, s32, float, float);
/* Damages whatever the hazard touches, pushing along `zero_vector_vidcomic_boss`, with its damage and radius
   settings. */
void vidcomic_arc_hazard_damage(s32 moby) {
    vidcomic_ball_damage(moby, zero_vector_vidcomic_boss, 1, -1, 0, 0, vidcomic_hazard_damage, vidcomic_hazard_radius);
}
/* localdecomp:end func_L31_00349830 */

/* localdecomp:start func_L31_00349868 */
typedef int u128_00349868 __attribute__((mode(TI)));
typedef union {
    u128_00349868 q;
    f32 f[4];
} VidcomicArcLightPos;

typedef struct {
    u8 pad0[0x30];
    f32 unk30;
    u8 pad34[0x40 - 0x34];
    u8 unk40[0x10];
} VidcomicArcHazardLightVars;

extern f32 vidcomic_arc_light_height;
extern f32 vidcomic_arc_light_pulse_rate;
extern s32 vidcomic_arc_light_color_a;
extern s32 vidcomic_arc_light_color_b;
extern f32 vidcomic_arc_light_radius;
extern f32 D_L31_001DD0C4;
extern f32 angle_wrap_front(f32);
extern f32 fast_sin(f32);
extern s32 colour_lerp(f32, s32, s32);
extern void vidcomic_light_update(void *, void *, s32, f32, f32);

/* Keeps the hazard's glow light just above it, with a color that pulses with its progress along
   the arc. */
void vidcomic_arc_hazard_light(u8 *moby) {
    VidcomicArcLightPos pos;
    VidcomicArcHazardLightVars *vars;
    f32 wave;
    s32 colour;

    vars = *(VidcomicArcHazardLightVars **)(moby + 0x68);
    pos.q = *(u128_00349868 *)(moby + 0x10);
    pos.f[2] += vidcomic_arc_light_height * 0.5f;
    wave = fast_sin(angle_wrap_front(vidcomic_arc_light_pulse_rate * vars->unk30));
    colour = colour_lerp(wave * 0.5f + 0.5f, vidcomic_arc_light_color_a, vidcomic_arc_light_color_b);
    vidcomic_light_update(&pos, vars->unk40, colour, vidcomic_arc_light_radius, D_L31_001DD0C4);
}
/* localdecomp:end func_L31_00349868 */
