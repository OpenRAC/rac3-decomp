#include "common.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/pause_menu_action_vidcomic_request_3.h"

typedef struct {
    int f0;
    char pad[64];
} WeaponMenuCell;
typedef struct {
    s32 idx;
    u8 pad[0x40];
} S_482AE0;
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
    u8 pad0[56];
    u16 x38;
    u8 pad3A[182];
} WeaponIconRow;
typedef struct Obj_484598 Obj_484598;
typedef struct {
    u8 pad[12];
    void (*fn)(Obj_484598 *);
} Vt_484598;
struct Obj_484598 {
    u8 pad[4];
    Vt_484598 *vt;
};
typedef struct { u8 pad[0x38]; u16 h38; u8 pad3A[0xF0 - 0x3A]; } QuickSelectIconRow;
typedef struct {
    s32 x0;
    s32 x4;
    u8 pad8[0x82];
    u16 x8A;
    u8 pad8C[0x64];
} QuickSelectWeaponRow;
typedef struct {
    u8 pad[56];
    u16 unk38;
    u8 pad2[182];
} VendorPricedRow;
typedef struct {
    u8 pad0[56];
    u16 f56;
    u8 pad58[182];
} Entry_00485FF8;
typedef struct {
    s32 id;
    u8 flag;
    u8 pad[0xAB];
} GalaxyMapEntry;
typedef struct {
    s32 obj;
    u8 pad[81];
    char name[91];
} Slot_00487740;
typedef struct ImageLoaderObject ImageLoaderObject;
typedef struct {
    u8 pad[12];
    void (*fn)(ImageLoaderObject *self);
} ImageLoaderVtable;
struct ImageLoaderObject {
    s32 pad;
    ImageLoaderVtable *vtbl;
};

/* localdecomp:start func_L01_004838A0 */
extern void *pause_menu_exit_screen_004838A0(void);
extern s32 gui_screen_set_next(s32);

/* Menu action: queues the exit screen, leaving the pause menu. */
void pause_menu_action_exit(void) {
    gui_screen_set_next(pause_menu_exit_screen_004838A0());
}
/* localdecomp:end func_L01_004838A0 */

/* localdecomp:start func_L01_004838C8 */
extern u8 vidcomic_level_request[];
extern void *pause_menu_exit_screen(void);
extern s32 gui_screen_set_next(s32);

/* Menu action: sets the byte at `vidcomic_level_request` to 2 and leaves the pause menu. */
void pause_menu_action_vidcomic_request_2(void) {
    vidcomic_level_request[0] = 2;
    gui_screen_set_next(pause_menu_exit_screen());
}
/* localdecomp:end func_L01_004838C8 */

/* localdecomp:start func_L01_004838F8 */
extern u8 vidcomic_level_request[];
extern void *pause_menu_exit_screen(void);
extern s32 gui_screen_set_next(s32);

/* Menu action: sets the byte at `vidcomic_level_request` to 3 and leaves the pause menu. */
void pause_menu_action_vidcomic_request_3(void) {
    vidcomic_level_request[0] = 3;
    gui_screen_set_next(pause_menu_exit_screen());
}
/* localdecomp:end func_L01_004838F8 */
