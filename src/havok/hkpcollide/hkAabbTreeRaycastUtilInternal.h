#pragma once
#ifndef __HKAABBTREERAYCASTUTILINTERNAL_H__
#define __HKAABBTREERAYCASTUTILINTERNAL_H__

#ifdef HK_AABB_TREE_RAYCAST_UTIL_INTERNAL

template<typename Aabb, typename hkIdxType>
struct Task
{
    typename hkAabbTree<Aabb, hkIdxType>::Node m_node;
    typename hkAabbTree<Aabb, hkIdxType>::Node const * m_skipNode;
    int m_activeStackIdx;
    int m_numRays;
};

#endif // HK_AABB_TREE_RAYCAST_UTIL_INTERNAL

#endif // __HKAABBTREERAYCASTUTILINTERNAL_H__
