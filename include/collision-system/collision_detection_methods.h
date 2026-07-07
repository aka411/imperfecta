#pragma once
#include <collision-system/geometry.h>
#include <collision-system/conatct_manifold.h>

namespace imperfecta
{




    bool isColliding(const AABB2D& a, const AABB2D& b, ContactManifold& contactManifold);
    bool isColliding(const Circle& a, const Circle& b, ContactManifold& contactManifold);






}
