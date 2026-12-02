#include <physics_engine.h>
#include <collision-system/collision_system.h>
#include <constraint-solver/jacobian.h>
#include <constraint-solver/pgs_solver.h>
#include <integrator.h>
#include <collision-system/collision_detection_methods.h>
#include <iostream>


namespace imperfecta
{

	PhysicsEngine::PhysicsEngine() :
		m_physicsWorld(),
		m_spatialSystem(m_physicsWorld)
	{

		CollisionSystem::initializeCollisionDispatchTable();//Called to fill COLLISION_DISPATCH_TABLE
	}

	PhysicsWorld& PhysicsEngine::getPhysicsWorld()
	{
		return m_physicsWorld;
	}

	const PhysicsWorld& PhysicsEngine::getPhysicsWorld() const
	{
		return m_physicsWorld;
	}





	//Working scratchpad management
	void PhysicsEngine::resetAllScratchpads()
	{
		m_quadTreeTraversalState.reset();
		m_broadPhaseQueryPairCache.clear();

		m_contactManifoldCache.clear();

		m_jacobianRowCache.clear();
	}

	//Helper methods
	bool PhysicsEngine::getBroadPhase(QuadTreeTraversalState& quadTreeTraversalState, std::vector<ContactPair>& cache)
	{
		return m_spatialSystem.getBodies(quadTreeTraversalState, cache);
	}



	//Collision constraint creator
	void PhysicsEngine::createCollisionConstraints(PhysicsWorld& physicsWorld, std::vector<ContactManifold>& contactManifolds, std::vector<JacobianRow>& jacobianRows, const float dt)
	{


		




		for (const auto& contactManifold : contactManifolds)
		{
			JacobianRow jacobianRow;


			const auto& bodyA = physicsWorld.getPhysicsBody(contactManifold.physicsBodyIDA);
			const auto& bodyB = physicsWorld.getPhysicsBody(contactManifold.physicsBodyIDB);

			const auto& kinamaticA = bodyA.getKinamaticProperties();
			const auto& kinamaticB = bodyB.getKinamaticProperties();

			const auto rA = contactManifold.contactPoints[0].localPointA;
			const auto rB = contactManifold.contactPoints[0].localPointB;
			const auto N = contactManifold.collisionNormal;

			//JM-1JT
			const auto& physicalPropertiesA = bodyA.getPhysicalProperties();
			const auto& physicalPropertiesB = bodyB.getPhysicalProperties();


			const auto& invMassA = physicalPropertiesA.inverseMass;
			const auto& invMassB = physicalPropertiesB.inverseMass;


			//const glm::vec3 invMassAVec = { invMassA ,invMassA ,invMassA };
			//const glm::vec3 invMassBVec = { invMassB ,invMassB ,invMassB };



			const auto& invIA = physicalPropertiesA.inverseInertiaTensorWorld;
			const auto& invIB = physicalPropertiesB.inverseInertiaTensorWorld;




			jacobianRow.physicsBodyIDA = contactManifold.physicsBodyIDA;
			jacobianRow.jLinearA = N;//  B ----> A

			jacobianRow.jAngularA = glm::cross(rA, N);

			jacobianRow.physicsBodyIDB = contactManifold.physicsBodyIDB;
			jacobianRow.jLinearB = -N;//  A ----> B
			jacobianRow.jAngularB = -glm::cross(rB, N);


			jacobianRow.b = contactManifold.penetrationDepth * ( (0.2f) /(dt));



		
			const float linearA = invMassA * glm::dot(jacobianRow.jLinearA, jacobianRow.jLinearA);
			const float linearB = invMassB * glm::dot(jacobianRow.jLinearB, jacobianRow.jLinearB);


			//JM-1J^T
			jacobianRow.effectiveInverseMass =
				+ linearA
				+ linearB
				+ glm::dot((jacobianRow.jAngularA * invIA), jacobianRow.jAngularA)
				+ glm::dot((jacobianRow.jAngularB * invIB), jacobianRow.jAngularB)
				;


			jacobianRow.accumulatedLambda = 0.0f;
			jacobianRows.push_back(jacobianRow);


		}


	}



	void PhysicsEngine::update(const float dt)
	{



		resetAllScratchpads();


		m_spatialSystem.reset();
		m_spatialSystem.run();
		m_spatialSystem.getQuadTree().validateState();//Only for debug builds


	
		while (m_spatialSystem.getBodies(m_quadTreeTraversalState, m_broadPhaseQueryPairCache))
		{



			//per loop clear
			m_contactManifoldCache.clear();
			m_jacobianRowCache.clear();



			CollisionSystem::detectCollision(m_physicsWorld, m_broadPhaseQueryPairCache.data(), m_broadPhaseQueryPairCache.size(), m_contactManifoldCache);


			createCollisionConstraints(m_physicsWorld, m_contactManifoldCache, m_jacobianRowCache,dt);


			//Feed constraints into PGS 
			ProjectedGaussSeidelSolver::solve(m_physicsWorld, m_jacobianRowCache.data(), m_jacobianRowCache.size());



		}


		

		Integrator::integrate(m_physicsWorld.getPhysicsBodies(), dt);


	}


	//For Debugging
	SpatialSystem& PhysicsEngine::getSpatialSystem()
	{
		return m_spatialSystem;
	}

}