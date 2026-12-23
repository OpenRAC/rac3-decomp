#include "common.h"
#include "names/us/levels/level_09.h"
#include "names/us/levels/shared.h"
#include "vu0.h"
/* localdecomp:start func_L09_003C52C0 */
extern void hover_vehicle_find_exit_position(void *,void *);
extern void hero_teleport(void *,void *,int,int);
extern void moby_set_state(void *,int,int);
typedef struct {u8 a[0x19E0];int f19E0;short f19E4;u8 b[0x25C0-0x19E6];u8 *f25C0;int f25C4;u8 c[0x280C-0x25C8];int f280C;} Hero;
extern Hero hero_us[];
typedef struct {int a,b,c;} Other;
extern Other message_slot0_owner_tyhrranosis_us[];

/* Finishes a hero interaction: gets a point from `hover_vehicle_find_exit_position`, calls `hero_teleport` with
 * the hero's stored value (or 0 when it is 49), resets several hero fields, clears the linked
 * object's fields, copies a model value, and calls moby_set_state 3. */
void hover_vehicle_dismount_hero_us(u8 *m) {
    vu0_v4 a,b;
    u8 *p=*(u8 **)(m+0x68);
    u8 *v;
    u8 *v2;
    *(vu0_q *)&b=*(vu0_q *)(m+0xF0);
    b.x=0.0f;b.y=0.0f;
    hover_vehicle_find_exit_position(m,&a);
    if(hero_us[0].f25C4==49)hero_teleport(&a,&b,0,1);
    else hero_teleport(&a,&b,hero_us[0].f25C4,1);
    hero_us[0].f280C=0;
    hero_us[0].f19E0=0;
    hero_us[0].f19E4=-1;
    message_slot0_owner_tyhrranosis_us[0].a=5;
    message_slot0_owner_tyhrranosis_us[0].c=10;
    v=*(u8 **)(p+0x6D0);
    if(*(float *)(v+0x138)<=0.0666666701f && *(short *)(v+0x128)==0) {
        qzero(v+0xC0);*(int *)(*(u8 **)(p+0x6D0)+0x138)=0;
    }
    v2=hero_us[0].f25C0;
    *(int *)(v2+0x98)=*(int *)(*(u8 **)(v2+0x24)+0x10);
    moby_set_state(m,3,-1);
}
/* localdecomp:end func_L09_003C52C0 */
