#include "blamlib\minidump_helper.h"

#include <stdlib.h>
#include <string.h>

unsigned char bytes_swap(unsigned char value)
{
    return value;
}

unsigned short bytes_swap(unsigned short value)
{
    return _byteswap_ushort(value);
}

unsigned int bytes_swap(unsigned int value)
{
    unsigned long result = _byteswap_ulong(value);
    return result;
}

unsigned long bytes_swap(unsigned long value)
{
    return _byteswap_ulong(value);
}

unsigned __int64 bytes_swap(unsigned __int64 value)
{
    return _byteswap_uint64(value);
}

signed char bytes_swap(signed char value)
{
    return value;
}

short bytes_swap(short value)
{
    unsigned short result = _byteswap_ushort(value);
    return static_cast<short>(result);
}

int bytes_swap(int value)
{
    unsigned long result = _byteswap_ulong(value);
    return static_cast<int>(result);
}

long bytes_swap(long value)
{
    unsigned long result = _byteswap_ulong(value);
    return static_cast<long>(result);
}

__int64 bytes_swap(__int64 value)
{
    unsigned __int64 result = _byteswap_uint64(value);
    return static_cast<__int64>(result);
}

void bytes_swap(unsigned short * value)
{
    if (value)
    {
        while (*value)
        {
            *value = _byteswap_ushort(*value);
            ++value;
        }
    }
}

void bytes_swap(wchar_t * value)
{
    bytes_swap(reinterpret_cast<unsigned short *>(value));
}

float bytes_swap(float value)
{
    unsigned long result = _byteswap_ulong(reinterpret_cast<unsigned long &>(value));
    return reinterpret_cast<float &>(result);
}

double bytes_swap(double value)
{
    unsigned __int64 result = _byteswap_uint64(reinterpret_cast<unsigned __int64 &>(value));
    return reinterpret_cast<double &>(result);
}

__int64 convert_32bit_address_to_64bit_value(void const * address)
{
    return reinterpret_cast<long>(address);
}

bool ansi_to_wide(char const * source, unsigned short * destination, long capacity)
{
    bool result = false;
    long index = 0;
    if (source && destination && capacity > 0)
    {
        while (index < capacity - 1 && *source)
        {
            *destination = static_cast<unsigned short>(*source);
            ++destination;
            ++source;
            ++index;
        }
        *destination = 0;
        result = true;
    }
    return result;
}

bool ansi_to_wide(char const * source, wchar_t * destination, long capacity)
{
    return ansi_to_wide(source, reinterpret_cast<unsigned short *>(destination), capacity);
}

bool is_bad_read_ptr(void const * pointer, unsigned long byte_count)
{
    bool bad_pointer = false;
    unsigned long read_size = 0;
    unsigned long const read_sizes[] = { 8, 4, 2, 1 };
    for (unsigned long index = 0; index < sizeof(read_sizes) / sizeof(read_sizes[0]); ++index)
    {
        if (byte_count % read_sizes[index] == 0)
        {
            read_size = read_sizes[index];
            break;
        }
    }
    if (read_size > 0)
    {
        unsigned __int64 read_buffer = 0;
        unsigned char const * read_address = static_cast<unsigned char const *>(pointer);
        __try
        {
            for (unsigned long index = 0; index < byte_count / read_size; ++index)
                memmove(&read_buffer, read_address + index * read_size, read_size);
        }
        __except (1)
        {
            bad_pointer = true;
        }
    }
    else
    {
        bad_pointer = true;
    }
    return bad_pointer;
}
