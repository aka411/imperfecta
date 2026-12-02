#pragma once
#include <collision-system/geometry.h>


namespace imperfecta
{


	AABB2D getAABB2DFromOOBB2D(const OOBB2D& oobb2d)
	{
		const float diagonal = glm::sqrt(oobb2d.height * oobb2d.height + oobb2d.width * oobb2d.width);
		const float hlfLength = diagonal/ 2.0f;

		AABB2D aabb2d;

		aabb2d.min = { -hlfLength,-hlfLength };
		aabb2d.max = { hlfLength  ,hlfLength };

		return aabb2d;
	}





}