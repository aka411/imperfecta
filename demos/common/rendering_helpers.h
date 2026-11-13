#pragma once
#include <raylib.h>
#include <physics_engine.h>
#include <string>

void drawAABB2D(const imperfecta::AABB2D& aabb, const Color color)
{

	float width = aabb.max.x - aabb.min.x;
	float height = aabb.max.y - aabb.min.y;




	DrawRectangleLines(
		static_cast<int>(aabb.min.x),
		static_cast<int>(aabb.min.y),
		static_cast<int>(width),
		static_cast<int>(height),
		color
	);
}



void drawOOBB2D(const imperfecta::OOBB2D& oobb2d,const Color& color)
{
	auto getPoints = [](const imperfecta::OOBB2D& oobb2d, glm::vec2* points) -> void
		{


			//glm::vec2 axisX{1.0f,0.0f};
			//glm::vec2 axisY{0.0f,1.0f};

			//glm::vec2 edgeX = oobb2d.width/2.0f * axisX;
			//glm::vec2 edgeY = oobb2d.height/2.0f * axisY;

			const float hlfX = oobb2d.width / 2.0f;
			const float hlfY = oobb2d.height / 2.0f;

			glm::vec2 A = { -hlfX,-hlfY };
			glm::vec2 B = { hlfX,-hlfY };
			glm::vec2 C = { hlfX, hlfY };
			glm::vec2 D = { -hlfX,hlfY };
	

			points[0] = glm::vec3(oobb2d.center, 0.0f) + oobb2d.orientation * glm::vec3(A, 0.0f);
			points[1] = glm::vec3(oobb2d.center, 0.0f) + oobb2d.orientation * glm::vec3(B, 0.0f);
			points[2] = glm::vec3(oobb2d.center, 0.0f) + oobb2d.orientation * glm::vec3(C, 0.0f);
			points[3] = glm::vec3(oobb2d.center, 0.0f) + oobb2d.orientation * glm::vec3(D, 0.0f);

		};






	glm::vec2 points[4];
	getPoints(oobb2d, points);

	//glm::vec2 normals[2];
	//getNormals(points,normals);


	for (int i = 0; i < 4; i++)
	{

		int nextIndex = (i + 1) % 4;

		DrawLineEx(
			Vector2{ points[i].x, points[i].y },
			Vector2{ points[nextIndex].x, points[nextIndex].y },
			1.0f,
			color
		);

	}
}



void drawText(const float x, const float y, const std::string& text)
{

	DrawText(TextFormat(text.c_str()),
		x, y + 12, 10, RED);
}

void drawVector(const glm::vec2& vec)
{
	const glm::vec2 origin = {400,400};

	const glm::vec2 dimensions = {1000,800};
	const glm::vec2 hlfDimensions = dimensions / 2.0f;

	DrawLineEx(
		{ hlfDimensions.x,hlfDimensions.y },
		{ vec.x + hlfDimensions.x,vec.y + hlfDimensions.y },
		1.0f,
		WHITE
	);

	DrawCircle( vec.x + hlfDimensions.x,vec.y + hlfDimensions.y ,6.0f,RED);



}


void drawVector(const glm::vec2& start, const glm::vec2& end)
{
	

	DrawLineEx(
		{ start.x,start.y },
		{ end.x,end.y },
		1.0f,
		WHITE
	);

	DrawCircle(end.x, end.y, 3.0f, BLUE);



}

void drawVector(const glm::vec2& vec, const Color color)
{
	const glm::vec2 origin = { 400,400 };

	const glm::vec2 dimensions = { 1000,800 };
	const glm::vec2 hlfDimensions = dimensions / 2.0f;

	DrawLineEx(
		{ hlfDimensions.x,hlfDimensions.y },
		{ vec.x + hlfDimensions.x,vec.y + hlfDimensions.y },
		1.0f,
		color
	);

	DrawCircle(vec.x + hlfDimensions.x, vec.y + hlfDimensions.y, 6.0f, color);
}