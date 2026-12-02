#include <collision-system/gjk-epa-2d/gjk_2d.h>
#include <glm/geometric.hpp>

#include <collision-system/gjk-epa-2d/minkowski_helpers_2d.h>
#include <debug-heplers/debug_rendering_helpers.h>

namespace imperfecta
{

	bool GJK2D::computeSimplexAndCheckIfInOrigin(Simplex2D& simplex, glm::vec2& direction)
	{


		switch (simplex.count)
		{

		case 1://Point
		{
			direction = -simplex.simplex[0];
			return false;

			break;
		}
		case 2://Line
		{
			glm::vec2 b = simplex.simplex[1];
			glm::vec2 a = simplex.simplex[0];

			glm::vec2 ab = b-a;
			glm::vec2 ao = -a;//to origin


			glm::vec2 perpendicular = { ab.y, -ab.x };

			perpendicular = (glm::dot(perpendicular, ao) > 0.0f) ? perpendicular : -perpendicular;

			direction = perpendicular;
			return false;

			break;
		}

		case 3://Triangle
		{

			const auto a = simplex.simplex[2];
			const auto b = simplex.simplex[1];
			const auto c = simplex.simplex[0];



			glm::vec2 normalCA = glm::vec2(-(a - c).y, (a - c).x);
			glm::vec2 normalBA = glm::vec2(-(a - b).y, (a - b).x);

			normalCA = (glm::dot(normalCA, b) > 0.0f) ? -normalCA : normalCA;
			normalBA = (glm::dot(normalBA, c) > 0.0f) ? -normalBA : normalBA;



			//check region CA , BA, A ,CAB

			if (glm::dot(normalCA, -a) > 0.0f) // true if origin is in CA region or A region
			{


				if (!(glm::dot(normalBA, -a) >= 0.0f)) // true if origin is in CA region
				{
					//In CA
					simplex.simplex[0] = c;
					simplex.simplex[1] = a;
					simplex.count = 2;
					direction = normalCA;
					return false;
				}
				else
				{
					// origin is in A region
					simplex.simplex[0] = a;
					simplex.count = 1;
					direction = -a;
					return false;
				}
			}
			else if (glm::dot(normalBA, -a) > 0.0f) // true if the origin is in BA region or A region
			{
				if (!(glm::dot(normalCA, -a) >= 0.0f)) // true if origin is in BA region
				{
					//In BA
					simplex.simplex[0] = b;
					simplex.simplex[1] = a;
					simplex.count = 2;
					direction = normalBA;
					return false;
				}
				else
				{
					// origin is in A region
					simplex.simplex[0] = a;
					simplex.count = 1;
					direction = -a;
					return false;
				}
			}
			else
			{
				// origin inside trinagle simplex


				return true;
			}

			break;
		}


		default:
		{
			assert(false && "This should be dead path");
			return false;

			break;
		}


		}

		assert(false && "This should be dead path");
		return false;

	}


	bool GJK2D::testCollisionGJKAndGenerateSimplex(Simplex2D& simplex, const std::span<const glm::vec2> shapeAVertices, const std::span<const glm::vec2> shapeBVertices)
	{


		assert(shapeAVertices.size() > 0);
		assert(shapeBVertices.size() > 0);
		const glm::vec2 initDir = shapeBVertices[0] - shapeAVertices[0];//b.center - a.center;

		simplex.pushBack(minkowskiDifferenceSupportFunction(initDir, shapeAVertices, shapeBVertices));

		glm::vec2 direction = -simplex.getNewestVertex();

		while (true)
		{
			glm::vec2 newPoint = minkowskiDifferenceSupportFunction(direction, shapeAVertices, shapeBVertices);


			if (glm::dot(newPoint, direction) < 0.0f)
			{
				return false;
			}

			simplex.pushBack(newPoint);

			if (computeSimplexAndCheckIfInOrigin(simplex, direction))
			{
				return true;
			}
		}


	}



	bool GJK2D::testCollisionGJK(const std::span<const glm::vec2> shapeAVertices, const std::span<const glm::vec2> shapeBVertices)
	{

		Simplex2D simplex;

		return testCollisionGJKAndGenerateSimplex(simplex, shapeAVertices, shapeBVertices);

	}

}


