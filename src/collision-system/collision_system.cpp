#include <collision-system/collision_system.h>
#include <collision-system/shape.h>
#include <collision-system/collision_detection_methods.h>



namespace imperfecta
{

	using CollisionFunc = bool (*)(const void*, const void*, ContactManifold&);


	constexpr std::uint8_t NUM_OF_SHAPES = static_cast<std::uint8_t>(ShapeType::NUM_OF_SHAPES);
	static CollisionFunc g_COLLISION_DISPATCH_TABLE[NUM_OF_SHAPES][NUM_OF_SHAPES];





	template<typename T1, typename T2, bool(*func)(const T1&, const T2&, ContactManifold&)>
	void registerCollisionFunction(const ShapeType s1, const ShapeType s2)
	{

	

		auto Wrapper = [](const void* a, const void* b, ContactManifold& cm) -> bool
			{

				return func(*static_cast<const T1*>(a), *static_cast<const T2*>(b), cm);
			};

		const uint8_t shapeIndexA = static_cast<uint8_t>(s1);
		const uint8_t shapeIndexB = static_cast<uint8_t>(s2);

		g_COLLISION_DISPATCH_TABLE[shapeIndexA][shapeIndexB] = Wrapper;


	}


	void CollisionSystem::initializeCollisionDispatchTable()
	{


		registerCollisionFunction<AABB2DShape, AABB2DShape, isColliding>(ShapeType::AABB2D, ShapeType::AABB2D);
		registerCollisionFunction<OOBB2DShape, OOBB2DShape, isColliding>(ShapeType::OOBB2D, ShapeType::OOBB2D);

	}




	CollisionSystem::CollisionSystem()
	{

		//initializeCollisionDispatchTable();
	}


	bool CollisionSystem::detectCollision(const Shape& shapeA, const Shape& shapeB, ContactManifold& contactManifold)
	{



		const uint8_t shapeIndexA = static_cast<uint8_t>(shapeA.getShapeType());
		const uint8_t shapeIndexB = static_cast<uint8_t>(shapeB.getShapeType());

		assert(g_COLLISION_DISPATCH_TABLE[shapeIndexA][shapeIndexB] != nullptr);
		return g_COLLISION_DISPATCH_TABLE[shapeIndexA][shapeIndexB](static_cast<const void*>(&shapeA), static_cast<const void*>(&shapeB), contactManifold);

	}



	void CollisionSystem::detectCollision(const PhysicsWorld& physicsWorld, ContactPair* contactPairs, const size_t numOfBodies, std::vector<ContactManifold>& contactManifoldCache)
	{


		assert(!(numOfBodies != 0 && contactPairs == nullptr));

		for (size_t i = 0; i < numOfBodies; ++i)
		{

		
				const PhysicsBodyID idA = contactPairs[i].idA;
				const PhysicsBodyID idB = contactPairs[i].idB;

				const PhysicsBody& bodyA = physicsWorld.getPhysicsBody(idA);
				const PhysicsBody& bodyB = physicsWorld.getPhysicsBody(idB);

				
				ContactManifold contactManifold;

				//For debugging
				contactManifold.physicsBodyIDA = idA;
				contactManifold.physicsBodyIDB = idB;

				//BroadPhase
				//This might be redundant, need to confirm later
				if (!bodyA.getWorldAABB2D().isIntersecting(bodyB.getWorldAABB2D()))
				{
					continue;
				}

				// Narrow phase
				if (detectCollision(bodyA.getShape(), bodyB.getShape(), contactManifold))
				{

					contactManifold.physicsBodyIDA = idA;
					contactManifold.physicsBodyIDB = idB;
					

					contactManifoldCache.push_back(contactManifold);
				}



			}


	}




}