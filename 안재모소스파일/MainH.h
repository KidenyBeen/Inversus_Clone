#pragma once

#include "targetver.h"
#define WIN32_LEAN_AND_MEAN             // 거의 사용되지 않는 내용을 Windows 헤더에서 제외합니다.
// Windows 헤더 파일
#include <Windows.h>
// C 런타임 헤더 파일입니다.
#include <stdlib.h>
#include <malloc.h>
#include <memory.h>
#include <tchar.h>
#include <math.h>
#include <cstdlib>
#include <cstdio>
#include <random>
#include <iostream>
#include <Mmsystem.h>
#pragma comment(lib, "winmm.lib")

#define FRAMEBUFFER_WIDTH		1040
#define FRAMEBUFFER_HEIGHT	600
#define PI 3.141592654f
#define DegreeToRadian(x)		float((x)*3.141592654f/180.0f)

class Point2D
{
public:
    Point2D() { }
    Point2D(float x, float y) { this->x = x; this->y = y; }
    ~Point2D() { }

    float						x = 0.0f;
    float						y = 0.0f;

};
enum class ContainmentType {Inside, Outside, Intersects};
class AABB  //AABB 충돌체 이걸 기준으로 모든 객체들의 충돌처리를 담당할 것. ==> Mesh 기준 모델 좌표계 충돌체도 설정할거고, GameObject 기준 모델 좌표계 또한 설정한다.
{
public:
    AABB() {};
    AABB(Point2D center,Point2D extents);
    virtual ~AABB() {};

    Point2D m_Center;  //AABB박스의 중심좌표
    Point2D m_Extents; //AABB박스의 반경 
    
    ContainmentType Contains(AABB& otherAABB);

    bool Intersects(AABB otherAABB);    //충돌판정.
    void Transform(AABB& selfAABB, AABB& otherAABB); //첫 번째 파라미터의 AABB를 두 번째 파라미터의 AABB의 값을 갖도록 만들어 준다.
};
namespace Vector2
{
    inline float Magnitude(Point2D& vec) {  //벡터의 크기
        return sqrt(vec.x * vec.x + vec.y * vec.y);
    }

    // 벡터를 단위 벡터(크기가 1인 벡터)로 정규화하는 함수
    inline Point2D normalize( Point2D& vec) {
        float mag = Magnitude(vec);
        if (mag > 0.0f) {
            return { vec.x / mag, vec.y / mag };
        }
        return vec; // 크기가 0인 경우 원래 벡터를 반환합니다.
    }

    // 두 벡터의 덧셈을 계산하는 함수
    inline Point2D Add(Point2D& vec1, Point2D& vec2) {
        return { vec1.x + vec2.x, vec1.y + vec2.y };
    }

    // 두 벡터의 뺄셈을 계산하는 함수
    inline Point2D Subtract( Point2D& vec1,  Point2D& vec2) {
        return { vec1.x - vec2.x, vec1.y - vec2.y };
    }
}

