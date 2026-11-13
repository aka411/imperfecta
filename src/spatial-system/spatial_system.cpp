#include <spatial-system/spatial_system.h>
#include <physics_world.h>
#include <iostream>
#include <chrono>

namespace imperfecta
{





	SpatialSystem::SpatialSystem(PhysicsWorld& physicsWorld) :
		m_physicsWorld(&physicsWorld)

	{



	}


	void SpatialSystem::run()
	{
		for (auto& body : m_physicsWorld->getActiveBodies())
		{
			m_quadTree.addBody(body);
			m_quadTree.addBodyAABB2D(m_physicsWorld->getPhysicsBody(body).getWorldAABB2D());
		}


		AABB2D worldBox = m_physicsWorld->getWorldAABB2D();



		m_quadTree.setRootAABB2D(worldBox);

		//auto start = std::chrono::steady_clock::now();

		m_quadTree.buildTree();

		//auto end = std::chrono::steady_clock::now();
		//auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end - start);
		//std::cout << "Execution time: " << duration.count() / 1000.0 << " ms" << std::endl;

	}




	bool SpatialSystem::getBodies(QuadTreeTraversalState& quadTreeTraversalState, std::vector<ContactPair>& cache)
	{
		return m_quadTree.collectPairsViaDFS(quadTreeTraversalState, cache);
	}




	void SpatialSystem::reset()
	{
		m_quadTree.reset();
	}

	QuadTree& SpatialSystem::getQuadTree()
	{
		return m_quadTree;
	}

}