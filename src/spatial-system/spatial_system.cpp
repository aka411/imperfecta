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


		AABB2D aabb2d;
		aabb2d.min = { -10000,-10000 };
		aabb2d.max = { 10000,10000 };

		m_quadTree.setRootAABB2D(aabb2d);

		auto start = std::chrono::steady_clock::now();

		m_quadTree.buildTree();

		//auto end = std::chrono::steady_clock::now();
		//auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end - start);
		//std::cout << "Execution time: " << duration.count() / 1000.0 << " ms" << std::endl;

	}




	bool SpatialSystem::getBodies(QuadTreeTraversalState& quadTreeTraversalState, std::vector<PhysicsBodyID>& cache)
	{

		return m_quadTree.collectViaDFS(quadTreeTraversalState, cache);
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