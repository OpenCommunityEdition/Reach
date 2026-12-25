#ifndef __RANDOM_MATH_H__
#define __RANDOM_MATH_H__
#pragma once

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

extern void random_seed_allow_use(void);
extern void random_seed_disallow_use(void);
extern unsigned long * get_local_random_seed_address(void);
extern unsigned long * get_random_seed_address(void);
extern unsigned long generate_random_seed(void);
extern unsigned short _random(unsigned long * seed, char const * purpose, char const * file, unsigned long line);
extern bool _random_boolean(unsigned long * seed, char const * purpose, char const * file, unsigned long line);
extern short _random_range(unsigned long * seed, char const * purpose, char const * file, unsigned long line, short min, short max);
extern float _real_random(unsigned long * seed, char const * purpose, char const * file, unsigned long line);
extern float _real_random_range(unsigned long * seed, char const * purpose, char const * file, unsigned long line, float min, float max);

#endif // __RANDOM_MATH_H__
