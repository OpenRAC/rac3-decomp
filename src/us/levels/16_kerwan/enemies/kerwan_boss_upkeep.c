#include "names/us/levels/level_16.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L16_003CB420 (src/levels/16_kerwan/L16_003C9768.c). */
#include "common.h"
#include "vu0.h"

typedef struct { u8 pad0[0x80]; vu0_v4 pos; } KerwanBossHeroPos;

#include "vu0.h"
extern f32 fe_func_003824E0(f32, f32);
extern f32 fe_func_00382538(void);
extern f32 fe_func_0038CEA8(void *);
extern f32 fe_func_0038CF38(void *, void *);
extern f32 fe_func_0038D098(f32);
extern f32 fe_func_0038D0B0(f32);
extern f32 fe_func_0038D160(f32, f32);
extern f32 fe_func_0038DBA0(f32, f32);
extern f32 dist2_xy(void *, void *);
extern s32 func_L01_004561B8(u8 *);
extern s32 func_L01_004561E0(void *);
extern s32 fe_func_00382468(s32);
extern s32 fe_func_00382498(s32, s32);
extern s32 fe_func_003A52A0(s32, s32, void *);
extern s32 func_L01_0044C108(void *);
extern s32 func_L01_00456250(void *);
extern void fe_func_0038CE20(void *, void *, f32);
extern void fe_func_0038CF68(void *, void *, f32);
extern void func_003888C8(void *, void *, void *);
extern void fe_func_003C2F58(u8 *, s32, void *);
extern void fe_func_003C3A10(void *, s32, s32, s32);
extern void func_L01_00456230(u8 *, s32);
extern s32 func_L03_00507030(void *);
extern f32 func_L01_004395E0(void *);
extern s32 moby_set_state(void *, s32, s32);
extern s32 func_L01_0044E1B8(void *, f32);
extern s32 kerwan_boss_upkeep_us(void *);
extern void func_L16_003CBBF0(u8 *a0);
extern s32  func_L16_003CBC88(void *, void *, f32, s32);
extern void func_L16_003CBF50(void *, f32 *, void *, f32 *, f32);
extern s32 func_L16_003CC0A8(void *);
extern s32 func_L16_003CC150(void *, f32 *);
extern s32 func_L16_003CC1A8(void *);
extern void *func_L16_003E6C48(void *, f32 *, f32, f32);
extern s32 func_L16_003E7280(void *, f32 *, void *, s32);
extern s32  func_L16_003E7300(void *, f32, f32 *, void *);
extern s32 func_L16_003E8580(void *, f32 *, f32 *, void *, f32, f32);
extern KerwanBossHeroPos hero_us;
extern s32 hero_health_us[];
extern s32 D_001A73E8[];
extern s16 D_001A4DBC[];
extern u8 D_1A4C60[];
extern s32 frame_counter_kerwan_us;
extern u8 *moby_array_base_kerwan_us;
extern f32 D_L16_001DE91C;
extern f32 D_L16_001DE92C;
extern f32 D_L16_001DE930;
extern f32 D_L16_001DE934;
extern f32 D_L16_001DE938;
extern f32 D_L16_001DE93C;
extern f32 D_L16_001DE940;
extern f32 D_L16_001DE944;
extern f32 D_L16_001DE948;
extern f32 D_L16_001DE94C;
extern s32 D_L16_001DE950;
extern s32 D_L16_001DE954;
extern s32 D_L16_001DE958;
extern s32 kerwan_boss_hover_height_us;
extern f32 D_L16_001DE960;
#define U8(p, o) (((struct { u8 _p[o]; u8 v; } *)(p))->v)
#define U16(p, o) (((struct { u8 _p[o]; u16 v; } *)(p))->v)
#define S16(p, o) (((struct { u8 _p[o]; s16 v; } *)(p))->v)
#define S32(p, o) (((struct { u8 _p[o]; s32 v; } *)(p))->v)
#define U32(p, o) (((struct { u8 _p[o]; u32 v; } *)(p))->v)
#define F32(p, o) (((struct { u8 _p[o]; f32 v; } *)(p))->v)
#define P8(p, o) (((struct { u8 _p[o]; u8 *v; } *)(p))->v)
#define HX D_001A4BE0.pos.x
#define HY D_001A4BE0.pos.y
#define NODE(st, s, i) (S16(st, s) != 0 ? D_L16_001E015C + (*ent((st) + 0x1FC, S16(st, i)) << 8) \
                                        : D_L16_001E015C + (*ent((st) + 0x1F0, S16(st, i)) << 8))


/* localdecomp:start func_L16_003C9AA0 */
#include "vu0.h"
extern u8 D_001DE9B0_sda;
__asm__(".extern D_001DE9B0_sda, 1");
extern s32 D_001DE9AC_sda;
__asm__(".extern D_001DE9AC_sda, 4");
extern u8 *D_001E015C_sda;
__asm__(".extern D_001E015C_sda, 4");
typedef struct { u8 pad[0x144]; void *owner; s32 timer; } KerwanBossHealthBar;
extern KerwanBossHealthBar kerwan_boss_health_bar_us;
typedef struct {u8 pad[0x20]; void *source; u8 pad28[8]; f32 damage;} KerwanBossHit;
typedef struct {u8 pad0[0x35C]; void *node; u8 pad1[0x25C0-0x360]; s32 clock; u8 pad2[0x2850-0x25C4]; s32 count;} KerwanBossHeroView;
typedef struct {
    u8 pad30[48];
    s16 f30;
    u8 pad37[5];
    u8 f37;
    u8 pad40[8];
    f32 f40;
    s16 f44;
    u8 pad57[17];
    u8 f57;
    u8 pad108[176];
    void *f108;
    u8 pad180[116];
    s32 f180;
    s16 f184;
    u8 pad190[10];
    s32 f190;
    u8 pad19c[8];
    s32 f19c;
    f32 f1a0;
    void * f1a4;
    void * f1a8;
    s32 f1ac;
    u8 pad1bc[12];
    s32 f1bc;
    u8 pad1e4[36];
    s32 f1e4;
    u8 pad1f0[8];
    s32 f1f0[3];
    s32 f1fc[3];
    u8 pad20c[4];
    s32 f20c;
    s16 f210;
    s16 f212;
    s16 f214;
    s16 f216;
    s16 f218;
    s16 f21a;
    u8 pad220[4];
    s32 f220;
    s32 f224;
} KerwanBossUpkeepVars;
s32 kerwan_boss_upkeep_us(void *arg) {
    extern void kerwan_boss_init(void *);
    extern KerwanBossHit *damage_queue_get(void *, s32, s32);
    extern s32 moby_weapon_item(void *);
    extern void func_003BF4F8(void *, void *);
    extern s32 moby_set_state(void *, s32, s32);
    extern s32 moby_killed_us(void *, s32, s32);
    extern void hud_l01_health_gauge_show(s32, s32, f32);
    extern void moby_colour_pulse_update_us(void *, void *);
    extern void moby_set_colour_packed(void *, s32);
    extern void enemy_roster_add(void *, s32);
    extern u8 *func_003BF7E8(void *);
    u8 *a = arg;
    KerwanBossUpkeepVars *st = *(KerwanBossUpkeepVars **)(a+0x68);
    u8 *e, *e2;
    s32 i, j, side, index, state, node;
    s32 *path, *path2, *path3, *path4;
    f32 d, best, health;
    if (a[0x20] == 0) kerwan_boss_init(a);
    if (!D_001DE9B0_sda && a[0x95]) { D_001DE9B0_sda=1; D_001DE9AC_sda++; }
    e=(u8 *)damage_queue_get(a,-1,0);
    if (e) {
        if (frame_counter_kerwan_us >= st->f19c && a[0x20]!=11 && a[0x95]!=3 && a[0x95]!=0) {
            if (((KerwanBossHit *)e)->source) st->f57=moby_weapon_item(((KerwanBossHit *)e)->source);
            st->f40-=((KerwanBossHit *)e)->damage;
            st->f19c=frame_counter_kerwan_us+10;
            st->f37=255;
            func_003BF4F8(a,(u8 *)st+0x30);
            st->f1a0+=((KerwanBossHit *)e)->damage;
            if (st->f1a0 >= (f32)st->f44/10.0f) {
                moby_set_state(a,11,-1);
                st->f1a0=-1000.0f;
            }
        }
        a[0xA8]=255;
    }
    if ((frame_counter_kerwan_us&31)==(((s32)a>>8)&31) && a[0x20]!=8 && a[0x20]!=9) {
        side=-1; index=-1; best=1000000.0f;
        for(i=0;i<3;i++) {
            d=dist2_xy(a+0x10,moby_array_base_kerwan_us+(st->f1f0[i]<<8)+0x10);
            if(d<best) {best=d;side=0;index=i;}
            d=dist2_xy(a+0x10,moby_array_base_kerwan_us+(st->f1fc[i]<<8)+0x10);
            if(d<best) {best=d;side=1;index=i;}
        }
        if(best>400.0f) {st->f218=side;st->f21a=index;moby_set_state(a,6,-1);}
    }
    health=st->f40/(f32)st->f44;
    if(health<=0.0f) {
        if(st->f1bc==0) {
            if(a[0x95]!=3) moby_killed_us(a,0x200,3);
            moby_set_state(a,12,3);
        } else moby_set_state(a,4,-1);
    }
    if(health>0.666f) st->f190=1; else if(health>0.333f) st->f190=2; else st->f190=3;
    if(st->f1bc==2) {
        if(st->f218) e=D_001E015C_sda+(st->f1fc[st->f21a]<<8);
        else e=D_001E015C_sda+(st->f1f0[st->f21a]<<8);
        func_003888C8((u8 *)st+0x260,(u8 *)st+0x250,e+0xC0);
        vec_add_ba((u8 *)st+0x260,(u8 *)st+0x260,e+0x10);
    }
    if(((KerwanBossHeroView *)&hero_us)->count<st->f220 && st->f1e4<=0) st->f224=1;
    st->f220=((KerwanBossHeroView *)&hero_us)->count;
    if(a[0x95] && a[0x95]!=3) {
        hud_l01_health_gauge_show(4,0,health<0.0f?0.0f:health);
        if(!kerwan_boss_health_bar_us.owner) {kerwan_boss_health_bar_us.owner=a;kerwan_boss_health_bar_us.timer=0;}
    } else if(kerwan_boss_health_bar_us.owner==a) kerwan_boss_health_bar_us.owner=0;
    moby_colour_pulse_update_us(a,(u8 *)st+0x30);
    if(!st->f30) moby_set_colour_packed(a,st->f20c);
    enemy_roster_add(a,3);
    qzero((u8 *)st+0x2D0);qzero((u8 *)st+0x350);
    st->f180=((KerwanBossHeroView *)&hero_us)->clock;
    st->f184=1;
    if(st->f108) st->f1a4=st->f108;
    if(st->f1a4) {
        for(j=0;j<3;j++) {
            if(((KerwanBossHeroView *)&hero_us)->node==moby_array_base_kerwan_us+(st->f1f0[j]<<8)) {st->f214=0;st->f216=j;}
            else if(((KerwanBossHeroView *)&hero_us)->node==moby_array_base_kerwan_us+(st->f1fc[j]<<8)) {st->f214=1;st->f216=j;}
            if(st->f1a4==moby_array_base_kerwan_us+(st->f1f0[j]<<8)) {st->f210=0;st->f212=j;}
            else if(st->f1a4==moby_array_base_kerwan_us+(st->f1fc[j]<<8)) {st->f210=1;st->f212=j;}
        }
        if(st->f21a==-1) st->f21a=st->f212;
        if(st->f218==-1) st->f218=st->f210;
        e2=func_003BF7E8(st->f1a4);
        if(e2) *(vu0_q *)((u8 *)st+0x240)=*(vu0_q *)(e2+0x10);
        if(st->f1a8!=st->f1a4) {st->f1a8=st->f1a4;st->f1ac=0;}
    }
}
/* localdecomp:end func_L16_003C9AA0 */
