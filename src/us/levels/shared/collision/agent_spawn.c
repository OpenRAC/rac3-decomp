#include "names/us/levels/data_01.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_003C27E0 (src/levels/shared/L01_003BE598.c). */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad[0x68];
    u8 *w68;
} Moby_003BD218;
typedef int s128_3C1AB8 __attribute__((mode(TI)));
typedef union { s128_3C1AB8 q; f32 f[4]; } AgentProbeVector;
typedef struct {
    u8 pad[0x38];
    f32 f38;
    u8 pad3C[0x180 - 0x3C];
    s128_3C1AB8 v180;
    s128_3C1AB8 v190;
    s128_3C1AB8 v1A0;
    u8 pad1B0[0x1D0 - 0x1B0];
    s32 w1D0;
} AgentGoalVars;
typedef struct {
    u8 pad[0x10];
    s128_3C1AB8 pos;
    u8 pad20[0x68 - 0x20];
    AgentGoalVars *p68;
} AgentGoalMoby;
typedef int s128_3C1EE0 __attribute__((mode(TI)));
typedef struct { u8 pad[0x20]; u8 b20; } M_3C1EE0;
typedef struct {
    u8 pad0;
    u8 unk1;
    u8 pad2[106];
    f32 unk6C;
    u8 pad70[128];
} VendorPricedRow;
typedef int u128_t __attribute__((mode(TI)));
typedef struct {
    u8 pad0[88];
    s32 a[6];
    s32 b[4];
    s32 c[4];
    u8 pad1[224];
    u8 d[16];
} TransportParticleVars;
typedef int u128_3C3E90 __attribute__((mode(TI)));
typedef struct { u8 pad[0x25C4]; s32 w25C4; u8 pad25C8[0x283C - 0x25C8]; f32 f283C; } HeroStateView;
typedef struct { u8 pad[0x98]; s32 w98; } TransportBarrierMoby;
typedef struct { u8 pad[0x54]; TransportBarrierMoby *p54; u8 pad58[0x100 - 0x58]; u8 b100; } TransportWalkVars;
typedef struct { u8 pad[0x20]; u8 b20; } TransportWalkMoby;
typedef struct {
    u8 pad0[1724];
    s32 idx;
    s32 arr[1];
} TransportStopChunkList;
typedef struct {
    u8 p0[0x24];
    s32 id;
    u8 p28[0x698];
    s32 a1728[36];
    s32 a1872[4];
} TransportFlightChunks;
typedef struct { u8 p0[0x34]; u16 h52; u8 p36[0xCA]; } TransportGroupMoby;
typedef struct TransportSquadMoby TransportSquadMoby;
typedef struct {
    u8 pad0[80];
    s32 link;
    u8 pad84[1360 - 84];
    TransportSquadMoby *child;
} TransportSquadVars;
struct TransportSquadMoby {
    u8 pad0[32];
    u8 state;
    u8 pad21[52 - 33];
    u16 flags;
    u8 pad36[104 - 54];
    TransportSquadVars *vars;
    u8 pad6C[152 - 108];
    s32 f98;
    u8 pad9C[256 - 156];
};
typedef struct {
    u8 pad0[258];
    u8 active;
    u8 pad103[264 - 259];
    s32 group;
} TransportSquadOwnerVars;

#include "vu0.h"
extern f32 D_L01_001DEB80;
extern f32 D_L01_001DEB84;
extern s32 hero_moby[];
typedef struct { u128_t position, normal; } CollHitPointNormal;
extern CollHitPointNormal D_L01_001EAA30;
extern vu0_v4 D_L01_001EAA20;
extern s32 gravity_cylinder_mode;
extern s16 hero_on_gravity_boots_us[];
extern s32 D_L01_001D673C_003BEAA0;
typedef union { vu0_q q; f32 f[4]; } AgentQuad;
typedef struct { u8 pad0[0x10]; s32 w10; } AgentClassCollision;
struct AgentVars;
typedef struct AgentMoby {
    u8 pad0[0x10];
    AgentQuad pos;
    u8 state;
    u8 pad21[2];
    u8 b23;
    AgentClassCollision *p24;
    u8 pad28[0xC];
    u16 flags;
    u8 pad36[0xA];
    u8 pad40[2];
    u8 anim;
    u8 b43;
    u8 pad44[4];
    f32 speed;
    u8 pad4C[0x14];
    u8 b60;
    u8 pad61[7];
    struct AgentVars *vars;
    u8 pad6C[0xC];
    u32 w78;
    u8 pad7C[0x1C];
    s32 w98;
    u8 pad9C[0xE];
    s16 oclass;
    u8 padAC[0xC];
    s32 wB8;
    u8 padBC[4];
    vu0_q qC0;
    vu0_q qD0;
    vu0_q qE0;
    AgentQuad rot;
} AgentMoby;
typedef struct AgentVars {
    u8 pad0[0x30];
    f32 f30;
    f32 f34;
    f32 f38;
    f32 f3C;
    f32 f40;
    u8 pad44[0x18];
    s32 f5C;
    f32 f60;
    f32 f64;
    s32 f68;
    u8 pad6C[0xB4];
    vu0_q q120;
    u8 pad130[4];
    u8 f134[8];
    s32 f13C;
    AgentMoby *f140;
    s32 f144;
    u8 pad148[4];
    f32 f14C;
    s32 f150;
    u8 pad154[8];
    s16 h15C;
    u8 pad15E[2];
    AgentQuad v160;
    AgentQuad v170;
    AgentQuad v180;
    AgentQuad v190;
    AgentQuad v1A0;
    u8 pad1B0[0x10];
    s32 f1C0;
    u8 pad1C4[4];
    f32 f1C8;
    f32 f1CC;
    AgentMoby *f1D0;
    f32 f1D4;
    u8 pad1D8[0x128];
    AgentMoby *f300;
    u8 f304[4];
    s32 f308;
    u8 pad30C[4];
    f32 f310;
    f32 f314;
    u8 pad318[8];
    AgentQuad v320;
    u8 f330[0xC];
    s32 f33C;
    s32 f340;
    s32 f344;
} AgentVars;
typedef struct {
    u8 pad0[0x80];
    AgentQuad pos;
    u8 pad90[0x368 - 0x90];
    s16 h368;
    u8 pad36A[0x25C0 - 0x36A];
    AgentMoby *moby;
} HeroAgentView;
extern HeroAgentView D_001A4BE0_003BEAE0;
extern s32 D_L01_001E2200[2];
extern u8 item_weapon_rows_us[];
extern VendorPricedRow weapon_table_l01_us[];
extern vu0_q hero_side_points_us[] __attribute__((section(".sdata")));
extern vu0_v4 D_L01_001E2A40_003C0F78[];
extern u8 *D_L01_002210B4[];
extern s32 agent_shared_ammo_us;
extern s32 D_L01_001DFB40;
extern s32 func_L01_003C1978(void *);
extern s32 func_L01_003BEAA0_003BEAE0(void);
extern void func_L01_003C38D0(u8 *);
extern void func_L01_003C39A8(u8 *);
extern void agent_path_find(AgentGoalMoby *, f32);
extern void func_L01_003C3320(AgentGoalMoby *);
extern s32 func_L01_003C3410_003BEAE0(u8 *);
extern void func_L01_003C35A0(M_3C1EE0 *);
extern u8 *func_L01_003968F8(void *, s32, void *, void *, s32, s32);
extern s32 fe_func_003D3CB0(void *, void *, s32, AgentGoalMoby *, s32);
extern s32 func_L01_003FB640(void *, s32, s32, f32);
extern s32 fe_func_003D5630(void);
extern s32 fe_func_0038CAD0(void *);
extern void fe_func_0038CE20(void *, void *, f32);
extern void func_00388758(void *, void *, void *);
extern f32 fe_func_0038CF00(void *, void *);
extern f32 fe_func_0038CF38(void *, void *);
extern f32 func_L01_0040E548(void *, void *);
extern void func_00388830(void *, void *, f32);
extern f32 fe_func_0038D098(f32);
extern f32 fe_func_0038D0B0(f32);
extern f32 func_00388A28(f32, f32);
extern void func_00388E38(void *, void *);
extern f32 fe_func_0038DAB8(f32, f32);
extern s32 fe_func_0038DC20(void *, f32);
extern f32 func_L01_004395E0(void *);
extern u8 *fe_func_00382348(void *);
extern s32 fe_func_00382468(s32);
extern s32 fe_func_00382498(s32, s32);
extern f32 func_0037E250(f32, f32);
extern f32 fe_func_00382538(void);
extern void func_003BE4F0(void *, s32, s32, s32);
extern void moby_set_state(u8 *, s32, s32);
extern void fe_func_003C3DA0(void *, void *, s32, f32, void *);
extern void func_L01_00448340(void *, void *, void *, f32, f32, f32);
extern void fe_func_003C41A0(void *, void *, f32, f32, f32, f32);
extern f32 func_L01_00448890(void *, f32, void *, f32, f32, f32, s32);
extern void func_003BF360(void *, void *);
extern void fe_func_003C4C18(s128_3C1EE0 *, f32);
extern s32 func_L01_0044E1B8(void *, f32);
extern s32 func_L01_004561B8(u8 *);
extern void func_L01_0045A898(void *, void *, f32);
extern void func_L01_0045AA30(void *, void *);
extern void walker_set_params(void *, f32, f32, f32, f32);
extern void func_L01_0045CED0(void *, void *);
extern s32 func_L01_0045D218(void *, void *);
extern u8 *func_L01_0046B458(void *, s32, f32, f32, s32, s32, s32, void *, f32, s32);
extern void gravity_up(u8 *, u8 *);
extern void func_L01_004CAB30(void *, void *);
extern void func_L01_004CB128(void *, void *, s32);
extern s32 func_L01_004CB2D8(void);
extern s32 func_0013D3E0(void);
extern s32 D_L01_001DFB40;
extern s32 whip_rope_quad_texture;
extern s32 D_L01_001E2200[];
extern s32 agent_shared_ammo_us;
extern u8 *D_L01_001EAA18_003C1978[];
extern u8 item_weapon_rows_us[];
extern VendorPricedRow weapon_table_l01_us[];
extern u8 sound_slots_base_us[];
typedef struct { u8 pad[0x25C0]; u8 *moby; } HeroMobyRef;
extern HeroMobyRef D_001A4BE0_003C1978;
typedef struct { s32 w[5]; } Blob20_003C1978;
extern u8 D_L01_001DEBF8[];
extern s32 level_custom_gravity_get(void);
extern void func_L01_003C3830(void);
extern void func_L01_004471A8(void *, f32);
extern s32 func_L01_004CB2D8(void);
extern void func_L01_004CAB30(void *, void *);
extern void func_L01_004C84D8(void *);
extern void func_L01_003C39A8(u8 *);
extern u8 *func_L01_004501E8(void *, void *, f32, f32, f32, void *, s32, s32, s32, f32, f32, s32, void *, s32, s32, s32);
extern u8 *target_search_level(void *, s32, f32, f32, f32, f32);
extern s32 func_L01_004C8258(void *, void *);
extern void func_L01_004C81F0(void *, void *, s32);
extern void func_003BE4F0(void *, s32, s32, s32);
extern void fe_func_003A4F28(s32);
extern void func_L01_00404808(void *, void *);
extern void func_L01_003C3748(M_3C1EE0 *);
extern s32 fe_func_0038CAD0(void *);
extern void fe_func_003C2F58(M_3C1EE0 *, s32, s128_3C1EE0 *);
extern void func_L01_004CB128(void *, void *, s32);
extern f32 func_0037E250(f32, f32);
extern void func_00388830(void *, void *, f32);
extern s32 fe_func_003A52A0_003C1978(s32, s32, u8 *);
extern void *func_L01_0035E638(void *, void *, void *, s32, f32);
extern u8 *func_L01_00344A88(void *, void *, u8, u8, u8, u8, u16, f32, f32, f32, f32, void *, s32, s32);
extern s32 fe_func_00382468(s32);
extern s32 fe_func_00382498(s32, s32);
extern f32 fe_func_0038DAB8(f32, f32);
extern f32 fe_func_0038D0B0(f32);
extern f32 func_00388A28(f32, f32);
extern f32 fe_func_0038CED8(void *);
extern s32 fe_func_0038DC20(void *, f32);
extern s32 func_L01_004AA710(s32, s32);
extern void func_L01_0044E850(void *, void *, s32, f32, f32);


/* localdecomp:start func_L01_003C0F78 */
#include "vu0.h"
typedef struct { u8 pad[0x30]; u8 b30,b31; s16 h32; } AgentSpawnMobyInit;
typedef struct { u8 pad[0x80]; f32 x,y; } HeroSpawnPosition;
typedef struct {
    u8 pad0[0x1C]; void *settings; u8 pad20[0x10];
    f32 scale,f34,f38,f3C,f40; u8 pad44[0x18];
    f32 f5C,f60,f64; s32 flags,f6C; u8 pad70[0xCC];
    s32 mode; u8 *target; s32 f144; f32 f148; u8 pad14C[4];
    f32 f150; u8 pad154[4]; s32 f158; s16 f15C,f15E;
    u8 pad160[0x10]; u128_t v170,v180,v190,v1A0;
    u8 pad1B0[0x20]; u8 *attacked; u8 pad1D4[0x134];
    s32 f308,f30C; f32 f310,f314; s32 f318;
    u8 pad31C[0x20]; s32 f33C; u8 pad340[4]; s32 f344;
} AgentSpawnVars;
extern u8 item_weapon_rows_us[];
extern VendorPricedRow weapon_table_l01_us[];
extern s32 agent_shared_ammo_us;
extern vu0_v4 D_L01_001E2A40_003C0F78[];
extern u8 hero_us[];
extern vu0_q hero_side_points_us[] __attribute__((section(".sdata")));
u8 *agent_spawn_us(s32 unused, u128_t *position) {
    extern u8 *func_003BCFB0(s32,s32);
    extern void func_L01_003F3CE0(u8 *);
    extern void func_0039FE80(s32,s32,u8 *);
    extern f32 func_0037E250(f32,f32);
    extern void agent_list_add(u8 *);
    extern s32 agent_slot_free(void);
    extern s32 AcquireEntitySlot(u8 *,s32,s32 *);
    extern s32 entity_slot_data(s32,s32);
    extern s32 agent_on_gravity_surface(Moby_003BD218 *);
    extern s32 level_custom_gravity_get(void);
    extern void gravity_up(u8 *,u8 *);
    extern void func_00388830(void *,void *,f32);
    extern void func_00388758(void *,void *,void *);
    extern void func_00388E38(void *,void *);
    extern void func_003BF360(void *,void *);
    extern f32 func_00388A28(f32,f32);
    extern u8 *target_search_level(void *,s32,f32,f32,f32,f32);
    extern void moby_set_state(u8 *,s32,s32);
    extern void agent_path_find(AgentGoalMoby *,f32);
    extern s32 agent_slot_claim(s32);
    extern void func_003C26C8(u8 *);
    vu0_v4 basis[3];
    u128_t matrix[4];
    s32 extra;
    u8 *m=func_003BCFB0(0x1ADA,0x380);
    AgentSpawnVars *v;
    s32 level;
    if(m) {
        ((AgentSpawnMobyInit *)m)->b30=127;
        ((AgentSpawnMobyInit *)m)->h32=127;
        ((AgentSpawnMobyInit *)m)->b31=1;
        v=*(AgentSpawnVars **)(m+0x68);
        *(u128_t *)(m+0x10)=*position;
        func_L01_003F3CE0(m);
        func_0039FE80(3,0,m);
        v->f148=func_0037E250(-50.0f,50.0f)*0.01745329238474369f;
        v->f158=27;
        v->settings=&v->scale;
        agent_list_add(m);
        if(weapon_table_l01_us[item_weapon_rows_us[0x57]].unk1>=3) {
            if(agent_slot_free()) v->mode=1;
        } else {
            *(u16 *)(m+0x34)&=~0x100;
            v->mode=0;
        }
        v->f15C=-1;
        v->f64=0.5f;
        v->f34=0.25f;
        v->scale=0.45f;
        v->f60=2.094395160675049f;
        v->f5C=0.00272222236f;
        v->f38=0.75f;
        v->f3C=1.0f;
        v->f40=1.57079637f;
        v->f310=func_0037E250(6.5f,8.0f);
        v->f314=func_0037E250(5.5f,6.5f);
        v->f6C=-1;
        level=weapon_table_l01_us[item_weapon_rows_us[0x57]].unk1;
        if(level>0) {
            v->f308=AcquireEntitySlot(m,0,&extra);
            v->f30C=entity_slot_data(*(s16 *)(m+0xAA),v->f308);
        }
        if(level>=4) *(s16 *)(m+0x7C)=5;
        if((u32)(level-1)<3) *(s16 *)(m+0x7C)=9;
        else if(level==0) *(s16 *)(m+0x7C)=1;
        agent_shared_ammo_us=0;
        v->f15E=0;
        if(level==1) v->f15E=50;
        else if(level==2) v->f15E=50;
        else if(level==3) agent_shared_ammo_us=120;
        else if(level>=4) agent_shared_ammo_us=40;
        if(v->mode==1) v->flags|=4;
        else v->flags|=1;
        walker_set_params(m,0.00194444449f,0.0500000045f,0.00349065871f,0.209439531f);
        *(u32 *)(m+0x78)=0x80808080;
        v->f150=func_0037E250(0.0218166169f,0.0581776462f);
        v->f318=-1;
        if(agent_on_gravity_surface((Moby_003BD218 *)m) || level_custom_gravity_get()) {
            u8 *rotation;
            gravity_up(m+0x10,(u8 *)&basis[0]);
            rotation=m+0xF0;
            func_00388830(&basis[0],&basis[0],-1.0f);
            vec_sub_ba(&basis[1],D_L01_001E2A40_003C0F78,m+0x10);
            func_00388830(&basis[1],&basis[1],1.0f);
            func_00388758(&basis[1],&basis[1],&basis[0]);
            func_00388758(&basis[2],&basis[1],&basis[0]);
            *(u128_t *)(m+0xC0)=*(u128_t *)&basis[2];
            *(u128_t *)(m+0xD0)=*(u128_t *)&basis[1];
            *(u128_t *)(m+0xE0)=*(u128_t *)&basis[0];
            *(u128_t *)(m+0xF0)=*(u128_t *)(m+0x10);
            func_00388E38(matrix,m+0xC0);
            func_003BF360(matrix,rotation);
        } else {
            u8 *target;
            qzero(m+0xF0);
            *(f32 *)(m+0xF8)=func_00388A28(((HeroSpawnPosition *)hero_us)->x-*(f32 *)(m+0x10),((HeroSpawnPosition *)hero_us)->y-*(f32 *)(m+0x14));
            *(u128_t *)&basis[0]=*(u128_t *)(m+0x10);
            target=target_search_level(&basis[0],0,0.3490658402442932f,25.0f,-1.0f,0.0872664600610733f);
            v->target=target;
            if(target && v->mode==0 && !(*(u16 *)(target+0x34)&2) && target[0x20]!=254 && target[0x20]!=253 && m[0x20]!=11 && *(s16 *)(target+0xAA)!=0x18AD) {
                v->attacked=target;
                moby_set_state(m,5,-1);
                v->f344=420;
                func_003BE4F0(m,3,0,10);
                *(f32 *)(m+0x48)=3.0f;
                v->attacked=v->target;
                v->v190=*(u128_t *)(v->target+0x10);
                v->v180=*(u128_t *)(v->target+0x10);
                v->v1A0=*(u128_t *)(v->target+0x10);
                agent_path_find((AgentGoalMoby *)m,12.0f);
                v->v170=*(u128_t *)(m+0x10);
                *(f32 *)(m+0xF8)=func_00388A28(*(f32 *)&v->v180-*(f32 *)(m+0x10),*((f32 *)&v->v180+1)-*(f32 *)(m+0x14));
            }
        }
        v->target=0;
        v->f144=0x7D0;
        *(s32 *)(m+0x98)=*(s32 *)(*(u8 **)(m+0x24)+0x10);
        if(v->mode==1) {
            if(m[0x43]!=9) func_003BE4F0(m,9,0,0);
            *(f32 *)(m+0x48)=func_0037E250(0.75f,1.25f);
            v->f15C=agent_slot_claim((s32)m);
            moby_set_state(m,16,-1);
            v->f33C=30;
            m[0x23]=0;
            *(u128_t *)(m+0x10)=hero_side_points_us[v->f15C];
        } else {
            moby_set_state(m,3,-1);
            if(m[0x43]!=3) func_003BE4F0(m,3,0,0);
        }
        func_003C26C8(m);
    }
    return m;
}
/* localdecomp:end func_L01_003C0F78 */
