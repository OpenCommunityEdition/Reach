/* ---------- headers */

#include "graphicslib\rasterizer_loading_screen_resource_loader.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

PackedResource::PackedResource()
{
    m_pSysMemData = NULL;
    m_dwSysMemDataSize = 0;
    m_pVidMemData = NULL;
    m_dwVidMemDataSize = 0;
    m_pResourceTags = NULL;
    m_dwNumResourceTags = 0;
    m_bInitialized = FALSE;
}

PackedResource::~PackedResource()
{
    Destroy();
}

VOID* PackedResource::GetData(const CHAR* strName, DWORD* pdwSize) const
{
    if (m_pResourceTags == NULL || strName == NULL)
    {
        return NULL;
    }

    for (DWORD i = 0; i < m_dwNumResourceTags; i++)
    {
        if (!_stricmp(strName, m_pResourceTags[i].strName))
        {
            if (pdwSize != NULL)
            {
                *pdwSize = m_pResourceTags[i].dwSize;
            }
            return &m_pSysMemData[m_pResourceTags[i].dwOffset];
        }
    }

    return NULL;
}

VOID* AllocateContiguousMemory(DWORD size, DWORD alignment, DWORD flags)
{
    return XMemAlloc(size, MAKE_XALLOC_ATTRIBUTES(0, 0, 0, 0, eXALLOCAllocatorId_GameMax, alignment, flags, 0, XALLOC_MEMTYPE_PHYSICAL));
}

HRESULT PackedResource::Create(BYTE* pResourceData)
{
    BYTE* pBuffer = pResourceData;
    XPR_HEADER xprh;

    memcpy(&xprh, pBuffer, sizeof(XPR_HEADER));
    pBuffer += sizeof(XPR_HEADER);

    if (xprh.dwMagic != XPR2_MAGIC_VALUE)
    {
        return E_FAIL;
    }

    m_dwSysMemDataSize = xprh.dwHeaderSize;
    m_dwVidMemDataSize = xprh.dwDataSize;

    m_pVidMemData = (BYTE*)AllocateContiguousMemory(m_dwVidMemDataSize, 2048, XALLOC_MEMPROTECT_WRITECOMBINE);
    if (m_pVidMemData == NULL)
    {
        m_dwSysMemDataSize = 0;
        m_dwVidMemDataSize = 0;
        m_pSysMemData = NULL;
        return E_FAIL;
    }

    m_pSysMemData = pBuffer;
    pBuffer += m_dwSysMemDataSize;

    memcpy(m_pVidMemData, pBuffer, m_dwVidMemDataSize);
    pBuffer += m_dwVidMemDataSize;

    m_dwNumResourceTags = *(DWORD*)(m_pSysMemData + 0);
    m_pResourceTags = (RESOURCE*)(m_pSysMemData + 4);

    for (DWORD i = 0; i < m_dwNumResourceTags; i++)
    {
        m_pResourceTags[i].strName = (CHAR*)(m_pSysMemData + (DWORD)m_pResourceTags[i].strName);

        if ((m_pResourceTags[i].dwType & 0xFFFF0000) == RESOURCETYPE_TEXTURE)
        {
            D3DTexture* pTexture = (D3DTexture*)(m_pSysMemData + m_pResourceTags[i].dwOffset);
            XGOffsetBaseTextureAddress(pTexture, m_pVidMemData, m_pVidMemData);
            PIXSetTextureName(pTexture, m_pResourceTags[i].strName);
        }
    }

    m_bInitialized = TRUE;
    return S_OK;
}

HRESULT PackedResource::Create(const CHAR* strFilename)
{
    HANDLE hFile = CreateFileA(strFilename, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_READONLY, NULL);
    if (hFile == INVALID_HANDLE_VALUE)
    {
        return E_FAIL;
    }

    XPR_HEADER xprh;
    DWORD dwNumBytesRead;

    if (!ReadFile(hFile, &xprh, sizeof(XPR_HEADER), &dwNumBytesRead, NULL))
    {
        CloseHandle(hFile);
        return E_FAIL;
    }

    if (xprh.dwMagic != XPR2_MAGIC_VALUE)
    {
        CloseHandle(hFile);
        return E_FAIL;
    }

    m_dwSysMemDataSize = xprh.dwHeaderSize;
    m_dwVidMemDataSize = xprh.dwDataSize;

    m_pSysMemData = new BYTE[m_dwSysMemDataSize];
    if (m_pSysMemData == NULL)
    {
        m_dwSysMemDataSize = 0;
        return E_FAIL;
    }

    m_pVidMemData = (BYTE*)AllocateContiguousMemory(m_dwVidMemDataSize, 2048, XALLOC_MEMPROTECT_WRITECOMBINE);
    if (m_pVidMemData == NULL)
    {
        m_dwSysMemDataSize = 0;
        m_dwVidMemDataSize = 0;
        delete[] m_pSysMemData;
        m_pSysMemData = NULL;
        return E_FAIL;
    }

    if (!ReadFile(hFile, m_pSysMemData, m_dwSysMemDataSize, &dwNumBytesRead, NULL) ||
        !ReadFile(hFile, m_pVidMemData, m_dwVidMemDataSize, &dwNumBytesRead, NULL))
    {
        CloseHandle(hFile);
        return E_FAIL;
    }

    CloseHandle(hFile);

    m_dwNumResourceTags = *(DWORD*)(m_pSysMemData + 0);
    m_pResourceTags = (RESOURCE*)(m_pSysMemData + 4);

    for (DWORD i = 0; i < m_dwNumResourceTags; i++)
    {
        m_pResourceTags[i].strName = (CHAR*)(m_pSysMemData + (DWORD)m_pResourceTags[i].strName);

        if ((m_pResourceTags[i].dwType & 0xFFFF0000) == RESOURCETYPE_TEXTURE)
        {
            D3DTexture* pTexture = (D3DTexture*)(m_pSysMemData + m_pResourceTags[i].dwOffset);
            XGOffsetBaseTextureAddress(pTexture, m_pVidMemData, m_pVidMemData);
            PIXSetTextureName(pTexture, m_pResourceTags[i].strName);
        }
    }

    m_bInitialized = TRUE;
    return S_OK;
}

VOID PackedResource::GetResourceTags(DWORD* pdwNumResourceTags, RESOURCE** ppResourceTags) const
{
    if (pdwNumResourceTags)
    {
        *pdwNumResourceTags = m_dwNumResourceTags;
    }

    if (ppResourceTags)
    {
        *ppResourceTags = m_pResourceTags;
    }
}

VOID PackedResource::Destroy()
{
    delete[] m_pSysMemData;
    m_pSysMemData = NULL;
    m_dwSysMemDataSize = 0;

    if (m_pVidMemData != NULL)
    {
        FreeContiguousMemory(m_pVidMemData);
    }
    m_pVidMemData = NULL;
    m_dwVidMemDataSize = 0;

    m_pResourceTags = NULL;
    m_dwNumResourceTags = 0;

    m_bInitialized = FALSE;
}

VOID FreeContiguousMemory(VOID* memory)
{
    XMemFree(memory, MAKE_XALLOC_ATTRIBUTES(0, 0, 0, 0, eXALLOCAllocatorId_GameMax, 0, 0, 0, XALLOC_MEMTYPE_PHYSICAL));
}

BOOL PackedResource::Initialized() const
{
    return m_bInitialized;
}

/* ---------- private code */

/* ---------- reverse engineering */
