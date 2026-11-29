#include "chart.h"

static int32_t s_scaled[CONFIG_ADC_SAMPLES];
static int32_t s_scaled_fft[CONFIG_FFT_BINS];

void ui_chart_bind_ext_array(lv_obj_t *chart, uint16_t count) {
  if (chart == NULL) return;
  lv_chart_series_t *ser = lv_chart_get_series_next(chart, NULL);
  if (ser == NULL) return;
  for (uint16_t i = 0; i < count; i++) s_scaled[i] = LV_CHART_POINT_NONE;
  lv_chart_set_series_ext_y_array(chart, ser, s_scaled);
}

void ui_chart_trim_redraw_area(lv_obj_t *chart, lv_obj_t *const *scales, size_t scale_count) {
  if (chart == NULL) return;
  // Scales have no ticks and no labels, they only cost layout and draw passes
  for (size_t i = 0; i < scale_count; i++) {
    if (scales[i] != NULL) lv_obj_add_flag(scales[i], LV_OBJ_FLAG_HIDDEN);
  }
  lv_obj_remove_flag(chart, LV_OBJ_FLAG_OVERFLOW_VISIBLE);
  lv_obj_set_style_outline_width(chart, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_outline_pad(chart, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
}

void ui_chart_push_data(lv_obj_t *chart, const uint16_t *points, uint16_t count) {
  if (chart == NULL) return;
  lv_chart_series_t *ser = lv_chart_get_series_next(chart, NULL);
  if (ser == NULL) return;
  for (uint16_t i = 0; i < count; i++) {
    s_scaled[i] = (int32_t)points[i] * 500 / 4095 - 250;
  }
  lv_chart_refresh(chart);
}

void ui_chart_push_float_data(lv_obj_t *chart, const float *points, uint16_t count, float scale) {
  if (chart == NULL) return;
  lv_chart_series_t *ser = lv_chart_get_series_next(chart, NULL);
  if (ser == NULL) return;
  if (count > CONFIG_FFT_BINS) count = CONFIG_FFT_BINS;
  for (uint16_t i = 0; i < count; i++) {
    s_scaled_fft[i] = (int32_t)(points[i] * scale);
  }
  lv_chart_set_series_ext_y_array(chart, ser, s_scaled_fft);
  lv_chart_refresh(chart);
}