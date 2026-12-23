// #include "lvgl.h"
// #include "esp_log.h"

// static lv_obj_t *bpm_text = NULL;
// static lv_obj_t *bpm_label = NULL;

// void example_lvgl_demo_ui(lv_display_t *disp)
// {
//   // lv_display_set_rotation(disp, LV_DISPLAY_ROTATION_180);

//   lv_obj_t *scr = lv_display_get_screen_active(disp);

//   lv_obj_set_flew_flow(scr, LV_FLEX_FLOW_COLUMN_REVERSE);
//   lv_obj_set_style_flex_main_place(scr, LV_FLEX_ALIGN_CENTER, 0);
//   lv_obj_set_style_flex_cross_place(scr, LV_FLEX_ALIGN_CENTER, 0);
//   lv_obj_set_style_flex_track_place(scr, LV_FLEX_ALIGN_CENTER, 0);
//   lv_obj_set_style_pad_column(scr, 0, 0);

//   bpm_label = lv_label_create(scr);
//   lv_label_set_text(bpm_label, "---");
//   lv_obj_set_width(bpm_label, lv_display_get_horizontal_resolution(disp));
//   // lv_obj_align(bpm_label, LV_ALIGN_BOTTOM_RIGHT, -2, -2); // x_offset, y_offset

//   bpm_text = lv_label_create(scr);
//   lv_label_set_text(bpm_text, "BPM");

//   lv_label_set_long_mode(bpm_label, LV_LABEL_LONG_SCROLL_CIRCULAR); 
// }

// void update_hr_ui(int bpm)
// {
//   ESP_LOGI("UI", "update_hr_ui called: %d, bpm_label=%p", bpm, bpm_label);
//   lv_label_set_text_fmt(bpm_label, "BPM: %d", bpm);
// }

#include "lvgl.h"
#include "esp_log.h"

static lv_obj_t *bpm_label = NULL;

void example_lvgl_demo_ui(lv_display_t *disp)
{
  // lv_display_set_rotation(disp, LV_DISPLAY_ROTATION_180);

  lv_obj_t *scr = lv_display_get_screen_active(disp);
  bpm_label = lv_label_create(scr);
  lv_label_set_long_mode(bpm_label, LV_LABEL_LONG_SCROLL_CIRCULAR); /* Circular scroll */
  lv_label_set_text(bpm_label, "BPM: ---");
  /* Size of the screen (if you use rotation 90 or 270, please use
   * lv_display_get_vertical_resolution) */
  lv_obj_set_width(bpm_label, lv_display_get_horizontal_resolution(disp));
  lv_obj_align(bpm_label, LV_ALIGN_BOTTOM_RIGHT, -2, -2); // x_offset, y_offset
}

void update_hr_ui(int bpm)
{
  if (bpm_label == NULL) {
        return;
    }

  ESP_LOGI("UI", "update_hr_ui called: %d, bpm_label=%p", bpm, bpm_label);
  lv_label_set_text_fmt(bpm_label, "BPM: %d", bpm);
}