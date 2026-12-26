#pragma once
#ifndef __ERROR_REPORT_DEFINITIONS_H__
#define __ERROR_REPORT_DEFINITIONS_H__

/* ---------- headers */

#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

/* ---------- definitions */

struct error_report_category
{
    char name[256];
    short report_type;
    unsigned short flags;
    short runtime_generation_flags;
    long runtime_unknown;
    s_tag_block reports;
};

/* ---------- prototypes */

extern bool postprocess_error_report(long tag_index, void * element, bool for_editor);

/* ---------- globals */

extern bool prune_error_geometry;

/* ---------- public code */

#endif // __ERROR_REPORT_DEFINITIONS_H__

