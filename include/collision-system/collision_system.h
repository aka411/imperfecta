#pragma once
#include <vector>
#include <collision-system/conatct_manifold.h>
#include <physics_world.h>
#include <spatial-system/quad_tree_traversal_state.h>



namespace imperfecta
{



	
	class CollisionSystem
	{

	private:

		static bool detectCollision(const Shape& shapeA, const Shape& shapeB, ContactManifold& contactManifold);

		

	public:


		CollisionSystem();

		static void initializeCollisionDispatchTable();
		static void detectCollision(const PhysicsWorld& physicsWorld, ContactPair* contactPairs, const size_t numOfBodies, std::vector<ContactManifold>& contactManifoldCache);


	};




}