#include "MainH.h"

AABB::AABB(Point2D center, Point2D extents)
{
	m_Center = center;
	m_Extents = extents;
}

ContainmentType AABB::Contains(AABB& otherAABB)
{
    // 충돌한 오브젝트의 좌표를 가져온다
    float minX = otherAABB.m_Center.x - otherAABB.m_Extents.x;
    float maxX = otherAABB.m_Center.x + otherAABB.m_Extents.x;
    float minY = otherAABB.m_Center.y + otherAABB.m_Extents.y;
    float maxY = otherAABB.m_Center.y - otherAABB.m_Extents.y;

    // 현재 AABB의 범위를 가져온다
    float thisMinX = m_Center.x - m_Extents.x;
    float thisMaxX = m_Center.x + m_Extents.x;
    float thisMinY = m_Center.y + m_Extents.y; 
    float thisMaxY = m_Center.y - m_Extents.y; 

    // 충돌한 오브젝트의 범위가 현재 AABB의 범위를 벗어나는지 확인한다
    if (maxX < thisMinX || minX > thisMaxX || maxY > thisMinY || minY < thisMaxY)
        return ContainmentType::Outside; // 외부
    else if (minX >= thisMinX && maxX <= thisMaxX && minY <= thisMinY && maxY >= thisMaxY)
        return ContainmentType::Inside; // 내부
    else
        return ContainmentType::Intersects; // 겹침
    return ContainmentType();
}

bool AABB::Intersects(AABB otherAABB)
{
    // AABB 간 충돌 판정
   // 두 AABB의 중심 사이의 거리가 두 AABB의 반경의 합보다 작으면 충돌로 판정
    float distanceX = abs(m_Center.x - otherAABB.m_Center.x);
    float distanceY = abs(m_Center.y - otherAABB.m_Center.y);

    float sumExtentsX = m_Extents.x + otherAABB.m_Extents.x;
    float sumExtentsY = m_Extents.y + otherAABB.m_Extents.y;

    return (distanceX < sumExtentsX) && (distanceY < sumExtentsY);
}

void AABB::Transform(AABB& selfAABB, AABB& otherAABB)    //
{
    selfAABB.m_Center = otherAABB.m_Center;
    selfAABB.m_Extents = otherAABB.m_Extents;
}
