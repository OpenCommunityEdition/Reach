#include <math.h>
#include <ppcintrinsics.h>
#include <stdlib.h>
#include <string.h>

#include "omaha\bitmaps\s3tc\s3tc.h"

extern bool assert_handle(char const * expression, char const * file, long line);
extern bool assert_is_debugger_present(void);
extern void assert_halt(void);
extern void byte_swap_memory(void * memory, long count, long code);

#ifndef VALID_INDEX
#define VALID_INDEX(index, count) ((index) >= 0 && (index) < (count))
#endif

#define S3TC_SOURCE_FILE "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\bitmaps\\s3tc\\s3tc.cpp"

#define s3tc_assert(line, expression) \
    do { \
        if (!(expression) && !assert_handle(#expression, S3TC_SOURCE_FILE, line)) \
        { \
            do { if (assert_is_debugger_present()) { __debugbreak(); } else { assert_halt(); } } while (0); \
        } \
    } while (0)

namespace HaloS3TC
{
    struct FCOLOR
    {
        float b;
        float g;
        float r;
        float a;
    };

    struct S3TCBlockRGBLayout
    {
        unsigned short c[2];
        unsigned int indices;
    };

    struct S3TCBlockAlpha4Layout
    {
        unsigned short alpha[4];
        S3TCBlockRGB rgb;
    };

    struct S3TCBlockAlpha3Layout
    {
        unsigned char alpha0;
        unsigned char alpha1;
        unsigned char bits[6];
        S3TCBlockRGB rgb;
    };

    static float luminance_weights[3] = { 0.0820f, 0.6094f, 0.3086f };
    static int index_map_4color[4] = { 0, 2, 3, 1 };
    static int index_map_3color[4] = { 0, 2, 1, 3 };

    void EncodeBlockRGBColorKey(S3TC_COLOR * const block, S3TCBlockRGB * encoded, unsigned char key_threshold);
    void ColorToFcolor(S3TC_COLOR const * color, FCOLOR * fcolor);
    void Square3x3(float (* const m)[3], float (* const out)[3]);
    void Quantize(FCOLOR * min_color, FCOLOR * max_color, S3TCBlockRGB * encoded, int opaque_count);
    void FcolorToColor(FCOLOR const * fcolor, S3TC_COLOR * color);
    void ColorToRGB(S3TC_COLOR const * color, unsigned short * rgb565);
    void RGBToColor(unsigned short const * rgb565, S3TC_COLOR * color);
    void ClipExtrema(FCOLOR * min_color, FCOLOR * max_color);
    void AllSame(S3TC_COLOR const * block, S3TCBlockRGB * encoded, unsigned short mask);
    void DecodeBlockRGB(S3TCBlockRGB const * encoded, S3TC_COLOR * const block, bool xenon);
    void EncodeBlockAlpha4(S3TC_COLOR * const block, S3TCBlockAlpha4 * encoded);
    void DecodeBlockAlpha4(S3TCBlockAlpha4 const * encoded, S3TC_COLOR * const block);
    void EncodeBlockAlpha3(S3TC_COLOR * const block, S3TCBlockAlpha3 * encoded);
    void DecodeBlockAlpha3(S3TCBlockAlpha3 const * encoded, S3TC_COLOR * const block);
    void DecodeBlockDXT5A__single_pixel(S3TCBlockDXT5A const * encoded, S3TC_COLOR * pixel, short u, short v);
    long decode_xenon_dxt5a_block_single_pixel_slow(unsigned char * const block, long u, long v);
    unsigned __int64 swap_bits_mask_shift(unsigned __int64 value, unsigned __int64 mask, long shift);

    void EncodeBlockRGB(S3TC_COLOR * const block, S3TCBlockRGB * encoded)
    {
        EncodeBlockRGBColorKey(block, encoded, 0);
    }

    void EncodeBlockRGBColorKey(S3TC_COLOR * const block, S3TCBlockRGB * encoded, unsigned char key_threshold)
    {
        float min_proj;
        {
            float proj;
            {
                unsigned short mask;
                {
                    int iter;
                    int i;
                    int j;
                    {
                        FCOLOR axis;
                        {
                            FCOLOR mean;
                            {
                                unsigned short bit;
                                {
                                    float length_sq;
                                    float max_proj;
                                    {
                                        FCOLOR min_color;
                                        {
                                            int opaque_count;
                                            int k;
                                            {
                                                FCOLOR fcolors[16];
                                                {
                                                    float cov[3][3];
                                                    {
                                                        FCOLOR max_color;
                                                        {
                                                            float max_diag;
                                                            {
                                                                int all_same;
                                                                int best_col;
                                                                {
                                                                    float trace;
                                                                    {
                                                                        float temp[3][3];

                                                                        mask = 0;
                                                                        if (encoded == 0)
                                                                        {
                                                                            return;
                                                                        }

                                                                        opaque_count = 0;
                                                                        for (i = 15; i >= 0; --i)
                                                                        {
                                                                            mask <<= 1;
                                                                            if (((unsigned char *)&block[i])[3] < key_threshold)
                                                                            {
                                                                                mask &= ~1;
                                                                            }
                                                                            else
                                                                            {
                                                                                mask |= 1;
                                                                                ++opaque_count;
                                                                            }
                                                                        }

                                                                        if (opaque_count == 0)
                                                                        {
                                                                            ((S3TCBlockRGBLayout *)encoded)->c[0] = 0;
                                                                            ((S3TCBlockRGBLayout *)encoded)->c[1] = 0xFFFF;
                                                                            ((S3TCBlockRGBLayout *)encoded)->indices = 0xFFFFFFFF;
                                                                            return;
                                                                        }

                                                                        all_same = 1;
                                                                        for (i = 0; i < 16; ++i)
                                                                        {
                                                                            if (all_same && i > 0)
                                                                            {
                                                                                if (block[i].r != block[i - 1].r ||
                                                                                    block[i].g != block[i - 1].g ||
                                                                                    block[i].b != block[i - 1].b)
                                                                                {
                                                                                    all_same = 0;
                                                                                }
                                                                            }
                                                                        }

                                                                        if (all_same)
                                                                        {
                                                                            AllSame(block, encoded, mask);
                                                                            return;
                                                                        }

                                                                        for (i = 0; i < 16; ++i)
                                                                        {
                                                                            ColorToFcolor(&block[i], &fcolors[i]);
                                                                        }

                                                                        for (j = 0; j < 3; ++j)
                                                                        {
                                                                            ((float *)&mean)[j] = 0.0f;
                                                                            bit = 1;
                                                                            for (i = 0; i < 16; ++i)
                                                                            {
                                                                                if (mask & bit)
                                                                                {
                                                                                    ((float *)&mean)[j] += ((float *)&fcolors[i])[j];
                                                                                }
                                                                                bit <<= 1;
                                                                            }
                                                                            ((float *)&mean)[j] /= (float)opaque_count;
                                                                        }

                                                                        for (j = 0; j < 3; ++j)
                                                                        {
                                                                            for (i = 0; i < 16; ++i)
                                                                            {
                                                                                ((float *)&fcolors[i])[j] -= ((float *)&mean)[j];
                                                                            }
                                                                        }

                                                                        for (j = 0; j < 3; ++j)
                                                                        {
                                                                            for (k = j; k < 3; ++k)
                                                                            {
                                                                                cov[j][k] = 0.0f;
                                                                                bit = 1;
                                                                                for (i = 0; i < 16; ++i)
                                                                                {
                                                                                    if (mask & bit)
                                                                                    {
                                                                                        cov[j][k] += ((float *)&fcolors[i])[j] * ((float *)&fcolors[i])[k];
                                                                                    }
                                                                                    bit <<= 1;
                                                                                }
                                                                            }
                                                                        }

                                                                        for (iter = 0; iter < 9; ++iter)
                                                                        {
                                                                            Square3x3(cov, temp);
                                                                            Square3x3(temp, cov);

                                                                            trace = cov[0][0] + cov[1][1] + cov[2][2];
                                                                            if (trace == 0.0f)
                                                                            {
                                                                                AllSame(block, encoded, mask);
                                                                                return;
                                                                            }
                                                                            else
                                                                            {
                                                                                trace = 3.0f / trace;
                                                                                for (j = 0; j < 3; ++j)
                                                                                {
                                                                                    for (k = j; k < 3; ++k)
                                                                                    {
                                                                                        cov[j][k] *= trace;
                                                                                    }
                                                                                }
                                                                            }
                                                                        }

                                                                        cov[1][0] = cov[0][1];
                                                                        cov[2][0] = cov[0][2];
                                                                        cov[2][1] = cov[1][2];

                                                                        max_diag = 0.0f;
                                                                        for (j = 0; j < 3; ++j)
                                                                        {
                                                                            if (cov[j][j] > max_diag)
                                                                            {
                                                                                max_diag = cov[j][j];
                                                                                best_col = j;
                                                                            }
                                                                        }

                                                                        max_diag = sqrt(max_diag);
                                                                        max_diag = 1.0f / max_diag;
                                                                        for (j = 0; j < 3; ++j)
                                                                        {
                                                                            ((float *)&axis)[j] = cov[j][best_col] * max_diag;
                                                                        }

                                                                        length_sq = 0.0f;
                                                                        for (j = 0; j < 3; ++j)
                                                                        {
                                                                            length_sq += ((float *)&axis)[j] * ((float *)&axis)[j];
                                                                        }

                                                                        if (length_sq == 0.0f)
                                                                        {
                                                                            AllSame(block, encoded, mask);
                                                                            return;
                                                                        }

                                                                        bit = 1;
                                                                        max_proj = -99999.0f;
                                                                        min_proj = 99999.0f;
                                                                        for (i = 0; i < 16; ++i)
                                                                        {
                                                                            if (mask & bit)
                                                                            {
                                                                                proj = 0.0f;
                                                                                for (j = 0; j < 3; ++j)
                                                                                {
                                                                                    proj += ((float *)&fcolors[i])[j] * ((float *)&axis)[j];
                                                                                }
                                                                                proj /= length_sq;
                                                                                if (proj < min_proj)
                                                                                {
                                                                                    min_proj = proj;
                                                                                }
                                                                                if (proj > max_proj)
                                                                                {
                                                                                    max_proj = proj;
                                                                                }
                                                                            }
                                                                            bit <<= 1;
                                                                        }

                                                                        for (j = 0; j < 3; ++j)
                                                                        {
                                                                            ((float *)&min_color)[j] = ((float *)&mean)[j] + min_proj * ((float *)&axis)[j];
                                                                            ((float *)&max_color)[j] = ((float *)&mean)[j] + max_proj * ((float *)&axis)[j];
                                                                        }

                                                                        ClipExtrema(&min_color, &max_color);
                                                                        Quantize(&min_color, &max_color, encoded, opaque_count);

                                                                        length_sq = 0.0f;
                                                                        for (j = 0; j < 3; ++j)
                                                                        {
                                                                            length_sq += (((float *)&max_color)[j] - ((float *)&min_color)[j]) *
                                                                                         (((float *)&max_color)[j] - ((float *)&min_color)[j]);
                                                                        }

                                                                        if (length_sq == 0.0f && opaque_count == 16)
                                                                        {
                                                                            AllSame(block, encoded, mask);
                                                                            return;
                                                                        }

                                                                        length_sq = (length_sq > 0.00001f) ? 0.00001f : length_sq;

                                                                        bit = 0x8000;
                                                                        for (i = 15; i >= 0; --i)
                                                                        {
                                                                            if (mask & bit)
                                                                            {
                                                                                proj = 0.0f;
                                                                                for (j = 0; j < 3; ++j)
                                                                                {
                                                                                    ((float *)&fcolors[i])[j] += ((float *)&mean)[j];
                                                                                    proj += (((float *)&fcolors[i])[j] - ((float *)&min_color)[j]) *
                                                                                            (((float *)&max_color)[j] - ((float *)&min_color)[j]);
                                                                                }
                                                                                proj /= length_sq;

                                                                                if (opaque_count == 16)
                                                                                {
                                                                                    proj *= 4.0f;
                                                                                    if (proj < 0.0f)
                                                                                    {
                                                                                        proj = 0.0f;
                                                                                    }
                                                                                    else if (proj >= 4.0f)
                                                                                    {
                                                                                        proj = 3.0f;
                                                                                    }
                                                                                    ((S3TCBlockRGBLayout *)encoded)->indices <<= 2;
                                                                                    ((S3TCBlockRGBLayout *)encoded)->indices |= index_map_4color[(int)proj];
                                                                                }
                                                                                else
                                                                                {
                                                                                    proj *= 3.0f;
                                                                                    if (proj < 0.0f)
                                                                                    {
                                                                                        proj = 0.0f;
                                                                                    }
                                                                                    else if (proj >= 3.0f)
                                                                                    {
                                                                                        proj = 2.0f;
                                                                                    }
                                                                                    ((S3TCBlockRGBLayout *)encoded)->indices <<= 2;
                                                                                    ((S3TCBlockRGBLayout *)encoded)->indices |= index_map_3color[(int)proj];
                                                                                }
                                                                            }
                                                                            else
                                                                            {
                                                                                ((S3TCBlockRGBLayout *)encoded)->indices <<= 2;
                                                                                ((S3TCBlockRGBLayout *)encoded)->indices |= 3;
                                                                            }
                                                                            bit >>= 1;
                                                                        }
                                                                    }
                                                                }
                                                            }
                                                        }
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }

    void ColorToFcolor(S3TC_COLOR const * color, FCOLOR * fcolor)
    {
        for (int i = 0; i < 3; ++i)
        {
            ((float *)fcolor)[i] = ((float)((unsigned char *)color)[i] * luminance_weights[i]) / 255.0f;
        }
    }

    void Square3x3(float (* const m)[3], float (* const out)[3])
    {
        out[0][0] = m[0][0] * m[0][0] + m[0][1] * m[0][1] + m[0][2] * m[0][2];
        out[0][1] = m[0][0] * m[0][1] + m[0][1] * m[1][1] + m[0][2] * m[1][2];
        out[0][2] = m[0][0] * m[0][2] + m[0][1] * m[1][2] + m[0][2] * m[2][2];
        out[1][1] = m[0][1] * m[0][1] + m[1][1] * m[1][1] + m[1][2] * m[1][2];
        out[1][2] = m[0][1] * m[0][2] + m[1][1] * m[1][2] + m[1][2] * m[2][2];
        out[2][2] = m[0][2] * m[0][2] + m[1][2] * m[1][2] + m[2][2] * m[2][2];
    }

    void Quantize(FCOLOR * min_color, FCOLOR * max_color, S3TCBlockRGB * encoded, int opaque_count)
    {
        S3TC_COLOR temp;
        unsigned short swap;

        FcolorToColor(min_color, &temp);
        ColorToRGB(&temp, &((S3TCBlockRGBLayout *)encoded)->c[0]);
        FcolorToColor(max_color, &temp);
        ColorToRGB(&temp, &((S3TCBlockRGBLayout *)encoded)->c[1]);

        if ((opaque_count == 16) ^ (((S3TCBlockRGBLayout *)encoded)->c[0] > ((S3TCBlockRGBLayout *)encoded)->c[1]))
        {
            swap = ((S3TCBlockRGBLayout *)encoded)->c[0];
            ((S3TCBlockRGBLayout *)encoded)->c[0] = ((S3TCBlockRGBLayout *)encoded)->c[1];
            ((S3TCBlockRGBLayout *)encoded)->c[1] = swap;
        }

        RGBToColor(&((S3TCBlockRGBLayout *)encoded)->c[0], &temp);
        ColorToFcolor(&temp, min_color);
        RGBToColor(&((S3TCBlockRGBLayout *)encoded)->c[1], &temp);
        ColorToFcolor(&temp, max_color);
    }

    void FcolorToColor(FCOLOR const * fcolor, S3TC_COLOR * color)
    {
        for (int i = 0; i < 3; ++i)
        {
            ((unsigned char *)color)[i] = (unsigned char)(int)((((float *)fcolor)[i] * 255.0f) / luminance_weights[i]);
        }
    }

    void ColorToRGB(S3TC_COLOR const * color, unsigned short * rgb565)
    {
        unsigned short component;
        unsigned short packed;

        component = color->r;
        component >>= 3;
        packed = (unsigned char)component;

        component = color->g;
        component >>= 2;
        packed <<= 6;
        packed |= (unsigned char)component;

        component = color->b;
        component >>= 3;
        packed <<= 5;
        packed |= (unsigned char)component;

        *rgb565 = packed;
    }

    void RGBToColor(unsigned short const * rgb565, S3TC_COLOR * color)
    {
        S3TC_COLOR decoded;
        unsigned short packed = *rgb565;

        decoded.b = (unsigned char)packed;
        packed >>= 5;
        decoded.g = (unsigned char)packed;
        packed >>= 6;
        decoded.r = (unsigned char)packed;

        decoded.b <<= 3;
        decoded.g <<= 2;
        decoded.r <<= 3;

        decoded.b |= decoded.b >> 5;
        decoded.g |= decoded.g >> 6;
        decoded.r |= decoded.r >> 5;

        *color = decoded;
    }

    void ClipExtrema(FCOLOR * min_color, FCOLOR * max_color)
    {
        float t;
        for (int i = 0; i < 3; ++i)
        {
            FCOLOR * target;
            if ((((float *)min_color)[i] < 0.0f) ^ (((float *)max_color)[i] < 0.0f))
            {
                t = -((float *)min_color)[i] / (((float *)max_color)[i] - ((float *)min_color)[i]);
                if (((float *)min_color)[i] < 0.0f)
                {
                    target = min_color;
                }
                else
                {
                    t -= 1.0f;
                    target = max_color;
                }
                target->r += t * (max_color->r - min_color->r);
                target->g += t * (max_color->g - min_color->g);
                target->b += t * (max_color->b - min_color->b);
            }

            if ((((float *)min_color)[i] > luminance_weights[i]) ^ (((float *)max_color)[i] > luminance_weights[i]))
            {
                t = (luminance_weights[i] - ((float *)min_color)[i]) / (((float *)max_color)[i] - ((float *)min_color)[i]);
                if (((float *)min_color)[i] > luminance_weights[i])
                {
                    target = min_color;
                }
                else
                {
                    t -= 1.0f;
                    target = max_color;
                }
                target->r += t * (max_color->r - min_color->r);
                target->g += t * (max_color->g - min_color->g);
                target->b += t * (max_color->b - min_color->b);
            }
        }
    }

    void AllSame(S3TC_COLOR const * block, S3TCBlockRGB * encoded, unsigned short mask)
    {
        S3TC_COLOR solid = block[0];
        ColorToRGB(&block[0], &((S3TCBlockRGBLayout *)encoded)->c[0]);
        ((S3TCBlockRGBLayout *)encoded)->c[1] = ((S3TCBlockRGBLayout *)encoded)->c[0];
        ((S3TCBlockRGBLayout *)encoded)->indices = 0;

        if (mask == 0xFFFF)
        {
            return;
        }
        {
            int i;
            unsigned short bit;
            unsigned int index_mask;
            for (i = 0, bit = 1, index_mask = 3; i < 16; ++i, bit <<= 1, index_mask <<= 2)
            {
                if ((mask & bit) == 0)
                {
                    ((S3TCBlockRGBLayout *)encoded)->indices |= index_mask;
                }
                else
                {
                    solid = block[i];
                }
            }
            ColorToRGB(&solid, &((S3TCBlockRGBLayout *)encoded)->c[0]);
            ((S3TCBlockRGBLayout *)encoded)->c[1] = ((S3TCBlockRGBLayout *)encoded)->c[0];
        }
    }

    void DecodeBlockRGB(S3TCBlockRGB const * encoded, S3TC_COLOR * const block, bool xenon)
    {
        if (encoded == 0)
        {
            memset(block, 0, sizeof(S3TC_COLOR) * 16);
            return;
        }

        int i;
        {
            int k;
            {
                S3TC_COLOR palette[4];
                {
                    bool three_color = xenon && ((S3TCBlockRGBLayout const *)encoded)->c[0] <= ((S3TCBlockRGBLayout const *)encoded)->c[1];

                    RGBToColor(&((S3TCBlockRGBLayout const *)encoded)->c[0], &palette[0]);
                    RGBToColor(&((S3TCBlockRGBLayout const *)encoded)->c[1], &palette[1]);

                    palette[0].a = palette[1].a = palette[2].a = 255;

                    if (!three_color)
                    {
                        for (i = 0; i < 3; ++i)
                        {
                            unsigned short c0 = ((unsigned char *)&palette[0])[i];
                            unsigned short c1 = ((unsigned char *)&palette[1])[i];
                            ((unsigned char *)&palette[2])[i] = (unsigned char)((2 * c0 + c1 + 1) / 3);
                            ((unsigned char *)&palette[3])[i] = (unsigned char)((c0 + 2 * c1 + 1) / 3);
                        }
                        palette[3].a = 255;
                    }
                    else
                    {
                        for (i = 0; i < 3; ++i)
                        {
                            unsigned short c0 = ((unsigned char *)&palette[0])[i];
                            unsigned short c1 = ((unsigned char *)&palette[1])[i];
                            ((unsigned char *)&palette[2])[i] = (unsigned char)((c0 + c1) / 2);
                            ((unsigned char *)&palette[3])[i] = 0;
                        }
                        palette[3].a = 0;
                    }
                }
                unsigned int indices = ((S3TCBlockRGBLayout const *)encoded)->indices;
                for (k = 0; k < 16; ++k)
                {
                    for (i = 0; i < 3; ++i)
                    {
                        ((unsigned char *)&block[k])[i] = ((unsigned char *)&palette[indices & 3])[i];
                    }
                    block[k].a = palette[indices & 3].a;
                    indices >>= 2;
                }
            }
        }
    }

    void DecodeBlockRGB__single_pixel(S3TCBlockRGB const * encoded, S3TC_COLOR * pixel, short u, short v, bool xenon)
    {
        if (encoded == 0)
        {
            memset(pixel, 0, sizeof(S3TC_COLOR));
            return;
        }

        S3TC_COLOR palette[4];
        {
            int i;
            {
                bool three_color = xenon && ((S3TCBlockRGBLayout const *)encoded)->c[0] <= ((S3TCBlockRGBLayout const *)encoded)->c[1];

                RGBToColor(&((S3TCBlockRGBLayout const *)encoded)->c[0], &palette[0]);
                RGBToColor(&((S3TCBlockRGBLayout const *)encoded)->c[1], &palette[1]);

                palette[0].a = palette[1].a = palette[2].a = 255;

                if (!three_color)
                {
                    for (i = 0; i < 3; ++i)
                    {
                        unsigned short c0 = ((unsigned char *)&palette[0])[i];
                        unsigned short c1 = ((unsigned char *)&palette[1])[i];
                        ((unsigned char *)&palette[2])[i] = (unsigned char)((2 * c0 + c1 + 1) / 3);
                        ((unsigned char *)&palette[3])[i] = (unsigned char)((c0 + 2 * c1 + 1) / 3);
                    }
                    palette[3].a = 255;
                }
                else
                {
                    for (i = 0; i < 3; ++i)
                    {
                        unsigned short c0 = ((unsigned char *)&palette[0])[i];
                        unsigned short c1 = ((unsigned char *)&palette[1])[i];
                        ((unsigned char *)&palette[2])[i] = (unsigned char)((c0 + c1) / 2);
                        ((unsigned char *)&palette[3])[i] = 0;
                    }
                    palette[3].a = 0;
                }

                s3tc_assert(777, u>=0 && u<=4);
                s3tc_assert(778, v>=0 && v<=4);

                v ^= 2;
                *pixel = palette[(((S3TCBlockRGBLayout const *)encoded)->indices >> (2 * u + 8 * v)) & 3];
            }
        }
    }

    void EncodeBlockAlpha4(S3TC_COLOR * const block, S3TCBlockAlpha4 * encoded)
    {
        unsigned short * row_bits;
        int row;
        int col;
        for (row = 0; row < 4; ++row)
        {
            row_bits = &((S3TCBlockAlpha4Layout *)encoded)->alpha[row];
            for (col = 3; col >= 0; --col)
            {
                *row_bits <<= 4;
                *row_bits |= (block[row * 4 + col].a >> 4) & 0xF;
            }
        }
        EncodeBlockRGB(block, &((S3TCBlockAlpha4Layout *)encoded)->rgb);
    }

    void DecodeBlockAlpha4(S3TCBlockAlpha4 const * encoded, S3TC_COLOR * const block)
    {
        DecodeBlockRGB(&((S3TCBlockAlpha4Layout const *)encoded)->rgb, block, false);
        int col;
        unsigned short row_bits;
        for (int row = 0; row < 4; ++row)
        {
            row_bits = ((S3TCBlockAlpha4Layout const *)encoded)->alpha[row];
            for (col = 0; col < 4; ++col)
            {
                block[row * 4 + col].a = (unsigned char)(((row_bits & 0xF) << 4) | (row_bits & 0xF));
                row_bits >>= 4;
            }
        }
    }

    long decode_xenon_dxt3a_block_single_pixel(S3TCBlockAlpha4 const * encoded, short u, short v)
    {
        int alpha = (((S3TCBlockAlpha4Layout const *)encoded)->alpha[v] >> (4 * u)) & 0xF;
        return (alpha << 4) | alpha;
    }

    void DecodeBlockAlpha4__single_pixel(S3TCBlockAlpha4 const * encoded, S3TC_COLOR * pixel, short u, short v)
    {
        DecodeBlockRGB__single_pixel(&((S3TCBlockAlpha4Layout const *)encoded)->rgb, pixel, u, v, false);
        unsigned short alpha = (((S3TCBlockAlpha4Layout const *)encoded)->alpha[v] >> (4 * u)) & 0xF;
        pixel->a = (unsigned char)((alpha << 4) | alpha);
    }

    void EncodeBlockAlpha3(S3TC_COLOR * const block, S3TCBlockAlpha3 * encoded)
    {
        unsigned char alpha_max;
        {
            int i;
            {
                int mode;
                unsigned char alpha_min;
                unsigned int packed = 0;

                alpha_min = block[0].a;
                alpha_max = alpha_min;

                for (i = 1; i < 16; ++i)
                {
                    if (block[i].a > alpha_max)
                    {
                        alpha_max = block[i].a;
                    }
                    if (block[i].a < alpha_min)
                    {
                        alpha_min = block[i].a;
                    }
                }

                if (alpha_max == 255 && alpha_min == 0)
                {
                    for (i = 0; i < 16; ++i)
                    {
                        if (block[i].a < alpha_max && block[i].a != 0)
                        {
                            alpha_max = block[i].a;
                        }
                        if (block[i].a > alpha_min && block[i].a != 255)
                        {
                            alpha_min = block[i].a;
                        }
                    }
                    if (alpha_max < alpha_min)
                    {
                        mode = 1;
                    }
                    else
                    {
                        mode = 0;
                        alpha_max = 255;
                        alpha_min = 0;
                    }
                }
                else
                {
                    mode = 0;
                }

                ((S3TCBlockAlpha3Layout *)encoded)->alpha0 = alpha_max;
                ((S3TCBlockAlpha3Layout *)encoded)->alpha1 = alpha_min;

                if (alpha_max != alpha_min)
                {
                    int steps;
                    {
                        int range = alpha_max - alpha_min;
                        int half_range = range >> 1;
                        steps = (mode == 0) ? 7 : 5;
                        for (i = 15; i >= 0; --i)
                        {
                            packed <<= 3;
                            if (mode != 0 && block[i].a == 0)
                            {
                                packed |= 6;
                            }
                            else if (mode != 0 && block[i].a == 255)
                            {
                                packed |= 7;
                            }
                            else
                            {
                                int index = alpha_max - block[i].a;
                                index = (index * steps + half_range) / range;
                                if (index >= steps)
                                {
                                    packed |= 1;
                                }
                                else if (index > 0)
                                {
                                    packed |= index + 1;
                                }
                            }

                            if ((i & 7) == 0)
                            {
                                if (i == 8)
                                {
                                    ((S3TCBlockAlpha3Layout *)encoded)->bits[3] = (unsigned char)packed;
                                    packed >>= 8;
                                    ((S3TCBlockAlpha3Layout *)encoded)->bits[4] = (unsigned char)packed;
                                    packed >>= 8;
                                    ((S3TCBlockAlpha3Layout *)encoded)->bits[5] = (unsigned char)packed;
                                }
                                else
                                {
                                    ((S3TCBlockAlpha3Layout *)encoded)->bits[0] = (unsigned char)packed;
                                    packed >>= 8;
                                    ((S3TCBlockAlpha3Layout *)encoded)->bits[1] = (unsigned char)packed;
                                    packed >>= 8;
                                    ((S3TCBlockAlpha3Layout *)encoded)->bits[2] = (unsigned char)packed;
                                }
                            }
                        }
                    }
                }
                else
                {
                    ((S3TCBlockAlpha3Layout *)encoded)->bits[5] = 0;
                    ((S3TCBlockAlpha3Layout *)encoded)->bits[4] = 0;
                    ((S3TCBlockAlpha3Layout *)encoded)->bits[3] = 0;
                    ((S3TCBlockAlpha3Layout *)encoded)->bits[2] = 0;
                    ((S3TCBlockAlpha3Layout *)encoded)->bits[1] = 0;
                    ((S3TCBlockAlpha3Layout *)encoded)->bits[0] = 0;
                }

                EncodeBlockRGB(block, &((S3TCBlockAlpha3Layout *)encoded)->rgb);
            }
        }
    }

    void DecodeBlockAlpha3(S3TCBlockAlpha3 const * encoded, S3TC_COLOR * const block)
    {
        int palette[8];
        {
            unsigned int packed = 0;
            int i;
            DecodeBlockRGB(&((S3TCBlockAlpha3Layout const *)encoded)->rgb, block, false);

            palette[0] = ((S3TCBlockAlpha3Layout const *)encoded)->alpha0;
            palette[1] = ((S3TCBlockAlpha3Layout const *)encoded)->alpha1;

            if (palette[0] > palette[1])
            {
                palette[2] = (6 * palette[0] + 1 * palette[1]) / 7;
                palette[3] = (5 * palette[0] + 2 * palette[1]) / 7;
                palette[4] = (4 * palette[0] + 3 * palette[1]) / 7;
                palette[5] = (3 * palette[0] + 4 * palette[1]) / 7;
                palette[6] = (2 * palette[0] + 5 * palette[1]) / 7;
                palette[7] = (1 * palette[0] + 6 * palette[1]) / 7;
            }
            else
            {
                palette[2] = (4 * palette[0] + 1 * palette[1]) / 5;
                palette[3] = (3 * palette[0] + 2 * palette[1]) / 5;
                palette[4] = (2 * palette[0] + 3 * palette[1]) / 5;
                palette[5] = (1 * palette[0] + 4 * palette[1]) / 5;
                palette[6] = 0;
                palette[7] = 255;
            }

            for (i = 0; i < 16; ++i)
            {
                if ((i & 7) == 0)
                {
                    if (i == 0)
                    {
                        packed = ((S3TCBlockAlpha3Layout const *)encoded)->bits[2];
                        packed <<= 8;
                        packed |= ((S3TCBlockAlpha3Layout const *)encoded)->bits[1];
                        packed <<= 8;
                        packed |= ((S3TCBlockAlpha3Layout const *)encoded)->bits[0];
                    }
                    else
                    {
                        packed = ((S3TCBlockAlpha3Layout const *)encoded)->bits[5];
                        packed <<= 8;
                        packed |= ((S3TCBlockAlpha3Layout const *)encoded)->bits[4];
                        packed <<= 8;
                        packed |= ((S3TCBlockAlpha3Layout const *)encoded)->bits[3];
                    }
                }

                block[i].a = (unsigned char)palette[packed & 7];
                packed >>= 3;
            }
        }
    }

    void DecodeBlockAlpha3__single_pixel(S3TCBlockAlpha3 const * encoded, S3TC_COLOR * pixel, short u, short v)
    {
        S3TCBlockAlpha3Layout swapped;
        memcpy(&swapped, encoded, 16);
        byte_swap_memory(&swapped, 4, -2);
        S3TCBlockAlpha3Layout const * alpha_block = &swapped;

        DecodeBlockRGB__single_pixel(&alpha_block->rgb, pixel, u, v, false);

        unsigned short palette[8];
        palette[0] = alpha_block->alpha0;
        palette[1] = alpha_block->alpha1;

        if (palette[0] > palette[1])
        {
            palette[2] = (unsigned short)((6 * palette[0] + palette[1]) / 7);
            palette[3] = (unsigned short)((5 * palette[0] + 2 * palette[1]) / 7);
            palette[4] = (unsigned short)((4 * palette[0] + 3 * palette[1]) / 7);
            palette[5] = (unsigned short)((3 * palette[0] + 4 * palette[1]) / 7);
            palette[6] = (unsigned short)((2 * palette[0] + 5 * palette[1]) / 7);
            palette[7] = (unsigned short)((palette[0] + 6 * palette[1]) / 7);
        }
        else
        {
            palette[2] = (unsigned short)((4 * palette[0] + palette[1]) / 5);
            palette[3] = (unsigned short)((3 * palette[0] + 2 * palette[1]) / 5);
            palette[4] = (unsigned short)((2 * palette[0] + 3 * palette[1]) / 5);
            palette[5] = (unsigned short)((palette[0] + 4 * palette[1]) / 5);
            palette[6] = 0;
            palette[7] = 255;
        }

        if (v < 2)
        {
            unsigned int packed = alpha_block->bits[0] | (alpha_block->bits[1] << 8) | (alpha_block->bits[2] << 16);
            pixel->a = (unsigned char)palette[(packed >> (3 * (u + 4 * v))) & 7];
        }
        else
        {
            unsigned int packed = alpha_block->bits[3] | (alpha_block->bits[4] << 8) | (alpha_block->bits[5] << 16);
            pixel->a = (unsigned char)palette[(packed >> (3 * (u + 4 * (v - 2)))) & 7];
        }
    }

    void DecodeBlockDXT5A__single_pixel(S3TCBlockDXT5A const * encoded, S3TC_COLOR * pixel, short u, short v)
    {
        unsigned short palette[8];
        palette[0] = encoded->data[0];
        palette[1] = encoded->data[1];

        if (palette[0] > palette[1])
        {
            palette[2] = (unsigned short)((6 * palette[0] + palette[1]) / 7);
            palette[3] = (unsigned short)((5 * palette[0] + 2 * palette[1]) / 7);
            palette[4] = (unsigned short)((4 * palette[0] + 3 * palette[1]) / 7);
            palette[5] = (unsigned short)((3 * palette[0] + 4 * palette[1]) / 7);
            palette[6] = (unsigned short)((2 * palette[0] + 5 * palette[1]) / 7);
            palette[7] = (unsigned short)((palette[0] + 6 * palette[1]) / 7);
        }
        else
        {
            palette[2] = (unsigned short)((4 * palette[0] + palette[1]) / 5);
            palette[3] = (unsigned short)((3 * palette[0] + 2 * palette[1]) / 5);
            palette[4] = (unsigned short)((2 * palette[0] + 3 * palette[1]) / 5);
            palette[5] = (unsigned short)((palette[0] + 4 * palette[1]) / 5);
            palette[6] = 0;
            palette[7] = 255;
        }

        if (v < 2)
        {
            unsigned int packed = encoded->data[2] | (encoded->data[3] << 8) | (encoded->data[4] << 16);
            pixel->a = (unsigned char)palette[(packed >> (3 * (u + 4 * v))) & 7];
        }
        else
        {
            unsigned int packed = encoded->data[5] | (encoded->data[6] << 8) | (encoded->data[7] << 16);
            pixel->a = (unsigned char)palette[(packed >> (3 * (u + 4 * (v - 2)))) & 7];
        }

        pixel->r = pixel->a;
        pixel->g = pixel->r;
        pixel->b = pixel->g;
    }

    long decode_xenon_dxt5a_block_single_pixel_slow(unsigned char * const block, long u, long v)
    {
        unsigned long alpha1;
        {
            long index;
            {
                unsigned int row_bits[4];
                long diff;
                {
                    unsigned long alpha0;
                    long result;
                    long palette[8];

                    s3tc_assert(1176, VALID_INDEX(u,4) && VALID_INDEX(v,4));

                    result = -1;
                    alpha1 = block[1];
                    alpha0 = block[0];
                    diff = alpha0 - alpha1;

                    row_bits[0] = block[3] + (block[2] << 8);
                    row_bits[1] = ((unsigned int)block[2] >> 4) + (block[5] << 4);
                    row_bits[2] = block[4] + (block[7] << 8);
                    row_bits[3] = ((unsigned int)block[7] >> 4) + (block[6] << 4);

                    palette[0] = alpha1;
                    palette[1] = alpha0;

                    if (diff <= 0)
                    {
                        for (long i = 2; i < 8; ++i)
                        {
                            palette[i] = alpha1 + (diff * (i - 1) + 3) / 7;
                        }
                    }
                    else
                    {
                        for (long i = 2; i < 6; ++i)
                        {
                            palette[i] = alpha1 + (diff * (i - 1) + 2) / 5;
                        }
                        palette[6] = 0;
                        palette[7] = 255;
                    }

                    index = (row_bits[v] >> (3 * u)) & 7;
                    result = palette[index];
                    return result;
                }
            }
        }
    }

    long decode_xenon_dxt5a_block_single_pixel(unsigned char * const block, long u, long v)
    {
        long chosen;
        long index;
        unsigned __int64 data;
        long diff;
        {
            long result;
            {
                long value5;
                long value7;
                {
                    long alpha0;
                    long alpha1;

                    data = *(unsigned __int64 *)block;
                    data = _byteswap_uint64(data);
                    data = swap_bits_mask_shift(data, 0x00FF00FF00FF00FFULL, 8);

                    alpha1 = (long)(data & 0xFF);
                    alpha0 = (long)((data >> 8) & 0xFF);
                    diff = alpha0 - alpha1;
                    index = (long)((data >> (3 * (4 * v + u) + 16)) & 7);

                    value7 = alpha1 + (diff * (index - 1) + 3) / 7;
                    value5 = alpha1 + (diff * (index - 1) + 2) / 5;
                    value5 = (index == 6) ? 0 : value5;
                    value5 = (index == 7) ? 255 : value5;

                    chosen = (diff < 0) ? value7 : value5;
                    result = (index == 0) ? alpha1 : chosen;
                    result = (index == 1) ? alpha0 : result;
                    return result;
                }
            }
        }
    }

    unsigned __int64 swap_bits_mask_shift(unsigned __int64 value, unsigned __int64 mask, long shift)
    {
        unsigned __int64 swapped = (value ^ (value >> shift)) & mask;
        unsigned __int64 result = value ^ (swapped | (swapped << shift));
        return result;
    }
}
