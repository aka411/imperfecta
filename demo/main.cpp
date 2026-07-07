#include <raylib.h>
#include <physics_engine.h>
#include <iostream>
#include <string>
#include <chrono>



auto g_start = std::chrono::steady_clock::now();
auto g_end = std::chrono::steady_clock::now();



static void start()
{
	 g_start = std::chrono::steady_clock::now();
}

static auto end()
{
    g_end = std::chrono::steady_clock::now();
	return std::chrono::duration_cast<std::chrono::microseconds>(g_end - g_start);
}






void DrawAABB(const imperfecta::AABB2D& aabb, Color color, float scale = 1.0f)
{

	float width = aabb.max.x - aabb.min.x;
	float height = aabb.max.y - aabb.min.y;




	DrawRectangleLines(
		static_cast<int>(aabb.min.x * scale),
		static_cast<int>(aabb.min.y * scale),
		static_cast<int>(width * scale),
		static_cast<int>(height * scale),
		color
	);
}



void drawText(const float x, const float y,const std::string& text)
{

	DrawText(TextFormat( text.c_str()),
		x, y + 12, 10, RED);
}



void drawQuadTree(const imperfecta::QuadTree& quadTree)
{
	using namespace imperfecta;

	const float scale = 1.0f;

	const auto& nodes = quadTree.getAllNodes();


	
	for (const auto& node : nodes)
	{
		
		const imperfecta::AABB2D aabb = node.aabb2d;

		DrawAABB(aabb, WHITE);

	}

}





void drawBodies(const imperfecta::PhysicsEngine& engine)
{
	const auto& physicsWorld = engine.getPhysicsWorld();


	for (const auto& bodyId : physicsWorld.getActiveBodies())
	{
		const auto& aabb = physicsWorld.getPhysicsBody(bodyId).getWorldAABB2D();

		DrawAABB(aabb, WHITE);
	
	}
}


void spawnBox(imperfecta::PhysicsEngine& engine, glm::vec3& position, glm::vec2& min , glm::vec2& max)
{
	imperfecta::PhysicsWorld& physicsWorld = engine.getPhysicsWorld();


	auto shape = std::make_unique<imperfecta::AABB2DShape>(min
		,max
	);

	imperfecta::AABB2D aabb2d;
	aabb2d.min = min;
	aabb2d.max = max;

	imperfecta::BodyCreationSettings settings(std::move(shape), aabb2d);
	settings.kinamaticProperties.position = position;

	physicsWorld.addPhysicsBody(imperfecta::PhysicsBody(settings));
}

void spawn(imperfecta::PhysicsEngine& physicsEngine)
{

	const int gridSide = 30;

	
	const glm::vec2 halfSize(5.0f, 5.0f);
	const glm::vec2 offset = { 1,1 };


	for (int x = offset.x; x < gridSide + offset.x; ++x)
	{
		for (int y = offset.y; y < gridSide + offset.y; ++y)
		{

	
			const float spacing = 10* std::max( halfSize.x, halfSize.y);
			glm::vec3 pos(x * spacing, y * spacing, 0.0f);

			glm::vec2 min = glm::vec2(pos.x, pos.y) - halfSize;
			glm::vec2 max = glm::vec2(pos.x, pos.y) + halfSize;

			spawnBox(physicsEngine, pos,min,max);




		}
	}

}





int main()
{

	InitWindow(1000, 800, "Demo");
	SetTargetFPS(200);

	imperfecta::PhysicsEngine physicsEngine;
	imperfecta::PhysicsWorld& physicsWorld = physicsEngine.getPhysicsWorld();

	spawn(physicsEngine);

	long long elapsedMicroseconds = 0;
	while (!WindowShouldClose())
	{
		BeginDrawing();
		ClearBackground(BLACK);
		DrawFPS(10, 10);


		Vector2 mousePos = GetMousePosition();
		glm::vec3 mouseVec = { mousePos.x, mousePos.y, 0.0f };

		auto& bodyA = physicsWorld.getPhysicsBody(0);
		bodyA.update(mouseVec);

		//IMPORTANT, Or else the velocity and collision happening wont match for the object we are moving with mouse
		bodyA.getKinamaticProperties().linearVelocity = glm::vec3(0.0f);
		bodyA.getKinamaticProperties().angularVelocity = glm::vec3(0.0f);


		const float dT = GetFrameTime() + (0.00005f/1000.0f);
		start();
		physicsEngine.update(dT);
		elapsedMicroseconds = end().count();



		DrawText(TextFormat("Physics Update: %lld ms", static_cast<long long>( elapsedMicroseconds/1000.0f)), 10, 30, 20, RED);
		DrawText(TextFormat("Objects : %i", physicsWorld.getActiveBodies().size()), 10, 70, 20, RED);


		drawBodies(physicsEngine);
		drawQuadTree(physicsEngine.getSpatialSystem().getQuadTree());

		EndDrawing();
	}





	return 0;
}