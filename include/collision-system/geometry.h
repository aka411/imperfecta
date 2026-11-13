#pragma once
#include <glm/ext/vector_float2.hpp>
#include <glm/ext/vector_float3.hpp>
#include <glm/ext/quaternion_float.hpp>

namespace imperfecta
{

	struct AABB2D
	{
		glm::vec2 min{-0.5f,-0.5f };
		glm::vec2 max{ 0.5f,0.5f };


		AABB2D getWorldSpaceAABB2D(const glm::vec2& position) const
		{
			AABB2D aabb2d;
			aabb2d.min = min + position;
			aabb2d.max = max + position;

			return aabb2d;
		}


		bool isIntersecting(const AABB2D& other) const
		{
			const auto& a = *this;
			const auto& b = other;

			const auto aMinX = a.min.x;
			const auto aMinY = a.min.y;

			const auto aMaxX = a.max.x;
			const auto aMaxY = a.max.y;


			const auto bMinX = b.min.x;
			const auto bMinY = b.min.y;

			const auto bMaxX = b.max.x;
			const auto bMaxY = b.max.y;


	
				

			if (aMinX <= bMaxX && bMinX <= aMaxX)
			{
				if (aMinY <= bMaxY && bMinY <= aMaxY)
				{
					return true;
				}
			}
			


			return false;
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

		glm::quat orientation{ glm::identity<glm::quat>() };

		float width{ 1.0f };
		float height{ 1.0f };

		OOBB2D() = default;
		OOBB2D(const glm::vec2& center, const glm::quat& inOrientation,const float width, const float height)
		{
			this->center = center;
			this->orientation = inOrientation;

			this->width = width;
			this->height = height;
		}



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