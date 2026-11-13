#pragma once
#include <collision-system/gjk-epa-2d/gjk_data_structures_2d.h>
#include <span>

namespace imperfecta
{

	class EPA2D
	{
	private:

		static void copySimplexTriangleToInternalBuffer(const std::span<glm::vec2> internalBuffer, const Simplex2D& simplex);


		static bool checkIfNewPointWithInTolerance(const glm::vec2& supportPoint, const glm::vec2& edgeNormal, const float edgeDistance);

		static glm::vec2 getPerpendicularAwayFromOrigin(const glm::vec2& vector, const glm::vec2& point);

		struct SimplexEdge
		{
			size_t aIndex = 0;
			size_t bIndex = 0;
			float distanceFromOrigin = 0.0f;
		};
		static void sitchPointIn(const SimplexEdge& simplexEdge, const std::span<glm::vec2> epaShapeVerticesBuffer,size_t& currentCountRef, const glm::vec2& point);
		static SimplexEdge getLineClosestsToOriginInSimplex2D(const std::span<const glm::vec2> epaShapeVertices);


		static glm::vec2 getPointNearestToOriginInSegment(const glm::vec2& a, const glm::vec2& b);

	public:

		
		struct EPAContactResult2D
		{
			glm::vec2 normal{ 0.0f, 0.0f };
			float penetrationDepth = 0.0f;

		};

		static EPAContactResult2D compute(const Simplex2D& simplex, const std::span<const glm::vec2> shapeAVertices, const std::span<const glm::vec2> shapeBVertices);

	};




}
