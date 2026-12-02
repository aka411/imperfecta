#include <debug-heplers/debug_rendering_helpers.h>

#include <collision-system/gjk-epa-2d/epa_2d.h>
#include <core/math_constants.h>
#include <glm/geometric.hpp>

#include <glm/vec3.hpp>
#include <collision-system/gjk-epa-2d/minkowski_helpers_2d.h>

#include <iostream>
#include <algorithm>

namespace imperfecta
{


	void EPA2D::copySimplexTriangleToInternalBuffer(const std::span<glm::vec2> internalBuffer, const Simplex2D& simplex)
	{
		assert(simplex.count == 3);
		assert(internalBuffer.size() >=3 );

		for (size_t i = 0; i < simplex.count; ++i)
		{
			internalBuffer[i] = simplex.simplex[i];
		}

	}


	bool EPA2D::checkIfNewPointWithInTolerance(const glm::vec2& supportPoint, const glm::vec2& edgeNormal,const float edgeDistance)
	{



		const float sDistance = glm::dot(supportPoint, edgeNormal);


		constexpr float TOLERANCE = 0.0001f;
		if (std::abs(sDistance - edgeDistance) <= TOLERANCE)
		{
			return true;
		}

		return false;

	}

	glm::vec2 EPA2D::getPerpendicularAwayFromOrigin(const glm::vec2& vector,const glm::vec2& point)
	{
		auto perp = glm::normalize(glm::vec2{ -vector.y,vector.x });
		const glm::vec2 oa = -point;
		perp = (glm::dot(oa, perp) > 0.0f) ? -perp : perp;

		return perp;

	}

	void EPA2D::sitchPointIn(const SimplexEdge& simplexEdge, const std::span<glm::vec2> epaShapeVerticesBuffer, size_t& currentCountRef, const glm::vec2& point)
	{

		
		assert(epaShapeVerticesBuffer.size() > currentCountRef && "Epa Buffer full");



		if (simplexEdge.bIndex != 0)
		{

			for (int i = currentCountRef; i >= simplexEdge.bIndex; --i)
			{
				epaShapeVerticesBuffer[i] = epaShapeVerticesBuffer[i - 1];
			}



			//sitch in new point
			epaShapeVerticesBuffer[simplexEdge.bIndex] = point;

		}
		else
		{
			epaShapeVerticesBuffer[currentCountRef] = point;
	
		}



		++currentCountRef;
		
	}

	EPA2D::SimplexEdge EPA2D::getLineClosestsToOriginInSimplex2D(const std::span<const glm::vec2> epaShapeVertices)
	{
		auto findDist = [](const glm::vec2& aIn, const glm::vec2& bIn) -> float
			{
				const glm::vec3 a = glm::vec3(aIn, 0.0f);
				const glm::vec3 b = glm::vec3(bIn, 0.0f);

			

				const auto ab = b - a;

				 float t = glm::dot(-a,ab)/ glm::dot(ab,ab);
				 t= std::max(0.0f, std::min(1.0f, t));

				 const auto distanceVec = (a + t * ab);

				 const float distanceSqr = glm::dot(distanceVec, distanceVec);

				return distanceSqr;
			};



		float leastDistance = POSITIVE_FLOAT_MAX;
		SimplexEdge simplexEdge;
		for (size_t i = 0; i < epaShapeVertices.size()-1; ++i)
		{
			const auto& a = epaShapeVertices[i];
			const auto& b = epaShapeVertices[i + 1];
			const auto edge =  b - a;
			float distance = findDist(a,b);

			if (distance < leastDistance)
			{
				leastDistance = distance;
				simplexEdge.aIndex = i;
				simplexEdge.bIndex = i + 1;
				simplexEdge.distanceFromOrigin = leastDistance;
			}

		}




		const auto& a = epaShapeVertices[epaShapeVertices.size() - 1];
		const auto& b = epaShapeVertices[0];
		const auto edge = b - a;
		float distance = findDist(a, b);

		if (distance < leastDistance)
		{
			leastDistance = distance;
			simplexEdge.aIndex = epaShapeVertices.size() - 1;
			simplexEdge.bIndex = 0;
			simplexEdge.distanceFromOrigin = leastDistance;
		}

		return simplexEdge;
	}




	glm::vec2 EPA2D::getPointNearestToOriginInSegment(const glm::vec2& a, const glm::vec2& b)
	{
		const auto ab = b - a;
		const float t = -glm::dot(a, ab) / glm::dot(ab, ab);


		float tClamped = std::clamp(t, 0.0f, 1.0f);

	
		auto closestPoint = a + tClamped * (b - a);
		return closestPoint;
	}





	EPA2D::EPAContactResult2D EPA2D::compute(const Simplex2D& simplex, const std::span<const glm::vec2> shapeAVertices, const std::span<const glm::vec2> shapeBVertices)
	{
		assert(simplex.count == 3);
		//assert buffer is enough to hold m * n points
		ShapePoints2D<38> epaShape;

		epaShape.getReferenceToCurrentCount() = 3;
		copySimplexTriangleToInternalBuffer(epaShape.getSpan(), simplex);



		while (true)
		{

			EPA2D::SimplexEdge simplexEdge = getLineClosestsToOriginInSimplex2D(epaShape.getSpan());
			const auto epaSpan = epaShape.getSpan();
			const auto perpendicular = getPerpendicularAwayFromOrigin(glm::normalize(epaSpan[simplexEdge.bIndex] - epaSpan[simplexEdge.aIndex]), epaSpan[simplexEdge.aIndex]);//Anti-Clockwise
			const auto v1 = getPointNearestToOriginInSegment(epaSpan[simplexEdge.aIndex] , epaSpan[simplexEdge.bIndex]);

			const auto newPoint = minkowskiDifferenceSupportFunction(perpendicular, shapeAVertices, shapeBVertices);


			const float edgeDistance = glm::length(v1);
			if (checkIfNewPointWithInTolerance( newPoint, perpendicular, edgeDistance))
			{
				//we found MTV ie newPoint;
				EPAContactResult2D epaContactResult2D;
				epaContactResult2D.normal = perpendicular;
				epaContactResult2D.penetrationDepth = glm::length(v1);
		

				const auto originShapeA = (shapeAVertices[0] + shapeAVertices[2]) / 2.0f;



		


				const auto iA = getIndexOfMaxPointInDirection(-perpendicular,shapeAVertices);
				const auto iB = getIndexOfMaxPointInDirection(perpendicular,shapeBVertices);

	

				return epaContactResult2D;
			}
			else
			{


				sitchPointIn(simplexEdge, epaShape.getFullCapacitySpan(), epaShape.getReferenceToCurrentCount(), newPoint);
				continue;
			}


		
		}	// do till checkIfNewPointWithInTolerance is true


		assert(false && "DEAD PATH");

	}


}
