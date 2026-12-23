#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_03.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_03.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l03_001dfa80.h"
#include "names/variants/levels/shared/gameplay/transport_update.h"

/* localdecomp:start func_L03_00397E90 */
typedef int Q_00397E90 __attribute__((mode(TI)));

typedef struct {
    u8 pad0[0x4D8];
    s32 cuboid;
    f32 speed;
    f32 start_y;
    s32 timer;
    s32 sound_slot;
} TransportVars;

extern void transport_l03_init(u8 *);
extern void moby_attachments_place(void *, void *);
extern u8 *cuboids;
extern u8 story_flag_08[], sound_slots_base[], hero_position[];
extern s32 message_slot0_owner[];
extern u8 *hero_pad;
extern s16 D_001A4DF2[];
extern u16 D_001A801C[], D_001A8538[];
extern s32 D_001A74A4[];
extern u8 item_owned_flags[] __attribute__((section(".sdata")));
extern u8 player_bolts[], story_flags[], story_flag_14[];
extern s32 moby_play_sound(s32, s32, void *);
extern void sound_stop(s32);
extern s32 point_in_cuboid(void *, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern void transport_fold_parts(u8 *, s32, s32);
extern void transport_spread_parts(u8 *, s32, s32);
extern s32 message_slot_show(s32, s32, s32, s32, s32, s32, s32);
extern void hero_change_state(s32, s32);
extern s32 moby_state_entered(void *);
extern void camera_moby_collision_disable(s32);
extern void camera_moby_collision_restore(s32);
extern s32 timer_tick(void *);
extern void help_show(s32, s32);
extern f32 approach_eased(f32 *, void *, f32, f32, f32, f32);
extern s32 objectives_refresh_all(void);
extern void help_queue_add(s32, s32);
extern void transport_show_first_set(u8 *);
extern void transport_hide_second_set(u8 *);
extern void transport_set_at_far_end(u8 *);

/* Updates a transport that carries the hero between its start position and y = 325. The hero
   boards its cuboid and presses Triangle, the segmented parts at the departure end move, it
   travels, and the parts at the other end move. The cuboid follows it. */
void transport_update(u8 *moby) {
    TransportVars *pvars;
    s32 i;
    transport_l03_init(moby);
    pvars = *(TransportVars **)(moby + 0x68);
    moby_attachments_place(moby, pvars);
    *(Q_00397E90 *)(cuboids + (pvars->cuboid << 7) + 0x30) = *(Q_00397E90 *)(moby + 0x10);
    switch (moby[0x20]) {
    case 1:
        if (story_flag_08[0]) {
            { s32 slot = pvars->sound_slot; u8 *sound;
            if (slot == -1 || ((sound = sound_slots_base + (slot << 7)), (*(u8 **)(sound + 0xDC) != moby || sound[0xD0] == 0)))
                pvars->sound_slot = moby_play_sound(1, 4, moby); }
            moby_set_state(moby, 2, -1);
        }
        break;
    case 2:
        transport_fold_parts(moby, 0, 3);
        break;
    case 3:
        if (point_in_cuboid(hero_position, pvars->cuboid, 0)) moby_set_state(moby, 4, -1);
        break;
    case 4:
        if (!point_in_cuboid(hero_position, pvars->cuboid, 0)) {
            moby_set_state(moby, 3, -1);
            break;
        }
        message_slot_show(0, 11, 0xA26, 1, 0, 0, 0);
        if (message_slot0_owner[0] == 11 && (*(s32 *)(hero_pad + 0x1A4) & 0x10)) {
            *(s32 *)(hero_position + 0x2844) = 1;
            hero_change_state(0x74, 1);
            { s32 slot = pvars->sound_slot; u8 *sound;
            if (slot == -1 || ((sound = sound_slots_base + (slot << 7)), (*(u8 **)(sound + 0xDC) != moby || sound[0xD0] == 0)))
                pvars->sound_slot = moby_play_sound(1, 4, moby); }
            moby_set_state(moby, 5, -1);
        }
        break;
    case 5:
        transport_spread_parts(moby, 0, 6);
        break;
    case 6:
        if (moby_state_entered(moby)) {
            camera_moby_collision_disable(0);
            pvars->timer = 125;
        }
        D_001A4DF2[0] = 4;
        if (timer_tick(&pvars->timer) && !D_001A801C[0]) help_show(0xB88, 0x2B);
        approach_eased((f32 *)(moby + 0x14), &pvars->speed, 325.0f, 0.003200000152f, 0.003200000152f, 0.3200000226f);
        if (*(f32 *)(moby + 0x14) == 325.0f) {
            { s32 slot = pvars->sound_slot; u8 *sound;
            if (slot != -1 && ((sound = sound_slots_base + (slot << 7)), (*(u8 **)(sound + 0xDC) == moby && sound[0xD0]))) sound_stop(slot); }
            pvars->sound_slot = -1;
            pvars->sound_slot = moby_play_sound(1, 4, moby);
            camera_moby_collision_restore(0);
            moby_set_state(moby, 7, -1);
        }
        break;
    case 7:
        transport_fold_parts(moby, 1, 9);
        break;
    case 9:
        if (point_in_cuboid(hero_position, pvars->cuboid, 0)) moby_set_state(moby, 10, -1);
        break;
    case 10: {
        s32 on = 1;
        message_slot_show(0, 11, 0xA27, on, 0, 0, 0);
        if (message_slot0_owner[0] == 11 && (*(s32 *)(hero_pad + 0x1A4) & 0x10)) {
            D_001A74A4[0] = on;
            hero_change_state(0x74, 1);
            { s32 slot = pvars->sound_slot; u8 *sound;
            if (slot == -1 || ((sound = sound_slots_base + (slot << 7)), (*(u8 **)(sound + 0xDC) != moby || sound[0xD0] == 0)))
                pvars->sound_slot = moby_play_sound(1, 4, moby); }
            moby_set_state(moby, 11, -1);
        } else if (!point_in_cuboid(hero_position, pvars->cuboid, 0)) {
            moby_set_state(moby, 9, -1);
        }
        break;
    }
    case 11:
        transport_spread_parts(moby, 1, 12);
        break;
    case 12:
        if (moby_state_entered(moby)) camera_moby_collision_disable(0);
        if (item_owned_flags[4] && !D_001A8538[0]) help_show(0xCF1, 0x98);
        D_001A4DF2[0] = 4;
        approach_eased((f32 *)(moby + 0x14), &pvars->speed, pvars->start_y, 0.003200000152f, 0.003200000152f, 0.3200000226f);
        if (*(f32 *)(moby + 0x14) == pvars->start_y) {
            /* Back at the start: shows a help message for each armor newly earned and not yet
               announced. */
            u8 *game_state = player_bolts;
            for (i = 1; i < 5; i++) {
                if ((u32)i < 8 && ((story_flags[0x3E] >> i) & 1)
                    && ((u32)i >= 8 || (((story_flags[0x75] >> i) ^ 1) & 1))
                    && *(s16 *)(game_state + 0x40) < i) {
                    if ((u32)i < 8) story_flags[0x75] |= 1 << i;
                    objectives_refresh_all();
                    help_show(0xC9A, 0x5D);
                    switch (i) {
                    case 2: help_queue_add(0x15FA, 0x131); break;
                    case 3: help_queue_add(0x15FB, 0x132); break;
                    }
                }
            }
            { s32 slot = pvars->sound_slot; u8 *sound;
            if (slot != -1 && ((sound = sound_slots_base + (slot << 7)), (*(u8 **)(sound + 0xDC) == moby && sound[0xD0]))) sound_stop(slot); }
            pvars->sound_slot = -1;
            pvars->sound_slot = moby_play_sound(1, 4, moby);
            moby_set_state(moby, 2, -1);
            camera_moby_collision_restore(0);
        }
        break;
    case 13:
        if (story_flag_14[0]) {
            transport_show_first_set(moby);
            transport_hide_second_set(moby);
            transport_set_at_far_end(moby);
            moby_set_state(moby, 9, -1);
        }
        break;
    }
}
/* localdecomp:end func_L03_00397E90 */

/* localdecomp:start func_L03_00398500 */
extern u8 *moby_array_00398500;
extern s32 level_current;
extern u8 item_owned_1e_us[];
extern s32 D_00142C14[];
extern u8 D_00142754[];
extern s32 D_00142C18[];
extern u8 story_flag_14[];
extern f32 hero_position_y[];
extern void moby_build_attachment_transforms(void *, void *, s32, s32, s32, s32, s32, s32);
extern void attachment_set_extra(void *, s32, s32, void *, s32);
extern void moby_set_state_00398500(void *, s32, s32);
extern void transport_hide_first_set_00398500(u8 *);
extern void transport_hide_second_set_00398500(u8 *);
extern void transport_show_second_set_00398500(u8 *);
extern void transport_set_at_far_end_00398500(u8 *);
extern void transport_set_parts_00398500(u8 *, s32, s32);

/* First-frame set-up of the transport: places its attached parts, then picks the starting state,
   hidden sets and part angles from the level number, the progress bytes and where it was last
   left. */
void transport_l03_init(u8 *moby) {
    u8 *pvars;
    s32 i;
    if (moby[0x20] != 0) {
        return;
    }
    pvars = *(u8 **)(moby + 0x68);
    *(f32 *)(pvars + 0x4E0) = *(f32 *)(moby + 0x14);
    moby_build_attachment_transforms(moby, pvars, 0xC, *(s32 *)(pvars + 0x4C4), *(s32 *)(pvars + 0x4C0), -1, 7, 0);
    for (i = 0; i < 12; i++) {
        u8 *link = (u8 *)((s32)pvars + i * 0x50);
        if (link[0x4C] == 0) {
            s16 id = *(s16 *)(link + 0x48);
            u8 *other = moby_array_00398500 + (id << 8);
            s16 k = *(s16 *)(other + 0xAA);
            if (k == 0x18DD || k == 0x18EB) {
                u8 *other_pvars = *(u8 **)(other + 0x68);
                attachment_set_extra(pvars, 0, id, pvars + 0x3C0 + other_pvars[0] * 0x80 + other_pvars[1] * 0x20, 0x80);
            }
        }
    }
    if (level_current == 3) {
        if ((item_owned_1e_us[0] != 0 && !(D_00142C14[0] & 0x400000)) ||
            (D_00142754[0] != 0 && !(D_00142C18[0] & 0x1000000))) {
            transport_set_at_far_end_00398500(moby);
            moby_set_state_00398500(moby, 9, -1);
        } else {
            transport_set_parts_00398500(moby, 0, -1);
            transport_set_parts_00398500(moby, 1, -1);
            moby_set_state_00398500(moby, 1, -1);
        }
        *(s16 *)(pvars + 0x4EC) = -1;
        *(s32 *)(pvars + 0x4E8) = -1;
    } else if (story_flag_14[0] != 0) {
        transport_hide_second_set_00398500(moby);
        if (*(f32 *)(moby + 0x14) > hero_position_y[0]) {
            transport_set_parts_00398500(moby, 0, 1);
            transport_set_parts_00398500(moby, 1, -1);
            moby_set_state_00398500(moby, 3, -1);
        } else {
            transport_set_at_far_end_00398500(moby);
            moby_set_state_00398500(moby, 9, -1);
        }
    } else {
        transport_hide_first_set_00398500(moby);
        transport_show_second_set_00398500(moby);
        moby_set_state_00398500(moby, 0xD, -1);
    }
}
/* localdecomp:end func_L03_00398500 */

/* localdecomp:start func_L03_00398760 */
typedef struct {
    u8 pad0[0x3C];
    u16 flags3C;
} E_A_00398760;

typedef struct {
    u8 pad0[0x24];
    u8 *p24;
    u8 pad28[0xC];
    u16 flags34;
    u8 pad36[0x62];
    s32 w98;
} TransportGroupMoby;

extern s16 **D_L03_001D6764_00398760;
extern u8 *D_L03_001E0854_00398760;
extern E_A_00398760 *D_L03_0023A700_00398760[];
extern s16 *moby_group_member_lists_00398760[];
extern u8 *moby_array_00398760;
extern s32 moby_group_last_index_00398760;
extern void moby_sounds_stop_00398760(TransportGroupMoby *, s32);

/* Hides the transport's first set: flags the scenery listed for group pvars +0x4C0 and makes the
   mobys of group +0x4C4 invisible, without collision or sound. */
void transport_hide_first_set(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    s16 *scenery;
    u8 *e;
    TransportGroupMoby *other;
    s16 *members;
    s32 n;
    scenery = D_L03_001D6764_00398760[*(s32 *)(pvars + 0x4C0)];
    while (scenery != 0) {
        if (scenery[-1] < 0 && scenery != D_L03_001D6764_00398760[*(s32 *)(pvars + 0x4C0)]) break;
        e = D_L03_001E0854_00398760 + ((u16)scenery[0] & 0x7FFF) * 32;
        if (e == 0) break;
        scenery += 1;
        D_L03_0023A700_00398760[e[0x1D]]->flags3C |= 1;
    }
    members = moby_group_member_lists_00398760[*(s32 *)(pvars + 0x4C4)];
    while (((n = *(s32 *)(pvars + 0x4C4)) & 0xFF) != 0xFF && n <= moby_group_last_index_00398760 && members != 0) {
        if (members[-1] < 0 && members != moby_group_member_lists_00398760[n]) break;
        other = (TransportGroupMoby *)(moby_array_00398760 + (((u16)members[0] & 0x7FFF) << 8));
        if (other == 0) break;
        other->w98 = 0;
        other->flags34 |= 0x41;
        other->flags34 &= 0xEFFF;
        moby_sounds_stop_00398760(other, 1);
        members += 1;
    }
}
/* localdecomp:end func_L03_00398760 */

/* localdecomp:start func_L03_00398900 */
typedef struct {
    u8 pad0[0x3C];
    u16 flags3C;
} E_A_00398900;

typedef struct {
    u8 pad0[0x24];
    u8 *p24;
    u8 pad28[0xC];
    u16 flags34;
    u8 pad36[0x62];
    s32 w98;
} E_B_00398900;

extern s16 **D_L03_001D6764_00398900;
extern u8 *D_L03_001E0854_00398900;
extern E_A_00398900 *D_L03_0023A700_00398900[];
extern s16 *moby_group_member_lists_00398900[];
extern u8 *moby_array_00398900;
extern s32 moby_group_last_index_00398900;

/* Shows the transport's first set again: unflags the scenery of group pvars +0x4C0 and restores
   the flags and collision of the mobys of group +0x4C4. */
void transport_show_first_set(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    s16 *scenery;
    u8 *e;
    E_B_00398900 *other;
    s16 *members;
    s32 n;
    scenery = D_L03_001D6764_00398900[*(s32 *)(pvars + 0x4C0)];
    while (scenery != 0) {
        if (scenery[-1] < 0 && scenery != D_L03_001D6764_00398900[*(s32 *)(pvars + 0x4C0)]) break;
        e = D_L03_001E0854_00398900 + ((u16)scenery[0] & 0x7FFF) * 32;
        if (e == 0) break;
        scenery += 1;
        D_L03_0023A700_00398900[e[0x1D]]->flags3C &= 0xFFFE;
    }
    members = moby_group_member_lists_00398900[*(s32 *)(pvars + 0x4C4)];
    while (((n = *(s32 *)(pvars + 0x4C4)) & 0xFF) != 0xFF && n <= moby_group_last_index_00398900 && members != 0) {
        if (members[-1] < 0 && members != moby_group_member_lists_00398900[n]) break;
        other = (E_B_00398900 *)(moby_array_00398900 + (((u16)members[0] & 0x7FFF) << 8));
        if (other == 0) break;
        other->flags34 &= 0xFFBE;
        other->flags34 |= *(u16 *)(other->p24 + 0x44) & 0x1000;
        other->w98 = *(s32 *)(other->p24 + 0x10);
        members += 1;
    }
}
/* localdecomp:end func_L03_00398900 */

/* localdecomp:start func_L03_00398A78 */
typedef struct {
    u8 pad0[0x3C];
    u16 flags3C;
} E_A_00398A78;

typedef struct {
    u8 pad0[0x24];
    u8 *p24;
    u8 pad28[0xC];
    u16 flags34;
    u8 pad36[0x62];
    s32 w98;
} E_B_00398A78;

extern s16 **D_L03_001D6764_00398A78;
__asm__(".extern D_L03_001D6764_00398A78, 4");
extern u8 *D_L03_001E0854_00398A78;
extern E_A_00398A78 *D_L03_0023A700_00398A78[];
extern s16 *moby_group_member_lists_00398A78[];
extern u8 *moby_array_00398A78;
extern s32 moby_group_last_index_00398A78;
__asm__(".extern D_L03_001DF9D8_00398A78, 4");
extern void moby_sounds_stop_00398A78(E_B_00398A78 *, s32);

/* Hides the transport's second set: the scenery group at pvars +0x4C8 and the moby group at
   +0x4CC, each skipped when -1. */
void transport_hide_second_set(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    s16 *scenery;
    u8 *e;
    E_B_00398A78 *other;
    s32 n;
    if (*(s32 *)(pvars + 0x4C8) != -1) {
        s16 **list = D_L03_001D6764_00398A78;
        scenery = list[*(s32 *)(pvars + 0x4C8)];
        while (scenery != 0) {
            if (scenery[-1] < 0 && scenery != D_L03_001D6764_00398A78[*(s32 *)(pvars + 0x4C8)]) break;
            e = D_L03_001E0854_00398A78 + ((u16)scenery[0] & 0x7FFF) * 32;
            if (e == 0) break;
            scenery += 1;
            D_L03_0023A700_00398A78[e[0x1D]]->flags3C |= 1;
        }
    }
    if (*(s32 *)(pvars + 0x4CC) != -1) {
        s16 *members = moby_group_member_lists_00398A78[*(s32 *)(pvars + 0x4CC)];
        while (((n = *(s32 *)(pvars + 0x4CC)) & 0xFF) != 0xFF && n <= moby_group_last_index_00398A78 && members != 0) {
            if (members[-1] < 0 && members != moby_group_member_lists_00398A78[n]) break;
            other = (E_B_00398A78 *)(moby_array_00398A78 + (((u16)members[0] & 0x7FFF) << 8));
            if (other == 0) break;
            other->w98 = 0;
            other->flags34 |= 0x41;
            other->flags34 &= 0xEFFF;
            moby_sounds_stop_00398A78(other, 1);
            members += 1;
        }
    }
}
/* localdecomp:end func_L03_00398A78 */

/* localdecomp:start func_L03_00398BF0 */
typedef struct {
    u8 pad0[0x3C];
    u16 flags3C;
} E_A_00398BF0;

typedef struct {
    u8 pad0[0x24];
    u8 *p24;
    u8 pad28[0xC];
    u16 flags34;
    u8 pad36[0x62];
    s32 w98;
} E_B_00398BF0;

extern s16 **D_L03_001D6764_00398BF0;
__asm__(".extern D_L03_001D6764_00398BF0, 4");
extern u8 *D_L03_001E0854_00398BF0;
extern E_A_00398900 *D_L03_0023A700_00398BF0[];
extern s16 *moby_group_member_lists_00398BF0[];
extern u8 *moby_array_00398BF0;
extern s32 moby_group_last_index_00398BF0;
__asm__(".extern D_L03_001DF9D8_00398BF0, 4");

/* Shows the transport's second set again: the scenery group at pvars +0x4C8 and the moby group
   at +0x4CC, each skipped when -1. */
void transport_show_second_set(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    s16 *scenery;
    u8 *e;
    E_B_00398BF0 *other;
    u8 *q;
    s32 m;
    s32 n;
    if (*(s32 *)(pvars + 0x4C8) != -1) {
        s16 **list = D_L03_001D6764_00398BF0;
        scenery = list[*(s32 *)(pvars + 0x4C8)];
        m = -2;
        while (scenery != 0) {
            if (scenery[-1] < 0 && scenery != D_L03_001D6764_00398BF0[*(s32 *)(pvars + 0x4C8)]) break;
            e = D_L03_001E0854_00398BF0 + ((u16)scenery[0] & 0x7FFF) * 32;
            if (e == 0) break;
            scenery += 1;
            D_L03_0023A700_00398BF0[e[0x1D]]->flags3C &= m;
        }
    }
    if (*(s32 *)(pvars + 0x4CC) != -1) {
        s16 *members = moby_group_member_lists_00398BF0[*(s32 *)(pvars + 0x4CC)];
        while (((n = *(s32 *)(pvars + 0x4CC)) & 0xFF) != 0xFF && n <= moby_group_last_index_00398BF0 && members != 0) {
            if (members[-1] < 0 && members != moby_group_member_lists_00398BF0[n]) break;
            other = (E_B_00398BF0 *)(moby_array_00398BF0 + (((u16)members[0] & 0x7FFF) << 8));
            members += 1;
            if (other == 0) break;
            other->flags34 &= 0xFFBE;
            other->flags34 |= *(u16 *)(other->p24 + 0x44) & 0x1000;
            other->w98 = *(s32 *)(other->p24 + 0x10);
        }
    }
}
/* localdecomp:end func_L03_00398BF0 */

/* localdecomp:start func_L03_00398D50 */
extern void transport_set_parts(u8 *, s32, s32);

/* Puts the transport at its far end: the parts of end 0 spread, those of end 1 folded, and y at
   325. */
void transport_set_at_far_end(u8 *moby) {
    transport_set_parts(moby, 0, -1);
    transport_set_parts(moby, 1, 1);
    *(f32 *)(moby + 20) = 325.0f;
}
/* localdecomp:end func_L03_00398D50 */

/* localdecomp:start func_L03_00398DA0 */
/* Sets the four part angles of one end at once: folded (all about 22.5 degrees) when mode is 1,
   otherwise spread in steps of -22.5 degrees. */
void transport_set_parts(u8 *moby, s32 end, s32 mode) {
    s32 k;
    u8 *pvars = *(u8 **)(moby + 0x68);
    f32 *angle;
    pvars += 0x3C0;
    angle = (f32 *)((end << 7) + (s32)pvars);
    for (k = 0; k < 4; k++) {
        if (mode == 1) {
            *angle = (f32)k * 0.0047996556f + 0.39269909f;
        } else {
            *angle = (f32)k * -0.39269909f;
        }
        angle += 8;
    }
}
/* localdecomp:end func_L03_00398DA0 */

/* localdecomp:start func_L03_00398E30 */
typedef struct {
    u8 pad[0x4D0];
    f32 target;
    f32 speed;
    u8 pad4D8[0x10];
    s32 sound_slot;
    s16 part;
} Vars_398E30;
extern f32 transport_part_goal_angle(s32, s32);
extern f32 angle_approach(void *, void *, f32, f32, f32, f32, s32);
extern f32 angle_add(f32, f32);
extern f32 angle_sub(f32, f32);
extern u8 sound_slots_base[];
extern void sound_stop(s32);
extern void moby_set_state(void *, s32, s32);

/* Folds the parts of one end a frame at a time, starting with part 3 and carrying the parts
   above along; when part 0 arrives, stops the sound and sets the given state. */
void transport_fold_parts(u8 *moby, s32 end, s32 next_state) {
    Vars_398E30 *pvars = *(Vars_398E30 **)(moby + 0x68);
    f32 *angle;
    f32 step, target;
    s32 i;
    s32 sound_slot;
    u8 *sound;
    if (pvars->part == -1) {
        pvars->speed = 0.0f;
        pvars->part = 3;
        pvars->target = transport_part_goal_angle(3, 1);
    }
    angle = (f32 *)((u8 *)pvars + 0x3C0 + (end << 7) + pvars->part * 0x20);
    target = transport_part_goal_angle(0, 1);
    step = angle_approach(angle, &pvars->speed, target, 0.00069813174f, 0.00069813174f, 54.000004f, 0);
    for (i = 3; i > pvars->part; i--) {
        f32 *p = (f32 *)((end << 7) + (u32)pvars + (i << 5));
        *(f32 *)((u8 *)p + 0x3C0) = angle_add(*(f32 *)((u8 *)p + 0x3C0), step);
    }
    if (angle_sub(*(f32 *)((u8 *)pvars + ((pvars->part << 5) + (end << 7)) + 0x3C0), pvars->target) >= 0.0f) {
        if (pvars->part > 0) {
            pvars->part--;
            pvars->target = transport_part_goal_angle(pvars->part, 1);
        } else {
            pvars->speed = 0.0f;
            pvars->part = -1;
            sound_slot = pvars->sound_slot;
            if (sound_slot != -1) {
                sound = sound_slots_base + (sound_slot << 7);
                if (*(u8 **)(sound + 0xDC) == moby && sound[0xD0]) {
                    sound_stop(sound_slot);
                }
            }
            pvars->sound_slot = -1;
            moby_set_state(moby, next_state, -1);
        }
    }
}
/* localdecomp:end func_L03_00398E30 */

/* localdecomp:start func_L03_00399010 */
typedef struct {
    u8 pad[0x4D0];
    f32 target;
    f32 speed;
    u8 pad4D8[0x10];
    s32 sound_slot;
    s16 part;
} Vars_399010;
extern f32 transport_part_goal_angle(s32, s32);
extern f32 angle_approach(void *, void *, f32, f32, f32, f32, s32);
extern f32 angle_add(f32, f32);
extern f32 angle_sub(f32, f32);
extern s32 D_001A74A4[];
__asm__(".extern D_001A74A4, 16");
extern u8 sound_slots_base[];
extern void hero_change_state(s32, s32);
extern void sound_stop(s32);
extern s32 moby_play_sound(s32, s32, void *);
extern void moby_set_state(void *, s32, s32);

/* Spreads the parts of one end a frame at a time, starting with part 0; when part 3 arrives,
   returns the hero to state 0, plays a sound and sets the given state. */
void transport_spread_parts(u8 *moby, s32 end, s32 next_state) {
    Vars_399010 *pvars = *(Vars_399010 **)(moby + 0x68);
    f32 *angle;
    f32 step, target;
    s32 i;
    s32 sound_slot;
    u8 *sound;
    if (pvars->part == -1) {
        pvars->part = 0;
        pvars->speed = 0.0f;
        pvars->target = transport_part_goal_angle(0, -1);
    }
    angle = (f32 *)((u8 *)pvars + 0x3C0 + (end << 7) + pvars->part * 0x20);
    target = transport_part_goal_angle(3, -1);
    step = angle_approach(angle, &pvars->speed, target, 0.00069813174f, 0.00069813174f, 54.000004f, 0);
    for (i = 3; i > pvars->part; i--) {
        f32 *p = (f32 *)((end << 7) + (u32)pvars + (i << 5));
        *(f32 *)((u8 *)p + 0x3C0) = angle_add(*(f32 *)((u8 *)p + 0x3C0), step);
    }
    if (angle_sub(*(f32 *)((u8 *)pvars + ((pvars->part << 5) + (end << 7)) + 0x3C0), pvars->target) <= 0.0f) {
        if (pvars->part < 3) {
            pvars->part++;
            pvars->target = transport_part_goal_angle(pvars->part, -1);
        } else {
            pvars->speed = 0.0f;
            pvars->part = -1;
            D_001A74A4[0] = 0;
            hero_change_state(0, 1);
            sound_slot = pvars->sound_slot;
            if (sound_slot != -1) {
                sound = sound_slots_base + (sound_slot << 7);
                if (*(u8 **)(sound + 0xDC) == moby && sound[0xD0]) {
                    sound_stop(sound_slot);
                }
            }
            pvars->sound_slot = -1;
            pvars->sound_slot = moby_play_sound(0, 4, moby);
            moby_set_state(moby, next_state, -1);
        }
    }
}
/* localdecomp:end func_L03_00399010 */

/* localdecomp:start func_L03_00399218 */
/* Returns the goal angle of part k: -22.5 degrees times k, or, with mode 1, times k - 1 plus a
   slight offset. */
f32 transport_part_goal_angle(s32 part, s32 mode) {
    if (mode == 1) {
        return (f32)(part - 1) * -0.39269909262657166f + 0.0047996556386351585f;
    }
    return (f32)part * -0.39269909262657166f;
}
/* localdecomp:end func_L03_00399218 */
