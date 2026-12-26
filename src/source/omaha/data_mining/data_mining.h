#pragma once
#ifndef __DATA_MINING_H__
#define __DATA_MINING_H__

union real_point3d;

class c_datamine
{
public:
    c_datamine(long arg1, char const * category, long arg3, ...);
    ~c_datamine(void);

    void additional_category(char const * category);
    void add_long(char const * name, long value);
    void add_int64(char const * name, __int64 value);
    void add_string(char const * name, char const * value);
    void add_point(char const * name, real_point3d const * point);
    void add_args(char const * format, char * arg_list);

private:
    unsigned char m_storage[0x618];
};

#endif // __DATA_MINING_H__
