#include "havok/hkSceneData/hkAlignSceneToNodeOptions.h"

hkAlignSceneToNodeOptions::hkAlignSceneToNodeOptions()
{
}

hkAlignSceneToNodeOptions::hkAlignSceneToNodeOptions(hkFinishLoadedObjectFlag flag)
    : hkReferencedObject(flag), m_nodeName(flag)
{
}

hkStringPtr const & hkAlignSceneToNodeOptions::getNodeName()
{
    return m_nodeName;
}

void hkAlignSceneToNodeOptions::setNodeName(char const * name)
{
    m_nodeName = name;
}
