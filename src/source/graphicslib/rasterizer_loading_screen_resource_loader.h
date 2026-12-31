#pragma once
#ifndef __RASTERIZER_LOADING_SCREEN_RESOURCE_LOADER_H__
#define __RASTERIZER_LOADING_SCREEN_RESOURCE_LOADER_H__

/* ---------- headers */

#ifndef USE_D3D_PIX_METHODS
#define USE_D3D_PIX_METHODS
#endif

#include <xtl.h>
#include <xgraphics.h>

/* ---------- constants */

const DWORD XPR2_MAGIC_VALUE = 0x58505232;
const DWORD RESOURCETYPE_TEXTURE = (('T' << 24) | ('X' << 16) | (0 << 8) | 0);

/* ---------- definitions */

struct RESOURCE
{
    DWORD dwType;
    DWORD dwOffset;
    DWORD dwSize;
    CHAR* strName;
};

struct XPR_HEADER
{
    DWORD dwMagic;
    DWORD dwHeaderSize;
    DWORD dwDataSize;
};

class PackedResource
{
protected:
    BYTE* m_pSysMemData;
    DWORD m_dwSysMemDataSize;

    BYTE* m_pVidMemData;
    DWORD m_dwVidMemDataSize;

    RESOURCE* m_pResourceTags;
    DWORD m_dwNumResourceTags;

    BOOL m_bInitialized;

public:
    PackedResource();
    ~PackedResource();

    HRESULT Create(const CHAR* strFilename);
    HRESULT Create(BYTE* pResourceData);
    VOID Destroy();

    BOOL Initialized() const;

    VOID GetResourceTags(DWORD* pdwNumResourceTags, RESOURCE** ppResourceTags) const;

    VOID* GetData(const CHAR* strName, DWORD* pdwSize = NULL) const;
};

/* ---------- prototypes */

void* __cdecl operator new[](size_t size);
void __cdecl operator delete[](void* ptr);

VOID* AllocateContiguousMemory(DWORD size, DWORD alignment, DWORD flags);
VOID FreeContiguousMemory(VOID* memory);

/* ---------- globals */

/* ---------- public code */

#endif // __RASTERIZER_LOADING_SCREEN_RESOURCE_LOADER_H__
