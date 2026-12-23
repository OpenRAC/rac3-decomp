#include "common.h"
#include "names/us/levels/level_02.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L02_002FEF08 (src/levels/shared/L02_002FEF08.c): timer 900 (30 s at 30 fps) for 750 */
/* localdecomp:start func_L02_002FED60 */
#include "vu0.h"
typedef struct { s32 id, unused, flags, state, repeat, event, area, count, timer, message; } CheckpointMobyVars;
typedef struct {
 u8 pad0[0x10]; vu0_v4 pos; u8 state, pad21[15]; u8 distance, pad31[0x37];
 CheckpointMobyVars *p; u8 pad6c[0x44]; u8 area, padb1; s16 index; u8 padb4[8];
 u8 initialized, padbd[0x33]; vu0_v4 rot;
} CheckpointMoby;
typedef struct { u8 pad0[0x38]; s32 a,b; } CheckpointHeroRecord;
typedef struct {
 s32 active; u8 pad4[12]; vu0_v4 pos,rot; s32 a,b,c;
 u8 d,e,f,g,h,i; u8 pad42[2]; f32 j,k,l,m; s32 mode; CheckpointHeroRecord *ptr; s32 n;
 u8 pad60[0x404]; u8 bits[0x800]; s32 o,p;
} CheckpointSaveRecord;
typedef struct { u8 pad0[0x25c0]; CheckpointHeroRecord *ptr; u8 pad25c4[0x20]; u8 mode; u8 pad25e5[0x295]; s16 n; } CheckpointHeroFields;
typedef struct { u8 pad0[0x40]; u8 a,b,c; u8 pad43[0x71]; s32 n; } CheckpointSoundFields;
extern s32 level_frame_count_florana_us;
extern s32 D_001D545C_sda;
extern s32 level_current_us;
extern u8 progress_flags_us[];
extern u8 moby_kill_counts_us[];
extern u8 hero_body_kind_us[];
extern u32 hero_state_type_us[];
extern s32 hero_state_us[];
extern u8 hero_position_us[];
extern CheckpointSaveRecord moby_spent_by_uid_florana_us;
extern u8 checkpoint_saved_data_florana_us[];
extern u8 checkpoint_current_data_florana_us[];
extern CheckpointSaveRecord checkpoint_current_florana_us;
extern CheckpointHeroFields hero_us;
extern CheckpointSoundFields sound_slots_base_us;
extern s16 sound_stream_state_us[];
extern s32 current_chunk_florana_us[];
extern u8 fog_red_florana_us,fog_green_florana_us,fog_blue_florana_us;
extern f32 fog_near_distance_florana_us,fog_far_distance_florana_us,fog_near_intensity_florana_us,fog_far_intensity_florana_us;
extern s32 level_change_source_level_us;
extern CheckpointMoby *checkpoint_message_moby_florana_us;
__asm__(".extern D_L02_001DE540, 16");
__asm__(".extern D_001D545C, 16");
__asm__(".extern D_L02_001DE3E4, 16");
__asm__(".extern D_L02_001DE3E5, 16");
__asm__(".extern D_L02_001DE3E6, 16");
__asm__(".extern D_L02_001DE3E8, 16");
__asm__(".extern D_L02_001DE3EC, 16");
__asm__(".extern D_L02_001DE3F0, 16");
__asm__(".extern D_L02_001DE3F4, 16");
__asm__(".extern D_001D4CF0, 16");
__asm__(".extern D_L02_001DC350, 4");
extern void camera_fixed_reset(s32);
extern s32 func_00388398(s32 *);
extern s32 func_0037E0F0(void *,s32,s32);
extern s32 game_mode_in_cutscene(void);
extern void progress_flag_set(s32);
extern f32 func_003BE7F0(void *,s32,s32,f32);
extern void checkpoint_save(void *,void *);
extern void func_00388550(void *,void *,s32);
extern void func_00399C90(s32,s32);
extern void message_show(s32,s32,s32);
void checkpoint_moby_update(CheckpointMoby *m) {
    CheckpointMobyVars *p = m->p;
    vu0_v4 pos;
    s32 i;
    s32 b;
    s32 level;
    s32 off;
    u8 *src;
    u8 *q;
    s32 entry;

    if (m->distance < 32) {
        m->distance = 32;
    }
    if (!level_frame_count_florana_us && p->event != -1) {
        camera_fixed_reset(p->event);
    }
    if (p->flags & 8) {
        return;
    }
    if (!m->initialized) {
        m->initialized = 1;
        p->count = 0;
        p->timer = 0;
        return;
    }
    if (p->area != -1 && !(progress_flags_us[p->area + (D_001D545C_sda << 4)] & 0x80)) {
        return;
    }
    if ((p->flags & 2) && hero_body_kind_us[0] != 1) {
        return;
    }
    if ((p->flags & 4) && hero_body_kind_us[0] != 3 && hero_body_kind_us[0] != 0) {
        return;
    }
    if ((p->flags & 16) && hero_state_type_us[0] >= 2 && hero_state_type_us[0] != 9) {
        return;
    }
    if ((p->flags & 32) && hero_state_us[0] == 49) {
        return;
    }
    if (p->state == 2 && func_00388398(&p->timer)) {
        p->state = 0;
    }
    if (!func_0037E0F0(hero_position_us, p->id, 0) && !moby_spent_by_uid_florana_us.bits[m->index]) {
        b = moby_kill_counts_us[(m->index >> 1) + (D_001D545C_sda << 10)];
        if (m->index & 1) {
            if ((b >> 4) & 7) {
                goto check;
            }
            goto inactive;
        } else if (!(b & 7)) {
            goto inactive;
        }
    }
check:
    if (!game_mode_in_cutscene()) {
        if (!p->state || (p->repeat && !p->timer)) {
            p->state = 1;
            progress_flag_set(m->area);
            *(vu0_q *)&pos = *(vu0_q *)&m->pos;
            pos.z = func_003BE7F0(&pos, 0, 0, 0.5f);
            if (fabs_asm(m->pos.z - pos.z) > 2.0f) {
                pos.z = m->pos.z;
            }
            if (level_current_us != 24) {
                checkpoint_save(&pos, &m->rot);
            } else {
                if (hero_us.mode == 4) {
                    return;
                }
                func_00388550(checkpoint_saved_data_florana_us, checkpoint_current_data_florana_us, 0x404);
                level = level_current_us;
                off = (level << 4) - 2;
                src = &checkpoint_current_data_florana_us[0x404];
                for (i = 0; i < 0x7ff; i++, src++) {
                    entry = *src;
                    if ((u8)entry != 0 && ((u8)entry == 1 || (progress_flags_us[(u8)entry + off] & 0x80))) {
                        (checkpoint_saved_data_florana_us + 0x404)[i] = entry;
                        if (i & 1) {
                            u8 *n = &moby_kill_counts_us[(i >> 1) + (level << 10)];
                            u8 v = *n;

                            if (((v >> 4) & 7) != 7) {
                                *n = v + 16;
                            }
                        } else {
                            u8 *n = &moby_kill_counts_us[(i >> 1) + (level << 10)];
                            u8 v = *n;

                            if ((v & 7) != 7) {
                                *n = v + 1;
                            }
                        }
                    }
                }
                moby_spent_by_uid_florana_us.active = 1;
                *(vu0_q *)&moby_spent_by_uid_florana_us.pos = *(vu0_q *)&pos;
                *(vu0_q *)&moby_spent_by_uid_florana_us.rot = *(vu0_q *)&m->rot;
                moby_spent_by_uid_florana_us.a = hero_us.ptr->a;
                moby_spent_by_uid_florana_us.b = hero_us.ptr->b;
                moby_spent_by_uid_florana_us.mode = hero_us.mode;
                moby_spent_by_uid_florana_us.ptr = hero_us.ptr;
                moby_spent_by_uid_florana_us.n = hero_us.n;
                moby_spent_by_uid_florana_us.c = sound_slots_base_us.n;
                moby_spent_by_uid_florana_us.d = sound_slots_base_us.a;
                moby_spent_by_uid_florana_us.e = sound_slots_base_us.b;
                moby_spent_by_uid_florana_us.f = sound_slots_base_us.c;
                moby_spent_by_uid_florana_us.o = sound_stream_state_us[0x24];
                moby_spent_by_uid_florana_us.p = current_chunk_florana_us[0];
                moby_spent_by_uid_florana_us.g = fog_red_florana_us;
                moby_spent_by_uid_florana_us.h = fog_green_florana_us;
                moby_spent_by_uid_florana_us.i = fog_blue_florana_us;
                moby_spent_by_uid_florana_us.j = fog_near_distance_florana_us;
                moby_spent_by_uid_florana_us.k = fog_far_distance_florana_us;
                moby_spent_by_uid_florana_us.l = fog_near_intensity_florana_us;
                moby_spent_by_uid_florana_us.m = fog_far_intensity_florana_us;
                func_00399C90(0, level_change_source_level_us);
            }
            checkpoint_current_florana_us.bits[m->index] = 0;
            moby_spent_by_uid_florana_us.bits[m->index] = 0;
            q = &moby_kill_counts_us[(m->index >> 1) + (level_current_us << 10)];
            {
                s32 c = *q;
                s32 v = c & 0xf8;

                if (m->index & 1) {
                    v = c & 0x8f;
                }
                *q = v;
            }
            if (p->message && checkpoint_message_moby_florana_us != m) {
                message_show(0x25a, 90, 0);
                checkpoint_message_moby_florana_us = m;
            }
            p->timer = 900;
        }
    } else {
inactive:
        if (p->state) {
            p->state = 2;
        }
    }
    if (!m->state && (progress_flags_us[m->area + (level_current_us << 4)] & 0x80)) {
        m->state = 1;
    }
}
/* localdecomp:end func_L02_002FED60 */
