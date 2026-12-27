#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_07.h"
#include "names/levels/shared.h"
#include "names/variants/levels/07_annihilation_nation/ui/hit_list_has_hero.h"
#include "pvars/annihilation_nation.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vu0.h"
#include "structs/annihilation_nation_records.h"

/* declared by functions of L07_003CDE48.c, which this file was cut from */
extern int hit_list_has_hero(int n);

/* localdecomp:start func_L07_003CE2B8 */
extern int hero_moby[];
extern int sphere_hit_mobys_l07[];

/* Returns 1 if the hero's moby is among the first n entries of the hit list `sphere_hit_mobys_l07`. */
int hit_list_has_hero(int count) {
    int i;
    int *entry;
    int ratchet_moby;
    i = 0;
    if (count > 0) {
        ratchet_moby = hero_moby[0];
        entry = sphere_hit_mobys_l07;
        for (; ; ) {
            if (*entry == ratchet_moby) return 1;
            i++;
            if (i >= count) break;
            entry++;
        }
    }
    return 0;
}
/* localdecomp:end func_L07_003CE2B8 */

/* localdecomp:start func_L07_003CE2F8 */
void vec_distance_xy(void *, s32);

/* Returns the ground-plane distance from the moby to the point at 0x130 of its private data (its
   target). */
void moby_target_distance_xy(struct Moby *moby) {
    vec_distance_xy(&moby->position, ((s32)moby->pvar) + 0x130);
}
/* localdecomp:end func_L07_003CE2F8 */

/* localdecomp:start func_L07_003CE320 */
/* Empties the blade trail. */
void blade_trail_reset(struct Moby *moby) {
    struct BladeVars *vars = moby->pvar;
    vars->unk_408 = 0;
    vars->count = 0;
}
/* localdecomp:end func_L07_003CE320 */

/* localdecomp:start func_L07_003CE330 */

static __inline__ void copy_3CE330(vu0_q *d, vu0_q *s) {
    *d = *s;
}

typedef struct {
    u8 pad0[0x2C0];
    vu0_q a[10];
    vu0_q b[10];
    u8 pad400[0x8];
    u8 head;
    u8 count;
} BladeBotTrailVars;

/* Appends the blade's two end points to the trail, a ring buffer of 10 samples. */
void blade_trail_push(struct Moby *moby, vu0_q *base, vu0_q *tip) {
    BladeBotTrailVars *vars = moby->pvar;
    int slot;

    vars->count++;
    if (vars->count > 10) {
        vars->head = (vars->head + 1) % 10;
        vars->count = 10;
    }
    slot = (vars->head + vars->count - 1) % 10;
    copy_3CE330(&vars->a[slot], base);
    copy_3CE330(&vars->b[slot], tip);
}
/* localdecomp:end func_L07_003CE330 */

/* localdecomp:start func_L07_003CE3A8 */
extern void moby_point_position(void *, s32, void *);
extern void fx_beam(void *, void *, s32, s32, f32, f32, u32, u32, u32, u32, f32);
extern void blade_trail_push(struct Moby *, vu0_q *, vu0_q *);
extern s32 byte_lerp(s32, s32);
extern void ribbon_l07_trail_draw(void *, void *, s32, s32, s32, u32, u32);

static __inline__ u32 pack_3CE3A8(s32 red, s32 blue, u32 alpha) {
    u32 c = (blue << 8) | alpha;
    return (blue << 16) | c | red;
}

/* Draw callback for the robot's two blades: two beam layers each, plus a fading trail behind the
   first blade while the trail is on. */
void blade_bot_blades_draw(struct Moby *moby) {
    vu0_q base, tip;
    struct BladeVars *vars = moby->pvar;
    f32 width, glow_size, core_size;
    u32 color, trail_color;
    s32 r, g, bl;

    if (moby->mode_flags & 1) return;
    width = 0.75f;
    moby_point_position(moby, 0, &base);
    glow_size = 0.08f;
    moby_point_position(moby, 1, &tip);
    core_size = 0.025f;
    color = pack_3CE3A8(vars->target_41D, vars->blue, 0x7F000000);
    fx_beam(&base, &tip, 14, 1, glow_size, width, color, color, color, color, vars->unk_400);
    fx_beam(&base, &tip, 14, 1, core_size, width, 0x6FFFFFFF, 0x6FFFFFFF, 0x6FFFFFFF, 0x6FFFFFFF, vars->unk_400);
    if (vars->unk_407) {
        blade_trail_push(moby, &base, &tip);
        trail_color = pack_3CE3A8(vars->target_41D, vars->blue, 0x40000000);
        r = byte_lerp(vars->target_41D, 128);
        g = byte_lerp(vars->target_41E, 128);
        bl = byte_lerp(vars->blue, 128);
        ribbon_l07_trail_draw(vars->edge_a, vars->edge_b, vars->count, vars->unk_408, vars->unk_40A + 100, trail_color, (bl << 16) | (g << 8) | r);
    }
    moby_point_position(moby, 2, &base);
    moby_point_position(moby, 3, &tip);
    fx_beam(&base, &tip, 14, 1, glow_size, width, color, color, color, color, vars->unk_400);
    fx_beam(&base, &tip, 14, 1, core_size, width, 0x6FFFFFFF, 0x6FFFFFFF, 0x6FFFFFFF, 0x6FFFFFFF, vars->unk_400);
}
/* localdecomp:end func_L07_003CE3A8 */

/* localdecomp:start func_L07_003CE618 */
typedef struct {
    /* 0x00 */ f32 xyz[3];
    /* 0x0C */ f32 other[3];
} RibbonVertexPair;
extern RibbonVertexPair ribbon_l07_vertices[];
extern u32 ribbon_l07_colors[][2];
extern Vec4f ribbon_l07_tex_coords[];
extern f32 ribbon_l07_segment_lengths[] __attribute__((section(".sdata")));
extern void fx_strip_vu1_setup(void);
extern long fx_tex0(s32);
extern s32 packet_set_gs_register(long, unsigned long);
extern f32 vec_distance(void *, void *);
extern void *copy_memory_aligned(void *, void *, s32);
extern s32 colour_lerp(s32, s32, f32);
extern s32 fx_strip(s32, void *, void *, void *, s32);

/* Draws a textured ribbon through count samples of the two point rings, starting at index start,
   with the color blended along its length. */
void ribbon_l07_trail_draw(void *edge_a, void *edge_b, s32 count, s32 start, s32 texture, u32 color1, u32 color2) {
    s32 i;
    s32 index;
    s32 next;
    s32 remaining;
    f32 inv_length;
    f32 along;
    s32 color;
    if (count < 2) return;
    fx_strip_vu1_setup();
    inv_length = 0.0f;
    packet_set_gs_register(6, fx_tex0(texture));
    packet_set_gs_register(20, 0x0000FF9000000260UL);
    packet_set_gs_register(8, 0);
    packet_set_gs_register(0x42, 0x4000000044UL);
    for (i = 0; i < count; i++) {
        index = (i + start) % count;
        next = (index + 1) % count;
        if (i != count - 1) {
            f32 segment = vec_distance((u8 *)edge_a + index * 16, (u8 *)edge_a + next * 16);
            inv_length += segment;
            ribbon_l07_segment_lengths[i] = segment;
        }
        copy_memory_aligned(ribbon_l07_vertices[i].xyz, (u8 *)edge_a + index * 16, 12);
        copy_memory_aligned(ribbon_l07_vertices[i].other, (u8 *)edge_b + index * 16, 12);
    }
    inv_length = 1.0f / inv_length;
    along = 0.0f;
    remaining = count;
    i = 0;
    if (remaining > 0) do {
        color = colour_lerp(color2, color1, along);
        ribbon_l07_colors[i][1] = color;
        ribbon_l07_colors[i][0] = color;
        ribbon_l07_tex_coords[i].x = along;
        ribbon_l07_tex_coords[i].y = 0.0f;
        ribbon_l07_tex_coords[i].z = along;
        ribbon_l07_tex_coords[i].w = 1.0f;
        along += ribbon_l07_segment_lengths[i] * inv_length;
        i++;
    } while (--remaining != 0);
    fx_strip(count * 2, ribbon_l07_vertices, ribbon_l07_colors, ribbon_l07_tex_coords, 1);
    packet_set_gs_register(0x47, 0x5360B);
}
/* localdecomp:end func_L07_003CE618 */

/* localdecomp:start func_L07_003CE858 */
extern u16 *annihilation_group_members[];
extern u8 *annihilation_moby_base;
__asm__(".extern D_L07_001DF41C, 16");
extern s32 annihilation_last_group_id;

/* Returns the robot's place in its group's attack queue, giving it one if it has none. As
   written it compares only its own empty slot, so a new place is always 0. */
s32 attack_queue_join(struct Moby *moby) {
    struct BladeBotVars *vars = moby->pvar;
    s32 slot = vars->unk_418;
    s32 t;
    s32 best;
    u16 *member;
    struct Moby *other;

    if (slot != -1) return slot;
    best = -1;
    member = annihilation_group_members[moby->group];
    while (moby->group != 0xFF && moby->group <= annihilation_last_group_id && member != 0 &&
           ((s16)member[-1] >= 0 || member == annihilation_group_members[moby->group])) {
        other = annihilation_moby_base + ((*member & 0x7FFF) << 8);
        if (other == 0) break;
        if (other != moby && other->oclass == moby->oclass && other->state != 1) {
            t = vars->unk_418;
            if (best < t) best = t;
        }
        member++;
    }
    return best + 1;
}
/* localdecomp:end func_L07_003CE858 */

/* localdecomp:start func_L07_003CE940 */
__asm__(".extern D_L07_001DF41C, 16");

/* Gives up the robot's place in the attack queue, setting its slot to -1. */
void attack_queue_leave(struct Moby *moby) {
    struct BladeBotVars *vars = moby->pvar;
    s32 slot = vars->unk_418;
    s32 t;
    u16 *member;
    struct Moby *other;
    if (slot == -1) return;
    member = annihilation_group_members[moby->group];
    while (moby->group != 0xFF && moby->group <= annihilation_last_group_id && member != 0 &&
           ((s16)member[-1] >= 0 || member == annihilation_group_members[moby->group])) {
        other = annihilation_moby_base + ((*member & 0x7FFF) << 8);
        if (other == 0) break;
        if (other != moby && other->oclass == moby->oclass && other->state != 1) {
            t = vars->unk_418;
            if (t != -1 && t >= slot) vars->unk_418 = t - 1;
        }
        member++;
    }
    vars->unk_418 = -1;
}
/* localdecomp:end func_L07_003CE940 */

/* localdecomp:start func_L07_003CEA38 */
/* Returns 1 if the robot holds the front place (0) in the attack queue. */
s32 attack_queue_is_first(struct Moby *moby) {
    s32 slot;

    slot = ((struct AttackQueueIsFirstVars *)moby->pvar)->unk_418;
    if (slot == -1) {
        return 0;
    }
    return slot < 1;
}
/* localdecomp:end func_L07_003CEA38 */

/* localdecomp:start func_L07_003CEA60 */
__asm__(".extern D_L07_001DF41C, 16");
/* Works out the angle around the target that the robot should move to, leaning away from the
   nearer of the other group members on either side. */
void attack_spread_angle(struct Moby *moby)
{
    extern f32 fast_atan2(f32, f32);
    extern f32 angle_make_positive(f32);
    extern f32 angle_add(f32, f32);
    struct BladeBotVars *vars = moby->pvar;
    u16 *member;
    struct Moby *other;
    f32 gap_ccw = 100.0f, gap_cw = 100.0f;
    f32 angle, delta, a, b;
    vars->unk_414 = fast_atan2(moby->position.x-vars->target_info.position.x, moby->position.y-vars->target_info.position.y);
    angle = angle_make_positive(vars->unk_414);
    if (moby->group != 0xFF) {
        member = annihilation_group_members[moby->group];
        while (moby->group != 0xFF && moby->group <= annihilation_last_group_id && member != 0 &&
               ((s16)member[-1] >= 0 || member == annihilation_group_members[moby->group])) {
            other = annihilation_moby_base + ((*member & 0x7FFF) << 8);
            if (other == 0) break;
            if (other != moby && other->oclass == moby->oclass && other->state != 1) {
                delta = angle - angle_make_positive(((struct AttackQueueIsFirstVars *)other->pvar)->unk_414);
                a = angle_make_positive(delta);
                b = angle_make_positive(-delta);
                if (a < gap_ccw) gap_ccw = a;
                if (b < gap_cw) gap_cw = b;
            }
            member++;
        }
        if (gap_ccw > 10.0f) vars->unk_410 = vars->unk_414;
        else vars->unk_410 = angle_add(vars->unk_414, (gap_cw-gap_ccw)*0.5f);
    } else vars->unk_410 = vars->unk_414;
}
/* localdecomp:end func_L07_003CEA60 */
