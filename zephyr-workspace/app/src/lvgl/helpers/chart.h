#ifndef HELPERS_CHART_H
#define HELPERS_CHART_H

#include "lvgl.h"

/**
 * @brief Binds the internal scaled buffer as the chart's external Y array.
 *        Call once from the screen's prepare() before data starts flowing.
 * @param chart Pointer to chart object
 * @param count Number of points the chart is configured for
 */
void ui_chart_bind_ext_array(lv_obj_t *chart, uint16_t count);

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
 * @brief Called to update chart values — writes scaled data then refreshes.
 * @param chart Pointer to chart to update
 * @param points Data points in Y axis
 * @param count Number of data points
 */
void ui_chart_push_data(lv_obj_t *chart, const uint16_t *points, uint16_t count);

/**
 * @brief Updates chart from a float array, scaling each value by `scale`
 * @param chart   Pointer to chart object
 * @param points  Float magnitudes (expected range 0..1)
 * @param count   Number of points (max 1024)
 * @param scale   Multiplier to map into chart Y range
 */
void ui_chart_push_float_data(lv_obj_t *chart, const float *points, uint16_t count, float scale);

#endif