#pragma once
#ifndef __DEFLATE_H__
#define __DEFLATE_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

namespace ens
{
    class BDeflate
    {
    public:
        BDeflate(void);
        ~BDeflate(void);
        void init(void);
        int compress(unsigned char const * input, int * input_size, unsigned char * output, int * output_size, int finish, int search_depth, int strategy, int flags);

    private:
        unsigned long m_state[0x394A0 / sizeof(unsigned long)];
    };
}

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __DEFLATE_H__

