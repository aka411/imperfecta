#pragma once
#include <span>

#include <core/math_constants.h>
#include <glm/vec2.hpp>
#include <collision-system/gjk-epa-2d/gjk_data_structures_2d.h>

namespace imperfecta
{

	class GJK2D
	{

	private:

		static bool computeSimplexAndCheckIfInOrigin(Simplex2D& simplex, glm::vec2& direction);

	public:

		static bool testCollisionGJKAndGenerateSimplex(Simplex2D& simplex, const std::span<const glm::vec2> shapeAVertices, const std::span<const glm::vec2> shapeBVertices);
		static bool testCollisionGJK(const std::span<const glm::vec2> shapeAVertices, const std::span<const glm::vec2> shapeBVertices);
		
	};

}