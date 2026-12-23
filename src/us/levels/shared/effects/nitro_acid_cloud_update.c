#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_0039B6B8 (src/levels/shared/L01_00396B78.c). */
#include "common.h"
#include "vu0.h"
typedef struct {
    f32 v[4];
} __attribute__((aligned(16))) Vec4;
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
extern u8 nitro_weapon_row_us[];
extern f32 acid_cloud_radius_us;

/* localdecomp:start func_L01_0039A1D8 */
typedef struct { f32 v[4]; } __attribute__((aligned(16))) Vec4_0039B6B8;
#include "vu0.h"
extern f32 acid_cloud_radius_us;
extern s32 D_L01_001DE130;
__asm__(".extern D_L01_001DE130, 4");
extern u8 nitro_weapon_row_us[];
typedef struct { u8 pad[0x25C0]; u8 *moby; } AcidHeroView;
extern AcidHeroView hero_us;
typedef struct { u8 pad[0x77]; u8 weapon; } AcidWeaponRowView;
extern AcidWeaponRowView item_weapon_rows_us;
typedef struct { vu0_q vec; u8 rest[0x20]; } AcidDamageRecord;
typedef struct { u8 pad[0x6C]; f32 damage; u8 tail[0x80]; } AcidWeaponStats;
extern AcidWeaponStats weapon_table_l01_us;
typedef struct { u8 pad[0x9C]; s32 owner; u8 tail[0x10]; } AcidArcOwnerView;
extern AcidArcOwnerView D_L01_002A1EF0;
extern u8 ball_touched_mobys_us[];
extern u8 acid_arcs_us[];
extern vu0_q coll_hit_point_us_l01;
void nitro_acid_cloud_update_us(u8 *self)
{
    extern s32 hero_ground_carry_check(void);
    extern void vec_copy_unless_flag(void *,void *);
    extern s32 func_00388398(s32 *);
    extern s32 func_003CF790(void *,s32,void *,s32,f32);
    extern u8 *func_0037E0B8(void *);
    extern void gravity_up(void *,void *);
    extern void func_00388830(Vec4_0039B6B8 *,Vec4_0039B6B8 *,f32);
    extern void nitro_acid_arc_add(u8 *,void *,s32);
    extern void damage_info_fill(void *,void *,s32,f32,void *);
    extern void damage_queue(void *,void *);
    extern f32 func_0037E2A8(void);
    extern void func_0037E4B8(void *,f32,f32,f32);
    extern s32 func_003CE740(Vec4 *,s32 *,s32,s32,s32);
    extern void nitro_acid_arcs_update(u8 *);
    extern void nitro_acid_cloud_draw_callback(u8 *);
    extern void draw_callback_add(void (*)(u8 *),u8 *);
    extern void func_003BD360(void *);
    struct { vu0_q pos,offset,delta; AcidDamageRecord hit; } work;
    u8 *state=*(u8 **)(self+0x68);
    s32 count;
    u8 **objects;
    f32 x,y;
    s32 active;
    s32 n;
    if(hero_ground_carry_check()) vec_copy_unless_flag(self+0x10,self+0x10);
    active=func_00388398((s32 *)state);
    n=D_L01_001DE130;
    if (!active) {
        count=func_003CF790(self+0x10,1,self,0,acid_cloud_radius_us);
        if(count && (&weapon_table_l01_us)[item_weapon_rows_us.weapon].pad[1]>=2) {
            if(count>0) {
            s32 remaining=count;
            objects=(u8 **)ball_touched_mobys_us;
            do {
                u8 *other=func_0037E0B8(*objects);
                if(other && (*(u16 *)(*objects+0x34)&0x4000) && *objects!=hero_us.moby
                   && *objects && *(u8 **)(*objects+0x24) && (*(u8 **)(*objects+0x24))[0x46]==5) {
                    gravity_up(self+0x10,&work.offset);
                    func_00388830((Vec4_0039B6B8 *)&work.offset,(Vec4_0039B6B8 *)&work.offset,*(f32 *)(other+0x10));
                    vec_add_ba(&work.pos,*objects+0x10,&work.offset);
                    nitro_acid_arc_add(self,&work.pos,5);
                    vec_sub_ba(&work.delta,*objects+0x10,self+0x10);
                    func_00388830((Vec4_0039B6B8 *)&work.delta,(Vec4_0039B6B8 *)&work.delta,1.5f);
                    func_00388830((Vec4_0039B6B8 *)((u8 *)&work.hit),(Vec4_0039B6B8 *)((u8 *)&work.hit),2.0f);
                    { AcidWeaponStats *w=&(&weapon_table_l01_us)[item_weapon_rows_us.weapon]; damage_info_fill(((u8 *)&work.hit),self,0x110000,w->damage*0.001f,&work.delta); }
                    *(vu0_q *)((u8 *)&work.hit)=work.delta;
                    *(s32 *)(((u8 *)&work.hit)+0x20)=1;
                    *(f32 *)(((u8 *)&work.hit)+0xC)=5627.9248046875f;
                    ((u8 *)&work.hit)[0x18]=5;
                    ((u8 *)&work.hit)[0x19]=3;
                    *(u16 *)(((u8 *)&work.hit)+0x1A)=*(u16 *)(*objects+0xAA);
                    damage_queue(*objects,((u8 *)&work.hit));
                }
            } while(--remaining,objects++,remaining!=0);
            }
        }
        x=func_0037E2A8();
        y=func_0037E2A8();
        func_0037E4B8(&work.pos,acid_cloud_radius_us,x,y);
        vec_add_ab(&work.pos,&work.pos,self+0x10);
        if(func_003CE740((Vec4 *)(self+0x10),(s32 *)&work.pos,0,(s32)self,0)) work.pos=coll_hit_point_us_l01;
        nitro_acid_arc_add(self,&work.pos,5);
        nitro_acid_arcs_update(self);
        draw_callback_add(nitro_acid_cloud_draw_callback,self);
    } else {

        s32 i;
        for(i=0;i<n;i++) (&D_L01_002A1EF0)[i].owner=0;
        func_003BD360(self);
    }
}
/* localdecomp:end func_L01_0039A1D8 */
