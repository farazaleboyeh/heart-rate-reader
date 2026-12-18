#include "lvgl.h"
#include "esp_log.h"

static lv_obj_t *bpm_label = NULL;

void example_lvgl_demo_ui(lv_display_t *disp)
{
  // lv_display_set_rotation(disp, LV_DISPLAY_ROTATION_180);

  lv_obj_t *scr = lv_display_get_screen_active(disp);
  bpm_label = lv_label_create(scr);
  lv_label_set_long_mode(bpm_label, LV_LABEL_LONG_SCROLL_CIRCULAR); /* Circular scroll */
  lv_label_set_text(bpm_label, "--- BPM");
  /* Size of the screen (if you use rotation 90 or 270, please use
   * lv_display_get_vertical_resolution) */
  lv_obj_set_width(bpm_label, lv_display_get_horizontal_resolution(disp));
  lv_obj_align(bpm_label, LV_ALIGN_BOTTOM_RIGHT, -2, -2); // x_offset, y_offset
}

void update_hr_ui(int bpm)
{
  ESP_LOGI("UI", "update_hr_ui called: %d, bpm_label=%p", bpm, bpm_label);
  lv_label_set_text_fmt(bpm_label, "BPM: %d", bpm);
}
