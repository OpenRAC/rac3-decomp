#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_06.h"
#include "names/us/levels/shared.h"
#include "vu0.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "structs/shared_gameplay_records.h"
#include "structs/globals_gameplay.h"

extern struct CollOutputMegabot coll_output_megabot_us;

/* localdecomp:start func_U_L06_003582D8 */
typedef struct {
    /* 0x00 */ f32 x, y, z, w;
} __attribute__((aligned(16))) V_00358FF0;
typedef struct {
    V_00358FF0 dir;
    u8 pad10[8];
    u8 unk_18;
    u8 pad19;
    u16 unk_1A;
    u8 pad1C[4];
    s32 flags;
    u8 pad24[0x30 - 0x24];
} D_00358FF0;
extern s32 timer_tick_us(s32 *a0);
extern void vec_set_length_us(void *, void *, f32);
extern void damage_info_fill(void *, void *, s32, f32, void *);
extern void moby_list_coll_on(void);
extern void moby_list_coll_off(void);
extern s32 coll_line_us(void *, void *, s32, void *, void *);
extern s32 coll_sphere_push(void *, f32, s32, u8 *);
extern s32 ball_damage_us(void *, f32, s32, void *, void *);
extern s32 explosion_spawn_us(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                             s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void moby_remove_us(void *);
extern void draw_callback2_add(void *, void *);
extern void moby_set_state(u8 *m, s32 a, s32 b);
extern void moby_sounds_stop(void *, s32);
extern s32 sound_start_us(u8 *, s32, s32, s32, s32);
extern s32 moby_play_sound_us(s32, s32, u8 *);
extern f32 angle_add_us(f32, f32);
extern void mat3_from_euler_vu0_us(u8 *a, u8 *b);
extern f32 fast_atan2_us(f32 a, f32 b);
extern f32 vec_length_xy_us(f32 *v);
extern int moby_state_entered(u8 *);
extern s32 megabot_mortar_pick_landing(u8 *a0, u8 *a1);
extern void megabot_mortar_exhaust(u8 *a0, u8 *a1);
struct Moby_00359CD0;
extern void megabot_mortar_marker_draw(struct Moby_00359CD0 *);
extern s16 D_L06_001DD418;
extern s16 D_L06_001DD41A;

typedef struct {
    /* 0x00 */ u8 pad_00[0x38];
    /* 0x38 */ s16 unk_38;
} MegabotMortarShellUpdateDataView;

typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ vu0_q unk_10;
    /* 0x20 */ u8 pad_20[0xC];
    /* 0x2C */ f32 unk_2C;
} MegabotMortarShellUpdateData;



/* Update of the mortar shell: it flies up and grows, picks a landing spot, shows a warning marker
   there, then drops from 24 units above it, explodes and is removed. State 1 launches, 2 aims, 3
   and 4 wait with the marker, 5 falls and 6 cleans up. */
void megabot_mortar_shell_update_us(u8 *a0) {
    u8 *v = ((struct MegabotMortarShellRecord2 *)a0)->pvar;
    V_00358FF0 pos;
    D_00358FF0 d;
    u8 *owner;
    u8 *m;
    s32 hit;
    f32 f;
    f32 r;

    switch (a0[0x20]) {
    case 1:
        f = (f32)*(s32 *)v / 100.0f;
        *(f32 *)&((MegabotMortarShellUpdateData *)a0)->unk_2C = (((struct MegabotMortarShellRecord *)((struct MegabotMortarShellRecord2 *)a0)->pclass)->unk_24 + ((struct MegabotMortarShellRecord *)((struct MegabotMortarShellRecord2 *)a0)->pclass)->unk_24) * f;
        *(s16 *)&((MegabotMortarShellUpdateDataView *)v)->unk_38 = (f32)D_L06_001DD418 * f;
        ((struct MegabotMortarVars *)v)->unk_3A = (f32)D_L06_001DD41A * f;
        vec_add_ba(&pos, a0 + 0x10, v + 0x10);
        ((struct MegabotMortarShellRecord2 *)a0)->angle = angle_add_us(((struct MegabotMortarShellRecord2 *)a0)->angle, DEG_TO_RAD(320.0f) * NTSC_FRAME_TIME);
        mat3_from_euler_vu0_us(a0 + 0xC0, a0 + 0xF0);
        ((MegabotMortarShellUpdateData *)a0)->unk_10 = *(vu0_q *)&pos;
        megabot_mortar_exhaust(a0, v);
        if (timer_tick_us((s32 *)v)) {
            moby_set_state(a0, 2, -1);
            ((struct MegabotMortarShellRecord2 *)a0)->collision = 0;
            ((struct MegabotMortarShellRecord2 *)a0)->mode_flags = (((struct MegabotMortarShellRecord2 *)a0)->mode_flags | 0x41) & 0xEFFF;
            moby_sounds_stop(a0, 1);
            *(s32 *)v = 10;
        }
        break;
    case 2:
        if (timer_tick_us((s32 *)v)) {
            moby_set_state(a0, 3, -1);
            if (megabot_mortar_pick_landing(a0, v) == 0) {
                moby_remove_us(a0);
            } else {
                *(s32 *)v = 60;
                sound_start_us(((struct MegabotMortarShellRecord *)((struct MegabotMortarShellRecord2 *)a0)->pclass)->unk_28 + 0x20, 0, 0, (s32)(v + 0x20), 0x400);
            }
        }
        break;
    case 3:
        draw_callback2_add(megabot_mortar_marker_draw, a0);
        if (timer_tick_us((s32 *)v)) {
            moby_set_state(a0, 4, -1);
            *(s32 *)v = 5;
        }
        break;
    case 4:
        draw_callback2_add(megabot_mortar_marker_draw, a0);
        if (timer_tick_us((s32 *)v)) {
            f32 *dir;
            moby_set_state(a0, 5, -1);
            dir = (f32 *)(v + 0x10);
            ((struct MegabotMortarShellRecord2 *)a0)->mode_flags &= 0xFFBE;
            ((struct MegabotMortarShellRecord2 *)a0)->mode_flags |= ((struct MegabotMortarShellRecord *)((struct MegabotMortarShellRecord2 *)a0)->pclass)->unk_44 & 0x1000;
            ((struct MegabotMortarShellRecord2 *)a0)->collision = ((struct MegabotMortarShellRecord *)((struct MegabotMortarShellRecord2 *)a0)->pclass)->unk_10;
            qzero(dir);
            ((struct MegabotMortarVars *)v)->push.z = -((struct MegabotMortarVars *)v)->unk_08;
            ((struct MegabotMortarShellRecord2 *)a0)->angle2 = fast_atan2_us(((struct MegabotMortarVars *)v)->push.x, ((struct MegabotMortarVars *)v)->push.y);
            ((struct MegabotMortarShellRecord2 *)a0)->unk_F4 = -fast_atan2_us(vec_length_xy_us(dir), ((struct MegabotMortarVars *)v)->push.z);
            mat3_from_euler_vu0_us(a0 + 0xC0, a0 + 0xF0);
            ((MegabotMortarShellUpdateData *)a0)->unk_10 = *(vu0_q *)&((struct MegabotMortarVars *)v)->spot;
            ((struct MegabotMortarShellRecord2 *)a0)->position.z += 24.0f;
            *(s32 *)v = 240;
        }
        break;
    case 5:
        draw_callback2_add(megabot_mortar_marker_draw, a0);
        r = ((struct MegabotMortarShellRecord *)((struct MegabotMortarShellRecord2 *)a0)->pclass)->unk_24;
        f = ((struct MegabotMortarShellRecord2 *)a0)->scale / r + 0.06f;
        if (2.0f < f)
            f = 2.0f;
        *(f32 *)&((MegabotMortarShellUpdateData *)a0)->unk_2C = r * f;
        f = f * 0.5f;
        *(s16 *)&((MegabotMortarShellUpdateDataView *)v)->unk_38 = (f32)D_L06_001DD418 * f;
        ((struct MegabotMortarVars *)v)->unk_3A = (f32)D_L06_001DD41A * f;
        vec_add_ba(&pos, a0 + 0x10, v + 0x10);
        damage_info_fill(&d, ((struct MegabotMortarShellRecord2 *)a0)->parent, 0x10001, ((struct MegabotMortarVars *)v)->damage, v + 0x10);
        d.unk_1A = ((struct MegabotMortarShellRecord2 *)a0)->oclass;
        vec_sub_ab(&d.dir, a0 + 0x10, ((struct MegabotMortarShellRecord2 *)a0)->parent + 0x10);
        d.dir.z = 0.0f;
        vec_set_length_us(&d.dir, &d.dir, 1.6666667f);
        d.unk_18 = 3;
        d.dir.w = 5627.925f;
        d.flags |= 1;
        owner = ((struct MegabotMortarShellRecord2 *)a0)->parent;
        moby_list_coll_on();
        hit = coll_line_us(a0 + 0x10, &pos, 0, owner, &d);
        if (hit) {
            m = coll_output_megabot_us.moby;
            if (m != 0 && ((struct Moby *)m)->oclass == 0x186D && m[0x20] != 2 && m[0x20] != 5) {
                m[0x20] = 4;
            }
        }
        moby_list_coll_off();
        if (hit || coll_line_us(a0 + 0x10, &pos, 0, ((struct MegabotMortarShellRecord2 *)a0)->parent, &d) ||
            coll_sphere_push(a0 + 0x10, 0.2f, 1, ((struct MegabotMortarShellRecord2 *)a0)->parent) || timer_tick_us((s32 *)v)) {
            ball_damage_us(a0 + 0x10, 1.5f, 0, ((struct MegabotMortarShellRecord2 *)a0)->parent, &d);
            moby_play_sound_us(0, 0, a0);
            explosion_spawn_us(a0 + 0x10, 1, 0xF, 0xA, 0xA, 0xA, 0x19, 1, 0.75f, 0.0f, 0.0f, 2.0f,
                              1, 1, 1, 0, 1, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF,
                              0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            ((struct MegabotMortarShellRecord2 *)a0)->collision = 0;
            ((struct MegabotMortarShellRecord2 *)a0)->mode_flags = (((struct MegabotMortarShellRecord2 *)a0)->mode_flags | 0x41) & 0xEFFF;
            moby_sounds_stop(a0, 1);
            moby_set_state(a0, 6, -1);
        } else {
            ((MegabotMortarShellUpdateData *)a0)->unk_10 = *(vu0_q *)&pos;
            megabot_mortar_exhaust(a0, v);
        }
        break;
    case 6:
        if (moby_state_entered(a0))
            *(s32 *)v = 60;
        if (timer_tick_us((s32 *)v))
            moby_remove_us(a0);
        break;
    }
}
/* localdecomp:end func_U_L06_003582D8 */
