#pragma once
#ifndef __STIMULUS_H__
#define __STIMULUS_H__

extern __declspec(thread) struct s_data_array * stimulus_data;
extern void stimulus_remove(long stimulus_index);

#endif // __STIMULUS_H__
