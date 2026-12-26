#pragma once
#ifndef __INFLATE_H__
#define __INFLATE_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

namespace ens
{
    class __declspec(align(8)) BInflate
    {
    public:
        BInflate(void);
        ~BInflate(void);
        void init(bool unbuffered, bool raw);
        void deinit(void);
        int decompress(unsigned char const * input, int * input_size, unsigned char * output, int * output_size, bool finish, bool flush, unsigned char * output_start);

    private:
        unsigned char m_state[0x9830];
    };
}

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __INFLATE_H__

