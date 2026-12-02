#pragma once
#include <span>

#include <glm/vec2.hpp>



namespace imperfecta
{


	//General Support Functions
	//2D
	inline size_t getIndexOfMaxPointInDirection(const glm::vec2& direction, const std::span<const glm::vec2> vertices)
	{
		float maxDotProduct = NEGATIVE_FLOAT_MAX;
		size_t index = 0;

		//O(n)
		for (size_t i = 0; i < vertices.size(); ++i)
		{
			const float dotProduct = glm::dot(direction, vertices[i]);
			if (maxDotProduct <= dotProduct)
			{
				maxDotProduct = dotProduct;
				index = i;

			}

		}

		return index;
	}


	//Minkowski difference support function
	// the Minkowski difference with max diff
	inline glm::vec2 minkowskiDifferenceSupportFunction(
		const glm::vec2& direction,
		const std::span<const glm::vec2> verticesA,
		const std::span<const glm::vec2> verticesB)
	{


		const size_t indexA = getIndexOfMaxPointInDirection(-direction, verticesA);
		const size_t indexB = getIndexOfMaxPointInDirection(direction, verticesB);

		assert(indexA < verticesA.size());
		assert(indexB < verticesB.size());

		return verticesB[indexB] - verticesA[indexA];

	};


}