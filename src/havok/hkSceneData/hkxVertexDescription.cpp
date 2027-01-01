#define HK_SOURCE_ROOT "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\"
#include "havok/hkSceneData/hkxVertexDescription.h"

hkxVertexDescription::hkxVertexDescription(hkFinishLoadedObjectFlag flag)
    : m_decls(flag)
{
}

bool hkxVertexDescription::operator==(hkxVertexDescription const & other) const
{
    if (m_decls.getSize() == other.m_decls.getSize())
    {
        for (int i = 0; i < m_decls.getSize(); ++i)
        {
            if (m_decls[i].m_type != other.m_decls[i].m_type ||
                m_decls[i].m_usage != other.m_decls[i].m_usage ||
                m_decls[i].m_byteOffset != other.m_decls[i].m_byteOffset ||
                m_decls[i].m_byteStride != other.m_decls[i].m_byteStride)
            {
                return false;
            }
        }
        return true;
    }
    return false;
}
