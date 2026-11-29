#include "chart.h"

#include <string.h>

/** Minimum height of a scope column, so flat stretches stay visible */
#define TRACE_MIN_THICKNESS 2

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

/** @brief Column of the trace data that pixel column x (from content left) shows */
static inline uint16_t trace_col(const ui_trace_t *t, int32_t x, int32_t width)
{
  return (uint16_t)((x * t->cols) / width);
}

static void trace_draw_cb(lv_event_t *e)
{
  ui_trace_t *t = lv_event_get_user_data(e);
  if (t->cols == 0) return;

  lv_layer_t *layer = lv_event_get_layer(e);
  lv_area_t content;
  lv_obj_get_content_coords(t->obj, &content);
  const int32_t width = lv_area_get_width(&content);
  if (width <= 0) return;

  // Only the columns and rows LVGL is redrawing in this pass
  const lv_area_t *clip = &layer->_clip_area;
  const int32_t x_first = LV_MAX(content.x1, clip->x1);
  const int32_t x_last  = LV_MIN(content.x2, clip->x2);

  lv_draw_fill_dsc_t dsc;
  lv_draw_fill_dsc_init(&dsc);
  dsc.color = t->color;
  dsc.opa = LV_OPA_COVER;

  for (int32_t x = x_first; x <= x_last; ) {
    const uint16_t col = trace_col(t, x - content.x1, width);
    // Merge neighbours with the same run into one fill: flat stretches and
    // the spectrum's floor become a handful of rectangles instead of hundreds
    int32_t x_end = x;
    while (x_end < x_last) {
      const uint16_t next = trace_col(t, x_end + 1 - content.x1, width);
      if (t->top[next] != t->top[col] || t->bot[next] != t->bot[col]) break;
      x_end++;
    }
    lv_area_t run = {
      .x1 = x,
      .y1 = LV_MAX(content.y1 + t->top[col], clip->y1),
      .x2 = x_end,
      .y2 = LV_MIN(content.y1 + t->bot[col], clip->y2),
    };
    if (run.y1 <= run.y2) lv_draw_fill(layer, &dsc, &run);
    x = x_end + 1;
  }
}

void ui_trace_attach(ui_trace_t *trace, lv_obj_t *obj, ui_trace_mode_t mode, lv_color_t color)
{
  memset(trace, 0, sizeof(*trace));
  trace->obj = obj;
  trace->mode = mode;
  trace->color = color;
  if (obj != NULL) {
    lv_obj_add_event_cb(obj, trace_draw_cb, LV_EVENT_DRAW_MAIN_END, trace);
  }
}

void ui_trace_set_occluder(ui_trace_t *trace, lv_obj_t *occluder)
{
  trace->occluder = occluder;
}

/** @brief Marks the visible part of the chart for redraw */
static void trace_invalidate(const ui_trace_t *t)
{
  if (t->obj == NULL) return;

  lv_area_t area;
  lv_obj_get_coords(t->obj, &area);

  if (t->occluder != NULL && !lv_obj_has_flag(t->occluder, LV_OBJ_FLAG_HIDDEN)) {
    lv_area_t cover;
    lv_obj_get_coords(t->occluder, &cover);
    // Only handled when it spans the chart's whole height, otherwise the
    // visible part isn't a single rectangle
    if (cover.y1 <= area.y1 && cover.y2 >= area.y2) {
      if (cover.x1 <= area.x1 && cover.x2 >= area.x2) return;      // Fully hidden
      if (cover.x1 > area.x1 && cover.x1 <= area.x2) area.x2 = cover.x1 - 1;
    }
  }
  lv_obj_invalidate_area(t->obj, &area);
}

void ui_trace_set_color(ui_trace_t *trace, lv_color_t color)
{
  trace->color = color;
  trace_invalidate(trace);
}

uint16_t ui_trace_get_width(const ui_trace_t *trace)
{
  if (trace->obj == NULL) return 0;
  int32_t width = lv_obj_get_content_width(trace->obj);
  return (uint16_t)LV_CLAMP(0, width, UI_TRACE_MAX_COLS);
}

/** @brief Row of value v, 0 at the top edge and height - 1 at the bottom */
static inline int16_t value_to_row(int32_t v, int32_t range_min, int32_t range_max, int32_t height)
{
  v = LV_CLAMP(range_min, v, range_max);
  return (int16_t)(((int64_t)(range_max - v) * (height - 1)) / (range_max - range_min));
}

void ui_trace_set(ui_trace_t *trace, const int32_t *lo, const int32_t *hi, uint16_t cols,
                  int32_t range_min, int32_t range_max)
{
  if (trace->obj == NULL || hi == NULL || range_max <= range_min) return;
  if (trace->mode == UI_TRACE_SPAN && lo == NULL) return;

  const int32_t height = lv_obj_get_content_height(trace->obj);
  cols = LV_MIN(cols, ui_trace_get_width(trace));
  if (height < TRACE_MIN_THICKNESS || cols == 0) return;

  for (uint16_t i = 0; i < cols; i++) {
    int16_t top = value_to_row(hi[i], range_min, range_max, height);
    int16_t bot;

    if (trace->mode == UI_TRACE_BARS) {
      bot = (int16_t)(height - 1);
    } else {
      bot = value_to_row(lo[i], range_min, range_max, height);
      // Join with the previous column, so steep edges stay one continuous line
      if (i > 0) {
        if (bot < trace->top[i - 1]) bot = trace->top[i - 1];
        if (top > trace->bot[i - 1]) top = trace->bot[i - 1];
      }
      if (bot - top + 1 < TRACE_MIN_THICKNESS) {
        bot = (int16_t)LV_MIN(top + TRACE_MIN_THICKNESS - 1, height - 1);
        top = (int16_t)(bot - TRACE_MIN_THICKNESS + 1);
      }
    }
    trace->top[i] = top;
    trace->bot[i] = bot;
  }
  trace->cols = cols;
  trace_invalidate(trace);
}
