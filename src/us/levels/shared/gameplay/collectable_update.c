#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_08.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/hero.h"
#include "structs/moby.h"

#include "vu0.h"
#include "structs/gameplay_types.h"
#include "structs/globals_gameplay.h"

/* localdecomp:start func_L08_00308908 */
#include "vu0.h"
typedef vu0_v4 V_00308C30;
__asm__(".extern D_L08_001DC4F4_00308908, 4");
__asm__(".extern D_L08_001DC4F8_00308908, 4");
__asm__(".extern D_L08_001DC4FC_00308908, 4");
__asm__(".extern D_L08_001DC500, 4");
__asm__(".extern D_L08_001DC504, 4");
__asm__(".extern D_L08_001DC508, 4");
extern f32 D_L08_001DC4F4_00308908, D_L08_001DC4F8_00308908, D_L08_001DC4FC_00308908, sewer_crystal_scale_ease_us, sewer_crystal_start_scale_us, sewer_crystal_shrink_rate_us;
extern u8 D_L08_001DF080_00308908[] __attribute__((section(".sdata")));
typedef struct {
    /* 0x000 */ u8 unk_00[0x464];
    /* 0x464 */ u8 a[1];
} CheckpointTakenMobys;
extern CheckpointTakenMobys D_L08_00234610_00308908, D_L08_00235280_00308908;
extern struct Hero hero_us;
extern struct PlayerBolts player_bolts_us;
__asm__(".extern D_001A4BE0, 16");
__asm__(".extern D_00142660, 16");
extern u8 hero_position_us[], hero_beam_target_block_us[], progress_flags_us[], moby_kill_counts_us[];
extern s32 D_001D545C_sda_00308908, level_current_us;
__asm__(".extern D_001D545C, 16");
__asm__(".extern D_001D545C_sda_00308908, 4");
extern void moby_set_state(void *, s32, s32);
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern f32 vec_distance_xy_us(void *, void *);
extern f32 vec_length_xy_us(void *);
extern void clamp_vector_length(void *, void *, f32);
extern void moby_play_sound_us(s32, s32, void *);
extern void message_show(s32, s32, s32);
extern void moby_remove_us(void *);

typedef struct {
    /* 0x00 */ u8 pad_00[0xB2];
    /* 0xB2 */ s16 unk_B2;
} CollectableUpdateObj2;


/* Update of a collectable: waits until the hero comes near, then flies to the hero, shrinking. On
   arrival it plays a sound, adds to a counter, shows message 0xD99, records its source moby as
   collected and removes itself. */
void collectable_update_us(struct Moby *m) {
    struct CollectableVars *p = m->pvar;
    ++m->state_time;
    switch (m->state) {
    case 0:
        moby_set_state(m,1,-1);
        if (m->cur_seq) moby_anim_blend_us(m,0,0,0);
        break;
    case 1:
        if (vec_distance_xy_us(&m->position,hero_position_us) < D_L08_001DC4F4_00308908) {
            p->scale = sewer_crystal_start_scale_us;
            m->anim_speed = sewer_crystal_start_scale_us + sewer_crystal_start_scale_us;
            moby_set_state(m,2,-1);
        }
        if (m->in_view) collectable_sparkle_us(m);
        break;
    case 2: {
        V_00308C30 d;
        f32 len, speed, threshold=0.12f;
        p->scale += (1.0f-p->scale)*sewer_crystal_scale_ease_us;
        m->anim_speed=p->scale*2.0f;
        vec_sub_ba(&d, hero_beam_target_block_us, &m->position);
        d.z+=0.6f;
        len=vec_length_xy_us(&d);
        if (m->state_time<180) {
            if (((HeroBeamTargetBlockData *)hero_beam_target_block_us)->unk_24F4!=49) speed=D_L08_001DC4F8_00308908*0.016666668f*p->scale;
            else { speed=D_L08_001DC4FC_00308908*0.016666668f*p->scale; threshold=0.8f; }
        } else speed=p->scale+p->scale;
        clamp_vector_length(&d,&d,speed);
        vec_add_ab(&m->position, &m->position, &d);
        if (m->scale>0.1f || len<threshold || len<speed) {
            m->scale-=sewer_crystal_shrink_rate_us*m->pclass->scale;
        }
        if ((len<speed && m->scale<m->pclass->scale*0.01f) || hero_us.state_type==20 || hero_us.state_type==25 || hero_us.state==57 || hero_us.state==116) {
            struct Moby *obj; u8 *obj2;
            moby_play_sound_us(1,0,m);
            ++player_bolts_us.crystals;
            message_show(0xD99,-1,0);
            obj=p->source;
            if (obj) {
                u16 idx;
                u8 *q;
                D_L08_00234610_00308908.a[*(s16 *)&obj->uid]=obj->mission+2;
                obj2=p->source;
                if (obj2[0xB0]==255 || (!(D_L08_001DF080_00308908[obj2[0xB0]]&0x80) && (progress_flags_us[obj2[0xB0]+level_current_us*16]&0x80))) {
                    D_L08_00235280_00308908.a[((CollectableUpdateObj2 *)obj2)->unk_B2]=obj2[0xB0]+2;
                }
                idx=((CollectableVarsSource *)p->source)->unk_B2;
                if (idx&1) {
                    q=&moby_kill_counts_us[((s16)idx>>1)+D_001D545C_sda_00308908*1024];
                    if (((*q>>4)&7)!=7) *q+=16;
                } else {
                    q=&moby_kill_counts_us[((s16)idx>>1)+D_001D545C_sda_00308908*1024];
                    if ((*q&7)!=7) ++*q;
                }
            }
            moby_remove_us(m);
        } else collectable_sparkle_us(m);
        break;
    }
    }
}
/* localdecomp:end func_L08_00308908 */
