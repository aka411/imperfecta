#pragma once
#include <physics_body.h>
#include <glm/vec3.hpp>
namespace imperfecta
{


	struct JacobianRow
	{
        PhysicsBodyID physicsBodyIDA = INVALID_PHYSICS_BODY_ID;
        PhysicsBodyID physicsBodyIDB = INVALID_PHYSICS_BODY_ID;


        glm::vec3 jLinearA{0.0f,0.0f,0.0f};
        glm::vec3  jAngularA{ 0.0f,0.0f,0.0f };

        glm::vec3 jLinearB{ 0.0f,0.0f,0.0f };
        glm::vec3  jAngularB{ 0.0f,0.0f,0.0f };

        float b = 0.0f;

        //JM-1J^T
        float effectiveInverseMass = 0.0f;

        //For solver
        float accumulatedLambda = 0.0f;
	};


}