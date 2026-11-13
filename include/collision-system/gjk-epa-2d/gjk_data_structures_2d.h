#pragma once
#include <glm/vec2.hpp>

#include <span>


namespace imperfecta
{

	inline constexpr size_t MAX_VERTICES_IN_SIMPLEX_2D = 3;//A triangle
	inline constexpr size_t MAX_VERTICES_IN_SIMPLEX_3D = 4;//A tetrahedron


	struct Simplex2D
	{

		//Winding order is ANTI-CLOCKWISE
		//At Index 0 -> Oldest vertex
		//At index MAX_VERTICES_IN_SIMPLEX -1 -> newest vertex
		glm::vec2 simplex[MAX_VERTICES_IN_SIMPLEX_2D];
		size_t count{ 0 };



		const glm::vec2& getNewestVertex() const
		{
			assert(count != 0);
			return simplex[count - 1];
		}

		void pushBack(const glm::vec2& vertex)
		{
			assert(count < MAX_VERTICES_IN_SIMPLEX_2D);
			simplex[count++] = vertex;

		}

		void clear()
		{
			count = 0;
		}


	};






	inline constexpr size_t MAX_INLINE_SHAPE_POINTS{ 40 };
	template<size_t Capacity>
	class ShapePoints2D
	{

	private:

		static_assert(Capacity < MAX_INLINE_SHAPE_POINTS);
		glm::vec2 m_points[Capacity];
		size_t m_count{ 0 };

	public:

		void pushBack(const glm::vec2& vertex)
		{
			assert(m_count < Capacity);
			m_points[m_count++] = vertex;
		}

		std::span<const glm::vec2> getSpan() const
		{
			return std::span<const glm::vec2>(&m_points[0], m_count);
		}

		std::span<glm::vec2> getSpan()
		{
			return std::span<glm::vec2>(&m_points[0], m_count);
		}

		std::span<glm::vec2> getFullCapacitySpan()
		{
			return std::span<glm::vec2>(&m_points[0], Capacity);
		}

		size_t getCapacity() const
		{
			return Capacity;
		}

		size_t getCount() const
		{
			return m_count;
		}

		size_t& getReferenceToCurrentCount()
		{
			return m_count;
		}

		void clear()
		{
			m_count = 0;
		}

	};

}