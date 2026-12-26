#pragma once
#ifndef __TAG_RESOURCE_CACHE_PREDICTOR_H__
#define __TAG_RESOURCE_CACHE_PREDICTOR_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

class c_tag_resource_prediction_filter
{
public:
    virtual bool should_predict_through_tag(long tag_index) = 0;
};

/* ---------- prototypes */

extern void tag_resources_set_prediction_filter(c_tag_resource_prediction_filter * filter);

/* ---------- globals */

/* ---------- public code */

#endif // __TAG_RESOURCE_CACHE_PREDICTOR_H__

