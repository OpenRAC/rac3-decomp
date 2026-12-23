#include "common.h"
#include "names/us/levels/level_04.h"
#include "names/us/levels/shared.h"

/* localdecomp:start func_L04_003BDDF8 */
typedef int Q_3BFB80 __attribute__((mode(TI)));
typedef union { u8 b[0x200]; u16 h[0x100]; s32 i[0x80]; f32 f[0x80]; void *p[0x80]; Q_3BFB80 q[0x20]; } MobyWordsView;
typedef union { f32 f[4]; Q_3BFB80 q; } VectorQuadUnion;
extern s32 D_00142C28[];
extern u8 story_flags_us[];
extern u8 cheat_big_clank_us[8];
__asm__(".extern D_001D5470, 16");
extern u8 popup_queue_marcadia_us[];
extern s32 game_mode_current_marcadia_us;
__asm__(".extern D_L04_001D6694, 4");
typedef struct {
    s32 unk_0;
    s32 active;
} SceneFlags_003BDDF8;
extern SceneFlags_003BDDF8 D_L04_001DFBB4;
__asm__(".extern D_L04_001DFBB4, 16");
extern u8 *D_L04_001DFE18[2];
__asm__(".extern D_L04_001DFE18, 16");
extern u8 hero_position_us[];
extern Q_3BFB80 hero_pickup_point_us[];
extern u8 camera_transform_marcadia_us[];
extern void func_003BD360(void *);
extern s32 moby_hero_interact_ready(void *, s32, f32);
extern void pause_menu_open_weapons(void *);
extern s32 func_0038E2E8(void *, s32);
extern s32 func_0038E440(void *);
extern void moby_set_state(void *, s32, s32);
extern s32 game_mode_in_cutscene(void);
extern void progress_flag_set(void *);
extern void help_show(s32, s32);
extern void message_show_from_table_us(s32, s32);
extern void hero_item_grant(s32);
extern void func_00399F90(void);
extern void moby_set_triggered(void *, s32);
extern void *class_vtable_get_kind0(s32, s32);
extern void checkpoint_save(void *, void *);
extern s32 func_00388398(s32 *);
extern f32 func_0037E250(f32, f32);
extern void func_003BE4F0(void *, s32, s32, s32);
extern f32 func_00388800(void *, void *);
extern f32 func_00388A28(f32, f32);
extern f32 func_00389468(f32, f32);
extern f32 func_00388770(void *);
extern f32 func_00389380(f32, f32);
extern void func_0037E4B8(void *, f32, f32, f32);
extern f32 func_003893C8(f32, f32);
extern f32 func_003887A0(void *);
extern f32 vec_distance_squared(void *, void *);
extern void moby_ground_probe(void *);
extern void joint_layer_drive(void *, void *, s32, f32, f32);

void marcadia_gift_character_update_us(MobyWordsView *m) {
    VectorQuadUnion target, pos, diff;
    MobyWordsView *v = m->p[0x68/4];
    s32 aim;
    f32 speed;
    f32 turn;
    f32 yaw, pitch, yaw2;
    switch (m->b[0x20]) {
    case 0:
        if (D_00142C28[0] & 0x200) {
            func_003BD360(m);
            return;
        }
        moby_set_state(m, 1, -1);
        break;
    case 1:
        if (moby_hero_interact_ready(m, 10, 2.5f)) {
            pause_menu_open_weapons(m);
            if (func_0038E2E8(popup_queue_marcadia_us, 0x89)) {
                story_flags_us[17] = 1;
                story_flags_us[10] = 1;
                func_0038E440(popup_queue_marcadia_us);
                moby_set_state(m, 2, -1);
            }
        }
        break;
    case 2:
        if (game_mode_current_marcadia_us == 2) {
            m->b[0x31] = 0;
            m->h[0x34/2] |= 1;
        }
        D_L04_001DFBB4.active = 1;
        if (!game_mode_in_cutscene()) {
            progress_flag_set(v->p[0x124/4]);
            help_show(0xC9B, 0x5E);
            message_show_from_table_us(0x1F, 0);
            hero_item_grant(0x1F);
            func_00399F90();
            moby_set_triggered(D_L04_001DFE18[1] + (v->i[0x128/4] << 8), 1);
            ((s32 (*)(s32))((MobyWordsView *)class_vtable_get_kind0(0x19E1, 0x6C))->p[0x68/4])(10);
            checkpoint_save(hero_position_us, hero_position_us + 0x10);
            D_L04_001DFBB4.active = 0;
            m->b[0x31] = 1;
            m->h[0x34/2] &= 0xFFFE;
            moby_set_state(m, 3, -1);
        }
        break;
    }
    if (m->b[0x20] != 0) {
        if (m->b[0x43] == 5 && func_00388398(&v->i[0x11C/4])) {
            v->i[0x11C/4] = func_0037E250(1200.0f, 2400.0f);
            if (m->b[0x43] != 5) func_003BE4F0(m, 5, 0, 10);
        } else if ((m->b[0x60] & 2) && m->b[0x43] != 5) {
            func_003BE4F0(m, 5, 0, 10);
        }
    }
    speed = 0.02f;
    turn = 0.3f;
    aim = 0;
    if (m->b[0x43] == 0) {
        aim = 1;
        if (func_00388800(&m->q[1], hero_position_us) < 8.0f &&
            func_00389468(m->f[0xF8/4], func_00388A28(((MobyWordsView *)(hero_position_us - 0x80))->f[0xE0/4] - m->f[0x10/4], ((MobyWordsView *)(hero_position_us - 0x80))->f[0xE4/4] - m->f[0x14/4])) < 1.5707964f) {
            if (func_00388770(hero_position_us + 0x90) > 0.01f) v->i[0x114/4] = 120;
            else func_00388398(&v->i[0x114/4]);
        } else if (v->i[0x114/4]) {
            v->i[0x114/4] = 0;
            v->q[0x100/16] = hero_pickup_point_us[0];
        }
        if (func_00388398(&v->i[0x118/4])) {
            v->i[0x118/4] = func_0037E250(180.0f, 300.0f);
            yaw = func_00389380(m->f[0xF8/4], func_0037E250(-90.0f, 90.0f) * 0.017453292f);
            pitch = func_0037E250(0.0f, 30.0f);
            func_0037E4B8(&v->q[0x100/16], 6.0f, yaw, pitch * 0.017453292f);
            __asm__("lqc2 $vf1, %1\n\tlqc2 $vf2, %2\n\tvadd.xyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, %0"
                    : "=m"(v->q[0x100/16]) : "m"(v->q[0x100/16]), "m"(m->q[1]) : "vf1", "vf2");
        }
        if (v->i[0x114/4]) {
            speed = 0.04f;
            turn = 0.3f;
            target.q = hero_pickup_point_us[0];
        } else target.q = v->q[0x100/16];
    }
    if (aim) {
        pos.q = m->q[1];
        pos.f[2] += 2.0f;
        __asm__("lqc2 $vf1, %1\n\tlqc2 $vf2, %2\n\tvsub.xyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, %0"
                : "=m"(diff) : "m"(target), "m"(pos) : "vf1", "vf2");
        yaw2 = func_003893C8(func_00388A28(diff.f[0], diff.f[1]), m->f[0xF8/4]);
        pitch = -func_00388A28(func_003887A0(&diff), diff.f[2]);
        if (yaw2 > 1.5707964f) yaw2 = 1.5707964f;
        else if (yaw2 < -1.5707964f) yaw2 = -1.5707964f;
        if (pitch > 0.5235988f) pitch = 0.5235988f;
        else if (pitch < -0.5235988f) pitch = -0.5235988f;
        v->f[0x64/4] = pitch;
        v->f[0x68/4] = yaw2 * 0.6f;
        v->f[0xE8/4] = yaw2 * 0.4f;
    }
    if (m->b[0x31] && vec_distance_squared(camera_transform_marcadia_us, &m->q[1]) < 576.0f) {
        moby_ground_probe(m);
        m->b[0x6F] = 22;
    }
    if (cheat_big_clank_us[1]) v->f[0x70/4] = 2.75f;
    joint_layer_drive(m, v, 0, speed, turn);
    joint_layer_drive(m, (u8 *)v + 0x80, 1, speed, turn);
}
/* localdecomp:end func_L04_003BDDF8 */
