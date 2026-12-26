#pragma once
#ifndef __CSERIES_EVENTS_H__
#define __CSERIES_EVENTS_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

struct s_file_reference;

/* ---------- prototypes */

extern s_file_reference * create_report_file_reference(s_file_reference * reference, char const * filename, bool use_reports_directory);
extern void events_disable_suppression(bool disable);

/* ---------- globals */

/* ---------- public code */

#endif // __CSERIES_EVENTS_H__

