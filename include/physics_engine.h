#pragma once
#include <physics_world.h>
#include <spatial-system/spatial_system.h>
#include <data-structures/ring_buffer.h>
#include <collision-system/conatct_manifold.h>
#include <data-structures/ring_buffer_single_threaded.h>
#include <constraint-solver/jacobian.h>


namespace imperfecta
{

	//class PhysicsBody;

	class PhysicsEngine
	{

	private:

		PhysicsWorld m_physicsWorld;
		SpatialSystem m_spatialSystem;


	private:

		//Working scratchpad

		//per engine update resetable only
		QuadTreeTraversalState m_quadTreeTraversalState;
		std::vector<PhysicsBodyID> m_broadPhaseQueryCache;

		//Per loop resetable
		std::vector<ContactManifold> m_contactManifoldCache;
		std::vector<JacobianRow> m_jacobianRowCache;//Constraint buffer


	private:

		//Working scratchpad management
		void resetAllScratchpads();
	


		//Helper methods
		bool getBroadPhase(QuadTreeTraversalState& quadTreeTraversalState, std::vector<PhysicsBodyID>& cache);


		//Collision constraint creator
		static void createCollisionConstraints(PhysicsWorld& physicsWorld,std::vector<ContactManifold>& contactManifolds, std::vector<JacobianRow>& jacobianRows, const float dt);

	public:

		PhysicsEngine();


		//World management
		PhysicsWorld& getPhysicsWorld();
		const PhysicsWorld& getPhysicsWorld() const;


		void update(const float dt);

		//For Debugging
		SpatialSystem& getSpatialSystem();

	};



}