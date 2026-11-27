#include "ui.h"
#include "scr_measure.h"
#include "lvgl.h"
#include "lvgl/screens.h"

void scr_measure_prepare(void)
{

}

void scr_measure_init(void)
{
  SCR_ADD_TO_GROUP(ui_scrMeasure_btnBack);
}

void scr_measure_deinit(void)
{
  SCR_CLEAR_GROUP();
}

void scr_measure_step(void)
{

}