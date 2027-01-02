#ifndef _TIFFDIR_
#define _TIFFDIR_

#define FIELD_SETLONGS 4

typedef struct {
    void* info;
    int count;
    void* value;
} TIFFTagValue;

typedef struct {
    unsigned long td_fieldsset[FIELD_SETLONGS];
    uint32 td_imagewidth;
    uint32 td_imagelength;
    uint32 td_imagedepth;
    uint32 td_tilewidth;
    uint32 td_tilelength;
    uint32 td_tiledepth;
    uint32 td_subfiletype;
    uint16 td_bitspersample;
    uint16 td_sampleformat;
    uint16 td_compression;
    uint16 td_photometric;
    uint16 td_threshholding;
    uint16 td_fillorder;
    uint16 td_orientation;
    uint16 td_samplesperpixel;
    uint32 td_rowsperstrip;
    uint16 td_minsamplevalue;
    uint16 td_maxsamplevalue;
    double td_sminsamplevalue;
    double td_smaxsamplevalue;
    float td_xresolution;
    float td_yresolution;
    uint16 td_resolutionunit;
    uint16 td_planarconfig;
    float td_xposition;
    float td_yposition;
    uint16 td_pagenumber[2];
    uint16* td_colormap[3];
    uint16 td_halftonehints[2];
    uint16 td_extrasamples;
    uint16* td_sampleinfo;
    tstrip_t td_stripsperimage;
    tstrip_t td_nstrips;
    uint32* td_stripoffset;
    uint32* td_stripbytecount;
    int td_stripbytecountsorted;
    uint16 td_nsubifd;
    uint32* td_subifd;
    uint16 td_ycbcrsubsampling[2];
    uint16 td_ycbcrpositioning;
    uint16* td_transferfunction[3];
    int td_inknameslen;
    char* td_inknames;
    int td_customValueCount;
    TIFFTagValue* td_customValues;
} TIFFDirectory;

#endif /* _TIFFDIR_ */
