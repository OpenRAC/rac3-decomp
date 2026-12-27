#include "common.h"
#include "names/levels/level_09.h"

/* localdecomp:start func_L09_00403E40 */
extern u8 camera_transform_tyhrranosis[];
__asm__(".extern D_L09_001E2B80, 16");
extern u8 *camera_classes_tyhrranosis;

typedef struct {
    /* 0x00 */ u8 pad_00[0x50];
    /* 0x50 */ u8 *unk_50;
} CameraSetClassDataByteTyhrranosisView;

typedef struct {
    /* 0x00 */ u8 pad_00[0x20];
    /* 0x20 */ u8 unk_20;
} CameraSetClassDataByteTyhrranosisData;

typedef struct {
    /* 0x00 */ u8 pad_00[0x1C];
    /* 0x1C */ u8 *unk_1C;
} CameraSetClassDataByteTyhrranosisEntry;

typedef struct {
    /* 0x00 */ u8 pad_00[0x84];
    /* 0x84 */ s16 entry_index;
} CameraSetClassDataByteTyhrranosisSource;




__asm__(".extern D_L09_001DF884, 16");

/* Writes value to byte +0x20 of the data of the `camera_classes_tyhrranosis` entry that the view record for
   player currently refers to (probably a setting of the active camera). */
void camera_set_class_data_byte_tyhrranosis(s32 player, s32 value) {
    CameraSetClassDataByteTyhrranosisView *view = camera_transform_tyhrranosis + player * 1120;
    CameraSetClassDataByteTyhrranosisSource *source = view->unk_50;
    s16 entry_index = source->entry_index;
    CameraSetClassDataByteTyhrranosisEntry *entry = (u8 *)((entry_index << 5) + (s32)camera_classes_tyhrranosis);
    CameraSetClassDataByteTyhrranosisData *data = entry->unk_1C;
    data->unk_20 = value;
}
/* localdecomp:end func_L09_00403E40 */
