#pragma once
#include <span>

#include <collision-system/geometry.h>
#include <glm/vec2.hpp>
#include <collision-system/gjk-epa-2d/gjk_data_structures_2d.h>


namespace imperfecta
{

	class Shape
	{

	private:

		ShapeType m_shapeType;

	public:

		Shape(const ShapeType shapeType) :
			m_shapeType(shapeType)
		{

		}

		virtual ~Shape() = default;

		ShapeType getShapeType() const
		{
			return m_shapeType;
		}


		virtual void update(const glm::vec3& position) = 0;
		virtual void update(const glm::vec2& position, const glm::quat& inOrientation) = 0;

	};





	class AABB2DShape final : public Shape
	{

	private:

		AABB2D m_aabb2d{};
		glm::vec2 m_position{0.0f,0.0f};
	public:

		AABB2DShape(const glm::vec2& min, const glm::vec2& max) :
			Shape(ShapeType::AABB2D)

		{
				m_aabb2d.max = max;
		        m_aabb2d.min = min;
		}

		AABB2D getShape()
		{
			return m_aabb2d.getWorldSpaceAABB2D(m_position);
		}

		const AABB2D getShape() const
		{
			return m_aabb2d.getWorldSpaceAABB2D(m_position);
		}


		virtual void update(const glm::vec3& position) override
		{
			m_position = position;

		}
		
		virtual void update(const glm::vec2& position, const glm::quat& inOrientation) override
		{
			m_position = position;
		}
	};




	class OOBB2DShape final: public Shape
	{
	private:

		OOBB2D m_oobb2d;
		ShapePoints2D<4> m_worldSpacePointsCache;


		void updatePoints()
		{
			m_worldSpacePointsCache.clear();
			const float hlfX = m_oobb2d.width / 2.0f;
			const float hlfY = m_oobb2d.height / 2.0f;

			const glm::vec2 A = { -hlfX,-hlfY };
			const glm::vec2 B = { hlfX,-hlfY };
			const glm::vec2 C = { hlfX, hlfY };
			const glm::vec2 D = { -hlfX,hlfY };


			m_worldSpacePointsCache.pushBack((glm::vec2(glm::vec3(m_oobb2d.center, 0.0f) + m_oobb2d.orientation * glm::vec3(A, 0.0f))));
			m_worldSpacePointsCache.pushBack((glm::vec2(glm::vec3(m_oobb2d.center, 0.0f) + m_oobb2d.orientation * glm::vec3(B, 0.0f))));
			m_worldSpacePointsCache.pushBack((glm::vec2(glm::vec3(m_oobb2d.center, 0.0f) + m_oobb2d.orientation * glm::vec3(C, 0.0f))));
			m_worldSpacePointsCache.pushBack((glm::vec2(glm::vec3(m_oobb2d.center, 0.0f) + m_oobb2d.orientation * glm::vec3(D, 0.0f))));
		}


	public:

		OOBB2DShape(const glm::vec2& center, const glm::quat& inOrientation, const float width, const float height) :
			Shape(ShapeType::OOBB2D),
			m_oobb2d(center,inOrientation,width,height)

		{
			updatePoints();
		}

		OOBB2D& getShape()
		{
			return m_oobb2d;
		}

		const OOBB2D& getShape() const
		{
			return m_oobb2d;
		}

		std::span<glm::vec2> getSpan()
		{
			assert(m_worldSpacePointsCache.getSpan().size() == 4);
			return m_worldSpacePointsCache.getSpan();
		}

		const std::span<const glm::vec2> getSpan() const
		{
			assert(m_worldSpacePointsCache.getSpan().size() == 4);
			return m_worldSpacePointsCache.getSpan();
		}

		virtual void update(const glm::vec3& position) override
		{
			m_oobb2d.update(position);
			updatePoints();
		}


		virtual void update(const glm::vec2& position, const glm::quat& inOrientation) override
		{
			m_oobb2d.update(position, inOrientation);
			updatePoints();
		}

	};



}