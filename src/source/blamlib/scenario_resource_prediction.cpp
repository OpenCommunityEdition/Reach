/* ---------- headers */

#include "blamlib\scenario_resource_prediction.h"

#include "omaha\cache\predicted_resources.h"

/* ---------- globals */

c_scenario_tag_resource_prediction_filter g_scenario_prediction_filter;

/* ---------- public code */

void scenario_resource_prediction_initialize(void)
{
    tag_resources_set_prediction_filter(&g_scenario_prediction_filter);
}

void scenario_resource_prediction_dispose(void)
{
    tag_resources_set_prediction_filter(NULL);
}

bool c_scenario_tag_resource_prediction_filter::should_predict_through_tag(long tag_index)
{
    return predicted_resources_can_predict_through_tag(tag_index);
}
