#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001e29c0.h"
#include "names/levels/single/d_l01_001eaa00.h"
#include "names/levels/single/d_l01_00221098.h"
#include "names/variants/levels/shared/ui/agent_pod_list_remove.h"

typedef int s128 __attribute__((mode(TI)));
typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} __attribute__((aligned(16))) S_38C110v;

typedef struct {
    s32 a[12];
} AgentPodList;

typedef struct {
    u8 unk0;
    u8 type;
    u8 pad[238];
} AgentsWeaponRow;

extern void projectile_curve_release(int);
extern void moby_remove(void *);


/* localdecomp:start func_L01_0035E450 */
/* small for gcc (retail builds its address with one la, which Ps2EeAs expands in place) */
extern AgentPodList agent_pod_list __attribute__((section(".sdata")));

/* Takes a pod out of the 12-slot list of live agent pods: clears the first slot that holds it. */
void agent_pod_list_remove(u8 *pod)
{
    s32 i;

    for (i = 0; i < 12; i++) {
        if (agent_pod_list.a[i] == (s32)pod) {
            agent_pod_list.a[i] = 0;
            return;
        }
    }
}
/* localdecomp:end func_L01_0035E450 */

/* localdecomp:start func_L01_0035E488 */
extern void moby_remove(void *);
extern s32 explosion_spawn(u8 *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                          s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void projectile_curve_release(s32);
extern void agent_pod_list_remove(u8 *);

/* Removes an Agents of Doom pod: unless it landed in a liquid it explodes, then its curve slot
   is freed and it leaves the pod list. */
void agent_pod_open(u8 *pod) {
    u8 *vars = *(u8 **)(pod + 0x68);

    if (*(s32 *)(vars + 0x24) == 0) {
        explosion_spawn(pod + 16, 0, 0, 0, 0, 30, 0, 0, 0.75f, 0.0f, 0.0f, 2.0f,
                      0, 0, 0, 0, 0, 0, 0x10000, 0, 0xF78E38, 0xF76300, 0xFF7F40, 0xFF2000, 0xFF8F00, 0xFF6430, 0x7FFFA060, 0x28FF0000, 0xFF6430, 0);
    }
    projectile_curve_release(*(s32 *)(vars + 0x2C));
    agent_pod_list_remove(pod);
    ((void (*)(u8 *))moby_remove)(pod);
}
/* localdecomp:end func_L01_0035E488 */

/* localdecomp:start func_L01_0035E598 */
extern AgentPodList agent_pod_list __attribute__((section(".sdata")));
extern s32 agent_pod_list_full(void);
extern s32 rand_below(s32);
extern void agent_pod_open(u8 *m);

/* Puts a new pod in the 12-slot list of live agent pods: in its first free slot, or, when the
   list is full, in a random one after removing the pod that was there. */
void agent_pod_list_add(u8 *pod)
{
    s32 i;
    s32 *slot;

    if (agent_pod_list_full() == 0) {
        for (i = 0; i < 12; i++) {
            if (agent_pod_list.a[i] == 0) {
                agent_pod_list.a[i] = (s32)pod;
                return;
            }
        }
        return;
    }
    slot = &agent_pod_list.a[rand_below(12)];
    agent_pod_open((u8 *)*slot);
    *slot = (s32)pod;
}
/* localdecomp:end func_L01_0035E598 */

LINKER_REMNANT("asm/levels", func_L01_0035E630);

/* localdecomp:start func_L01_0035E638 */
typedef struct {
    s128 velocity; /* u a frame */
    f32 phase;     /* a random start */
    s32 ticks;
    s32 x18;
    s32 owner;     /* who fired it */
    s32 x20;
    f32 damage;    /* a flat damage */
    s32 flags;     /* its damage flags */
} EnemyBulletVars;

/* moby_spawn; an alias, because a later block of this file declares it with its own moby type */
extern u8 *moby_spawn(s32, s32);
extern f32 rand_angle(void);
extern void moby_sounds_stop(u8 *a0, s32 a1);

/* enemy_bullet_spawn: a small bullet (class 0x1855), the agents' and the Nitro Eruptor's,
   at pos flying at velocity, owned by owner, doing a flat damage with these flags. */
u8 *enemy_bullet_spawn(s32 owner, s128 *pos, s128 *velocity, f32 damage, s32 flags)
{
    u8 *bullet = moby_spawn(0x1855, 0x80);
    EnemyBulletVars *vars;

    if (bullet != 0) {
        s32 opaque = 0xFF;

        bullet[0x20] = 0;
        *(u16 *)(bullet + 0x32) = opaque;
        bullet[0x30] = opaque;
        vars = *(EnemyBulletVars **)(bullet + 0x68);
        *(s128 *)(bullet + 0x10) = *pos;
        vars->velocity = *velocity;
        vars->flags = flags;
        vars->owner = owner;
        vars->phase = rand_angle();
        vars->damage = damage;
        vars->ticks = 0;
        vars->x18 = 0;
        *(void **)(bullet + 0x98) = 0;
        *(u16 *)(bullet + 0x34) = (*(u16 *)(bullet + 0x34) | 0x41) & ~0x1000;
        moby_sounds_stop(bullet, 1);
    }
    return bullet;
}
/* localdecomp:end func_L01_0035E638 */

/* localdecomp:start func_L01_0035E710 */
#include "vu0.h"

typedef struct {
    u8 pad_0[0x18];
    u8 b18;
    u8 b19;
    s16 source_class;
    u8 pad_1C[0x30 - 0x1C];
} EnemyBulletDamageInfo;

typedef struct EnemyBulletMobyView {
    u8 pad_0[0x24];
    u8 *pclass;
    u8 pad_28[0x68 - 0x28];
    u8 *vars;
    u8 pad_6C[0x98 - 0x6C];
    void *coll_record;
    u8 pad_9C[0xAA - 0x9C];
    s16 class_id;
} EnemyBulletMobyView;

typedef struct {
    u8 pad_0[0x18];
    EnemyBulletMobyView *moby;
} EnemyBulletCollisionResult;

extern u8 hero[];
extern EnemyBulletCollisionResult coll_result;
extern u8 agents_weapon_row[];
extern AgentsWeaponRow weapon_table_l01[];

/* Updates an agent's small bullet: moves it, damages what it hits (never the hero or its owner),
   and removes it after a hit, on leaving the level, after 150 frames or more than 80 u from the
   hero. While in view it queues the bullet and its trail for drawing. */
void enemy_bullet_update(u8 *bullet) {
    extern s32 hero_ground_carry_check(void);
    extern void vec_copy_unless_flag(void *, void *);
    extern s32 coll_line(void *, void *, s32, void *, s32);
    extern void vec_scale(s128 *, s128 *, f32);
    extern void damage_info_fill(EnemyBulletDamageInfo *, u8 *, s32, f32, void *);
    extern s32 ball_damage(void *, s32, f32, void *, void *);
    extern f32 vec_distance_squared(void *, void *);
    extern void agent_bullet_hit_embers(S_38C110v *);
    extern s32 explosion_spawn(u8 *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
        s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
    extern void moby_remove(void *);
    extern s32 sphere_frustum_classify(void *, f32);
    extern void draw_callback_add(void *, void *);
    extern void agent_bullet_draw(u8 *);
    extern void agent_bullet_trail(u8 *, s128 *, s128 *);

    S_38C110v previous_position;
    S_38C110v push;
    EnemyBulletDamageInfo damage;
    u8 *vars = *(u8 **)(bullet + 0x68);
    u8 *ratchet, *hero_after;

    switch (bullet[0x20]) {
    case 0:
    {
        S_38C110v *previous_ptr;
        previous_position = *(S_38C110v *)(bullet + 0x10);
        previous_ptr = &previous_position;
        vec_add_ba(bullet + 0x10, vars, bullet + 0x10);
        if (hero_ground_carry_check()) {
            vec_copy_unless_flag(bullet + 0x10, bullet + 0x10);
        }
        if (*(f32 *)(bullet + 0x10) < 2.0f || *(f32 *)(bullet + 0x10) > 1021.0f ||
            *(f32 *)(bullet + 0x14) < 2.0f || *(f32 *)(bullet + 0x14) > 1021.0f ||
            *(f32 *)(bullet + 0x18) < 2.0f || *(f32 *)(bullet + 0x18) > 1021.0f) {
            goto destroy;
        }
        ++*(s32 *)(vars + 0x14);
        ratchet = hero;
        *(s32 *)(*(u8 **)(ratchet + 0x25C0) + 0x98) = 0;
        if (coll_line(previous_ptr, bullet + 0x10, 0x20, bullet, 0)) {
            u8 *hit = (u8 *)coll_result.moby;
            if (hit == 0 || hit != *(u8 **)(vars + 0x1C)) {
                *(s128 *)(bullet + 0x10) = *(s128 *)((u8 *)&coll_result + 0x20);
                bullet[0x20] = 1;
                push = *(S_38C110v *)vars;
                vec_scale((s128 *)&push, (s128 *)&push, 3.0f);
                push.w = 5627.9248046875f;
                damage_info_fill(&damage, bullet, *(s32 *)(vars + 0x28), *(f32 *)(vars + 0x24), &push);
                damage.source_class = *(u16 *)(bullet + 0xAA);
                damage.b19 = 1;
                damage.b18 = 0;
                if (coll_result.moby != 0) {
                    if ((u8 *)coll_result.moby != *(u8 **)(vars + 0x1C)) {
                        ball_damage((u8 *)&coll_result + 0x20, 0, 1.0f, bullet, &damage);
                    }
                } else {
                    ball_damage((u8 *)&coll_result + 0x20, 0, 0.6f, bullet, &damage);
                }
            }
        }
        hero_after = hero;
        {
            u8 *ratchet_moby = *(u8 **)(hero_after + 0x25C0);
            *(s32 *)(ratchet_moby + 0x98) = *(s32 *)(*(u8 **)(ratchet_moby + 0x24) + 0x10);
        }
        if (*(s32 *)(vars + 0x14) < 151) {
            if (!(vec_distance_squared(bullet + 0x10, hero_after + 0x80) > 6400.0f)) {
                break;
            }
        }
        goto destroy;
    }
    case 1:
        if (((AgentsWeaponRow *)((s32)weapon_table_l01 + agents_weapon_row[0] * 0xF0))->type >= 2) {
            agent_bullet_hit_embers((S_38C110v *)(bullet + 0x10));
        } else {
            explosion_spawn(bullet + 0x10, 0, 5, 2, 2, 2, 2, 0, 0.2f, 0.0f, 0.0f, 0.0f,
                0, 1, 0, 0, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF,
                0x7F60A0FF, 0x280000FF, 0xFF6430, 0);
        }
        goto destroy;
    }
    goto draw;
destroy:
    moby_remove(bullet);
    return;
draw:
    push = *(S_38C110v *)(bullet + 0x10);
    push.w = 0.5f;
    if (sphere_frustum_classify(&push, 96.0f) > 0) {
        draw_callback_add(agent_bullet_draw, bullet);
        *(S_38C110v *)&damage = *(S_38C110v *)(bullet + 0x10);
        agent_bullet_trail(bullet, (s128 *)&damage, (s128 *)&previous_position);
    }
    return;
}
/* localdecomp:end func_L01_0035E710 */

LINKER_REMNANT("asm/levels", func_L01_0035EB18);

/* localdecomp:start func_L01_0035EB20 */
#include "vu0.h"
extern S_38C110v camera_position;
/* agent_bullet_hit_embers: twenty embers thrown from where an agent's bullet hit. */
void agent_bullet_hit_embers(S_38C110v *origin) {
    extern f32 fast_atan2(f32, f32);
    extern f32 rand_range(f32, f32);
    extern f32 rand_range_signed(f32, f32);
    extern f32 angle_add(f32, f32);
    extern void dir_from_angles(void *, f32, f32, f32);
    extern void particle_spawn_ember(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
    S_38C110v direction;
    S_38C110v velocity;
    S_38C110v position;
    f32 heading;
    f32 factor, elevation, yaw;
    s32 kind;
    s32 i;
    f32 lifetime_scale;
    vec_sub_ab(&direction, &camera_position, origin);
    heading = fast_atan2(direction.x, direction.y);
    for (i = 19; i >= 0; i--) {
        factor = rand_range(0.5f, 1.0f);
        kind = (s32)rand_range_signed(1.0f, 2.0f);
        rand_range(0.05f, 0.2f);
        lifetime_scale = 210000.0f;
        elevation = rand_range(0.0f, 1.3962634f);
        yaw = angle_add(heading, rand_range_signed(0.0f, 1.3962634f));
        dir_from_angles(&velocity, factor * 0.020000001f, yaw, elevation);
        position.x = origin->x + rand_range_signed(0.0f, 0.1f);
        position.y = origin->y + rand_range_signed(0.0f, 0.1f);
        position.z = origin->z + rand_range_signed(0.0f, 0.1f);
        particle_spawn_ember(&position, &velocity, 25, 127, 0x7F7F7F, kind,
                         rand_range(0.05f, 0.2f) * lifetime_scale, 500.0f, 1.0f, 0.0f, 1.0f);
    }
}
/* localdecomp:end func_L01_0035EB20 */

/* localdecomp:start func_L01_0035ED40 */
#include "vu0.h"
extern S_38C110v camera_position;
/* agent_bullet_tracer: the tracer quad behind an agent's bullet, along its velocity. */
void agent_bullet_tracer(u8 *moby) {
    extern f32 rand_range(f32, f32);
    extern void vec_set_length(void *, void *, f32);
    extern void vec3_cross(void *, void *, void *);
    extern void fx_quad_setup(void *, s32, s32, s32);
    extern void fx_quad_draw(void *, void *, s32);
    S_38C110v basis[4];
    u8 packet[0x90] __attribute__((aligned(16)));
    S_38C110v shifted;
    void *vars=*(void **)(moby+0x68);
    f32 width=rand_range(0.14f,0.22f);
    f32 length=rand_range(1.333f,1.5f);
    s32 i;
    vec_set_length(&basis[0],vars,1.0f);
    vec_sub_ba(&basis[1], &camera_position, moby+0x10);
    vec3_cross(&basis[2],&basis[1],&basis[0]);
    vec_set_length(&basis[2],&basis[2],width);
    vec_set_length(&basis[0],&basis[0],length);
    *(s32 *)&basis[0].w=0;
    *(s32 *)&basis[1].w=0;
    *(s32 *)&basis[2].w=0;
    fx_quad_setup(packet,63,1,128);
    *(s32 *)(packet+0x50)=0; *(s32 *)(packet+0x54)=0;
    *(s32 *)(packet+0x58)=0; *(f32 *)(packet+0x5C)=1.0f;
    *(f32 *)(packet+0x60)=1.0f; *(s32 *)(packet+0x64)=0;
    *(f32 *)(packet+0x68)=1.0f; *(f32 *)(packet+0x6C)=1.0f;
    for (i=0;i<4;i++) {
        qzero((vu0_q *)packet+i);
        { S_38C110v *v=(S_38C110v *)packet+i;
        if (i<2) *(s32 *)&v->x=0; else v->x=1.0f;
        *(s32 *)&v->y=0;
        if (i&1) v->z=1.0f; else v->z=-1.0f;
        v->w=1.0f;
        ((u32 *)(packet+0x40))[i]=0x7FFFFFFF;
        }
    }
    vec_set_length(&shifted,vars,-1.25f);
    vec_add_ba(&basis[3], &shifted, moby+0x10);
    basis[3].w=1.0f;
    fx_quad_draw(packet,basis,0);
}
/* localdecomp:end func_L01_0035ED40 */

/* localdecomp:start func_L01_0035EF20 */
typedef struct {
    f32 step[4];  /* 0x00: its move a frame */
    f32 spin;     /* 0x10: the glows' roll */
    u8 pad_14[4];
    f32 flown;    /* 0x18: how far it has gone */
} AgentBulletDrawVars;

__asm__(".extern D_L01_001DD6EC, 4");
extern s32 agent_bullet_glow_texture;
__asm__(".extern D_L01_001DD6F0, 4");
extern u32 agent_bullet_glow_color;
__asm__(".extern D_L01_001DD6F4, 4");
extern f32 agent_bullet_spin_degrees;
__asm__(".extern D_L01_001DD6F8, 4");
extern f32 agent_bullet_spark_size;
__asm__(".extern D_L01_001DD6FC, 4");
extern f32 agent_bullet_glow_size;
__asm__(".extern D_L01_001DD700, 4");
extern f32 agent_bullet_tracer_distance;
extern f32 angle_add(f32, f32);
extern void fx_billboard(void *, s32, u32, s32, f32, f32, f32);
extern f32 rand_angle(void);
extern f32 vec_length(void *);
extern void agent_bullet_tracer(u8 *);

/* agent_bullet_draw: the agents' small bullet (class 0x1855): two glows (texture 57) turning
 * opposite ways, one of 47 at a random roll, all added; its tracer once it has flown far enough. */
void agent_bullet_draw(u8 *moby)
{
    AgentBulletDrawVars *vars = *(AgentBulletDrawVars **)(moby + 0x68);
    u8 *position = moby + 0x10;
    f32 height = 0.08f;

    /* `agent_bullet_spin_degrees`: degrees a frame */
    vars->spin = angle_add(vars->spin, agent_bullet_spin_degrees * 0.017453292f);
    fx_billboard(position, agent_bullet_glow_texture, agent_bullet_glow_color, 1, agent_bullet_glow_size, height,
                  angle_add(-vars->spin * 1.5f, 0.0f));
    fx_billboard(position, agent_bullet_glow_texture, agent_bullet_glow_color, 1, agent_bullet_glow_size, height,
                  vars->spin * 0.5f);
    fx_billboard(position, 0x2F, 0x507F7F7F, 1, agent_bullet_spark_size, height, rand_angle());
    vars->flown += vec_length(vars);
    if (agent_bullet_tracer_distance < vars->flown) {
        agent_bullet_tracer(moby);
    }
}
/* localdecomp:end func_L01_0035EF20 */

/* localdecomp:start func_L01_0035F048 */
#include "vu0.h"
typedef struct { u8 pad[0x57]; u8 player; } AgentsItemRows;
typedef struct { u8 pad[0x5C]; u8 *id; } AgentTrailTextureTable;
extern AgentsItemRows item_weapon_rows;
extern AgentTrailTextureTable particle_type_textures;
extern AgentsWeaponRow weapon_table_l01[];
extern S_38C110v hero_gravity_down;
/* Draws the trail of an agent's bullet: a short-lived ember particle every 0.1 u from its
   previous position towards the current one, colored by the gun's level. */
void agent_bullet_trail(u8 *bullet,s128 *current_position,s128 *previous_position) {
    extern f32 vec_length(void *);
    extern void vec_set_length(void *out,void *in,f32 length);
    extern f32 rand_range_signed(f32,f32);
    extern f32 rand_range(f32,f32);
    extern void vec_scale(s128 *,s128 *,f32);
    extern s32 rand_int(s32,s32);
    extern s32 func_0013D3E0(void);
    extern u8 *particle_spawn_ember_0035F048(S_38C110v *,S_38C110v *,s32,s32,u32,s32,f32,f32,f32,f32,f32);
    S_38C110v head,tail,velocity,position,step;
    s32 i;
    s32 count;
    s32 kind,life,mode;
    u32 color;
    u8 gun_level;
    u8 *particle;
    f32 length;
    f32 speed;
    *(s128 *)&head=*current_position;
    *(s128 *)&tail=*previous_position;
    length=vec_length(*(void **)(bullet+0x68));
    position=tail;
    count=(s32)(length/0.1f);
    vec_sub_ab(&step, &head, &tail);
    vec_set_length(&step,&step,length/(f32)count);
    i=0;
    while (i<count-2) {
        kind=(s32)rand_range_signed(1.0f,3.0f);
        speed=rand_range(0.1f,0.2f);
        vec_scale((s128 *)&velocity,(s128 *)&hero_gravity_down,-(speed*0.0200000014f));
        life=rand_int(3,6);
        if (func_0013D3E0()&2) {mode=0x40;color=0x4080FF;} else {mode=0x60;color=0x4080FF;}
        gun_level=((AgentsWeaponRow *)(item_weapon_rows.player*sizeof(AgentsWeaponRow)+(s32)weapon_table_l01))->type;
        if (gun_level>=3) {
            if (func_0013D3E0()&2) {mode=0x40;color=0x407FFF;}
            else {mode=0x60;color=0x4040FF;}
        } else if (gun_level==2) {
            if (func_0013D3E0()&2) {mode=0x40;color=0x4080FF;}
            else {mode=0x60;color=0x4080FF;}
        } else if (gun_level==1) {
            if (func_0013D3E0()&2) {mode=0x40;color=0x407F7F;}
            else {mode=0x60;color=0x40AFAF;}
        }
        particle=particle_spawn_ember_0035F048(&position,&velocity,(life*5+2)/6,mode,color,kind,63000.00390625f,10000.0f,1.0f,0.0f,0.0f);
        vec_add_ab(&position, &position, &step);
        if (particle) {
            particle[2]=particle_type_textures.id[0];
            particle[3]=mode==0x40?0x48:0x44;
        }
        i++;
    }
}
/* localdecomp:end func_L01_0035F048 */
