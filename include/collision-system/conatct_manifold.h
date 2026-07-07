#pragma once
#include <glm/vec3.hpp>
#include <physics_body.h>


namespace imperfecta
{

	struct ContactPoint
	{
		//Relative to COM
		glm::vec3 localPointA{ 0.0f,0.0f,0.0f };
		glm::vec3 localPointB{ 0.0f,0.0f,0.0f };

	};


	struct ContactManifold
	{
		PhysicsBodyID physicsBodyIDA = INVALID_PHYSICS_BODY_ID;
		PhysicsBodyID physicsBodyIDB = INVALID_PHYSICS_BODY_ID;

		glm::vec3 collisionNormal{0.0f,0.0f,0.0f};

		ContactPoint contactPoints[4];
		uint8_t countOfContactPoints = 0;

		float penetrationDepth = 0.0f;


	};





}