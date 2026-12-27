#include "common.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/globals_camera.h"
/* localdecomp:start func_L01_003EA9F0 */
typedef unsigned int Q_A9F0 __attribute__((mode(TI)));
typedef struct {
    /* 0x000 */ u8 pad[0x100];
    /* 0x100 */ int state;
    /* 0x104 */ u8 pad104[0x34];
    /* 0x138 */ int id;
} Sub_A9F0;
typedef struct {
    /* 0x000 */ u8 pad[0x54];
    /* 0x054 */ struct CameraTransformUnk54 *m;
    /* 0x058 */ u8 pad58[0xF8];
    /* 0x150 */ Sub_A9F0 sub;
    /* 0x28C */ u8 pad28c[0x98];
    /* 0x324 */ int state324;
    /* 0x328 */ u8 pad328[0x138];
} S_A9F0;
extern S_A9F0 camera_transform_us[];
extern void camera_swing_init_us(struct CameraTransformUnk54 *);
extern void func_L01_003EA998_003EA9F0(struct CameraTransformUnk54 *);
extern void camera_move_collide(int, void *, float);

typedef struct {
    /* 0x00 */ u8 pad_00[0x8];
    /* 0x08 */ int unk_08;
} CameraSwingUpdateData;

typedef struct {
    /* 0x00 */ u8 pad_00[0x80];
    /* 0x80 */ int unk_80;
} CameraTransformUnk54Unk70;



/*
 * Updates a camera entry: in states 35-37 or 43, when the id differs, copies its four camera
 * matrix rows to the table object's, calls `camera_swing_init_us` and sets state 45; then runs
 * func_L01_003EA998_003EA9F0 and clears a field.
 */
void camera_swing_update_us(struct CameraTransformUnk54 *m) {
 S_A9F0 *p = &camera_transform_us[m->index];
 CameraSwingUpdateData *d=m->unk_70+0xB8;
 Sub_A9F0 *sub=&p->sub;
 int state=sub->state;
 if(state==43 || (unsigned)(state-35)<3) {
  if(d->unk_08!=sub->id) {
   p->m->position=m->position;
   p->m->pos=m->pos;
   p->m->unk_10=m->unk_10;
   p->m->unk_20=m->unk_20;
   camera_swing_init_us(m);
   camera_transform_us[m->index].state324=45;
  }
 }
 func_L01_003EA998_003EA9F0(m);
 camera_move_collide(m->index,&m->position,0.5f);
 ((CameraTransformUnk54Unk70 *)m->unk_70)->unk_80=0;
}
/* localdecomp:end func_L01_003EA9F0 */
