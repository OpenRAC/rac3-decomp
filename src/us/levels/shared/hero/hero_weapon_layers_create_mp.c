#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/mp_hero.h"
#include "structs/globals_weapons.h"

/* localdecomp:start func_L39_0062A388 */
typedef union {
    u8 b[8];
    u32 w[2];
    u16 h[4];
} B_A388;
typedef struct {
    /* 0x00 */ u8 pad0[8];
    /* 0x08 */ s32 value;
    /* 0x0C */ u8 padC[0x1C];
    /* 0x28 */ f32 scale;
} O_A388;
extern struct MpWeaponTable mp_weapon_table_us[];
extern u8 hero_value_decode_table_us[];
extern s32 hero_anim_layer_points_us[2];
__asm__(".extern D_L39_00246268, 16");
extern s32 hero_weapon_upgraded_mp_us(struct MpHero *, s32);
extern O_A388 *moby_anim_layer_add_mp(void *, s32, void *, s32);
extern void moby_anim_layer_set(void *, void *, s32, s32, s32, s32);

/* Creates up to two animated child objects on a menu object for the selected item (from
 * +0x474/+0x478) when its checks pass, starting each with `moby_anim_layer_set` using the item's
 * animation and scale 1.0. */
void hero_weapon_layers_create_mp_us(struct MpHero *g, s32 a1, s32 a2) {
    s32 id, animation, i;
    struct MpWeaponTable *entry;
    O_A388 **slots;
    O_A388 *o;
    if (!g->firing || !g->unk_1A05 || a1 || !a2) return;
    id=-1;
    if (g->unk_474==2) id=g->item_in_hand;
    if (id==-1 || id==0) return;
    if (hero_weapon_upgraded_mp_us(g,id)) entry=&mp_weapon_table_us[mp_weapon_table_us[id].mp_weapon_index2];
    else entry=&mp_weapon_table_us[id];
    animation=entry->animation;
    if(animation==-1) return;
    slots=(O_A388 **)&g->fire_layers;
    for(i=0;i<2;i++) {
        if(slots[i]==0) {
            if(i==1) {
                B_A388 buf;
                u8 *q=g->unk_1A17;
                u8 *d;
                s32 n,k,m,j;
                u32 a,b;
                s32 r;
                if(*q==0) r=0;
                else {
                    n=*q;k=((u32)q-n)&7;m=n+1;d=buf.b;
                    for(j=0;j<24;j+=3) *d++=hero_value_decode_table_us[m+((k+j)&7)*255];
                    a=buf.w[0]^(u32)q;
                    b=buf.w[1]^a;
                    buf.w[0]=a;
                    buf.w[1]=(b>>16)/(((b^(b>>16))<<16)+1);
                    r=buf.b[4];
                }
                if((r^2)!=0) break;
            }
            o=moby_anim_layer_add_mp(g->body_moby,hero_anim_layer_points_us[i],(u8 *)g+(i*0x3C0+0x2580),0x3C0);
            slots[i]=o;
            if(o) {
                g->fire_layers_fade=0;
                o->value=0;
                moby_anim_layer_set(g->body_moby,o,animation,0,15,1);
                o->scale=1.0f;
            }
        }
    }
}
/* localdecomp:end func_L39_0062A388 */
