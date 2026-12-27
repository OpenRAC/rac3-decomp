#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_16.h"
#include "names/us/levels/shared.h"
#include "pvars/kerwan.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/weapons_types.h"

extern void moby_set_state(s32, s32, s32);
extern u8 hero_position_us[];

/* localdecomp:start func_L16_003E7710 */
#include "vu0.h"


extern s32 level_chunk_is_current_at(void *);
extern s32 moby_state_entered(void *);
extern void kerwan_boss_arena_set_visible(struct Moby *, s32, s32);
extern s32 point_in_cuboid_us(void *, s32, s32);
extern s32 timer_tick_us(void *);
extern s32 moby_is_triggered(void *);
extern void progress_flag_set(s32);
extern void autosave_request_us(s32, s32);
extern void hero_change_state_us(s32, s32);
extern f32 approach_float_us(f32 *, f32, f32);
extern void item_machine_init(u8 *);
extern f32 fast_atan2_us(f32, f32);
extern void hero_teleport(void *, void *, s32, s32);
extern s32 camera_volume_add_us(s32, s32);
extern void hero_ground_carry_hold_kerwan(s32);
extern void approach_eased_us(f32 *, void *, f32, f32, f32, f32);
extern void func_L16_00400938(s32, void *);
extern void camera_volume_remove(s32, void *);
extern s32 popup_queue_push_us(void *, s32);
extern s32 popup_queue_show_next_us(void *);
extern void scene_start_fade_begin_us(void);
extern void moby_sounds_stop(void *, s32);
extern s32 objectives_refresh_all_us(void);

extern s32 D_L16_001D6694_003E7710;
__asm__(".extern D_L16_001D6694_003E7710, 4");
extern s32 D_L16_001D6690_003E7710;
extern s32 level_current_us;
extern u8 progress_flags_us[][16];
extern struct Hero hero_us;
extern s32 player_bolts_us[];
extern u8 story_flags_us[];
extern u32 D_00142C50[];
extern f32 D_L16_001DFA50_003E7710;
extern s16 *D_L16_0021D460_003E7710[];
extern u8 *D_L16_001E015C_003E7710;
extern u8 *D_001E015C_sda_003E7710;
__asm__(".extern D_001E015C_sda_003E7710, 4");
extern s32 D_L16_001E0198_003E7710;
extern s32 D_001E0198_sda_003E7710;
__asm__(".extern D_001E0198_sda_003E7710, 4");
extern const f32 kerwan_fight_teleport_lift_us;
__asm__(".extern D_L16_001DF694, 4");
extern const f32 D_L16_001DF698;
__asm__(".extern D_L16_001DF698, 4");
extern const f32 D_L16_001DF69C;
__asm__(".extern D_L16_001DF69C, 4");
extern const f32 D_L16_001DF6A0;
__asm__(".extern D_L16_001DF6A0, 4");
extern u8 D_L16_001E9680_003E7710[];
extern u8 *D_L16_001E0240_003E7710;

/* Runs the Kerwan boss fight: waits for the hero to enter the arena (or for a trigger), plays the
   transition, places the boss and the hero and shows the arena, lowers a barrier when the boss is
   weak, and on victory cleans up, teleports the hero out and sets the progress flag. */
void kerwan_boss_fight_update_us(struct Moby *o) {
    struct KerwanBossL16Vars *p;
    KerwanFightMoby *m;
    s16 *q;
    u8 *mobys;

    if (level_chunk_is_current_at(&o->position) == 0) return;
    if (D_L16_001D6694_003E7710 == 1 || D_L16_001D6694_003E7710 == 2 || D_L16_001D6690_003E7710 == 1 || D_L16_001D6690_003E7710 == 2) return;
    p = o->pvar;
    switch (o->state) {
    case 0:
        p->target = 0;
        p->timer = 0;
        if (progress_flags_us[level_current_us][o->mission] & 0x80) {
            moby_set_state((s32)o, 4, -1);
        } else {
            moby_set_state((s32)o, 1, -1);
        }
        break;
    case 1:
        if (moby_state_entered(o)) {
            kerwan_boss_arena_set_visible(o, 0, 1);
        }
        if ((progress_flags_us[level_current_us][p->flag] & 0x80) && point_in_cuboid_us(hero_position_us, p->cuboid_index, 0)) {
            if (++p->timer > 60) {
                moby_set_state((s32)o, 2, -1);
            }
        } else {
            timer_tick_us(&p->timer);
        }
        if (!(progress_flags_us[level_current_us][p->flag] & 0x80) && moby_is_triggered(o)) {
            progress_flag_set(p->flag);
            moby_set_state((s32)o, 3, -1);
            autosave_request_us(0, -1);
        }
        break;
    case 2:
        if (moby_state_entered(o)) {
            hero_change_state_us(0x74, 1);
        }
        approach_float_us(&D_L16_001DFA50_003E7710, 1.0f, 0.05f);
        if (1.0f <= D_L16_001DFA50_003E7710) {
            moby_set_state((s32)o, 3, -1);
        }
        break;
    case 3:
        if (moby_state_entered(o)) {
            vu0_v4 a, b, r;
            kerwan_boss_arena_set_visible(o, 1, 1);
            q = D_L16_0021D460_003E7710[p->moby_group_index];
            while ((mobys = D_001E015C_sda_003E7710, (p->moby_group_index & 0xFF) != 0xFF) && p->moby_group_index <= D_L16_001E0198_003E7710 && q != 0 &&
                   (q[-1] >= 0 || q == D_L16_0021D460_003E7710[p->moby_group_index])) {
                KerwanGroupMobyClass *c;
                m = (KerwanFightMoby *)(D_L16_001E015C_003E7710 + ((*(u16 *)q & 0x7FFF) << 8));
                mobys = D_L16_001E015C_003E7710;
                if (m == 0) break;
                m->mode_flags &= 0xFFBE;
                c = m->pclass;
                m->mode_flags |= c->unk_44 & 0x1000;
                m->collision = c->unk_10;
                m->update_dist = 0xFF;
                m->draw_dist = 0xFF;
                q++;
                item_machine_init((u8 *)m);
            }
            a = ((KerwanFightMoby *)mobys)[p->moby_index2].boss_pos;
            a.z += kerwan_fight_teleport_lift_us;
            b = ((KerwanFightMoby *)mobys)[p->moby_index3].boss_pos;
            b.z += kerwan_fight_teleport_lift_us;
            hero_us.health = player_bolts_us[2];
            ((KerwanFightMoby *)mobys)[p->moby_index].boss_pos = a;
            ((KerwanFightMoby *)D_L16_001E015C_003E7710)[p->moby_index].angle = fast_atan2_us(b.x - a.x, b.y - a.y);
            qzero(&r);
            r.z = fast_atan2_us(a.x - b.x, a.y - b.y);
            hero_teleport(&b, &r, 0, 1);
            hero_us.pack_moves_locked = 1;
            moby_set_state((s32)(D_L16_001E015C_003E7710 + (p->moby_index << 8)), 2, 1);
            if ((f32 *)(void *)p->target == 0) {
                p->target = (f32 *)camera_volume_add_us(0, 5);
            }
        }
        hero_ground_carry_hold_kerwan(2);
        if (p->unk_3C == 0) {
            KerwanBossFightUpdateKerwanBossVars *s = (KerwanBossFightUpdateKerwanBossVars *)((KerwanFightMoby *)D_L16_001E015C_003E7710)[p->moby_index].boss_pvars;
            if (s->unk_40 / (f32)s->unk_44 < p->unk_28) {
                f32 *t = (f32 *)((u8 *)((KerwanFightMoby *)(D_L16_001E015C_003E7710 + (p->moby_index4 << 8)))->boss_pvars + 0x7C);
                approach_eased_us(t, &p->unk_34[4], 0.0f, 0.011111111380159855f, 0.0027777778450399637f, 0.3333333432674408f);
                if (*t < 0.05f) {
                    *t = 0.0f;
                    p->unk_3C = 1;
                    s->unk_1E8 = 1;
                }
            }
        }
        if ((f32 *)(void *)p->target != 0) {
            ((vu0_v4 *) p->target)->z = D_L16_001DF698;
            ((vu0_v4 *) p->target)->y = D_L16_001DF6A0;
            ((vu0_v4 *) p->target)->x = D_L16_001DF69C;
            func_L16_00400938(0, p->target);
        }
        hero_us.pickup_instant = 1;
        hero_us.unk_214 = 2;
        if (hero_us.pos.z < p->unk_24) {
            if (hero_us.state != 0x79) {
                hero_change_state_us(0x79, 1);
            }
            break;
        }
        if (moby_is_triggered(D_L16_001E015C_003E7710 + (p->moby_index << 8)) == 0) break;
        if (hero_us.health <= 0) break;
        moby_set_state((s32)o, 4, -1);
        break;
    case 4:
        if (hero_us.health <= 0) break;
        if (hero_us.state == 0x79) break;
        if (moby_state_entered(o)) {
            kerwan_boss_arena_set_visible(o, 0, 1);
            if ((f32 *)(void *)p->target != 0) {
                camera_volume_remove(0, p->target);
                p->target = 0;
            }
            if (o->prev_state == 3 && !(D_00142C50[0] & 0x10000) && popup_queue_push_us(D_L16_001E9680_003E7710, 0xB0)) {
                popup_queue_show_next_us(D_L16_001E9680_003E7710);
                scene_start_fade_begin_us();
            }
            ((KerwanFightMoby *)D_L16_001E015C_003E7710)[p->moby_index].mode_flags |= 0x41;
            ((KerwanFightMoby *)D_L16_001E015C_003E7710)[p->moby_index].mode_flags &= 0xEFFF;
            ((KerwanFightMoby *)D_L16_001E015C_003E7710)[p->moby_index].collision = 0;
            moby_sounds_stop(D_L16_001E015C_003E7710 + (p->moby_index << 8), 1);
            break;
        }
        ((KerwanFightMoby *)D_L16_001E015C_003E7710)[p->moby_index].mode_flags |= 0x41;
        ((KerwanFightMoby *)D_L16_001E015C_003E7710)[p->moby_index].mode_flags &= 0xEFFF;
        ((KerwanFightMoby *)D_L16_001E015C_003E7710)[p->moby_index].collision = 0;
        moby_sounds_stop(D_L16_001E015C_003E7710 + (p->moby_index << 8), 1);
        q = D_L16_0021D460_003E7710[p->moby_group_index2];
        while ((p->moby_group_index2 & 0xFF) != 0xFF && p->moby_group_index2 <= D_001E0198_sda_003E7710 && q != 0 &&
               (q[-1] >= 0 || q == D_L16_0021D460_003E7710[p->moby_group_index2])) {
            struct Moby *n = (struct Moby *)(D_L16_001E015C_003E7710 + ((*(u16 *)q & 0x7FFF) << 8));
            if (n == 0) break;
            n->mode_flags = (n->mode_flags | 0x41) & 0xEFFF;
            n->collision = 0;
            moby_sounds_stop(n, 1);
            q++;
        }
        progress_flag_set(o->mission);
        hero_teleport(D_L16_001E0240_003E7710 + (p->cuboid_index2 << 7) + 0x30, D_L16_001E0240_003E7710 + (p->cuboid_index2 << 7) + 0x70, 0, 1);
        story_flags_us[0x28] = 1;
        hero_us.pack_moves_locked = 0;
        hero_us.pickup_instant = 0;
        objectives_refresh_all_us();
        o->mode_flags |= 2;
        break;
    }
}
/* localdecomp:end func_L16_003E7710 */
