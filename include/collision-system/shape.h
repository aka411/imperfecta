#pragma once
#include <collision-system/geometry.h>
#include <glm/vec2.hpp>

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

		ShapeType getShapeType() const
		{
			return m_shapeType;
		}

		virtual void* getShape() = 0;
		virtual const void* getShape() const = 0;

		virtual void update(const glm::vec3& position) = 0;
	

	};





	class AABB2DShape : public Shape
	{

	private:

		AABB2D m_aabb2d;
	
	public:

		AABB2DShape(const glm::vec2& min, const glm::vec2& max) :
			Shape(ShapeType::AABB2D)

		{
				m_aabb2d.max = max;
		        m_aabb2d.min = min;
		}

		virtual void* getShape() override
		{
			return &m_aabb2d;
		}

		virtual const void* getShape() const override
		{
			return &m_aabb2d;
		}

		virtual void update(const glm::vec3& position) override
		{
			m_aabb2d.update(position);

		}
		
	};





}