#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L01_0037C798 */
/* Overwrites the last of the first i points with a straight extension of the two before it:
   p[i-1] = p[i-2] + (p[i-2] - p[i-3]). */
void func_L01_0037C798(vu0_v4 *points, s32 count) {
    vu0_v4 step;

    vec_sub_ab(&step, &points[count - 2], &points[count - 3]);
    vec_add_ab(&points[count - 1], &points[count - 2], &step);
}
/* localdecomp:end func_L01_0037C798 */

/* localdecomp:start func_L01_0037C7D8 */
/* Sets up a textured quad for fx_quad_draw: corners (0, -1 or 1, -1 or 1, 1), texture
   coordinates over the whole texture, 0 at +0x70 and a fixed register value at +0x80. The colors
   and the other register words are left to the caller. */
void func_L01_0037C7D8(u8 *quad)
{
    *(unsigned long *)(quad + 128) = 0xFF9000000260;
    *(unsigned long *)(quad + 112) = 0;
    *(f32 *)(quad + 80) = 0.0f;
    *(f32 *)(quad + 84) = 0.0f;
    *(f32 *)(quad + 88) = 1.0f;
    *(f32 *)(quad + 92) = 0.0f;
    *(f32 *)(quad + 96) = 0.0f;
    *(f32 *)(quad + 100) = 1.0f;
    *(f32 *)(quad + 104) = 1.0f;
    *(f32 *)(quad + 108) = 1.0f;
    *(f32 *)(quad + 8) = -1.0f;
    *(f32 *)(quad + 24) = 1.0f;
    *(f32 *)(quad + 40) = -1.0f;
    *(f32 *)(quad + 56) = 1.0f;
    *(f32 *)(quad + 4) = -1.0f;
    *(f32 *)(quad + 36) = 1.0f;
    *(f32 *)(quad + 52) = 1.0f;
    *(f32 *)(quad + 0) = 0.0f;
    *(f32 *)(quad + 16) = 0.0f;
    *(f32 *)(quad + 32) = 0.0f;
    *(f32 *)(quad + 48) = 0.0f;
    *(f32 *)(quad + 12) = 1.0f;
    *(f32 *)(quad + 28) = 1.0f;
    *(f32 *)(quad + 20) = -1.0f;
    *(f32 *)(quad + 44) = 1.0f;
    *(f32 *)(quad + 60) = 1.0f;
}
/* localdecomp:end func_L01_0037C7D8 */

/* localdecomp:start func_L01_0037C860 */
#include "vu0.h"
/* Cubic interpolation of a point between a (t = 0) and b (t = 1), with c the control point
   before a and d the one after b. Writes x, y and z to out with w = 0; at exactly t = 0 or 1 it
   copies a or b whole. */
void func_L01_0037C860(f32 *out, f32 *from, f32 *to, f32 *before, f32 *after, f32 t) {
    f32 t2, t3, cubic, square, linear, ca, db;
    if (t == 0.0f) { *(vu0_q *)out = *(vu0_q *)from; return; }
    if (t == 1.0f) { *(vu0_q *)out = *(vu0_q *)to; return; }
    t2 = t * t;
    t3 = t2 * t;
    cubic = (after[0] - to[0]) - (before[0] - from[0]);
    square = (before[0] - from[0]) - cubic;
    linear = to[0] - before[0];
    out[0] = cubic * t3 + square * t2 + linear * t + from[0];
    cubic = (after[1] - to[1]) - (before[1] - from[1]);
    square = (before[1] - from[1]) - cubic;
    linear = to[1] - before[1];
    out[1] = cubic * t3 + square * t2 + linear * t + from[1];
    cubic = (after[2] - to[2]) - (before[2] - from[2]);
    square = (before[2] - from[2]) - cubic;
    linear = to[2] - before[2];
    out[2] = cubic * t3 + square * t2 + linear * t + from[2];
    out[3] = 0.0f;
}
/* localdecomp:end func_L01_0037C860 */

/* localdecomp:start func_L01_0037C978 */
/* Links the Holo Shield to a moby for the given number of frames, using the first free of its 12
   links, unless that moby is already linked. Each of the link's two sway offsets gets random
   phases, speeds and amplitudes on three axes. */
void func_L01_0037C978(u8 *shield, s32 target, s32 frames)
{
    extern f32 func_003824E0(f32, f32);
    extern f32 func_L01_00443A18(f32, f32);
    extern f32 func_00382538(void);
    extern void func_00382760(void *, f32, f32, f32);
    u8 *pvars = *(u8 **)(shield + 0x68);
    u8 *entry;
    u8 *link;
    u8 *random_direction;
    s32 i;
    f32 yaw, pitch;
    for (i = 0; i < 12; i++) {
        if (*(s32 *)(pvars + 0x134 + i * 0xB0) == target) return;
    }
    for (i = 0; i < 12; i++) {
        entry = pvars + i * 0xB0;
        if (*(s32 *)(entry + 0x130) != 0) continue;
        link = pvars + 0x90 + i * 0xB0;
        random_direction = link + 0x40;
        *(u8 **)(link + 0xA0) = shield;
        *(s32 *)(link + 0xA4) = target;
        ++*(s32 *)(pvars + 0x50);
        *(f32 *)(link + 0x50) = func_003824E0(-3.1415927f, 3.1415927f);
        *(f32 *)(link + 0x54) = func_003824E0(-3.1415927f, 3.1415927f);
        *(f32 *)(link + 0x58) = func_003824E0(-3.1415927f, 3.1415927f);
        *(f32 *)(link + 0x74) = func_003824E0(-3.1415927f, 3.1415927f);
        *(f32 *)(link + 0x78) = func_003824E0(-3.1415927f, 3.1415927f);
        *(f32 *)(link + 0x7C) = func_003824E0(-3.1415927f, 3.1415927f);
        *(f32 *)(link + 0x5C) = func_L01_00443A18(0.2f, 0.5f) * 0.5f;
        *(f32 *)(link + 0x60) = func_L01_00443A18(0.2f, 0.5f) * 0.5f;
        *(f32 *)(link + 0x64) = func_L01_00443A18(0.2f, 0.5f) * 0.5f;
        *(f32 *)(link + 0x80) = func_L01_00443A18(0.2f, 0.5f) * 0.5f;
        *(f32 *)(link + 0x84) = func_L01_00443A18(0.2f, 0.5f) * 0.5f;
        *(f32 *)(link + 0x88) = func_L01_00443A18(0.2f, 0.5f) * 0.5f;
        *(f32 *)(link + 0x68) = func_003824E0(3.25f, 4.75f) * 0.25f;
        *(f32 *)(link + 0x6C) = func_003824E0(3.25f, 4.75f) * 0.25f;
        *(f32 *)(link + 0x70) = func_003824E0(3.25f, 4.75f) * 0.25f;
        *(f32 *)(link + 0x8C) = func_003824E0(3.25f, 4.75f) * 0.25f;
        *(f32 *)(link + 0x90) = func_003824E0(3.25f, 4.75f) * 0.25f;
        *(f32 *)(link + 0x94) = func_003824E0(3.25f, 4.75f) * 0.25f;
        /* +0x98 counts down the frames left; +0x9C keeps the starting value. */
        *(s32 *)(link + 0x9C) = frames;
        *(s32 *)(link + 0x98) = frames;
        qzero(link + 0x10);
        qzero(link);
        yaw = func_00382538();
        pitch = func_00382538();
        func_00382760(random_direction, *(f32 *)(pvars + 0x2C), yaw, pitch);
        return;
    }
}
/* localdecomp:end func_L01_0037C978 */

LINKER_REMNANT("asm/levels", func_L01_0037CC28);

/* localdecomp:start func_L01_0037CC30 */
#include "vu0.h"
typedef int s128 __attribute__((mode(TI)));
typedef union { u8 b[0x2A00]; s32 i[0xA80]; } Hero;
typedef struct {
    f32 start_offset_x, start_offset_y, start_offset_z, dC;
    f32 end_offset_x, end_offset_y, end_offset_z, eC;
    s128 start;
    s128 end;
    u8 p40[0x10];
    f32 start_phase_x, start_phase_y, start_phase_z, start_speed_x, start_speed_y, start_speed_z, start_amp_x, start_amp_y, start_amp_z, end_phase_x, end_phase_y, end_phase_z, end_speed_x, end_speed_y, end_speed_z, end_amp_x, end_amp_y, end_amp_z;
    u8 timer[8];
    u8 *shield;
    u8 *target;
    u8 pA8[8];
} HoloLinkState;
typedef struct {
    u8 p0[0x50];
    s32 link_count;
    u8 p54[0x3C];
    HoloLinkState links[12];
} S_Obj;

extern u8 D_001A4BE0_0037CC30[];
extern s32 D_L01_001EEA80[];
extern void func_003C2F58(void *, s32, void *);
extern s32 func_003D4D00_0037CC30(void *, s32, f32, void *, void *);
extern void func_L01_0037C978_0037CC30(void *, s32, s32);
extern f32 func_0038DAB8(f32, f32);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern void func_L01_004C7D98(void *, void *);
extern void func_0038CE20(void *, void *, f32);
extern u8 *func_00382348_0037CC30(u8 *);
extern s32 func_0038CAD0_0037CC30(void *);

/* Updates the Holo Shield's links: links each moby that its 6 u ball_damage touches for 2500
   frames, sways each link's two curve offsets, moves its ends to the shield and to the target
   (raised along gravity's up), and drops a link whose time has run out. */
void func_L01_0037CC30(u8 *shield) {
    S_Obj *pvars = *(S_Obj **)(shield + 0x68);
    s128 shield_point;
    s128 up;
    HoloLinkState *link;
    u8 *record;
    s32 found;
    s32 i;
    s32 k;
    u8 *hero;
    func_003C2F58(shield, 0, &shield_point);
    found = func_003D4D00_0037CC30(shield + 0x10, 1, 6.0f, shield, 0);
    for (i = 0; i < found; i++) {
        func_L01_0037C978_0037CC30(shield, D_L01_001EEA80[i], 2500);
    }
    for (k = 0; k < 12; k++) {
        if (pvars->links[k].shield != shield) continue;
        if (pvars->links[k].target == 0) continue;
        link = &pvars->links[k];
        link->start_phase_x = func_0038DAB8(link->start_phase_x, link->start_speed_x);
        link->start_phase_y = func_0038DAB8(link->start_phase_y, link->start_speed_y);
        link->start_phase_z = func_0038DAB8(link->start_phase_z, link->start_speed_z);
        link->end_phase_x = func_0038DAB8(link->end_phase_x, link->end_speed_x);
        link->end_phase_y = func_0038DAB8(link->end_phase_y, link->end_speed_y);
        link->end_phase_z = func_0038DAB8(link->end_phase_z, link->end_speed_z);
        link->start_offset_x = func_0038D098(link->start_phase_x) * link->start_amp_x;
        link->start_offset_y = func_0038D0B0(link->start_phase_y) * link->start_amp_y;
        link->start_offset_z = -func_0038D0B0(link->start_phase_z) * link->start_amp_z;
        link->end_offset_x = func_0038D098(link->end_phase_x) * link->end_amp_x;
        link->end_offset_y = func_0038D0B0(link->end_phase_y) * link->end_amp_y;
        link->end_offset_z = -func_0038D0B0(link->end_phase_z) * link->end_amp_z;
        link->start = shield_point;
        hero = D_001A4BE0_0037CC30;
        if (pvars->links[k].target == *(u8 **)(hero + 0x25C0)) {
            func_L01_004C7D98(shield + 0x10, &up);
            func_0038CE20(&up, &up, 0.8f);
            vec_add_ba(&link->end, hero + 0x80, &up);
        } else {
            record = func_00382348_0037CC30(pvars->links[k].target);
            if (record != 0) {
                func_L01_004C7D98(shield + 0x10, &up);
                func_0038CE20(&up, &up, *(f32 *)(record + 0x10));
                vec_add_ba(&link->end, pvars->links[k].target + 0x10, &up);
            }
        }
        if (func_0038CAD0_0037CC30(link->timer) != 0) {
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
extern struct Hero D_001A4BE0;
/* player_bolts and the words after it, read as one object (a plain hero_max_health,
   D_00142668, loads late and changes the schedule). */
typedef struct {
    s32 bolts;                     /* 0x142660: player_bolts */
    s32 unk_4;                     /* 0x142664 */
    s32 max_health;                /* 0x142668: hero_max_health */
    s32 unk_C;                     /* 0x14266C */
} Player_37CEC8;
extern Player_37CEC8 D_00142660;
extern s32 D_L01_001D6694;
/* A damage record, as blast_damage_apply (func_L01_00447718) fills it. */
typedef struct {
    vu0_v4 momentum;               /* 0x00 */
    struct Moby *attacker;         /* 0x10 */
    s32 flags;                     /* 0x14 */
    u8 type;                       /* 0x18 */
    u8 mode;                       /* 0x19 */
    u16 attacker_class;            /* 0x1A */
    f32 damage;                    /* 0x1C */
    s32 pushed;                    /* 0x20 */
    s32 unk_24;                    /* 0x24 */
    s32 extra;                     /* 0x28 */
} DamageIn_37CEC8;
/* A drain link: the Holo Shield links itself to up to 12 mobys within 6 u, drawn as wavering
   beams (open-rac-engine docs/research/weapons.md, "Holo Shield Glove"). */
typedef struct {
    u8 beam[0x20];                 /* 0x00: func_L01_0037D210 draws the beam from the link */
    Vec4f position;                /* 0x20 */
    u8 pad_30[0xA0 - 0x30];
    struct Moby *shield;           /* 0xA0: the shield that made the link */
    struct Moby *moby;             /* 0xA4: the linked moby */
    u8 pad_A8[0xB0 - 0xA8];
} HoloLink_37CEC8;
/* The Holo Shield's pvars (class 0x186D; weapons.md, "Holo Shield Glove"). */
typedef struct {
    u8 pad_0[0x20];
    s32 heal_timer;                /* 0x20: 37 frames (45 on NTSC-U) between points of health */
    u8 pad_24[0x26 - 0x24];
    s16 hits;                      /* 0x26: hits left */
    u8 pad_28[0x54 - 0x28];
    s32 heal;                      /* 0x54: health a heal gives, 1 */
    u8 pad_58[0x64 - 0x58];
    s32 drain_timer;               /* 0x64: 150 frames (180 on NTSC-U) between drain hits */
    u8 pad_68[0x90 - 0x68];
    HoloLink_37CEC8 links[12];     /* 0x90 */
} HoloShield_37CEC8;
/* holo_drain_update: the Holo Shield's drain: while a living enemy is linked, hits each linked
   enemy for 1 when the shared drain timer runs out, and while the hero is linked and within 5 u
   (25 squared), gives him a point of health up to his maximum, which costs the shield a hit. */
void func_L01_0037CEC8(struct Moby *shield) {
    extern f32 *func_00382348(struct Moby *);
    extern s32 func_0038CAD0(s32 *);
    extern void func_L01_00446748(void *, struct Moby *, s32, f32);
    extern void func_L01_00446978(struct Moby *, void *);
    extern void func_L01_0037D210(struct Moby *, void *);
    extern f32 func_L01_0040E548(void *, void *);
    extern s32 func_00382468(s32);
    extern void func_00382580(void *, f32, f32);
    extern void func_L01_0046C470(void *, void *, u32, s32, s32, s32, s32, s32, f32);
    extern void func_003E4D10(s32);
    DamageIn_37CEC8 hit;
    HoloShield_37CEC8 *vars = shield->pvar;
    HoloLink_37CEC8 *link;
    HoloLink_37CEC8 *heal_link;
    u8 *at;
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
    at = (u8 *)vars;
    do {
        target = *(struct Moby **)(at + 0x134);
        if (*(struct Moby **)(at + 0x130) != shield || target == 0) goto next_link;
        health = func_00382348(target);
        if (health == 0 || target == D_001A4BE0.hero_moby ||
            target == 0 || target->pclass == 0 ||
            ((u8 *)target->pclass)[0x46] != 5 ||  /* the class's category, 5 an enemy */
            (u8)target->state == 0xFE || (u8)target->state == 0xFD || !(*health > 0.0f) ||
            (target->mode_flags & 2) ||
            target->oclass == 0x1AE6 || target->oclass == 0x1A17 ||
            target->oclass == 0x1B27) goto next_link;
        enemy_linked = 1;
        if (D_L01_001D6694 == 0 && func_0038CAD0(&vars->drain_timer)) {
            func_L01_00446748(&hit, shield, 0x10000, 1.0f);
            hit.type = 0;
            hit.attacker_class = shield->oclass;
            hit.mode = enemy_linked;
            func_L01_00446978(target, &hit);
            vars->drain_timer = 150;
        }
        func_L01_0037D210(shield, link);
next_link:
        at += sizeof(HoloLink_37CEC8);
        link++;
    } while ((s32)at < (s32)((u8 *)vars + 12 * sizeof(HoloLink_37CEC8)));
    i = 0;
    heal_link = vars->links;
    position = &vars->links[0].position;
    linked = &vars->links[0].moby;
    for (; i < 12; i++, heal_link++, position = (Vec4f *)((u8 *)position + sizeof(HoloLink_37CEC8)),
                   linked = (struct Moby **)((u8 *)linked + sizeof(HoloLink_37CEC8))) {
        s32 old, cap, value;
        if (*linked != D_001A4BE0.hero_moby) continue;
        if (!enemy_linked) continue;
        if (!(func_L01_0040E548(&D_001A4BE0.pos, position) < 25.0f)) continue;
        if (func_00382468(2) == 0) {
            func_00382580(&hit.momentum, 0.020000001415610313f, 0.040000002831220627f);
            func_L01_0046C470(&D_001A4BE0.pickup_point, &hit.momentum, 0x50804040, 60,
                func_00382468(255) & 255, 1, 64, 0, 0.4f);
            func_L01_0046C470(&D_001A4BE0.pickup_point, &hit.momentum, 0x407F7F7F, 60,
                func_00382468(255) & 255, 1, 64, 0, 0.2f);
        }
        cap = D_00142660.max_health;
        if (!D_L01_001D6694 && func_0038CAD0(&vars->heal_timer)) {
            old = D_001A4BE0.health;
            if (old != 0) {
                value = old + vars->heal;
                if (value > cap) value = cap;
                D_001A4BE0.health = value;
                if (old != value) {
                    vars->heal_timer = 37;
                    vars->hits -= (u16)vars->heal;
                    if (vars->hits < 0) vars->hits = 0;
                    func_003E4D10(300);
                }
            }
        }
        func_L01_0037D210(shield, heal_link);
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
extern s32 func_00382498(s32, s32);
extern void func_L01_0037D358(void *, s32, vu0_v4 *, s32);
void func_L01_0037C860(f32 *out, f32 *a, f32 *b, f32 *c, f32 *d, f32 t);
typedef struct {
    vu0_v4 start_offset;
    vu0_v4 end_offset;
    vu0_v4 start;
    vu0_v4 end;
    u8 pad40[0x58];
    s32 frames_left;
    s32 duration;
} S_37D210;
/* Draws one Holo Shield link: samples eight points of a swaying curve from the link's start to
   its end, then draws them, plus one extrapolated point, as a ribbon. The blend alpha is higher
   while at least half of the link's time remains. */
void func_L01_0037D210(void *shield, S_37D210 *link) {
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
        func_L01_0037C860((f32 *)&points[i], (f32 *)&link->start, (f32 *)&link->end, (f32 *)&before, (f32 *)&after, (f32)i / 7.0f);
    }
    if (link->frames_left >= (link->duration >> 1)) {
        func_L01_0037D358(shield, func_00382498(0x10, 0x20), points, 9);
    } else {
        func_L01_0037D358(shield, func_00382498(0, 0x10), points, 9);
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
} Packet_0037D358;
extern u8 D_001425C0[];
extern u8 D_L01_002C5600_0037D358[];
extern vu0_v4 D_L01_001E29C0[];
/* Draws a ribbon through the points as two camera-facing strips, a thin core and a wider glow,
   narrowing to a tip at the end. The colors depend on the level of the weapon at item 0x67
   (probably the Holo Shield Glove); blend_alpha is the core's fixed blend alpha and the glow
   uses a third of it. */
void func_L01_0037D358(void *moby, s32 blend_alpha, vu0_v4 *points, s32 count)
{
    extern void func_L01_0037C798(vu0_v4 *p, s32 i);
    extern void func_L01_0037C7D8(u8 *p);
    extern unsigned long func_00389598(s32);
    extern f32 func_003824E0(f32, f32);
    extern void func_0038CF68(void *, void *, f32);
    extern void func_0038CE90(void *, void *, void *);
    extern void func_0038CE20(void *, void *, f32);
    extern void func_0038D028(void *, void *, void *);
    extern u32 func_0038DBD8(u32, u32, f32);
    extern void func_0038CDF8(void *, void *, void *, f32);
    extern void func_003D2DA0(void *, s32, s32);
    Packet_0037D358 core, glow;
    vu0_v4 frame[4];
    vu0_v4 core_edge, glow_edge;
    u32 core_end_color, glow_end_color;
    u32 core_color, glow_color;
    s32 i;
    u8 *weapon_row;
    core_color=0x3FFF8040;
    glow_color=0x0FFF8040;
    core_end_color=0x3FAF7F7F;
    weapon_row = D_L01_002C5600_0037D358 + D_001425C0[0x67]*240;
    glow_end_color=0x0FAF7F7F;
    if (weapon_row[1] >= 3) {
        core_end_color=0x3F101070; glow_end_color=0x0F101070;
        core_color=0x3F4080FF; glow_color=0x0F4080FF;
    }
    core.tag[1]=func_00389598(43);
    core.tag[2]=0xFF9000000260;
    /* GS blend setting: additive, with the fixed alpha in the upper word. */
    core.tag[3]=((unsigned long)blend_alpha<<32)|104;
    core.tag[0]=0;
    core.color[0]=core.color[1]=core_color;
    i=1;
    glow.tag[1]=func_00389598(43);
    glow.tag[2]=0xFF9000000260;
    glow.tag[3]=((unsigned long)(blend_alpha/3)<<32)|104;
    glow.tag[0]=0;
    glow.color[0]=glow.color[1]=glow_color;
    *(vu0_q *)&core_edge = 0;
    *(vu0_q *)&glow_edge = 0;
    core_edge.w=1.0f; glow_edge.w=1.0f;
    core_edge.z=func_003824E0(0.01f,0.085f)*1.5f;
    glow_edge.z=func_003824E0(0.15f,0.25f)*1.5f;
    func_L01_0037C798(points,count);
    func_L01_0037C7D8((u8 *)&core);
    func_L01_0037C7D8((u8 *)&glow);
    core.uv[0]=0; core.uv[1]=0; core.uv[2]=0; core.uv[3]=1;
    core.uv[4]=1; core.uv[5]=0; core.uv[6]=1; core.uv[7]=1;
    glow.uv[0]=0; glow.uv[1]=0; glow.uv[2]=0; glow.uv[3]=1;
    glow.uv[4]=0.33f; glow.uv[5]=0; glow.uv[6]=0.33f; glow.uv[7]=1;
    vec_sub_ba(&frame[0], &points[1], &points[0]);
    func_0038CF68(&frame[0], &frame[0], 1);
    vec_sub_ba(&frame[1], D_L01_001E29C0, &points[0]);
    func_0038CE90(&frame[2], &frame[1], &frame[0]);
    func_0038CF68(&frame[2], &frame[2], 1);
    func_0038CE90(&frame[1], &frame[0], &frame[2]);
    *(vu0_v4 *)&frame[3]=*(vu0_v4 *)&points[0];
    *(vu0_v4 *)&core.p[0]=*(vu0_v4 *)&core_edge;
    func_0038CE20(&core.p[1],&core.p[0],-1);
    func_0038D028(&core.p[0],&core.p[0],frame);
    func_0038D028(&core.p[1],&core.p[1],frame);
    *(vu0_v4 *)&glow.p[0]=*(vu0_v4 *)&glow_edge;
    func_0038CE20(&glow.p[1],&glow.p[0],-1);
    func_0038D028(&glow.p[0],&glow.p[0],frame);
    func_0038D028(&glow.p[1],&glow.p[1],frame);
    while (i<count-1) {
        f32 t, fi;
        fi=(f32)i;
        *(vu0_v4 *)&core.p[2]=*(vu0_v4 *)&core_edge;
        func_0038CE20(&core.p[3],&core.p[2],-1);
        *(vu0_v4 *)&glow.p[2]=*(vu0_v4 *)&glow_edge;
        func_0038CE20(&glow.p[3],&glow.p[2],-1);
        vec_sub_ab(&frame[0], &points[i+1], &points[i]);
        func_0038CF68(&frame[0], &frame[0],1);
        vec_sub_ab(&frame[1], D_L01_001E29C0, &points[i]);
        func_0038CE90(&frame[2], &frame[1], &frame[0]);
        func_0038CF68(&frame[2], &frame[2],1);
        func_0038CE90(&frame[1], &frame[0], &frame[2]);
        *(vu0_v4 *)&frame[3]=*(vu0_v4 *)&points[i];
        func_0038D028(&core.p[2],&core.p[2],frame);
        func_0038D028(&core.p[3],&core.p[3],frame);
        func_0038D028(&glow.p[2],&glow.p[2],frame);
        func_0038D028(&glow.p[3],&glow.p[3],frame);
        t=(f32)count-2.0f;
        t=fi/t;
        core.color[2]=core.color[3]=func_0038DBD8(core_color,core_end_color,t);
        /* The glow's gradient also starts from the core's color, not its own. */
        glow.color[2]=glow.color[3]=func_0038DBD8(core_color,glow_end_color,t);
        if(i==count-2) {
            func_0038CDF8(&core.p[2],&core.p[2],&core.p[3],0.5f);
            func_0038CDF8(&glow.p[2],&glow.p[2],&glow.p[3],0.5f);
            *(vu0_v4 *)&core.p[3]=*(vu0_v4 *)&core.p[2];
            *(vu0_v4 *)&glow.p[3]=*(vu0_v4 *)&glow.p[2];
        }
        func_003D2DA0(&core,0,0);
        func_003D2DA0(&glow,0,0);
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
typedef struct { u8 pad[0x30]; f32 spin_phase; s32 age; u8 *owner; f32 damage; s32 damage_flags, f44, scoped, f4c; } S_0037D920;
typedef struct { u8 pad0[0x34]; u16 flags; } Obj_0037D920;
typedef struct { s32 mode, count, f8, color0, color1; f32 scale; } Settings_0037D920;
extern Settings_0037D920 D_L01_002B3AC0_0037D920;
extern s32 D_L01_001DFB40;
extern s32 D_L01_001E1D94;
extern s32 D_L01_001E1D90_0037D920;
extern u8 D_0014262F[];
extern u8 D_L01_002C5600_0037D920[];
extern f32 D_L01_001DDB60 __attribute__((section(".sdata")));
__asm__(".extern D_L01_001DDB60, 4");
extern f32 D_L01_001DDB64 __attribute__((section(".sdata")));
__asm__(".extern D_L01_001DDB64, 4");
extern vu0_v4 D_L01_001E2DE0[];
extern u8 D_L01_001E1D70[8];
extern u8 D_L01_001E1D80[8];
extern s32 D_L01_001E1DA0;
extern f32 D_L01_001E1DBC;
extern f32 D_L01_001E1DB8;
/* Spawns a Flux Rifle beam (class 0x186F) at pos and returns it, or 0 if no moby is free. Both
   direction vectors are scaled in place; a scoped shot flies along alt_direction and starts its
   beam line from the camera instead of pos. */
u8 *func_L01_0037D920(u8 *owner, vu0_q *pos, vu0_q *direction, vu0_q *alt_direction, s32 damage_flags, s32 a5, s32 scoped, f32 damage)
{
    extern u8 *func_003C24B0(s32, s32);
    extern void func_0038CE20(void *, void *, f32);
    extern void func_0038CF68(void *, void *, f32);
    extern f32 func_00382538(void);
    extern void func_L01_004AA7E8(void *, s32);
    vu0_v4 offset_a, offset_b, from, to, reach;
    u8 *beam = func_003C24B0(0x186F, 0x80);
    u8 *pvars;
    u8 *alt_velocity;
    Settings_0037D920 *rings;
    s32 color;
    s32 ring_count;
    f32 ring_scale;
    vu0_v4 *camera_axis;
    if (beam != 0) {
        *(s16 *)(beam + 0x32) = 255; beam[0x20] = 0; beam[0x30] = 255;
        rings = &D_L01_002B3AC0_0037D920;
        pvars = *(u8 **)(beam + 0x68);
        *(vu0_q *)(beam + 0x10) = *pos;
        *(vu0_q *)(pvars + 0x20) = *pos;
        alt_velocity = pvars + 0x10;
        func_0038CE20(direction, direction, 0.1f);
        func_0038CE20(alt_direction, alt_direction, 0.1f);
        *(vu0_q *)pvars = *direction;
        *(vu0_q *)(pvars + 0x10) = *alt_direction;
        ((S_0037D920 *)pvars)->damage_flags = damage_flags;
        ((S_0037D920 *)pvars)->owner = owner;
        *(u8 **)(beam + 0xB8) = owner;
        ((S_0037D920 *)pvars)->spin_phase = func_00382538();
        ((S_0037D920 *)pvars)->damage = damage;
        ((S_0037D920 *)pvars)->age = 0;
        ((S_0037D920 *)pvars)->f44 = a5;
        ((S_0037D920 *)pvars)->scoped = scoped;
        ((S_0037D920 *)pvars)->f4c = 0;
        D_L01_001E1D90_0037D920 = 1;
        D_L01_001E1D94 = D_L01_001DFB40;
        rings->color0 = 0xBFB0B0B0;
        {
            u8 *weapon_table = D_L01_002C5600_0037D920;
            u8 level = *(D_0014262F[0] * 240 + weapon_table + 1);
            color = 0xBFA0FFA0;
            if (level == 1) color = 0xBFFFA0A0;
            if (level == 2) color = 0xBFFF8040;
            if (level == 3) color = 0xBFA0A0FF;
            if (level >= 4) color = 0xBFA0A0FF;
        }
        rings->color1 = color;
        func_0038CF68(pvars, pvars, 30.0f);
        func_0038CF68(alt_velocity, alt_velocity, 30.0f);
        if (scoped) {
            camera_axis = D_L01_001E2DE0;
            func_0038CE20(&offset_a, camera_axis, D_L01_001DDB60);
            func_0038CE20(&offset_b, camera_axis - 2, D_L01_001DDB64);
            vec_add_ba(&from, camera_axis - 58, &offset_b);
            vec_add_ba(&from, &from, &offset_a);
            func_0038CF68(&reach, alt_velocity, 100.0f);
            ring_count = 5;
            ring_scale = 0.25f;
            vec_add_ab(&to, &from, &reach);
            D_L01_002B3AC0_0037D920.mode = 2;
            *(vu0_q *)D_L01_001E1D70 = *(vu0_q *)&from;
            rings->count = ring_count;
            rings->scale = ring_scale;
        } else {
            func_0038CF68(&reach, pvars, 100.0f);
            vec_add_ab(&to, pos, &reach);
            *(vu0_q *)D_L01_001E1D70 = *pos;
            ring_count = 10;
            ring_scale = 0.75f;
            D_L01_002B3AC0_0037D920.mode = 4;
            rings->count = ring_count;
            rings->scale = ring_scale;
        }
        *(vu0_q *)D_L01_001E1D80 = *(vu0_q *)&to;
        D_L01_001E1DA0 = 17;
        D_L01_001E1DB8 = 0.2f;
        D_L01_001E1DBC = 0.2f;
        ((Obj_0037D920 *)beam)->flags = (((Obj_0037D920 *)beam)->flags | 0x41) & 0xEFFF;
        *(s32 *)(beam + 0x98) = 0;
        func_L01_004AA7E8(beam, 1);
    }
    return beam;
}
/* localdecomp:end func_L01_0037D920 */

/* localdecomp:start func_L01_0037DC70 */
typedef struct {
    u8 p0[0x10]; vu0_v4 pos; u8 state; u8 p21[0x47]; u8 *pvars; u8 p6C[0x3E]; u16 oclass;
} M_37DC70;
typedef struct {
    vu0_v4 v0; vu0_v4 v10; u8 p20[0x14]; s32 w34; u8 p38[4]; f32 f3C; s32 w40; u8 p44[4]; s32 w48; s32 w4C;
} St_37DC70;
typedef struct { u8 p0[0xAA]; s16 oclass; } H_37DC70;
typedef struct { u8 p0[0x18]; H_37DC70 *moby; u8 p1C[4]; vu0_v4 point; } T_37DC70;
typedef struct { vu0_v4 v; u8 p10[8]; u8 type; u8 mode; u16 attacker_class; u8 p1C[0x14]; } S_37DC70;
typedef struct { u8 p0; u8 level; u8 p2[0xEE]; } Row_37DC70;
extern T_37DC70 D_L01_001EAA00;
extern vu0_v4 D_L01_001EAA20;
extern vu0_v4 D_001A52D0;
extern u8 D_001425C0[];
extern Row_37DC70 D_L01_002C5600[];
extern s32 D_L01_001E1DA0;
extern f32 D_L01_001E1DB8;
extern f32 D_L01_001E1DBC;
typedef struct { s32 a; s32 b; } G_37DC70;
extern G_37DC70 D_L01_001E1D90;
extern s32 D_L01_001DFB40;
extern s32 D_L01_002B3AC0[];
extern s32 func_003D3CB0(void *, void *, s32, void *, s32);
extern void func_0038CE20(void *, void *, f32);
extern void func_0038CF68(void *, void *, f32);
extern void func_L01_00446760(void *, void *, s32, f32, void *);
extern s32 func_003D4D00_0037DC70(void *, s32, void *, void *, f32);
extern s32 func_0038CAD0(s32 *);
extern void func_003C2880(void *);
extern void func_L01_00404A10_0037DC70(void *, void *);
extern void func_L01_0037E2E8();
extern void func_L01_0037E620();
extern void func_L01_0037E670();

/* Per-frame update of a Flux Rifle beam: moves it, tests the step for hits and damages what it
   touches, queues its draw callbacks and removes it after 22 frames. At V1 it stops testing
   after the first hit; from V2 it makes up to six line tests a frame, each skipping the last
   moby hit, so it pierces. */
void func_L01_0037DC70(M_37DC70 *beam) {
    s32 *pvars;
    vu0_v4 last_position;
    vu0_v4 hit_point;
    vu0_v4 push;
    S_37DC70 damage;
    vu0_v4 bounce_point;
    M_37DC70 *last_hit;
    s32 i;
    s32 row_offset;

    pvars = (s32 *)beam->pvars;
    if (beam->state != 0) {
        return;
    }
    last_position = beam->pos;
    if (pvars[18] != 0) {
        vec_add_ab(&beam->pos, &beam->pos, (pvars + 4));
    } else {
        vec_add_ab(&beam->pos, &beam->pos, pvars);
    }
    /* pvars words: 0 velocity, 4 scoped velocity, 13 age in frames, 15 damage, 16 damage flags,
       18 scoped, 19 already hit. */
    pvars[13]++;
    if (((Row_37DC70 *)((u8 *)D_L01_002C5600 + D_001425C0[0x6F] * 0xF0))->level == 0) {
        if (pvars[19] == 0) {
            if (!(beam->pos.x < 2.0f || 1021.0f < beam->pos.x || beam->pos.y < 2.0f || 1021.0f < beam->pos.y ||
                  beam->pos.z < 2.0f || 1021.0f < beam->pos.z)) {
                if (func_003D3CB0(&last_position, &beam->pos, 0, beam, 0)) {
                    pvars[19] = 1;
                    hit_point = D_L01_001EAA20;
                    push = D_001A52D0;
                    func_0038CE20(&push, &push, 1.0f);
                    push.w = 5627.925f;
                    func_L01_00446760(&damage, beam, pvars[16], ((f32 *)pvars)[15], &push);
                    damage.mode = 1;
                    damage.attacker_class = beam->oclass;
                    damage.type = 0;
                    func_003D4D00_0037DC70(&hit_point, 0, beam, &damage, 0.6f);
                    if (pvars[18] != 0) {
                        func_0038CF68((pvars + 4), (pvars + 4), -0.2f);
                        vec_add_ab(&bounce_point, &hit_point, (pvars + 4));
                    } else {
                        func_0038CF68(pvars, pvars, -0.2f);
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
            if (func_003D3CB0(&last_position, &beam->pos, 0, last_hit, 0)) {
                T_37DC70 *t = &D_L01_001EAA00;
                if (t->moby != 0 && t->moby->oclass == 0x1CF7) {
                    break;
                }
                hit_point = t->point;
                last_hit = (M_37DC70 *)t->moby;
                push = D_001A52D0;
                func_0038CE20(&push, &push, 1.75f);
                push.w = 5627.925f;
                func_L01_00446760(&damage, beam, pvars[16], ((f32 *)pvars)[15], &push);
                damage.type = 0;
                damage.attacker_class = beam->oclass;
                damage.mode = 1;
                row_offset = D_001425C0[0x6F] * 0xF0;
                if (((Row_37DC70 *)((u8 *)D_L01_002C5600 + row_offset))->level >= 3) {
                    func_003D4D00_0037DC70(&hit_point, 0, beam, &damage, 2.5f);
                } else {
                    func_003D4D00_0037DC70(&hit_point, 0, beam, &damage, 0.8f);
                }
                if (pvars[18] != 0) {
                    func_0038CF68((pvars + 4), (pvars + 4), -0.2f);
                    vec_add_ab(&bounce_point, &hit_point, (pvars + 4));
                } else {
                    func_0038CF68(pvars, pvars, -0.2f);
                    vec_add_ab(&bounce_point, &hit_point, pvars);
                }
            }
        }
    }
    if (func_0038CAD0(&D_L01_001E1DA0) == 0 && ((Row_37DC70 *)((u8 *)D_L01_002C5600 + D_001425C0[0x6F] * 0xF0))->level >= 3) {
        if (D_L01_001E1DA0 >= 5) {
            D_L01_001E1DB8 += 0.05f;
            D_L01_001E1DBC += 0.05f;
        } else {
            D_L01_001E1DB8 -= 0.05f;
            D_L01_001E1DBC -= 0.05f;
        }
        func_L01_00404A10_0037DC70(func_L01_0037E2E8, beam);
    }
    if (pvars[13] >= 0x16) {
        func_003C2880(beam);
        return;
    }
    if (pvars[18] != 0) {
        if (pvars[13] < 0x11) {
            func_L01_00404A10_0037DC70(func_L01_0037E620, beam);
            func_L01_00404A10_0037DC70(func_L01_0037E670, beam);
        }
        if (pvars[13] == 8) {
            D_L01_001E1D90.a = 2;
            D_L01_001E1D90.b = D_L01_001DFB40;
        }
    } else {
        if (pvars[13] < 8) {
            func_L01_00404A10_0037DC70(func_L01_0037E620, beam);
            func_L01_00404A10_0037DC70(func_L01_0037E670, beam);
        }
        if (pvars[13] == 3) {
            D_L01_001E1D90.a = 2;
            D_L01_001E1D90.b = D_L01_001DFB40;
        }
        D_L01_002B3AC0[3] = ((0xBF - pvars[13] * 15) << 24) | 0x808080;
        D_L01_002B3AC0[4] = ((0xBF - pvars[13] * 15) << 24) | 0x8080B4;
    }
}
/* localdecomp:end func_L01_0037DC70 */

