#pragma once
#ifndef __MAIN_PREDICT_H__
#define __MAIN_PREDICT_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

struct s_tag_resource;

class c_tag_resource_collector
{
public:
    virtual long find_or_add_resource_molecule(long, long, long) = 0;
    virtual bool predict_molecule(long molecule_index) = 0;
    virtual void begin_prediction_molecule(long molecule_index) = 0;
    virtual void end_prediction_molecule(void) = 0;
    virtual void add_resource(s_tag_resource const * resource) = 0;
    virtual void add_tag(long tag_index) = 0;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __MAIN_PREDICT_H__

