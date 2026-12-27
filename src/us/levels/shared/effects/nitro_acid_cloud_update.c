#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "common.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
extern vu0_q coll_hit_point_us_l01;
extern s32 hero_ground_carry_check(void);
extern void vec_copy_unless_flag(void *, void *);
extern void damage_queue(void *, void *);
extern void gravity_up(void *, void *);
extern u8 ball_touched_mobys_us[];
#include "vu0.h"
#include "vu0.h"
#include "structs/moby.h"
#include "structs/shared_effects_records.h"
#include "structs/weapon.h"
#include "structs/effects_types.h"
#include "structs/globals_gameplay.h"
extern f32 acid_cloud_radius_us;

/* localdecomp:start func_L01_0039A1D8 */
#include "vu0.h"
extern s32 D_L01_001DE130;
__asm__(".extern D_L01_001DE130, 4");
extern struct Hero hero_us;
extern struct ItemWeaponRows item_weapon_rows_us;
extern struct WeaponRow weapon_table_l01_us;
extern AcidArcOwnerView D_L01_002A1EF0;

typedef struct {
    /* 0x00 */ u8 pad_00[0x24];
    /* 0x24 */ u8 *unk_24;
    /* 0x28 */ u8 pad_28[0xC];
    /* 0x34 */ u16 unk_34;
} NitroAcidCloudUpdateObjects;

typedef struct {
    /* 0x00 */ u8 pad_00[0xC];
    /* 0x0C */ f32 unk_0C;
} NitroAcidCloudUpdateHit;


/* Update of a Nitro Launcher acid cloud. While its timer runs, from upgrade level 2 it arcs to
   and damages nearby enemies, throws an arc to a random point on its radius, and moves the arcs;
   when the timer ends it frees the arc slots and removes itself. */
void nitro_acid_cloud_update_us(struct Moby *self)
{
    extern s32 hero_ground_carry_check(void);
    extern void vec_copy_unless_flag(void *,void *);
    extern s32 timer_tick_us(s32 *);
    extern s32 ball_damage_us(void *,s32,void *,s32,f32);
    extern u8 *moby_damage_record_us(void *);
    extern void gravity_up(void *,void *);
    extern void vec_set_length_us(Vec4 *,Vec4 *,f32);
    extern void nitro_acid_arc_add_us(u8 *,void *,s32);
    extern void damage_info_fill(void *,void *,s32,f32,void *);
    extern void damage_queue(void *,void *);
    extern f32 rand_angle_us(void);
    extern void dir_from_angles_us(void *,f32,f32,f32);
    extern s32 coll_line_us(Vec4 *,s32 *,s32,s32,s32);
    extern void nitro_acid_arcs_update(u8 *);
    extern void nitro_acid_cloud_draw_callback(u8 *);
    extern void draw_callback_add(void (*)(u8 *),u8 *);
    extern void moby_remove_us(void *);
    struct { vu0_q pos,offset,delta; AcidDamageRecord hit; } work;
    u8 *state=self->pvar;
    s32 count;
    u8 **objects;
    f32 x,y;
    s32 active;
    s32 n;
    if(hero_ground_carry_check()) vec_copy_unless_flag((u8 *)self+0x10,(u8 *)self+0x10);
    active=timer_tick_us((s32 *)state);
    n=D_L01_001DE130;
    if (!active) {
        count=ball_damage_us((u8 *)self+0x10,1,self,0,acid_cloud_radius_us);
        if(count && (&weapon_table_l01_us)[item_weapon_rows_us.weapon_table_index].level>=2) {
            if(count>0) {
            s32 remaining=count;
            objects=(u8 **)ball_touched_mobys_us;
            do {
                struct Moby *other=moby_damage_record_us(*objects);
                if(other && (((NitroAcidCloudUpdateObjects *)(*objects))->unk_34&0x4000) && *objects!=(u8 *)hero_us.body_moby
                   && *objects && ((NitroAcidCloudUpdateObjects *)(*objects))->unk_24 && (((NitroAcidCloudUpdateObjects *)(*objects))->unk_24)[0x46]==5) {
                    gravity_up((u8 *)self+0x10,&work.offset);
                    vec_set_length_us((Vec4 *)&work.offset,(Vec4 *)&work.offset,other->position.x);
                    vec_add_ba(&work.pos,*objects+0x10,&work.offset);
                    nitro_acid_arc_add_us((u8 *)self,&work.pos,5);
                    vec_sub_ba(&work.delta,*objects+0x10,(u8 *)self+0x10);
                    vec_set_length_us((Vec4 *)&work.delta,(Vec4 *)&work.delta,1.5f);
                    vec_set_length_us((Vec4 *)((u8 *)&work.hit),(Vec4 *)((u8 *)&work.hit),2.0f);
                    { struct WeaponRow *w=&(&weapon_table_l01_us)[item_weapon_rows_us.weapon_table_index]; damage_info_fill(((u8 *)&work.hit),self,0x110000,w->damage*0.001f,&work.delta); }
                    *(vu0_q *)((u8 *)&work.hit)=work.delta;
                    *(s32 *)&(&work.hit)->rest[16]=1;
                    ((NitroAcidCloudUpdateHit *)(&work.hit))->unk_0C=5627.9248046875f;
                    ((u8 *)&work.hit)[0x18]=5;
                    ((u8 *)&work.hit)[0x19]=3;
                    *(u16 *)&(&work.hit)->rest[10]=((struct NitroAcidCloudObjects *)*objects)->unk_AA;
                    damage_queue(*objects,((u8 *)&work.hit));
                }
            } while(--remaining,objects++,remaining!=0);
            }
        }
        x=rand_angle_us();
        y=rand_angle_us();
        dir_from_angles_us(&work.pos,acid_cloud_radius_us,x,y);
        vec_add_ab(&work.pos,&work.pos,(u8 *)self+0x10);
        if(coll_line_us((Vec4 *)((u8 *)self+0x10),(s32 *)&work.pos,0,(s32)self,0)) work.pos=coll_hit_point_us_l01;
        nitro_acid_arc_add_us((u8 *)self,&work.pos,5);
        nitro_acid_arcs_update((u8 *)self);
        draw_callback_add(nitro_acid_cloud_draw_callback,self);
    } else {

        s32 i;
        for(i=0;i<n;i++) (&D_L01_002A1EF0)[i].owner=0;
        moby_remove_us(self);
    }
}
/* localdecomp:end func_L01_0039A1D8 */
