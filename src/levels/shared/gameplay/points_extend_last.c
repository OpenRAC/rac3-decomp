#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001d6694.h"
#include "names/levels/single/d_l01_001dfb40.h"
#include "names/levels/single/d_l01_001e29c0.h"
#include "names/levels/single/d_l01_001eaa00.h"
#include "names/variants/levels/shared/gameplay/points_extend_last.h"
#include "pvars/shared_gameplay.h"
#include "structs/shared_gameplay_records.h"
#include "vu0.h"
#include "structs/weapon.h"
#include "structs/globals_gameplay.h"
#include "structs/gameplay_types.h"

/* localdecomp:start func_L01_0037C798 */
/* Overwrites the last of the first i points with a straight extension of the two before it:
   p[i-1] = p[i-2] + (p[i-2] - p[i-3]). */
void points_extend_last(vu0_v4 *points, s32 count) {
    vu0_v4 step;

    vec_sub_ab(&step, &points[count - 2], &points[count - 3]);
    vec_add_ab(&points[count - 1], &points[count - 2], &step);
}
/* localdecomp:end func_L01_0037C798 */

/* localdecomp:start func_L01_0037C7D8 */
/*
 * Sets up a textured quad for fx_quad_draw: corners (0, -1 or 1, -1 or 1, 1), texture coordinates
 * over the whole texture, 0 and a fixed register value. The colors and the other register words
 * are left to the caller.
 */
void fx_quad_init(struct FxQuadRecord2 *quad)
{
    quad->unk_80 = 0xFF9000000260;
    quad->unk_70 = 0;
    quad->unk_50 = 0.0f;
    quad->unk_54 = 0.0f;
    quad->unk_58 = 1.0f;
    quad->unk_5C = 0.0f;
    quad->unk_60 = 0.0f;
    quad->unk_64 = 1.0f;
    quad->unk_68 = 1.0f;
    quad->unk_6C = 1.0f;
    quad->unk_08 = -1.0f;
    quad->unk_18 = 1.0f;
    quad->unk_28 = -1.0f;
    quad->unk_38 = 1.0f;
    quad->unk_04 = -1.0f;
    quad->unk_24 = 1.0f;
    quad->unk_34 = 1.0f;
    quad->unk_00 = 0.0f;
    quad->unk_10 = 0.0f;
    quad->unk_20 = 0.0f;
    quad->unk_30 = 0.0f;
    quad->unk_0C = 1.0f;
    quad->unk_1C = 1.0f;
    quad->unk_14 = -1.0f;
    quad->unk_2C = 1.0f;
    quad->unk_3C = 1.0f;
}
/* localdecomp:end func_L01_0037C7D8 */

/* localdecomp:start func_L01_0037C860 */
#include "vu0.h"

typedef struct {
    /* 0x000 */ u8 pad_00[0x130];
    /* 0x130 */ s32 unk_130;
} PointsExtendLastEntry;

typedef struct {
    /* 0x00 */ u8 pad_00[0x68];
    /* 0x68 */ u8 *pvars;
} PointsExtendLastShield;


/* Cubic interpolation of a point between a (t = 0) and b (t = 1), with c the control point
   before a and d the one after b. Writes x, y and z to out with w = 0; at exactly t = 0 or 1 it
   copies a or b whole. */
void vec_cubic_interpolate(f32 *out, f32 *from, f32 *to, f32 *before, f32 *after, f32 t) {
    f32 t2, t3, cubic_sum, corners, linear, ca, db;
    if (t == 0.0f) { *(vu0_q *)out = *(vu0_q *)from; return; }
    if (t == 1.0f) { *(vu0_q *)out = *(vu0_q *)to; return; }
    t2 = t * t;
    t3 = t2 * t;
    cubic_sum = (after[0] - to[0]) - (before[0] - from[0]);
    corners = (before[0] - from[0]) - cubic_sum;
    linear = to[0] - before[0];
    out[0] = cubic_sum * t3 + corners * t2 + linear * t + from[0];
    cubic_sum = (after[1] - to[1]) - (before[1] - from[1]);
    corners = (before[1] - from[1]) - cubic_sum;
    linear = to[1] - before[1];
    out[1] = cubic_sum * t3 + corners * t2 + linear * t + from[1];
    cubic_sum = (after[2] - to[2]) - (before[2] - from[2]);
    corners = (before[2] - from[2]) - cubic_sum;
    linear = to[2] - before[2];
    out[2] = cubic_sum * t3 + corners * t2 + linear * t + from[2];
    out[3] = 0.0f;
}
/* localdecomp:end func_L01_0037C860 */

/* localdecomp:start func_L01_0037C978 */
/* Links the Holo Shield to a moby for the given number of frames, using the first free of its 12
   links, unless that moby is already linked. Each of the link's two sway offsets gets random
   phases, speeds and amplitudes on three axes. */
void holo_link_add(PointsExtendLastShield *shield, s32 target, s32 frames)
{
    extern f32 rand_range(f32, f32);
    extern f32 rand_range_signed(f32, f32);
    extern f32 rand_angle(void);
    extern void dir_from_angles(void *, f32, f32, f32);
    struct HoloVars *pvars = shield->pvars;
    PointsExtendLastEntry *entry;
    struct HoloLinkAddRecord *link;
    u8 *random_direction;
    s32 i;
    f32 yaw, pitch;
    for (i = 0; i < 12; i++) {
        if (*(s32 *)((u8 *)pvars + 0x134 + i * 0xB0) == target) return;
    }
    for (i = 0; i < 12; i++) {
        entry = (u8 *)pvars + i * 0xB0;
        if (entry->unk_130 != 0) continue;
        link = (u8 *)pvars + 0x90 + i * 0xB0;
        random_direction = &link->unk_20[32];
        link->shield = shield;
        link->target = target;
        ++pvars->link_count;
        link->unk_50 = rand_range(-3.1415927f, 3.1415927f);
        link->unk_54 = rand_range(-3.1415927f, 3.1415927f);
        link->unk_58 = rand_range(-3.1415927f, 3.1415927f);
        link->unk_74 = rand_range(-3.1415927f, 3.1415927f);
        link->unk_78 = rand_range(-3.1415927f, 3.1415927f);
        link->unk_7C = rand_range(-3.1415927f, 3.1415927f);
        link->unk_5C = rand_range_signed(0.2f, 0.5f) * 0.5f;
        link->unk_60 = rand_range_signed(0.2f, 0.5f) * 0.5f;
        link->unk_64 = rand_range_signed(0.2f, 0.5f) * 0.5f;
        link->unk_80 = rand_range_signed(0.2f, 0.5f) * 0.5f;
        link->unk_84 = rand_range_signed(0.2f, 0.5f) * 0.5f;
        link->unk_88 = rand_range_signed(0.2f, 0.5f) * 0.5f;
        link->unk_68 = rand_range(3.25f, 4.75f) * 0.25f;
        link->unk_6C = rand_range(3.25f, 4.75f) * 0.25f;
        link->unk_70 = rand_range(3.25f, 4.75f) * 0.25f;
        link->unk_8C = rand_range(3.25f, 4.75f) * 0.25f;
        link->unk_90 = rand_range(3.25f, 4.75f) * 0.25f;
        link->unk_94 = rand_range(3.25f, 4.75f) * 0.25f;
        /* +0x98 counts down the frames left; +0x9C keeps the starting value. */
        link->frames_9C = frames;
        link->frames_98 = frames;
        qzero(&link->unk_10);
        qzero(link);
        yaw = rand_angle();
        pitch = rand_angle();
        dir_from_angles(random_direction, pvars->length, yaw, pitch);
        return;
    }
}
/* localdecomp:end func_L01_0037C978 */

LINKER_REMNANT("asm/levels", func_L01_0037CC28);

/* localdecomp:start func_L01_0037CC30 */
#include "vu0.h"
typedef struct {
    f32 start_offset_x, start_offset_y, start_offset_z, unk_0C;
    f32 end_offset_x, end_offset_y, end_offset_z, eC;
    vu0_q start;
    vu0_q end;
    u8 unk_40[0x10];
    f32 start_phase_x, start_phase_y, start_phase_z, start_speed_x, start_speed_y, start_speed_z, start_amp_x, start_amp_y, start_amp_z, end_phase_x, end_phase_y, end_phase_z, end_speed_x, end_speed_y, end_speed_z, end_amp_x, end_amp_y, end_amp_z;
    u8 timer[8];
    u8 *shield;
    u8 *target;
    u8 unk_A8[8];
} HoloLinkState;
typedef struct {
    u8 unk_00[0x50];
    s32 link_count;
    u8 unk_54[0x3C];
    HoloLinkState links[12];
} S_Obj;

extern struct Hero hero_0037CC30;
extern s32 ball_touched_mobys[];
extern void moby_point_position(void *, s32, void *);
extern s32 ball_damage_0037CC30(void *, s32, f32, void *, void *);
extern void holo_link_add_0037CC30(void *, s32, s32);
extern f32 angle_add(f32, f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern void gravity_up(void *, void *);
extern void vec_scale(void *, void *, f32);
extern u8 *moby_damage_record_0037CC30(u8 *);
extern s32 timer_tick_0037CC30(void *);

typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ f32 scale;
} PointsExtendLastRecord;

typedef struct {
    /* 0x0000 */ u8 pad_00[0x25C0];
    /* 0x25C0 */ u8 *unk_25C0;
} PointsExtendLastRatchet;


/* Updates the Holo Shield's links: links each moby that its 6 u ball_damage touches for 2500
   frames, sways each link's two curve offsets, moves its ends to the shield and to the target
   (raised along gravity's up), and drops a link whose time has run out. */
void holo_links_update(u8 *shield) {
    S_Obj *pvars = ((S_Obj *)((PointsExtendLastShield *)shield)->pvars);
    vu0_q shield_point;
    vu0_q up;
    HoloLinkState *link;
    PointsExtendLastRecord *record;
    s32 found;
    s32 i;
    s32 k;
    u8 *ratchet;
    moby_point_position(shield, 0, &shield_point);
    found = ball_damage_0037CC30(shield + 0x10, 1, 6.0f, shield, 0);
    for (i = 0; i < found; i++) {
        holo_link_add_0037CC30(shield, ball_touched_mobys[i], 2500);
    }
    for (k = 0; k < 12; k++) {
        if (pvars->links[k].shield != shield) continue;
        if (pvars->links[k].target == 0) continue;
        link = &pvars->links[k];
        link->start_phase_x = angle_add(link->start_phase_x, link->start_speed_x);
        link->start_phase_y = angle_add(link->start_phase_y, link->start_speed_y);
        link->start_phase_z = angle_add(link->start_phase_z, link->start_speed_z);
        link->end_phase_x = angle_add(link->end_phase_x, link->end_speed_x);
        link->end_phase_y = angle_add(link->end_phase_y, link->end_speed_y);
        link->end_phase_z = angle_add(link->end_phase_z, link->end_speed_z);
        link->start_offset_x = fast_cos(link->start_phase_x) * link->start_amp_x;
        link->start_offset_y = fast_sin(link->start_phase_y) * link->start_amp_y;
        link->start_offset_z = -fast_sin(link->start_phase_z) * link->start_amp_z;
        link->end_offset_x = fast_cos(link->end_phase_x) * link->end_amp_x;
        link->end_offset_y = fast_sin(link->end_phase_y) * link->end_amp_y;
        link->end_offset_z = -fast_sin(link->end_phase_z) * link->end_amp_z;
        link->start = shield_point;
        ratchet = ((u8 *)&hero_0037CC30);
        if (pvars->links[k].target == ((PointsExtendLastRatchet *)ratchet)->unk_25C0) {
            gravity_up(shield + 0x10, &up);
            vec_scale(&up, &up, 0.8f);
            vec_add_ba(&link->end, ratchet + 0x80, &up);
        } else {
            record = moby_damage_record_0037CC30(pvars->links[k].target);
            if (record != 0) {
                gravity_up(shield + 0x10, &up);
                vec_scale(&up, &up, record->scale);
                vec_add_ba(&link->end, pvars->links[k].target + 0x10, &up);
            }
        }
        if (timer_tick_0037CC30(link->timer) != 0) {
            link->shield = 0;
            link->target = 0;
            pvars->link_count--;
        }
    }
}
/* localdecomp:end func_L01_0037CC30 */

LINKER_REMNANT("asm/levels", func_L01_0037CEC0);

/* localdecomp:start func_L01_0037CEC8 */
#include "vu0.h"
#include "structs/moby.h"
#include "structs/hero.h"
extern struct Hero hero;
extern PlayerBoltsAndHealth player_bolts;
extern s32 game_mode_current;
/*
 * The Holo Shield's drain: while a living enemy is linked, hits each linked enemy for 1 when the
 * shared drain timer runs out, and while the hero is linked and within 5 u (25 squared), gives him
 * a point of health up to his maximum, which costs the shield a hit.
 */
void holo_drain_update(struct Moby *shield) {
    extern f32 *moby_damage_record(struct Moby *);
    extern s32 timer_tick(s32 *);
    extern void damage_info_fill_unpushed(void *, struct Moby *, s32, f32);
    extern void damage_queue(struct Moby *, void *);
    extern void holo_link_draw(struct Moby *, void *);
    extern f32 vec_distance_squared(void *, void *);
    extern s32 rand_below(s32);
    extern void rand_direction(void *, f32, f32);
    extern void particle_spawn_drift(void *, void *, u32, s32, s32, s32, s32, s32, f32);
    extern void hud_health_show(s32);
    HoloDrainDamage hit;
    HoloShieldVars *vars = shield->pvar;
    HoloDrainLink *link;
    HoloDrainLink *heal_link;
    struct HoloDrainRecord *at;
    Vec4f *position;
    struct Moby **linked;
    struct Moby *target;
    f32 *health;
    s32 enemy_linked = 0;
    s32 i;
    link = vars->links;
    /* `at` steps through the pvars a link at a time, and the link's shield and moby are read at
       +0x130 and +0x134 from it (links[0]'s): retail addresses them from that cursor, not from
       the link. */
    at = (struct HoloDrainRecord *)vars;
    do {
        target = at->target;
        if (at->unk_130 != shield || target == 0) goto next_link;
        health = moby_damage_record(target);
        if (health == 0 || target == hero.body_moby ||
            target == 0 || target->pclass == 0 ||
            target->pclass->kind != 5 ||  /* the class's category, 5 an enemy */
            (u8)target->state == 0xFE || (u8)target->state == 0xFD || !(*health > 0.0f) ||
            (target->mode_flags & 2) ||
            target->oclass == 0x1AE6 || target->oclass == 0x1A17 ||
            target->oclass == 0x1B27) goto next_link;
        enemy_linked = 1;
        if (game_mode_current == 0 && timer_tick(&vars->drain_timer)) {
            damage_info_fill_unpushed(&hit, shield, 0x10000, 1.0f);
            hit.type = 0;
            hit.attacker_class = shield->oclass;
            hit.mode = enemy_linked;
            damage_queue(target, &hit);
            vars->drain_timer = 150;
        }
        holo_link_draw(shield, link);
next_link:
        at = (struct HoloDrainRecord *)((u8 *)at + sizeof(HoloDrainLink));
        link++;
    } while ((s32)at < (s32)((u8 *)vars + 12 * sizeof(HoloDrainLink)));
    i = 0;
    heal_link = vars->links;
    position = &vars->links[0].position;
    linked = &vars->links[0].moby;
    for (; i < 12; i++, heal_link++, position = (Vec4f *)((u8 *)position + sizeof(HoloDrainLink)),
                   linked = (struct Moby **)((u8 *)linked + sizeof(HoloDrainLink))) {
        s32 old, cap, value;
        if (*linked != hero.body_moby) continue;
        if (!enemy_linked) continue;
        if (!(vec_distance_squared(&hero.pos, position) < 25.0f)) continue;
        if (rand_below(2) == 0) {
            rand_direction(&hit.momentum, 0.020000001415610313f, 0.040000002831220627f);
            particle_spawn_drift(&hero.pickup_point, &hit.momentum, 0x50804040, 60,
                rand_below(255) & 255, 1, 64, 0, 0.4f);
            particle_spawn_drift(&hero.pickup_point, &hit.momentum, 0x407F7F7F, 60,
                rand_below(255) & 255, 1, 64, 0, 0.2f);
        }
        cap = player_bolts.max_health;
        if (!game_mode_current && timer_tick(&vars->heal_timer)) {
            old = hero.health;
            if (old != 0) {
                value = old + vars->heal;
                if (value > cap) value = cap;
                hero.health = value;
                if (old != value) {
                    vars->heal_timer = 37;
                    vars->hits -= vars->heal;
                    if (vars->hits < 0) vars->hits = 0;
                    hud_health_show(300);
                }
            }
        }
        holo_link_draw(shield, heal_link);
        break;
    }
}
/* localdecomp:end func_L01_0037CEC8 */

/* localdecomp:start func_L01_0037D210 */
#include "vu0.h"
static __inline__ void gp_add_lo2_0037D210(void *d, void *a, void *b) {
    vu0_q qr, qb;
    __asm__("lqc2 %1, %2\n\tlqc2 %0, %3\n\tvadd.xyz %1, %1, %0" : "=&j"(qb), "=&j"(qr) : "m"(*(vu0_v4 *)a), "m"(*(vu0_v4 *)b));
    __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)d) : "j"(qr));
}
extern s32 rand_int(s32, s32);
extern void holo_link_ribbon_draw(void *, s32, vu0_v4 *, s32);
void vec_cubic_interpolate(f32 *out, f32 *a, f32 *b, f32 *c, f32 *d, f32 t);
typedef struct {
    vu0_v4 start_offset;
    vu0_v4 end_offset;
    vu0_v4 start;
    vu0_v4 end;
    u8 pad40[0x58];
    s32 frames_left;
    s32 duration;
} HoloDrawLink;
/* Draws one Holo Shield link: samples eight points of a swaying curve from the link's start to
   its end, then draws them, plus one extrapolated point, as a ribbon. The blend alpha is higher
   while at least half of the link's time remains. */
void holo_link_draw(void *shield, HoloDrawLink *link) {
    vu0_v4 points[9];
    vu0_v4 before, after, end;
    s32 i;
    for (i = 0; i < 8; i++) {
        before = link->start_offset;
        {
            vu0_q qc, q2, qa, qr, tb;
            tb = *(vu0_q *)&link->end_offset;
            __asm__("lqc2 %0, %1" : "=j"(qc) : "m"(link->end));
            __asm__("lqc2 %0, %1" : "=j"(q2) : "m"(link->start));
            __asm__("sqc2 %1, %0" : "=m"(end) : "j"(qc), "j"(q2));
            *(vu0_q *)&after = tb;
            __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(before));
            __asm__("vadd.xyz %0, %1, %2" : "=j"(qr) : "j"(qa), "j"(q2));
            __asm__("sqc2 %1, %0" : "=m"(before) : "j"(qr));
        }
        gp_add_lo2_0037D210(&after, &after, &end);
        vec_cubic_interpolate((f32 *)&points[i], (f32 *)&link->start, (f32 *)&link->end, (f32 *)&before, (f32 *)&after, (f32)i / 7.0f);
    }
    if (link->frames_left >= (link->duration >> 1)) {
        holo_link_ribbon_draw(shield, rand_int(0x10, 0x20), points, 9);
    } else {
        holo_link_ribbon_draw(shield, rand_int(0, 0x10), points, 9);
    }
}
/* localdecomp:end func_L01_0037D210 */

/* localdecomp:start func_L01_0037D358 */
#include "vu0.h"
typedef struct {
    vu0_v4 p[4];
    u32 color[4];
    f32 uv[8];
    unsigned long tag[4];
} HoloRibbonPacket;
extern u8 item_weapon_rows[];
extern u8 weapon_table_l01_0037D358[];
extern vu0_v4 camera_position[];
/* Draws a ribbon through the points as two camera-facing strips, a thin core and a wider glow,
   narrowing to a tip at the end. The colors depend on the level of the weapon at item 0x67
   (probably the Holo Shield Glove); blend_alpha is the core's fixed blend alpha and the glow
   uses a third of it. */
void holo_link_ribbon_draw(void *moby, s32 blend_alpha, vu0_v4 *points, s32 count)
{
    extern void points_extend_last(vu0_v4 *p, s32 i);
    extern void fx_quad_init(struct FxQuadRecord2 *p);
    extern unsigned long fx_tex0(s32);
    extern f32 rand_range(f32, f32);
    extern void vec_set_length(void *, void *, f32);
    extern void vec3_cross(void *, void *, void *);
    extern void vec_scale(void *, void *, f32);
    extern void vec4_transform(void *, void *, void *);
    extern u32 colour_lerp(u32, u32, f32);
    extern void vec3_lerp(void *, void *, void *, f32);
    extern void fx_quad_draw(void *, s32, s32);
    HoloRibbonPacket core, glow;
    vu0_v4 frame[4];
    vu0_v4 core_edge, glow_edge;
    u32 core_end_color, glow_end_color;
    u32 core_color, glow_color;
    s32 i;
    u8 *weapon_row;
    core_color=0x3FFF8040;
    glow_color=0x0FFF8040;
    core_end_color=0x3FAF7F7F;
    weapon_row = weapon_table_l01_0037D358 + item_weapon_rows[0x67]*240;
    glow_end_color=0x0FAF7F7F;
    if (weapon_row[1] >= 3) {
        core_end_color=0x3F101070; glow_end_color=0x0F101070;
        core_color=0x3F4080FF; glow_color=0x0F4080FF;
    }
    core.tag[1]=fx_tex0(43);
    core.tag[2]=0xFF9000000260;
    /* GS blend setting: additive, with the fixed alpha in the upper word. */
    core.tag[3]=((unsigned long)blend_alpha<<32)|104;
    core.tag[0]=0;
    core.color[0]=core.color[1]=core_color;
    i=1;
    glow.tag[1]=fx_tex0(43);
    glow.tag[2]=0xFF9000000260;
    glow.tag[3]=((unsigned long)(blend_alpha/3)<<32)|104;
    glow.tag[0]=0;
    glow.color[0]=glow.color[1]=glow_color;
    *(vu0_q *)&core_edge = 0;
    *(vu0_q *)&glow_edge = 0;
    core_edge.w=1.0f; glow_edge.w=1.0f;
    core_edge.z=rand_range(0.01f,0.085f)*1.5f;
    glow_edge.z=rand_range(0.15f,0.25f)*1.5f;
    points_extend_last(points,count);
    fx_quad_init((u8 *)&core);
    fx_quad_init(&glow);
    core.uv[0]=0; core.uv[1]=0; core.uv[2]=0; core.uv[3]=1;
    core.uv[4]=1; core.uv[5]=0; core.uv[6]=1; core.uv[7]=1;
    glow.uv[0]=0; glow.uv[1]=0; glow.uv[2]=0; glow.uv[3]=1;
    glow.uv[4]=0.33f; glow.uv[5]=0; glow.uv[6]=0.33f; glow.uv[7]=1;
    vec_sub_ba(&frame[0], &points[1], &points[0]);
    vec_set_length(&frame[0], &frame[0], 1);
    vec_sub_ba(&frame[1], camera_position, &points[0]);
    vec3_cross(&frame[2], &frame[1], &frame[0]);
    vec_set_length(&frame[2], &frame[2], 1);
    vec3_cross(&frame[1], &frame[0], &frame[2]);
    frame[3]=points[0];
    *(vu0_v4 *)&core.p[0]=*(vu0_v4 *)&core_edge;
    vec_scale(&core.p[1],&core.p[0],-1);
    vec4_transform(&core.p[0],&core.p[0],frame);
    vec4_transform(&core.p[1],&core.p[1],frame);
    *(vu0_v4 *)&glow.p[0]=*(vu0_v4 *)&glow_edge;
    vec_scale(&glow.p[1],&glow.p[0],-1);
    vec4_transform(&glow.p[0],&glow.p[0],frame);
    vec4_transform(&glow.p[1],&glow.p[1],frame);
    while (i<count-1) {
        f32 t, fi;
        fi=(f32)i;
        *(vu0_v4 *)&core.p[2]=*(vu0_v4 *)&core_edge;
        vec_scale(&core.p[3],&core.p[2],-1);
        *(vu0_v4 *)&glow.p[2]=*(vu0_v4 *)&glow_edge;
        vec_scale(&glow.p[3],&glow.p[2],-1);
        vec_sub_ab(&frame[0], &points[i+1], &points[i]);
        vec_set_length(&frame[0], &frame[0],1);
        vec_sub_ab(&frame[1], camera_position, &points[i]);
        vec3_cross(&frame[2], &frame[1], &frame[0]);
        vec_set_length(&frame[2], &frame[2],1);
        vec3_cross(&frame[1], &frame[0], &frame[2]);
        frame[3]=*(vu0_v4 *)&points[i];
        vec4_transform(&core.p[2],&core.p[2],frame);
        vec4_transform(&core.p[3],&core.p[3],frame);
        vec4_transform(&glow.p[2],&glow.p[2],frame);
        vec4_transform(&glow.p[3],&glow.p[3],frame);
        t=(f32)count-2.0f;
        t=fi/t;
        core.color[2]=core.color[3]=colour_lerp(core_color,core_end_color,t);
        /* The glow's gradient also starts from the core's color, not its own. */
        glow.color[2]=glow.color[3]=colour_lerp(core_color,glow_end_color,t);
        if(i==count-2) {
            vec3_lerp(&core.p[2],&core.p[2],&core.p[3],0.5f);
            vec3_lerp(&glow.p[2],&glow.p[2],&glow.p[3],0.5f);
            *(vu0_v4 *)&core.p[3]=*(vu0_v4 *)&core.p[2];
            *(vu0_v4 *)&glow.p[3]=*(vu0_v4 *)&glow.p[2];
        }
        fx_quad_draw(&core,0,0);
        fx_quad_draw(&glow,0,0);
        {
            f32 u_start, u_end;
            u_start=fi*0.33f;
            u_end=u_start+0.33f;
            if(u_start>=1) { u_start-=1; u_end-=1; }
            core.color[1]=core.color[2];
            glow.color[1]=glow.color[2];
            glow.uv[0]=u_start;
            glow.uv[4]=u_end;
            core.color[0]=core.color[2];
            glow.color[0]=glow.color[2];
            glow.uv[2]=u_start;
            glow.uv[6]=u_end;
            *(vu0_v4 *)&core.p[0]=*(vu0_v4 *)&core.p[2];
            *(vu0_v4 *)&core.p[1]=*(vu0_v4 *)&core.p[3];
            *(vu0_v4 *)&glow.p[0]=*(vu0_v4 *)&glow.p[2];
            *(vu0_v4 *)&glow.p[1]=*(vu0_v4 *)&glow.p[3];
        }
        i++;
    }
}
/* localdecomp:end func_L01_0037D358 */

/* localdecomp:start func_L01_0037D920 */
#include "vu0.h"
extern FluxBeamRingSettings flux_scope_beam_ring_settings_0037D920;
extern s32 frame_counter;
extern s32 flux_scope_shot_state_frame;
extern s32 flux_scope_shot_state_0037D920;
extern u8 flux_rifle_weapon_row[];
extern u8 weapon_table_l01_0037D920[];
extern f32 flux_scope_muzzle_offset_up __attribute__((section(".sdata")));
__asm__(".extern D_L01_001DDB60, 4");
extern f32 flux_scope_muzzle_offset_forward __attribute__((section(".sdata")));
__asm__(".extern D_L01_001DDB64, 4");
extern vu0_v4 camera_up_axis[];
extern u8 flux_scope_beam_start[8];
extern u8 flux_scope_beam_end[8];
extern s32 flux_scope_ring_timer;
extern f32 flux_scope_ring_scale_x;
extern f32 flux_scope_ring_scale_y;
/* Spawns a Flux Rifle beam (class 0x186F) at pos and returns it, or 0 if no moby is free. Both
   direction vectors are scaled in place; a scoped shot flies along alt_direction and starts its
   beam line from the camera instead of pos. */
struct Moby *flux_scope_beam_spawn(struct FluxOwner *owner, vu0_q *pos, vu0_q *direction, vu0_q *alt_direction, s32 damage_flags, s32 a5, s32 scoped, f32 damage)
{
    extern struct Moby *moby_spawn(s32, s32);
    extern void vec_scale(void *, void *, f32);
    extern void vec_set_length(void *, void *, f32);
    extern f32 rand_angle(void);
    extern void moby_sounds_stop(void *, s32);
    vu0_v4 offset_a, offset_b, from, to, reach;
    struct Moby *beam = moby_spawn(0x186F, 0x80);
    struct FluxScopeBeamVars *pvars;
    u8 *alt_velocity;
    FluxBeamRingSettings *rings;
    s32 color;
    s32 ring_count;
    f32 ring_scale;
    vu0_v4 *camera_axis;
    if (beam != 0) {
        beam->draw_dist = 255; beam->state = 0; beam->update_dist = 255;
        rings = &flux_scope_beam_ring_settings_0037D920;
        pvars = beam->pvar;
        *(vu0_q *)&beam->position = *pos;
        *(vu0_q *)&pvars->unk_20 = *pos;
        alt_velocity = &pvars->alt_velocity;
        vec_scale(direction, direction, 0.1f);
        vec_scale(alt_direction, alt_direction, 0.1f);
        *(vu0_q *)&pvars->unk_00 = *direction;
        *(vu0_q *)&pvars->alt_velocity = *alt_direction;
        pvars->damage_flags = damage_flags;
        pvars->owner = owner;
        beam->parent = owner;
        pvars->spin_phase = rand_angle();
        pvars->damage = damage;
        pvars->age = 0;
        pvars->unk_44 = a5;
        pvars->scoped = scoped;
        pvars->unk_4C = 0;
        flux_scope_shot_state_0037D920 = 1;
        flux_scope_shot_state_frame = frame_counter;
        rings->color0 = 0xBFB0B0B0;
        {
            u8 *weapon_table = weapon_table_l01_0037D920;
            u8 level = *(flux_rifle_weapon_row[0] * 240 + weapon_table + 1);
            color = 0xBFA0FFA0;
            if (level == 1) color = 0xBFFFA0A0;
            if (level == 2) color = 0xBFFF8040;
            if (level == 3) color = 0xBFA0A0FF;
            if (level >= 4) color = 0xBFA0A0FF;
        }
        rings->color1 = color;
        vec_set_length(pvars, pvars, 30.0f);
        vec_set_length(alt_velocity, alt_velocity, 30.0f);
        if (scoped) {
            camera_axis = camera_up_axis;
            vec_scale(&offset_a, camera_axis, flux_scope_muzzle_offset_up);
            vec_scale(&offset_b, camera_axis - 2, flux_scope_muzzle_offset_forward);
            vec_add_ba(&from, camera_axis - 58, &offset_b);
            vec_add_ba(&from, &from, &offset_a);
            vec_set_length(&reach, alt_velocity, 100.0f);
            ring_count = 5;
            ring_scale = 0.25f;
            vec_add_ab(&to, &from, &reach);
            flux_scope_beam_ring_settings_0037D920.mode = 2;
            *(vu0_q *)flux_scope_beam_start = *(vu0_q *)&from;
            rings->count = ring_count;
            rings->scale = ring_scale;
        } else {
            vec_set_length(&reach, pvars, 100.0f);
            vec_add_ab(&to, pos, &reach);
            *(vu0_q *)flux_scope_beam_start = *pos;
            ring_count = 10;
            ring_scale = 0.75f;
            flux_scope_beam_ring_settings_0037D920.mode = 4;
            rings->count = ring_count;
            rings->scale = ring_scale;
        }
        *(vu0_q *)flux_scope_beam_end = *(vu0_q *)&to;
        flux_scope_ring_timer = 17;
        flux_scope_ring_scale_y = 0.2f;
        flux_scope_ring_scale_x = 0.2f;
        beam->mode_flags = (beam->mode_flags | 0x41) & 0xEFFF;
        beam->collision = 0;
        moby_sounds_stop(beam, 1);
    }
    return beam;
}
/* localdecomp:end func_L01_0037D920 */

/* localdecomp:start func_L01_0037DC70 */
typedef struct {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 pos;
    /* 0x20 */ u8 state;
    /* 0x21 */ u8 unk_21[0x47];
    /* 0x68 */ u8 *pvars;
    /* 0x6C */ u8 unk_6C[0x3E];
    /* 0xAA */ u16 oclass;
} FluxBeamMoby;
typedef struct {
    /* 0x00 */ vu0_v4 v;
    /* 0x10 */ u8 unk_10[8];
    /* 0x18 */ u8 type;
    /* 0x19 */ u8 mode;
    /* 0x1A */ u16 attacker_class;
    /* 0x1C */ u8 unk_1C[0x14];
} FluxDamageRecord;
extern struct CollResult coll_result;
extern vu0_v4 coll_hit_point_l01;
extern vu0_v4 hero_aim_dir;
extern struct WeaponRow weapon_table_l01[];
extern FluxScopeShotStatus flux_scope_shot_state;
extern s32 flux_scope_beam_ring_settings[];
extern s32 coll_line(void *, void *, s32, void *, s32);
extern void vec_set_length(void *, void *, f32);
extern void damage_info_fill(void *, void *, s32, f32, void *);
extern s32 ball_damage_0037DC70(void *, s32, void *, void *, f32);
extern s32 timer_tick(s32 *);
extern void moby_remove(void *);
extern void draw_callback_add(void *, void *);
extern void flux_scope_beam_rings();
extern void flux_scope_beam_draw();
extern void flux_scope_beam_sparks();

/* Per-frame update of a Flux Rifle beam: moves it, tests the step for hits and damages what it
   touches, queues its draw callbacks and removes it after 22 frames. At V1 it stops testing
   after the first hit; from V2 it makes up to six line tests a frame, each skipping the last
   moby hit, so it pierces. */
void flux_scope_beam_update(FluxBeamMoby *beam) {
    struct FluxScopeBeamVars *pvars;
    vu0_v4 last_position;
    vu0_v4 hit_point;
    vu0_v4 push;
    FluxDamageRecord damage;
    vu0_v4 bounce_point;
    FluxBeamMoby *last_hit;
    s32 i;
    s32 row_offset;

    pvars = (struct FluxScopeBeamVars *)beam->pvars;
    if (beam->state != 0) {
        return;
    }
    last_position = beam->pos;
    if (pvars->scoped != 0) {
        vec_add_ab(&beam->pos, &beam->pos, (&pvars->alt_velocity));
    } else {
        vec_add_ab(&beam->pos, &beam->pos, pvars);
    }
    /* pvars words: 0 velocity, 4 scoped velocity, 13 age in frames, 15 damage, 16 damage flags,
       18 scoped, 19 already hit. */
    pvars->age++;
    if (((struct WeaponRow *)((u8 *)weapon_table_l01 + item_weapon_rows[0x6F] * 0xF0))->level == 0) {
        if (pvars->unk_4C == 0) {
            if (!(beam->pos.x < 2.0f || 1021.0f < beam->pos.x || beam->pos.y < 2.0f || 1021.0f < beam->pos.y ||
                  beam->pos.z < 2.0f || 1021.0f < beam->pos.z)) {
                if (coll_line(&last_position, &beam->pos, 0, beam, 0)) {
                    pvars->unk_4C = 1;
                    hit_point = coll_hit_point_l01;
                    push = hero_aim_dir;
                    vec_scale(&push, &push, 1.0f);
                    push.w = 5627.925f;
                    damage_info_fill(&damage, beam, pvars->damage_flags, pvars->damage, &push);
                    damage.mode = 1;
                    damage.attacker_class = beam->oclass;
                    damage.type = 0;
                    ball_damage_0037DC70(&hit_point, 0, beam, &damage, 0.6f);
                    if (pvars->scoped != 0) {
                        vec_set_length((&pvars->alt_velocity), (&pvars->alt_velocity), -0.2f);
                        vec_add_ab(&bounce_point, &hit_point, (&pvars->alt_velocity));
                    } else {
                        vec_set_length(pvars, pvars, -0.2f);
                        vec_add_ab(&bounce_point, &hit_point, pvars);
                    }
                }
            }
        }
    } else {
        last_hit = 0;
        for (i = 0; i < 6; i++) {
            if (beam->pos.x < 2.0f || 1021.0f < beam->pos.x || beam->pos.y < 2.0f || 1021.0f < beam->pos.y ||
                beam->pos.z < 2.0f || 1021.0f < beam->pos.z) {
                continue;
            }
            if (coll_line(&last_position, &beam->pos, 0, last_hit, 0)) {
                struct CollResult *t = &coll_result;
                if (t->moby != 0 && t->moby->oclass == 0x1CF7) {
                    break;
                }
                hit_point = t->pos;
                last_hit = (FluxBeamMoby *)t->moby;
                push = hero_aim_dir;
                vec_scale(&push, &push, 1.75f);
                push.w = 5627.925f;
                damage_info_fill(&damage, beam, pvars->damage_flags, pvars->damage, &push);
                damage.type = 0;
                damage.attacker_class = beam->oclass;
                damage.mode = 1;
                row_offset = item_weapon_rows[0x6F] * 0xF0;
                if (((struct WeaponRow *)((u8 *)weapon_table_l01 + row_offset))->level >= 3) {
                    ball_damage_0037DC70(&hit_point, 0, beam, &damage, 2.5f);
                } else {
                    ball_damage_0037DC70(&hit_point, 0, beam, &damage, 0.8f);
                }
                if (pvars->scoped != 0) {
                    vec_set_length((&pvars->alt_velocity), (&pvars->alt_velocity), -0.2f);
                    vec_add_ab(&bounce_point, &hit_point, (&pvars->alt_velocity));
                } else {
                    vec_set_length(pvars, pvars, -0.2f);
                    vec_add_ab(&bounce_point, &hit_point, pvars);
                }
            }
        }
    }
    if (timer_tick(&flux_scope_ring_timer) == 0 && ((struct WeaponRow *)((u8 *)weapon_table_l01 + item_weapon_rows[0x6F] * 0xF0))->level >= 3) {
        if (flux_scope_ring_timer >= 5) {
            flux_scope_ring_scale_y += 0.05f;
            flux_scope_ring_scale_x += 0.05f;
        } else {
            flux_scope_ring_scale_y -= 0.05f;
            flux_scope_ring_scale_x -= 0.05f;
        }
        draw_callback_add(flux_scope_beam_rings, beam);
    }
    if (pvars->age >= 0x16) {
        moby_remove(beam);
        return;
    }
    if (pvars->scoped != 0) {
        if (pvars->age < 0x11) {
            draw_callback_add(flux_scope_beam_draw, beam);
            draw_callback_add(flux_scope_beam_sparks, beam);
        }
        if (pvars->age == 8) {
            flux_scope_shot_state.a = 2;
            flux_scope_shot_state.b = frame_counter;
        }
    } else {
        if (pvars->age < 8) {
            draw_callback_add(flux_scope_beam_draw, beam);
            draw_callback_add(flux_scope_beam_sparks, beam);
        }
        if (pvars->age == 3) {
            flux_scope_shot_state.a = 2;
            flux_scope_shot_state.b = frame_counter;
        }
        flux_scope_beam_ring_settings[3] = ((0xBF - pvars->age * 15) << 24) | 0x808080;
        flux_scope_beam_ring_settings[4] = ((0xBF - pvars->age * 15) << 24) | 0x8080B4;
    }
}
/* localdecomp:end func_L01_0037DC70 */

