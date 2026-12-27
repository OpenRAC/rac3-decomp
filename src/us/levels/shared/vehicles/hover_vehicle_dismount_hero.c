#include "common.h"
#include "names/us/levels/level_09.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_vehicles.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/shared_vehicles_records.h"
#include "vu0.h"
#include "structs/globals_vehicles.h"
#include "structs/vehicles_types.h"
/* localdecomp:start func_L09_003C52C0 */
extern void hover_vehicle_find_exit_position(void *,void *);
extern void hero_teleport(void *,void *,int,int);
extern void moby_set_state(void *,int,int);
extern struct Hero hero_us;
extern struct MessageSlot0Owner message_slot0_owner_tyhrranosis_us[];


typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ int unk_10;
} HoverVehicleDismountHeroRecordUnk24;


/* Finishes a hero interaction: gets a point from `hover_vehicle_find_exit_position`, calls `hero_teleport` with
 * the hero's stored value (or 0 when it is 49), resets several hero fields, clears the linked
 * object's fields, copies a model value, and calls moby_set_state 3. */
void hover_vehicle_dismount_hero_us(struct Moby *m) {
    vu0_v4 a,b;
    struct HoverVehicleVars *p=m->pvar;
    struct HoverVehicleMotion2 *v;
    struct HoverVehicleDismountHeroRecord *v2;
    b=m->rotation;
    b.x=0.0f;b.y=0.0f;
    hover_vehicle_find_exit_position(m,&a);
    if(hero_us.state==49)hero_teleport(&a,&b,0,1);
    else hero_teleport(&a,&b,hero_us.state,1);
    hero_us.camera_request=0;
    ((HoverVehicleSuspensionUpdateHero *)&hero_us)[0].unk_19E0=0;
    ((HoverVehicleSuspensionUpdateHero *)&hero_us)[0].unk_19E4=-1;
    message_slot0_owner_tyhrranosis_us[0].unk_00=5;
    message_slot0_owner_tyhrranosis_us[0].unk_08=10;
    v=p->motion;
    if(v->length<=0.0666666701f && v->unk_128==0) {
        qzero(&v->unk_C0);((HoverVehicleVarsMotion *)p->motion)->unk_138=0;
    }
    v2=(struct HoverVehicleDismountHeroRecord *)hero_us.body_moby;
    v2->collision=((HoverVehicleDismountHeroRecordUnk24 *)v2->pclass)->unk_10;
    moby_set_state(m,3,-1);
}
/* localdecomp:end func_L09_003C52C0 */
