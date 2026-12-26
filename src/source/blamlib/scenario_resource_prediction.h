#pragma once
#ifndef __SCENARIO_RESOURCE_PREDICTION_H__
#define __SCENARIO_RESOURCE_PREDICTION_H__

/* ---------- headers */

#include "omaha\tag_files\tag_resource_cache_predictor.h"

/* ---------- constants */

/* ---------- definitions */

class c_scenario_tag_resource_prediction_filter : public c_tag_resource_prediction_filter
{
public:
    virtual bool should_predict_through_tag(long tag_index);
};

/* ---------- prototypes */

extern void scenario_resource_prediction_initialize(void);
extern void scenario_resource_prediction_dispose(void);

/* ---------- globals */

extern c_scenario_tag_resource_prediction_filter g_scenario_prediction_filter;

/* ---------- public code */

#endif // __SCENARIO_RESOURCE_PREDICTION_H__

