#pragma once
#include <collision-system/geometry.h>
#include <collision-system/conatct_manifold.h>

namespace imperfecta
{



    bool isColliding(const AABB2DShape& a, const AABB2DShape& b, ContactManifold& contactManifold);


}
