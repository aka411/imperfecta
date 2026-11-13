#include <raylib.h>
#include <physics_engine.h>
#include <iostream>
#include <string>
#include <chrono>
#include <collision-system/shape_helpers.h>
#include <rendering_helpers.h>



constexpr size_t WINDOW_WIDTH{ 1000 };
constexpr size_t WINDOW_HEIGHT{ 800 };

constexpr Color COLOR_BG = { 30, 30, 30, 255 };    
constexpr Color COLOR_TEXT_BG = { 20, 20, 20, 200 };
constexpr Color COLOR_QUADTREE = { 0, 255, 255, 200 };       
constexpr Color COLOR_PRIMITIVE = { 255, 127, 80, 255 };     

constexpr Color COLOR_TEXT = { 240, 240, 240, 255 };
constexpr Color COLOR_TEXT_MUTED = { 150, 150, 150, 255 }; 

void drawQuadTree(const imperfecta::QuadTree& quadTree)
{
	using namespace imperfecta;

	const float scale = 1.0f;

	const auto& nodes = quadTree.getAllNodes();



	for (const auto& node : nodes)
	{

		const imperfecta::AABB2D aabb = node.aabb2d;

		drawAABB2D(aabb, COLOR_QUADTREE);

	}

}





void drawBodies(const imperfecta::PhysicsEngine& engine)
{
	const auto& physicsWorld = engine.getPhysicsWorld();


	for (const auto& bodyId : physicsWorld.getActiveBodies())
	{
		const auto& aabb = physicsWorld.getPhysicsBody(bodyId).getWorldAABB2D();
		const auto& oobb2d = static_cast<const imperfecta::OOBB2DShape&>(physicsWorld.getPhysicsBody(bodyId).getShape());

		drawAABB2D(aabb, COLOR_PRIMITIVE);
		//drawOOBB2D(oobb2d.getShape(), COLOR_PRIMITIVE);
	}
}


void spawnBoxAABB2D(imperfecta::PhysicsEngine& engine, glm::vec3& position, const float width, const float height)
{
	imperfecta::PhysicsWorld& physicsWorld = engine.getPhysicsWorld();

	imperfecta::AABB2D aabb2d;
	aabb2d.min = { -width / 2.0f ,-height / 2.0f };
	aabb2d.max = { width/2.0f ,height/2.0f};

	auto shape = std::make_unique<imperfecta::AABB2DShape>(
		aabb2d.min
		,aabb2d.max
	);


	imperfecta::BodyCreationSettings settings(std::move(shape), aabb2d);
	settings.kinamaticProperties.position = position;

	physicsWorld.addPhysicsBody(imperfecta::PhysicsBody(settings));
}

void spawnBoxOOBB2D(imperfecta::PhysicsEngine& engine, glm::vec3& position,const float width, const float height)
{
	imperfecta::PhysicsWorld& physicsWorld = engine.getPhysicsWorld();


	auto shape = std::make_unique<imperfecta::OOBB2DShape>(
			position, glm::identity<glm::quat>(),
		width, height);

	imperfecta::AABB2D aabb2d = imperfecta::getAABB2DFromOOBB2D(shape->getShape());


	imperfecta::BodyCreationSettings settings(std::move(shape), aabb2d);
	settings.kinamaticProperties.position = position;
	settings.kinamaticProperties.orientation = glm::identity<glm::quat>();

	physicsWorld.addPhysicsBody(imperfecta::PhysicsBody(settings));
}


void spawn(imperfecta::PhysicsEngine& physicsEngine)
{

	const int gridSideX = WINDOW_WIDTH;
	const int gridSideY = WINDOW_HEIGHT;

	const glm::vec2 boxSize(11.0f, 11.0f);



	const float spacingX = 2.0f * (boxSize.x + 2.0f);
	const float spacingY = 2.0f * (boxSize.y + 2.0f);
	const glm::vec2 offset = { spacingX,spacingY };
	imperfecta::AABB2D aabb2d;

	aabb2d.min = { -10,-10 };
	aabb2d.max = { WINDOW_WIDTH,WINDOW_HEIGHT };
	

	physicsEngine.getPhysicsWorld().setWorldAABB2D(aabb2d);



	for (float x = offset.x; x < gridSideX- offset.x; x+= spacingX)
	{
		for (float y = offset.y; y < gridSideY- offset.y; y+= spacingY)
		{

			glm::vec3 pos(x, y , 0.0f);



			spawnBoxAABB2D(physicsEngine, pos, boxSize.x, boxSize.y);
			//spawnBoxOOBB2D(physicsEngine, pos, boxSize.x, boxSize.y);



		}
	}

}




int main()
{

	InitWindow(WINDOW_WIDTH, WINDOW_HEIGHT, "Demo");
	SetTargetFPS(200);

	imperfecta::PhysicsEngine physicsEngine;
	imperfecta::PhysicsWorld& physicsWorld = physicsEngine.getPhysicsWorld();

	spawn(physicsEngine);

	float drawTime{ 0.0f };
	while (!WindowShouldClose())
	{

	


		Vector2 mousePos = GetMousePosition();
		glm::vec3 mouseVec = { mousePos.x, mousePos.y, 0.0f };

		auto& bodyA = physicsWorld.getPhysicsBody(0);
		bodyA.update(mouseVec);


		bodyA.getKinamaticProperties().linearVelocity = glm::vec3(0.0f);
		bodyA.getKinamaticProperties().angularVelocity = glm::vec3(0.0f);


		const float dT = GetFrameTime() + (0.00005f / 1000.0f);
	
		const double physicsTimeStart = GetTime();
		physicsEngine.update(dT);
		const double physicsTimeEnd = GetTime();

		float physicsTime = (physicsTimeEnd - physicsTimeStart) * 1000.0f;




		const double drawTimeStart = GetTime();

		BeginDrawing();
		ClearBackground(COLOR_BG);

		drawBodies(physicsEngine);
		drawQuadTree(physicsEngine.getSpatialSystem().getQuadTree());

		DrawRectangle(5, 5, 340, 170, COLOR_TEXT_BG);
		DrawFPS(10, 10);


		DrawText("Objects : ", 10, 70, 20, COLOR_TEXT_MUTED);
		int objWidth = MeasureText("Objects : ", 20);
		DrawText(TextFormat("%zu", physicsWorld.getActiveBodies().size()), 10 + objWidth, 70, 20, COLOR_TEXT);

		DrawText("Last RayLib Draw Time : ", 10, 95, 20, COLOR_TEXT_MUTED);
		int drawWidth = MeasureText("Last RayLib Draw Time : ", 20);
		DrawText(TextFormat("%.2f ms", drawTime), 10 + drawWidth, 95, 20, COLOR_TEXT);

		DrawText("Physics Engine Runtime : ", 10, 120, 20, COLOR_TEXT_MUTED);
		int physWidth = MeasureText("Physics Engine Runtime : ", 20);
		DrawText(TextFormat("%.2f ms", physicsTime), 10 + physWidth, 120, 20, COLOR_TEXT);


		EndDrawing();
		const double drawTimeEnd = GetTime();
		drawTime =( drawTimeEnd - drawTimeStart) * 1000.0f;
	}





	return 0;
}