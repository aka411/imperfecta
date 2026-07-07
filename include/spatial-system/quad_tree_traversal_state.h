
#include <spatial-system/quad_tree_data_structures.h>
#include <cstddef>


namespace imperfecta
{


	struct QuadTreeTraversalState
	{


		std::size_t toPopOutNext = 0;
		NodeId nextNodeId = NULL_NODE_ID;


		bool transversalDone = false;

		void reset()
		{
			toPopOutNext = 0;
			nextNodeId = NULL_NODE_ID;
			transversalDone = false;
		}

	};

}