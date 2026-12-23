#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_02.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/gameplay/titanium_bolt_update.h"

typedef int u128_t __attribute__((mode(TI)));
typedef struct { u8 pad[0x24]; s32 i24; u8 pad28[0x6C - 0x28]; s32 i6C; u8 pad70[6]; s16 h76; u8 pad78[0x94 - 0x78]; s32 i94; s16 h98; u8 pad9A[4]; s16 h9E; } G_00325BA0;

/* localdecomp:start func_L02_00325BA0 */
#include "vu0.h"

extern u8 hero[];
extern u8 mirror_mode_enabled;
extern s32 titanium_bolt_sequence_active;
extern G_00325BA0 sound_stream_state;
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
/* Starts the collection sequence of what is probably a Titanium Bolt: fades to black, moves the
   hero to a spot 2.5 units from the bolt facing it, sets up the scripted camera, puts the bolt
   on the hero and enters state 2. */
void titanium_bolt_collect_start(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    f32 hero_spot[4];
    f32 hero_angles[4];
    f32 camera_pos[4];
    f32 camera_angles[4];
    u8 *ratchet;
    hero_spot[0] = fast_cos(*(f32 *)(pvars + 0x1C)) * 2.5f;
    hero_spot[1] = fast_sin(*(f32 *)(pvars + 0x1C)) * 2.5f;
    hero_spot[2] = 0.0f;
    vec_add_ab(hero_spot, hero_spot, pvars + 0x10);
    qzero(hero_angles);
    hero_angles[2] = angle_add(*(f32 *)(pvars + 0x1C), 3.1415927f);
    fade_to_black(8);
    ratchet = hero;
    if (ratchet[0x25E4] == 3) {
        hero_body_restore(0);
    }
    hero_teleport(hero_spot, hero_angles, 0x74, 0);
    moby_play_sound(0, 0, moby);
    camera_pos[0] = fast_cos(*(f32 *)(pvars + 0x1C)) * 1.25f;
    camera_pos[1] = fast_sin(*(f32 *)(pvars + 0x1C)) * 1.25f;
    camera_pos[2] = 0.0f;
    camera_pos[0] = camera_pos[0] + fast_cos(angle_add(*(f32 *)(pvars + 0x1C), 1.5707964f)) * 4.0f;
    camera_pos[1] = camera_pos[1] + fast_sin(angle_add(*(f32 *)(pvars + 0x1C), 1.5707964f)) * 4.0f;
    vec_add_ab(camera_pos, camera_pos, pvars + 0x10);
    camera_pos[2] = camera_pos[2] + 1.0f;
    qzero(camera_angles);
    camera_angles[2] = angle_sub(*(f32 *)(pvars + 0x1C), 1.5707964f);
    camera_scripted_set(0, camera_pos, camera_angles, 1, 0, 0);
    camera_scripted_set_position(0, camera_pos);
    camera_scripted_set_angles(0, camera_angles);
    *(u128_t *)(moby + 0x10) = *(u128_t *)(ratchet + 0x80);
    *(u128_t *)(moby + 0xF0) = *(u128_t *)(ratchet + 0x90);
    if (moby[0x43] != 1) {
        moby_anim_blend(moby, 1, 0, 0);
    }
    hero_anim_set(0x66, 0, 0.0f);
    if (mirror_mode_enabled != 0) {
        *(u16 *)(moby + 0x34) |= 0x8000;
    }
    ratchet[0x25F0] = 1;
    titanium_bolt_sequence_active = 1;
    moby[0x20] = 2;
    *(s32 *)(pvars + 0x6C) = 0x32;
    if (sound_stream_state.i6C == 0) {
        if (sound_stream_state.i24 == -1 && sound_stream_state.i94 == 0) {
            stream_voice_request(0xEB8, 0);
        }
    }
    if (sound_stream_state.h76 == 0 && sound_stream_state.h9E == 3 && sound_stream_state.h98 < 0x1B58) {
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
typedef struct TitaniumBoltVars {
 s32 index; u8 pad4[8]; s16 hC; u8 padE[2];
 f32 pos[4]; u8 pad20[0x40]; f32 spin_z,spin_y,spin_x; s32 timer;
 u8 pad70[8]; s32 i78;
} TitaniumBoltVars;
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
    TitaniumBoltVars *pvars = m->pvar;
    u8 *ratchet,*hero_data,*hero_pos,*hero_base;
    s32 i;
    f32 distance;
    switch (((u8 *)m)[0x20]) {
    case 0:
        if (pvars->index == -1 || D_001BBB18[pvars->index + D_001D545C_sda*8]) {
            moby_remove(p);
            break;
        }
        *(u128_t *)(pvars->pos) = *(u128_t *)(p+0x10);
        pvars->pos[3] = m->rotation.z;
        m->rotation.x = rand_angle();
        m->rotation.y = rand_angle();
        m->rotation.z = rand_angle();
        m->rotation.w = rand_angle();
        pvars->spin_x=D_L02_001DC8FC_00325E90*0.017453292f*0.020000001f;
        pvars->spin_y=D_L02_001DC900_00325E90*0.017453292f*0.020000001f;
        pvars->spin_z=D_L02_001DC904_00325E90*0.017453292f*0.020000001f;
        if (m->draw_dist < 0x40) m->draw_dist = 0x40;
        ((u8 *)m)[0x20] = 1;
        titanium_bolt_glow_init(p);
        break;
    case 1:
        m->scale = *(f32 *)(*(u8 **)(p+0x24)+0x24)*titanium_bolt_scale;
        m->position.z = pvars->pos[2] + titanium_bolt_hover_height + titanium_bolt_bob_amplitude * fast_sin(m->rotation.w);
        m->rotation.x = angle_add(m->rotation.x,D_L02_001DC8FC_00325E90*0.017453292f*0.020000001f);
        m->rotation.y = angle_add(m->rotation.y,D_L02_001DC900_00325E90*0.017453292f*0.020000001f);
        m->rotation.z = angle_add(m->rotation.z,D_L02_001DC904_00325E90*0.017453292f*0.020000001f);
        m->rotation.w = angle_add(m->rotation.w,titanium_bolt_bob_speed*0.017453292f*0.020000001f);
        titanium_bolt_glow_draw(p);
        titanium_bolt_spawn_sparkles(p);
        hero_pos = hero+0x80;
        distance=vec_distance_xy(p+0x10,hero_pos);
        if (distance < 3.0f && (hero_base=hero_pos-0x80, fabs_asm(m->position.z-*(f32 *)(hero_base+0x88)) < 2.0f) && *(s32 *)(hero_base+0x2850) && (hero_base[0x25E4] == 3 || hero_base[0x25E4] == 0)) {
            if (pvars->hC == 0 && *(s32 *)(hero_base+0x25C4) != 0x31) goto blocked;
                D_L02_001DE5B8=0x96;
                message_show(0xC93,-1,0);
                if (!D_001A8EB0[0]) {
                    if ((u32)((u16)sound_stream_state.h76-6)>=2) sound_stream_state.h76=5;
                    if ((u32)((u16)sound_stream_state.h9E-6)>=2) sound_stream_state.h9E=5;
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
            if (pvars->i78) {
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
        if (sound_stream_state.h76 == 0 && sound_stream_state.h9E == 3 && sound_stream_state.h98 < 0x1B58) stream_voice_play_preloaded();
        ratchet=hero;
        D_L02_001DE6B8=1;
        *(s16 *)(ratchet+0x1DC)=3;
        titanium_bolt_camera_update(p);
        *(u128_t *)(p+0x10)=*(u128_t *)(ratchet+0x80);
        *(u128_t *)(p+0xF0)=*(u128_t *)(ratchet+0x90);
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
        hero_data=hero;
        if (*(s32 *)(hero_data+0xC08)&2) hero_anim_set(0,0,25.0f);
        if (m->prev_seq==0 && timer_tick(&pvars->timer)) {
            D_L02_001DE5B8=0x96;
            message_show(0xC93,-1,0);
            if (!D_001A8EB0[0]) help_show(0x1911,0x162);
            D_001BBB18[pvars->index+D_001D545C_sda*8]=1;
            titanium_bolt_count_pickup();
            titanium_bolt_sequence_active=0;
            hero_teleport(hero_data+0x80,hero_data+0x90,0,0);
            camera_end_current(0,0);
            autosave_request(0,-1);
            moby_remove(p);
        }
        break;
    }
}
/* localdecomp:end func_L02_00325E90 */
