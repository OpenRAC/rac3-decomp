#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_02.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/gameplay/titanium_bolt_update.h"
#include "pvars/shared_gameplay.h"
#include "structs/hero.h"
#include "structs/shared_gameplay_records.h"
#include "structs/gameplay_types.h"
#include "structs/stream.h"


/* localdecomp:start func_L02_00325BA0 */
#include "vu0.h"

extern struct Hero hero;
extern u8 mirror_mode_enabled;
extern s32 titanium_bolt_sequence_active;
extern StreamState sound_stream_state;
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern f32 angle_add(f32, f32);
extern f32 angle_sub(f32, f32);
extern void fade_to_black(s32);
extern void hero_body_restore(s32);
extern void hero_teleport(void *, void *, s32, s32);
extern void moby_play_sound(s32, s32, void *);
extern void camera_scripted_set(s32, void *, void *, s32, s32, s32);
extern void camera_scripted_set_position(s32, void *);
extern void camera_scripted_set_angles(s32, void *);
extern void moby_anim_blend(void *, s32, s32, s32);
extern void hero_anim_set(s32, s32, f32);
extern void stream_voice_request(s32, s32);
extern void stream_voice_play_preloaded(void);

typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ vu0_q position;
    /* 0x20 */ u8 pad_20[0x14];
    /* 0x34 */ u16 mode_flags;
    /* 0x36 */ u8 pad_36[0x32];
    /* 0x68 */ u8 *pvars;
    /* 0x6C */ u8 pad_6C[0x84];
    /* 0xF0 */ vu0_q rotation;
} TitaniumBoltUpdateMoby;

/* Starts the collection sequence of what is probably a Titanium Bolt: fades to black, moves the
   hero to a spot 2.5 units from the bolt facing it, sets up the scripted camera, puts the bolt
   on the hero and enters state 2. */
void titanium_bolt_collect_start(u8 *moby) {
    struct TitaniumBoltVars *pvars = ((TitaniumBoltUpdateMoby *)moby)->pvars;
    f32 hero_spot[4];
    f32 hero_angles[4];
    f32 camera_pos[4];
    f32 camera_angles[4];
    struct Hero *ratchet;
    hero_spot[0] = fast_cos(pvars->pos.w) * 2.5f;
    hero_spot[1] = fast_sin(pvars->pos.w) * 2.5f;
    hero_spot[2] = 0.0f;
    vec_add_ab(hero_spot, hero_spot, &pvars->pos);
    qzero(hero_angles);
    hero_angles[2] = angle_add(pvars->pos.w, 3.1415927f);
    fade_to_black(8);
    ratchet = &hero;
    if (ratchet->body_kind == 3) {
        hero_body_restore(0);
    }
    hero_teleport(hero_spot, hero_angles, 0x74, 0);
    moby_play_sound(0, 0, moby);
    camera_pos[0] = fast_cos(pvars->pos.w) * 1.25f;
    camera_pos[1] = fast_sin(pvars->pos.w) * 1.25f;
    camera_pos[2] = 0.0f;
    camera_pos[0] = camera_pos[0] + fast_cos(angle_add(pvars->pos.w, 1.5707964f)) * 4.0f;
    camera_pos[1] = camera_pos[1] + fast_sin(angle_add(pvars->pos.w, 1.5707964f)) * 4.0f;
    vec_add_ab(camera_pos, camera_pos, &pvars->pos);
    camera_pos[2] = camera_pos[2] + 1.0f;
    qzero(camera_angles);
    camera_angles[2] = angle_sub(pvars->pos.w, 1.5707964f);
    camera_scripted_set(0, camera_pos, camera_angles, 1, 0, 0);
    camera_scripted_set_position(0, camera_pos);
    camera_scripted_set_angles(0, camera_angles);
    ((TitaniumBoltUpdateMoby *)moby)->position = *(vu0_q *)&ratchet->pos;
    ((TitaniumBoltUpdateMoby *)moby)->rotation = *(vu0_q *)&ratchet->rot;
    if (moby[0x43] != 1) {
        moby_anim_blend(moby, 1, 0, 0);
    }
    hero_anim_set(0x66, 0, 0.0f);
    if (mirror_mode_enabled != 0) {
        ((TitaniumBoltUpdateMoby *)moby)->mode_flags |= 0x8000;
    }
    ratchet->no_hold = 1;
    titanium_bolt_sequence_active = 1;
    moby[0x20] = 2;
    pvars->timer = 0x32;
    if (sound_stream_state.channels[1].handle == 0) {
        if (sound_stream_state.voice_request == -1 && sound_stream_state.channels[2].handle == 0) {
            stream_voice_request(0xEB8, 0);
        }
    }
    if (sound_stream_state.channels[1].state == 0 && sound_stream_state.channels[2].state == 3 && sound_stream_state.channels[2].track < 0x1B58) {
        stream_voice_play_preloaded();
    }
}
/* localdecomp:end func_L02_00325BA0 */

/* localdecomp:start func_L02_00325E90 */
#include "vu0.h"
#include "structs/moby.h"
extern s32 D_001D545C_sda;
extern u8 D_001BBB18[];
extern f32 titanium_bolt_scale, titanium_bolt_hover_height, titanium_bolt_bob_amplitude;
extern f32 D_L02_001DC8FC_00325E90, D_L02_001DC900_00325E90, D_L02_001DC904_00325E90, titanium_bolt_bob_speed;
extern s32 D_L02_001DE5B8, D_L02_001DE6B8;
extern u16 D_001A8EB0[];
extern s16 hero_air_frames[];
__asm__(".extern D_L02_001DC8F0_00325E90, 4");
__asm__(".extern D_L02_001DC8F4_00325E90, 4");
__asm__(".extern D_L02_001DC8F8_00325E90, 4");
__asm__(".extern D_L02_001DC8FC_00325E90, 4");
__asm__(".extern D_L02_001DC900_00325E90, 4");
__asm__(".extern D_L02_001DC904_00325E90, 4");
__asm__(".extern D_L02_001DC908_00325E90, 4");
typedef struct TitaniumBoltVarsLocal {
    /* 0x00 */ s32 index;
    /* 0x04 */ u8 pad4[8];
    /* 0x0C */ s16 unk_0C;
    /* 0x0E */ u8 padE[2];
    /* 0x10 */ f32 pos[4];
    /* 0x20 */ u8 pad20[0x40];
    /* 0x60 */ f32 spin_z;
    /* 0x64 */ f32 spin_y;
    /* 0x68 */ f32 spin_x;
    /* 0x6C */ s32 timer;
    /* 0x70 */ u8 pad70[8];
    /* 0x78 */ s32 unk_78;
} TitaniumBoltVars;

typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ vu0_q unk_10;
    /* 0x20 */ u8 pad_20[0xD0];
    /* 0xF0 */ vu0_q unk_F0;
} TitaniumBoltUpdateData;

typedef struct {
    /* 0x00 */ u8 pad_00[0x24];
    /* 0x24 */ f32 unk_24;
} TitaniumBoltRecord2Unk24;


/* Update function of what is probably a Titanium Bolt. It removes itself if already collected,
   otherwise spins and bobs until the hero touches it, then plays the collection sequence (or
   records the pickup at once) and disappears. */
void titanium_bolt_update(u8 *p)
{
    extern void titanium_bolt_collect_start(u8 *);
    extern f32 rand_angle(void);
    extern void titanium_bolt_glow_init(u8 *);
    extern void titanium_bolt_glow_draw(u8 *);
    extern void titanium_bolt_spawn_sparkles(u8 *);
    extern f32 vec_distance_xy(void *, void *);
    extern void message_show(s32,s32,s32);
    extern void stream_update(void);
    extern void help_show(s32,s32);
    extern void titanium_bolt_count_pickup(void);
    extern void autosave_request(s32,s32);
    extern void moby_remove(void *);
    extern void moby_set_state(void *,s32,s32);
    extern void titanium_bolt_camera_update(void *);
    extern void titanium_bolt_animate(void *);
    extern s32 rand_below(s32);
    extern s32 timer_tick(void *);
    extern void camera_end_current(s32,s32);
    struct Moby *m=(struct Moby *)p;
    struct TitaniumBoltVars *pvars = m->pvar;
    struct Hero *ratchet;
    struct Hero *hero_data;
    u8 *hero_pos;
    struct TitaniumBoltHeroBase2 *hero_base;
    s32 i;
    f32 distance;
    switch (m->state) {
    case 0:
        if (pvars->index == -1 || D_001BBB18[pvars->index + D_001D545C_sda*8]) {
            moby_remove(p);
            break;
        }
        *(vu0_q *)&pvars->pos = ((TitaniumBoltUpdateData *)p)->unk_10;
        pvars->pos.w = m->rotation.z;
        m->rotation.x = rand_angle();
        m->rotation.y = rand_angle();
        m->rotation.z = rand_angle();
        m->rotation.w = rand_angle();
        pvars->spin_x=D_L02_001DC8FC_00325E90*0.017453292f*0.020000001f;
        pvars->spin_y=D_L02_001DC900_00325E90*0.017453292f*0.020000001f;
        pvars->spin_z=D_L02_001DC904_00325E90*0.017453292f*0.020000001f;
        if (m->draw_dist < 0x40) m->draw_dist = 0x40;
        m->state = 1;
        titanium_bolt_glow_init(p);
        break;
    case 1:
        m->scale = ((TitaniumBoltRecord2Unk24 *)((struct TitaniumBoltRecord2 *)p)->unk_24)->unk_24*titanium_bolt_scale;
        m->position.z = pvars->pos.z + titanium_bolt_hover_height + titanium_bolt_bob_amplitude * fast_sin(m->rotation.w);
        m->rotation.x = angle_add(m->rotation.x,D_L02_001DC8FC_00325E90*0.017453292f*0.020000001f);
        m->rotation.y = angle_add(m->rotation.y,D_L02_001DC900_00325E90*0.017453292f*0.020000001f);
        m->rotation.z = angle_add(m->rotation.z,D_L02_001DC904_00325E90*0.017453292f*0.020000001f);
        m->rotation.w = angle_add(m->rotation.w,titanium_bolt_bob_speed*0.017453292f*0.020000001f);
        titanium_bolt_glow_draw(p);
        titanium_bolt_spawn_sparkles(p);
        hero_pos = &hero.pos;
        distance=vec_distance_xy(p+0x10,hero_pos);
        if (distance < 3.0f && (hero_base=(struct TitaniumBoltHeroBase2 *)(hero_pos-0x80), fabs_asm(m->position.z-hero_base->unk_88) < 2.0f) && hero_base->unk_2850 && (hero_base->unk_25C8[28] == 3 || hero_base->unk_25C8[28] == 0)) {
            if (pvars->unk_0C == 0 && hero_base->unk_25C4 != 0x31) goto blocked;
                D_L02_001DE5B8=0x96;
                message_show(0xC93,-1,0);
                if (!D_001A8EB0[0]) {
                    if ((u32)((u16)sound_stream_state.channels[1].state-6)>=2) sound_stream_state.channels[1].state=5;
                    if ((u32)((u16)sound_stream_state.channels[2].state-6)>=2) sound_stream_state.channels[2].state=5;
                    stream_update();
                    help_show(0x1911,0x162);
                }
                D_001BBB18[pvars->index+D_001D545C_sda*8]=1;
                titanium_bolt_count_pickup();
                autosave_request(0,-1);
                moby_play_sound(1,0,p);
                moby_remove(p);
            break;
blocked:
            if (pvars->unk_78) {
                m->mode_flags |= 0x41;
                moby_set_state(p,3,-1);
            } else titanium_bolt_collect_start(p);
        }
        break;
    /* Waits until the hero is out of the air before starting the sequence. */
    case 3:
        if (!hero_air_frames[0]) titanium_bolt_collect_start(p);
        break;
    /* The collection sequence; the pickup is recorded when the timer runs out. */
    case 2:
        if (sound_stream_state.channels[1].state == 0 && sound_stream_state.channels[2].state == 3 && sound_stream_state.channels[2].track < 0x1B58) stream_voice_play_preloaded();
        ratchet=&hero;
        D_L02_001DE6B8=1;
        ratchet->invulnerable_frames=3;
        titanium_bolt_camera_update(p);
        ((TitaniumBoltUpdateData *)p)->unk_10=*(vu0_q *)&ratchet->pos;
        ((TitaniumBoltUpdateData *)p)->unk_F0=*(vu0_q *)&ratchet->rot;
        if (m->prev_seq==1) {
            titanium_bolt_animate(p);
            if (!rand_below(10)) titanium_bolt_spawn_sparkles(p);
            if (m->anim_flags&2) {
                if (m->cur_seq) moby_anim_blend(p,0,0,0);
                p[0x31]=0;
                m->mode_flags|=1;
                for(i=3;i>=0;i--) titanium_bolt_spawn_sparkles(p);
            }
        }
        hero_data=&hero;
        if (hero_data->anim_flags&2) hero_anim_set(0,0,25.0f);
        if (m->prev_seq==0 && timer_tick(&pvars->timer)) {
            D_L02_001DE5B8=0x96;
            message_show(0xC93,-1,0);
            if (!D_001A8EB0[0]) help_show(0x1911,0x162);
            D_001BBB18[pvars->index+D_001D545C_sda*8]=1;
            titanium_bolt_count_pickup();
            titanium_bolt_sequence_active=0;
            hero_teleport(&hero_data->pos,&hero_data->rot,0,0);
            camera_end_current(0,0);
            autosave_request(0,-1);
            moby_remove(p);
        }
        break;
    }
}
/* localdecomp:end func_L02_00325E90 */
