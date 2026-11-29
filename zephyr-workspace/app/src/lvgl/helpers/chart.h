#ifndef HELPERS_CHART_H
#define HELPERS_CHART_H

#include "lvgl.h"

/** Widest trace supported, in pixel columns (the panel is 480 px wide) */
#define UI_TRACE_MAX_COLS 480

/** @brief How each column of a trace is drawn */
typedef enum ui_trace_mode {
  UI_TRACE_SPAN,  /**< From the column's lowest to highest value, like a scope */
  UI_TRACE_BARS,  /**< From the bottom edge up to the column's value, like a spectrum */
} ui_trace_mode_t;

/**
 * @brief A signal drawn into a chart as one filled run of pixels per column.
 *        Much cheaper than an LVGL line series: plain fills, no anti-aliasing,
 *        and only the columns inside the area being redrawn are touched.
 *        Keep it static, LVGL holds a pointer to it.
 */
typedef struct ui_trace {
  lv_obj_t *obj;                     /**< Chart drawn into */
  lv_obj_t *occluder;                /**< Opaque object that may cover part of it, or NULL */
  ui_trace_mode_t mode;
  lv_color_t color;
  uint16_t cols;                     /**< Columns holding data, 0 draws nothing */
  int16_t top[UI_TRACE_MAX_COLS];    /**< First row of each column, from the content top */
  int16_t bot[UI_TRACE_MAX_COLS];    /**< Last row of each column, inclusive */
} ui_trace_t;

/**
 * @brief Shrinks what LVGL redraws on every chart update to the chart itself.
 *        Undoes SquareLine's "overflow visible" workaround: an invisible
 *        outline padded 50 px, which grows the redrawn area by 50 px on every
 *        side (most of the screen), for axis scales that draw nothing.
 *        Call once from the screen's prepare().
 * @param chart Pointer to chart object
 * @param scales Axis scale children to hide, NULL entries are skipped
 * @param scale_count Number of entries in scales
 */
void ui_chart_trim_redraw_area(lv_obj_t *chart, lv_obj_t *const *scales, size_t scale_count);

/**
 * @brief Starts drawing a trace into a chart, between the chart's background
 *        and its children (grid lines stay on top). Call from the screen's
 *        prepare(), again whenever the chart object is rebuilt.
 * @param trace Trace state, cleared here
 * @param obj Chart (or any object) to draw into, within its content area
 * @param mode How columns are drawn
 * @param color Trace color
 */
void ui_trace_attach(ui_trace_t *trace, lv_obj_t *obj, ui_trace_mode_t mode, lv_color_t color);

/**
 * @brief Declares an opaque object that can slide over the chart, like a side
 *        menu. While it covers the chart's full height, updates only redraw
 *        the part of the chart left of it, instead of the chart plus
 *        everything on top of it.
 * @note The occluder must be fully opaque, or the chart behind it goes stale
 * @param trace Trace to configure
 * @param occluder Object to watch, NULL to always redraw the whole chart
 */
void ui_trace_set_occluder(ui_trace_t *trace, lv_obj_t *occluder);

/** @brief Changes the trace color and redraws it */
void ui_trace_set_color(ui_trace_t *trace, lv_color_t color);

/**
 * @brief Replaces the trace data and redraws it
 * @param trace Trace to update
 * @param lo Lowest value of each column, ignored (may be NULL) in UI_TRACE_BARS
 * @param hi Highest value of each column
 * @param cols Number of columns, at most the content width and UI_TRACE_MAX_COLS
 * @param range_min Value drawn at the bottom edge
 * @param range_max Value drawn at the top edge, values outside are clamped
 */
void ui_trace_set(ui_trace_t *trace, const int32_t *lo, const int32_t *hi, uint16_t cols,
                  int32_t range_min, int32_t range_max);

/** @return Number of columns available in the trace's content area */
uint16_t ui_trace_get_width(const ui_trace_t *trace);

#endif
