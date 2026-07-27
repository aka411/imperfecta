#pragma once
#include <glm/ext/vector_float2.hpp>
#include <glm/ext/vector_float3.hpp>
#include <glm/ext/quaternion_float.hpp>

namespace imperfecta
{

	struct AABB2D
	{
		glm::vec2 min;
		glm::vec2 max;

		void update(const glm::vec2& position)
		{
			
			const glm::vec2 diagonalVector = max - min;
			min = position;
			max = min + diagonalVector;
		}
	};


	struct Circle
	{
		glm::vec2 center { 0.0f,0.0f };
		float radius = 0.0f;

		void update(const glm::vec2& position)
		{
			center = position;
			
		}
	};



	struct OOBB2D
	{
		glm::vec2 center{ 0.0f,0.0f };

		glm::quat orientation;

		float width = 0.0f;
		float height = 0.0f;


		void update(const glm::vec2& position)
		{
			center = position;

		}
		void update(const glm::vec2& position, const glm::quat& inOrientation)
		{
			center = position;

			orientation = inOrientation;
		}

	};




	struct AABB3D
	{

		glm::vec3 min{ 0.0f,0.0f,0.0f };//in positive z axsis
		glm::vec3 max{ 0.0f,0.0f,0.0f };//goes into negative z axsis


		void update(const glm::vec3& position)
		{
		
			const glm::vec3 diagonalVector = max - min;
			min = position;
			max = min + diagonalVector;
		}


	};


	struct OOBB3D
	{

	};

	struct Sphere
	{
		glm::vec3 center { 0.0f,0.0f,0.0f };
		float radius = 0.0f;

		void update(const glm::vec3& position)
		{
			center = position;

		}

	};





		enum class ShapeType : uint8_t
		{
			AABB2D,
			CIRCLE,
			OOBB2D,

			AABB3D,
			OOBB3D,
			SPHERE,

			NUM_OF_SHAPES
		};
	


}