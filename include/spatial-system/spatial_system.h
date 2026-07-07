#pragma once
#include <spatial-system/quad_tree.h>


namespace imperfecta
{
	class PhysicsWorld;
	class SpatialSystem
	{

	private:

		PhysicsWorld* m_physicsWorld = nullptr;
		QuadTree m_quadTree;

	public:

		SpatialSystem(PhysicsWorld& physicsWorld);


		
		void run();

		bool getBodies(QuadTreeTraversalState& quadTreeTraversalState, std::vector<PhysicsBodyID>& cache);
		void reset();


		QuadTree& getQuadTree();


	};



}