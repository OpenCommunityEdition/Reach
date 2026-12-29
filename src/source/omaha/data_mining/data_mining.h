#pragma once
#ifndef __DATA_MINING_H__
#define __DATA_MINING_H__

union real_point3d;
struct utf8;

class c_datamine
{
public:
    c_datamine(long arg1, char const * category, long arg3, ...);
    ~c_datamine(void);

    void additional_category(char const * category);
    void add_long(char const * name, long value);
    void add_float(char const * name, float value);
    void add_int64(char const * name, __int64 value);
    void add_string(char const * name, char const * value);
    void add_utf8_string(char const * name, utf8 const * value);
    void add_wchar_string(char const * name, wchar_t const * value);
    void add_point(char const * name, real_point3d const * point);
    void add_camera(void);
    void add_args(char const * format, char * arg_list);
    void commit(void);

private:
    unsigned char m_storage[0x618];
};

#endif // __DATA_MINING_H__
