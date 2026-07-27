#include <collision-system/collision_detection_methods.h>



namespace imperfecta
{


	bool isColliding(const AABB2DShape& a, const AABB2DShape& b, ContactManifold& contactManifold)
	{


		const auto& aAABB2D = a.getShape();
		const auto& bAABB2D = b.getShape();

		const auto& maxA = aAABB2D.max;
		const auto& minA = aAABB2D.min;


		const auto& maxB = bAABB2D.max;
		const auto& minB = bAABB2D.min;


	



		if ((minA.x <= maxB.x)&&(minB.x <= maxA.x))
		{
			if ((minA.y <= maxB.y) && (minB.y <= maxA.y))
			{

				const auto centreA = (minA + maxA) / 2.0f;
				const auto centreB = (minB + maxB) / 2.0f;

				//Collision has occured 
				const auto centreToCenter = centreB - centreA;

				const float widthA = maxA.x - minA.x;
				const float widthB = maxB.x - minB.x;

				const float heightA = maxA.y - minA.y;
				const float heightB = maxB.y - minB.y;

				const float totalHalfWidth = (widthA + widthB) * 0.5f;
				const float totalHalfHeight = (heightA + heightB) * 0.5f;


				const float diffX = totalHalfWidth - std::abs(centreToCenter.x);
				const float diffY = totalHalfHeight - std::abs(centreToCenter.y);

				contactManifold.countOfContactPoints = 1;


				if (std::abs(centreToCenter.x) / totalHalfWidth > std::abs(centreToCenter.y) / totalHalfHeight)
				{
					//x overlapp more

					const float sign = (centreToCenter.x >= 0) ? 1.f : -1.0f;// + means from right side relative to A

					contactManifold.collisionNormal = { -sign * 1.0f,0.0f,0.0f };
					contactManifold.penetrationDepth = diffX;
					contactManifold.contactPoints[0].localPointA = -contactManifold.collisionNormal * widthA * 0.5f;
					contactManifold.contactPoints[0].localPointB = contactManifold.collisionNormal * widthB * 0.5f;

				}
				else
				{
					const float sign = (centreToCenter.y >= 0) ? 1.f : -1.0f;// + means from top side relative to A
					contactManifold.collisionNormal = { 0.0f,-sign * 1.0f,0.0f };
					contactManifold.penetrationDepth = diffY;
					contactManifold.contactPoints[0].localPointA = -contactManifold.collisionNormal * heightA * 0.5f;
					contactManifold.contactPoints[0].localPointB = contactManifold.collisionNormal * heightB * 0.5f;

				}






				return true;
			}

		}



		return false;


	}




	bool isColliding(const Circle& a, const Circle& b, ContactManifold& contactManifold)
	{

		const float RADIUS_SQUARED_SUM = a.radius * a.radius + b.radius * b.radius;
		const auto ab = b.center - a.center;
		const float CENTER_TO_CENTER_DISTANCE_SQUARED = glm::abs(glm::dot(ab, ab));


		if (CENTER_TO_CENTER_DISTANCE_SQUARED > RADIUS_SQUARED_SUM)
		{
			return false;
		}




		const float PENETRATION_DEPTH = ((a.radius + b.radius) - glm::length(ab)) / 2.0f;
		const auto normal = glm::normalize(ab);

		contactManifold.collisionNormal = { normal,0.0f };
		contactManifold.penetrationDepth = PENETRATION_DEPTH;
		contactManifold.countOfContactPoints = 1;

		ContactPoint contactPoint;
		contactPoint.localPointA = -contactManifold.collisionNormal * a.radius;
		contactPoint.localPointB = contactManifold.collisionNormal * b.radius;


		contactManifold.contactPoints[0] = contactPoint;

		return true;
	}




}