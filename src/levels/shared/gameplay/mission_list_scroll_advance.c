#include "common.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"

typedef struct {
    s32 w0;
    s32 w4;
    s32 w8;
    s32 w12;
} CollectionItemText;
typedef struct VT_00489FA8 { u8 p0[12]; void (*f12)(void *); } VT_00489FA8;
typedef struct O_00489FA8 { u8 p0[4]; VT_00489FA8 *vt; } O_00489FA8;
typedef struct MissionImageLoader MissionImageLoader;
typedef struct {
    void *pad0[3];
    void (*fn)(MissionImageLoader *);
} MissionImageLoaderVtable;
struct MissionImageLoader {
    s32 pad0;
    MissionImageLoaderVtable *vtbl;
};
typedef struct {
    u8 pad0[0x4954];
    s32 f4954;
    u8 pad1[0x6F30 - 0x4958];
    u8 f6F30[1];
} MissionDiscTableView;
typedef struct Obj Obj;
typedef struct {
    s32 pad[3];
    void (*fn)(Obj *);
} ObjVt;
struct Obj {
    s32 pad;
    ObjVt *vt;
};
typedef struct {
    s32 w0;
    void (*fn)(u32);
    s32 w8;
} E_0048D0C8;
typedef struct { u8 b[16]; } PauseOptionsScreenTable;

/* declared by functions of L01_0048B738.c, which this file was cut from */
extern s32 mission_screen_scroll_state[] __attribute__((section(".sdata")));
extern f32 mission_list_scroll_offset;

/* localdecomp:start func_L01_0048DF60 */
__asm__(".extern D_L01_001D8CCC, 4");
extern s32 mission_screen_scroll_state[] __attribute__((section(".sdata")));
extern f32 mission_list_scroll_offset;

/* Advances the list's scroll offset for the scroll state in `mission_screen_scroll_state`: 1 and 3 move it
   negative, 2 and 4 positive, with 3 and 4 four times as fast. */
void mission_list_scroll_advance(void) {
    f32 speed;
    f32 direction;

    speed = 0.0048076923f;
    switch (mission_screen_scroll_state[0]) {
    case 1:
        direction = -1.0f;
        break;
    case 3:
        direction = -1.0f;
        speed = 0.01923077f;
        break;
    case 2:
        direction = 1.0f;
        break;
    case 4:
        direction = 1.0f;
        speed = 0.01923077f;
        break;
    default:
        direction = 0.0f;
        break;
    }
    mission_list_scroll_offset += direction * speed;
}
/* localdecomp:end func_L01_0048DF60 */
