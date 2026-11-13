#include <debug-heplers/external-linkage/debug_rendering.h>
#include <debug-heplers/debug_rendering_helpers.h>

extern "C"
{

	static DrawVector2D_Callback drawVector2D_Callback_G = nullptr;
	static DrawPoint2D_Callback drawPoint2D_Callback_G = nullptr;

	void imperfecta_registerDrawVector2DMethod(DrawVector2D_Callback callback)
	{
		assert(drawVector2D_Callback_G != nullptr);
		drawVector2D_Callback_G = callback;
	}

	void imperfecta_registerDrawPoint2DMethod(DrawPoint2D_Callback callback)
	{
		assert(drawPoint2D_Callback_G != nullptr);
		drawPoint2D_Callback_G = callback;
	}

}

namespace imperfecta
{
	void drawPoint(const glm::vec2& point, const float size)
	{
		assert(drawPoint2D_Callback_G != nullptr);
		if (drawPoint2D_Callback_G != nullptr)
		{
			drawPoint2D_Callback_G(point.x, point.y,size);
		}
	
	}



	void drawVector2D(const glm::vec2& start, const glm::vec2& end)
	{
		assert(drawVector2D_Callback_G != nullptr);
		if (drawVector2D_Callback_G != nullptr)
		{
			drawVector2D_Callback_G(start.x, start.y, end.x, end.y);
		}
	}



	void drawShape2D(const glm::vec2& origin,const std::span<const glm::vec2> points)
	{
		for (size_t i = 0; i < points.size() - 1; ++i)
		{
			const auto a = points[i]+ origin;
			const auto b = points[i + 1] + origin;

			drawVector2D(b, a);
		}
		const auto a = points[points.size() - 1] + origin;
		const auto b = points[0] + origin;

		drawVector2D(b,a);

	}

}