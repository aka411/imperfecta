#pragma once
#include <glm/vec2.hpp>
#include <span>


namespace imperfecta
{

	void drawPoint(const glm::vec2& point, const float size);
	void drawVector2D(const glm::vec2& start, const glm::vec2& end);
	void drawShape2D(const glm::vec2& origin, const std::span<const glm::vec2> points);

}