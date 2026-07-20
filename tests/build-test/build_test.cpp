#include <physics_engine.h>


int main()
{
	imperfecta::PhysicsEngine physicsEngine;
	volatile imperfecta::PhysicsWorld& physicsWorld = physicsEngine.getPhysicsWorld();

	(void)physicsWorld;

	return 0;
}