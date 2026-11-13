#pragma once
#include <spatial-system/quad_tree_data_structures.h>
#include <vector>
#include <physics_body.h>

namespace imperfecta
{


	struct QuadTreeTraversalState
	{
		std::vector<NodeId> m_currentNode;
		bool isTraversalDone = false;

		void reset()
		{
			m_currentNode.clear();
			isTraversalDone = false;
		}
	};


	struct ContactPair
	{
		PhysicsBodyID idA = INVALID_PHYSICS_BODY_ID;
		PhysicsBodyID idB = INVALID_PHYSICS_BODY_ID;
	};

}