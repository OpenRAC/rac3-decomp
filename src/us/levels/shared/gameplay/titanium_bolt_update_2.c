#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_02.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/hero.h"
#include "structs/shared_gameplay_records.h"

#include "vu0.h"
#include "structs/gameplay_types.h"
#include "structs/stream.h"
extern struct Hero hero_us;
extern s32 titanium_bolt_sequence_active_us;
extern StreamState sound_stream_state_us;
extern f32 fast_sin_us(f32);
extern f32 angle_add_us(f32, f32);
extern void hero_teleport(void *, void *, s32, s32);
extern void moby_play_sound_us(s32, s32, void *);
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern void hero_anim_set(s32, s32, f32);
extern void stream_voice_play_preloaded_us(void);

/* localdecomp:start func_L02_00325618 */
#include "vu0.h"
#include "structs/moby.h"
extern s32 D_001D545C_sda_00325618;
extern u8 rt_client_static_data_us[];
extern f32 D_L02_001DC930_00325618, D_L02_001DC934_00325618, D_L02_001DC938_00325618;
extern f32 D_L02_001DC93C_00325618, D_L02_001DC940_00325618, D_L02_001DC944_00325618, D_L02_001DC948_00325618;
extern s32 D_L02_001DE638, D_L02_001DE738;
extern u16 D_001A8EB0[];
extern s16 hero_air_frames_us[];
__asm__(".extern D_L02_001DC930_00325618, 4");
__asm__(".extern D_L02_001DC934_00325618, 4");
__asm__(".extern D_L02_001DC938_00325618, 4");
__asm__(".extern D_L02_001DC93C_00325618, 4");
__asm__(".extern D_L02_001DC940_00325618, 4");
__asm__(".extern D_L02_001DC944_00325618, 4");
__asm__(".extern D_L02_001DC948_00325618, 4");
typedef struct TitaniumBoltVarsLocal {
    /* 0x00 */ s32 index;
    /* 0x04 */ u8 pad4[8];
    /* 0x0C */ s16 unk_0C;
    /* 0x0E */ u8 padE[2];
    /* 0x10 */ f32 pos[4];
    /* 0x20 */ u8 pad20[0x40];
    /* 0x60 */ f32 unk_60;
    /* 0x64 */ f32 unk_64;
    /* 0x68 */ f32 unk_68;
    /* 0x6C */ s32 timer;
    /* 0x70 */ u8 pad70[8];
    /* 0x78 */ s32 unk_78;
} TitaniumBoltVars;

typedef struct {
    /* 0x00 */ u8 pad_00[0x24];
    /* 0x24 */ f32 unk_24;
} TitaniumBoltRecordUnk24;

/* Update function of what is probably a Titanium Bolt. It removes itself if already collected,
   otherwise spins and bobs until the hero touches it, then plays the collection sequence (or
   records the pickup at once) and disappears. */
void titanium_bolt_update_us(struct TitaniumBoltRecord *p)
{
    extern void titanium_bolt_collect_start_us(struct TitaniumBoltRecord *);
    extern f32 rand_angle_us(void);
    extern void titanium_bolt_glow_init_us(struct TitaniumBoltRecord *);
    extern void titanium_bolt_glow_draw_us(struct TitaniumBoltRecord *);
    extern void titanium_bolt_spawn_sparkles_us(struct TitaniumBoltRecord *);
    extern f32 vec_distance_xy_us(void *, void *);
    extern void message_show(s32,s32,s32);
    extern void stream_update_us(void);
    extern void help_show(s32,s32);
    extern void titanium_bolt_count_pickup(void);
    extern void autosave_request_us(s32,s32);
    extern void moby_remove_us(void *);
    extern void moby_set_state(void *,s32,s32);
    extern void titanium_bolt_camera_update(void *);
    extern void titanium_bolt_animate_us(void *);
    extern s32 rand_below_us(s32);
    extern s32 timer_tick_us(void *);
    extern void camera_end_current(s32,s32);
    struct Moby *m=(struct Moby *)p;
    struct TitaniumBoltVars *q = m->pvar;
    struct Hero *h;
    struct Hero *tail;
    u8 *hero_pos;
    struct TitaniumBoltHeroBase *hero_base;
    s32 i;
    f32 distance;
    switch (m->state) {
    case 0:
        if (q->index == -1 || rt_client_static_data_us[q->index + D_001D545C_sda_00325618*8]) {
            moby_remove_us(p);
            break;
        }
        q->pos = p->pos;
        q->pos.w = m->rotation.z;
        m->rotation.x = rand_angle_us();
        m->rotation.y = rand_angle_us();
        m->rotation.z = rand_angle_us();
        m->rotation.w = rand_angle_us();
        q->spin_x=D_L02_001DC93C_00325618*DEG_TO_RAD(1.0f)*NTSC_FRAME_TIME;
        q->spin_y=D_L02_001DC940_00325618*DEG_TO_RAD(1.0f)*NTSC_FRAME_TIME;
        q->spin_z=D_L02_001DC944_00325618*DEG_TO_RAD(1.0f)*NTSC_FRAME_TIME;
        if (m->draw_dist < 0x40) m->draw_dist = 0x40;
        m->state = 1;
        titanium_bolt_glow_init_us(p);
        break;
    case 1:
        m->scale = ((TitaniumBoltRecordUnk24 *)p->unk_24)->unk_24*D_L02_001DC930_00325618;
        m->position.z = q->pos.z + D_L02_001DC934_00325618 + D_L02_001DC938_00325618 * fast_sin_us(m->rotation.w);
        m->rotation.x = angle_add_us(m->rotation.x,D_L02_001DC93C_00325618*DEG_TO_RAD(1.0f)*NTSC_FRAME_TIME);
        m->rotation.y = angle_add_us(m->rotation.y,D_L02_001DC940_00325618*DEG_TO_RAD(1.0f)*NTSC_FRAME_TIME);
        m->rotation.z = angle_add_us(m->rotation.z,D_L02_001DC944_00325618*DEG_TO_RAD(1.0f)*NTSC_FRAME_TIME);
        m->rotation.w = angle_add_us(m->rotation.w,D_L02_001DC948_00325618*DEG_TO_RAD(1.0f)*NTSC_FRAME_TIME);
        titanium_bolt_glow_draw_us(p);
        titanium_bolt_spawn_sparkles_us(p);
        hero_pos = &hero_us.pos;
        distance=vec_distance_xy_us(&p->pos,hero_pos);
        if (distance < 3.0f && (hero_base=hero_pos-0x80, fabs_asm(m->position.z-hero_base->unk_88) < 2.0f) && hero_base->unk_2850 && (hero_base->unk_25E4 == 3 || hero_base->unk_25E4 == 0)) {
            if (q->unk_0C == 0 && hero_base->unk_25C4 != 0x31) goto blocked;
                D_L02_001DE638=0xB4;
                message_show(0xC93,-1,0);
                if (!D_001A8EB0[0]) {
                    if ((u32)((u16)sound_stream_state_us.channels[1].state-6)>=2) sound_stream_state_us.channels[1].state=5;
                    if ((u32)((u16)sound_stream_state_us.channels[2].state-6)>=2) sound_stream_state_us.channels[2].state=5;
                    stream_update_us();
                    help_show(0x1911,0x162);
                }
                rt_client_static_data_us[q->index+D_001D545C_sda_00325618*8]=1;
                titanium_bolt_count_pickup();
                autosave_request_us(0,-1);
                moby_play_sound_us(1,0,p);
                moby_remove_us(p);
            break;
blocked:
            if (q->unk_78) {
                m->mode_flags |= 0x41;
                moby_set_state(p,3,-1);
            } else titanium_bolt_collect_start_us(p);
        }
        break;
    case 3:
        if (!hero_air_frames_us[0]) titanium_bolt_collect_start_us(p);
        break;
    case 2:
        if (sound_stream_state_us.channels[1].state == 0 && sound_stream_state_us.channels[2].state == 3 && sound_stream_state_us.channels[2].track < 0x1B58) stream_voice_play_preloaded_us();
        h=&hero_us;
        D_L02_001DE738=1;
        h->invulnerable_frames=3;
        titanium_bolt_camera_update(p);
        p->pos=h->pos;
        p->rot=h->rot;
        if (m->prev_seq==1) {
            titanium_bolt_animate_us(p);
            if (!rand_below_us(10)) titanium_bolt_spawn_sparkles_us(p);
            if (m->anim_flags&2) {
                if (m->cur_seq) moby_anim_blend_us(p,0,0,0);
                p->unk_31=0;
                m->mode_flags|=1;
                for(i=3;i>=0;i--) titanium_bolt_spawn_sparkles_us(p);
            }
        }
        tail=&hero_us;
        if (tail->anim_flags&2) hero_anim_set(0,0,30.0f);
        if (m->prev_seq==0 && timer_tick_us(&q->timer)) {
            D_L02_001DE638=0xB4;
            message_show(0xC93,-1,0);
            if (!D_001A8EB0[0]) help_show(0x1911,0x162);
            rt_client_static_data_us[q->index+D_001D545C_sda_00325618*8]=1;
            titanium_bolt_count_pickup();
            titanium_bolt_sequence_active_us=0;
            hero_teleport(&tail->pos,&tail->rot,0,0);
            camera_end_current(0,0);
            autosave_request_us(0,-1);
            moby_remove_us(p);
        }
        break;
    }
}
/* localdecomp:end func_L02_00325618 */
