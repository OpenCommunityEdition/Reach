#define HK_SOURCE_ROOT "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\"

#include "havok/hkSceneData/hkxNode.h"
#include "havok/hkbase/hkString.h"

hkxNode::~hkxNode()
{
}

hkxNode * hkxNode::findChildByName(char const * name) const
{
    if (!name)
    {
        return HK_NULL;
    }
    for (int i = 0; i < m_children.getSize(); ++i)
    {
        hkxNode * child = m_children[i];
        if (child->m_name && hkString::strCasecmp(child->m_name, name) == 0)
        {
            return child;
        }
    }
    return HK_NULL;
}

hkxNode * hkxNode::findDescendantByName(char const * name) const
{
    if (!name)
    {
        return HK_NULL;
    }
    for (int i = 0; i < m_children.getSize(); ++i)
    {
        hkxNode * child = m_children[i];
        if (child->m_name && hkString::strCasecmp(child->m_name, name) == 0)
        {
            return child;
        }
        else
        {
            hkxNode * descendant = child->findDescendantByName(name);
            if (descendant)
            {
                return descendant;
            }
        }
    }
    return HK_NULL;
}

hkResult hkxNode::getPathToNode(hkxNode const * node, hkArray<hkxNode const *> & path) const
{
    path.pushBack(this);
    if (this == node)
    {
        return HK_SUCCESS;
    }

    hkResult result = HK_FAILURE;
    for (int i = 0; i < m_children.getSize(); ++i)
    {
        result = m_children[i]->getPathToNode(node, path);
        if (result == HK_SUCCESS)
        {
            break;
        }
    }
    if (result != HK_SUCCESS)
    {
        path.popBack();
    }
    return result;
}

hkRefVariant hkxNode::findVariantByObject(hkReferencedObject const * object) const
{
    if (m_object.m_object == object)
    {
        return m_object;
    }
    for (int i = 0; i < m_children.getSize(); ++i)
    {
        hkRefVariant variant = m_children[i]->findVariantByObject(object);
        if (variant.m_object)
        {
            return variant;
        }
    }
    return HK_NULL;
}

void hkxNode::replaceAllObjects(hkReferencedObject const * oldObject, hkReferencedObject const * newObject)
{
    if (m_object.m_object == oldObject)
    {
        m_object = newObject;
    }
    for (int i = 0; i < m_children.getSize(); ++i)
    {
        m_children[i]->replaceAllObjects(oldObject, newObject);
    }
}

int hkxNode::getNumDescendants() const
{
    int count = m_children.getSize();
    for (int i = 0; i < m_children.getSize(); ++i)
    {
        count += m_children[i]->getNumDescendants();
    }
    return count;
}

hkRefVariant::hkRefVariant(hkReferencedObject const * object)
    : m_object(const_cast<hkReferencedObject *>(object))
{
}

void hkRefVariant::operator=(hkReferencedObject const * object)
{
    if (m_object.val() != object)
    {
        m_object = const_cast<hkReferencedObject *>(object);
    }
}
