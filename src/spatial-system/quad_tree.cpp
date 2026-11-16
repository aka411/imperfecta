#include <spatial-system/quad_tree.h>



namespace imperfecta
{

	bool QuadTree::isVectorInsideAABB2D(const AABB2D& AABB2D, const glm::vec2& vector)
	{
		if ((AABB2D.min.x <= vector.x && vector.x <= AABB2D.max.x))
		{
			if ((AABB2D.min.y <= vector.y && vector.y <= AABB2D.max.y))
			{
				return true;
			}
		}

		return false;
	}

	bool QuadTree::isAABB2DsIntersecting(const AABB2D& parentAABB2D, const AABB2D& testAABB2D)
	{
		return parentAABB2D.isIntersecting(testAABB2D);
	}

	bool QuadTree::isPerfectlyInsideOneOfQuadrant(const AABB2D& parentAABB2D, const AABB2D& testAABB2D)
	{
		const glm::vec2 midPoint = (parentAABB2D.max + parentAABB2D.min) / 2.0f;




		const float X1 = testAABB2D.min.x;
		const float X2 = testAABB2D.max.x;



		//What about equal -> treating them also as failures would be best 

		if (X1 < midPoint.x && midPoint.x < X2)
		{
			return false;
		}

		const float Y1 = testAABB2D.min.y;
		const float Y2 = testAABB2D.max.y;

		if (Y1 < midPoint.y && midPoint.y < Y2)
		{
			return false;
		}

		return true;
	}

	bool QuadTree::isPerfectlyInsideAABB2D(const AABB2D& parentAABB2D, const AABB2D& testAABB2D)
	{

		if (isVectorInsideAABB2D(parentAABB2D, testAABB2D.min))
		{
			if (isVectorInsideAABB2D(parentAABB2D, testAABB2D.max))
			{

				return true;
			}
		}


		return false;
	}





	//Tree Buidling Helpers



	AABB2D QuadTree::getAABB2DForQuadrant(const Quadrant quadrant, const AABB2D& parentAABB2D)
	{

		const glm::vec2 min = parentAABB2D.min;
		const glm::vec2 max = parentAABB2D.max;
		const glm::vec2 center = (min + max) / 2.0f;



		AABB2D targetBox;

		switch (quadrant)
		{
		case Quadrant::NW:
		{
			targetBox.max = { center.x,max.y };
			targetBox.min = { min.x,center.y };
			break;
		}

		case Quadrant::NE:
		{
			targetBox.max = { max.x,max.y };
			targetBox.min = { center.x,center.y };
			break;
		}

		case Quadrant::SE:
		{
			targetBox.max = { max.x,center.y };
			targetBox.min = { center.x,min.y };
			break;
		}

		case Quadrant::SW:
		{
			targetBox.max = { center.x,center.y };
			targetBox.min = { min.x,min.y };
			break;
		}
		default:
		{
			assert(false && "Unknown Quadrant enum used");
			break;
		}

		}

		return targetBox;

	}

	std::array<AABB2D, 4> QuadTree::getChildrenAABB2D(const AABB2D& parentAABB2D)
	{
		std::array<AABB2D, 4> childrenAABB2D;

		childrenAABB2D[0] = getAABB2DForQuadrant(Quadrant::NW, parentAABB2D);
		childrenAABB2D[1] = getAABB2DForQuadrant(Quadrant::NE, parentAABB2D);
		childrenAABB2D[2] = getAABB2DForQuadrant(Quadrant::SE, parentAABB2D);
		childrenAABB2D[3] = getAABB2DForQuadrant(Quadrant::SW, parentAABB2D);

		return childrenAABB2D;
	}

	uint8_t QuadTree::getArrayIndexForQuadrant(const Quadrant quadrant)
	{


		uint8_t index = static_cast<uint8_t>(quadrant);

		if (index >= 4)
		{
			assert(false && "Unknown Quadrant");
			return NULL_CHILD_INDEX;
		}

		return index;
	}




	NodeId QuadTree::getNextValidNodeToProcess(const NodeId nodeId, std::size_t& treeDepth) const
	{


		//gets next sibling or parents sibling if no more siblings
		//BFS like

		NodeId toProcessNodeId = nodeId;
		while (toProcessNodeId != NULL_NODE_ID)
		{
			const auto& node = m_nodes[toProcessNodeId];

			if (node.parentNodeId == NULL_NODE_ID)
			{
				return NULL_NODE_ID;
			}


			bool valid = false;
			NodeId resultNodeId = getNextValidSibling(toProcessNodeId);
			if (resultNodeId != NULL_NODE_ID)
			{
				return resultNodeId;
			}


			//we have no valid siblings repeat process by sending parent to process
			toProcessNodeId = node.parentNodeId;
			assert(treeDepth != 0);
			--treeDepth;
		}
		return NULL_NODE_ID;
	}




	//Tree traversal
	NodeId QuadTree::getNextValidSibling(const NodeId currentChild) const
	{


		if (currentChild == NULL_NODE_ID)
		{
			assert(currentChild != NULL_NODE_ID);
			return NULL_NODE_ID;
		}


		const NodeId parentNodeId = m_nodes[currentChild].parentNodeId;

		if (parentNodeId == NULL_NODE_ID)
		{
			return NULL_NODE_ID;
		}

		const auto& parentNode = m_nodes[parentNodeId];


		bool valid = false;
		NodeId resultNodeId = NULL_NODE_ID;
		const auto& children = parentNode.children;
		for (int i = 0; i < 4; ++i)
		{

			if (children[i] != NULL_NODE_ID && valid)
			{
				resultNodeId = children[i];
				return resultNodeId;
			}
			if (children[i] == currentChild)
			{
				valid = true;

			}
		}

		return NULL_NODE_ID;

	}



	NodeId QuadTree::getFirstValidChild(const NodeId nodeId) const
	{
		assert(nodeId != NULL_NODE_ID);

		auto& node = m_nodes[nodeId];
		for (int i = 0; i < 4; ++i)
		{
			if (node.children[i] != NULL_NODE_ID)
			{
				return node.children[i];
			}
		}

		return NULL_NODE_ID;
	}

	//DFS Helpers
	bool QuadTree::isLeafNode(const NodeId nodeId) const
	{
		assert(nodeId != NULL_NODE_ID);

		if (nodeId == NULL_NODE_ID)
		{
			return false;
		}
		const auto& node = m_nodes[nodeId];

		for (int i = 0; i < 4; ++i)
		{
			if (node.children[i] != NULL_NODE_ID)
			{
				return false;
			}
		}
		return true;
	};











	void QuadTree::setMaxTreeDepth(const size_t maxTreeDepth)
	{
		MAX_TREE_DEPTH = maxTreeDepth;
	}

	void QuadTree::setMaxElementsPerQuadrant(const size_t maxElementsPerQuadrant)
	{
		MAX_ELEMENTS_PER_QUADRANT = maxElementsPerQuadrant;
	}



	void QuadTree::setRootAABB2D(const AABB2D& rootAABB2D)
	{
		m_rootAABB2D = rootAABB2D;
	}

	void QuadTree::addBody(const PhysicsBodyID physicsBodyID)
	{

		m_elements.push_back(physicsBodyID);
	}

	void QuadTree::addBodyAABB2D(const AABB2D& aabb2d)
	{
		m_elementAABB2Ds.push_back(aabb2d);
	}






	//PUBLIC METHODS




	void QuadTree::buildTree()
	{





		Node rootNode{};
		rootNode.aabb2d = m_rootAABB2D;
		rootNode.startIndex = 0;
		rootNode.count = m_elements.size();

		m_nodes.push_back(rootNode);

		const NodeId rootNodeId = 0;
		NodeId nodeIdToPoccess = rootNodeId;



		//Used to track current tree depth
		size_t treeDepth = 0;

		//Exit condition is node is Invalid
		while (nodeIdToPoccess != NULL_NODE_ID)
		{


			const NodeId CURRENT_NODE_ID = nodeIdToPoccess;
			const AABB2D currentAABB2D = m_nodes[CURRENT_NODE_ID].aabb2d;
			const uint32_t currentNodeElementCount = m_nodes[CURRENT_NODE_ID].count;



			if (currentNodeElementCount <= MAX_ELEMENTS_PER_QUADRANT || treeDepth >= MAX_TREE_DEPTH)
			{
				//Need to select next based on what is left or exit
				if (m_nodes[CURRENT_NODE_ID].parentNodeId == NULL_NODE_ID)
				{
					nodeIdToPoccess = NULL_NODE_ID;
				}
				else
				{
					//We need to select next valid
					//----->select next if no next signal false means check parent, its a back track till valid


					nodeIdToPoccess = getNextValidNodeToProcess(CURRENT_NODE_ID, treeDepth);//return NULL_NODE_ID if no more remaining

				}

				continue;
			}



			//Continue to process parent and children


			//Process parent
			const Node currentNode = m_nodes[CURRENT_NODE_ID];
			std::size_t replacableIndex = m_nodes[CURRENT_NODE_ID].startIndex;
			std::size_t newCountForCurrentNode = 0;
			for (uint32_t i = 0; i < currentNodeElementCount; ++i)
			{
				const size_t currentIndex = currentNode.startIndex + i;
				if (!isPerfectlyInsideOneOfQuadrant(currentAABB2D, m_elementAABB2Ds[currentIndex]))
				{
					//store in parent
					std::swap(m_elements[replacableIndex], m_elements[currentIndex]);//for element
					std::swap(m_elementAABB2Ds[replacableIndex], m_elementAABB2Ds[currentIndex]);//for aabb


					++replacableIndex;
					++newCountForCurrentNode;
				}

			}

			//store new data of parent
			auto& currentNodeRef = m_nodes[CURRENT_NODE_ID];

			currentNodeRef.count = newCountForCurrentNode;
			if (newCountForCurrentNode == 0)
			{
				currentNodeRef.startIndex = 0;
			}






			//Process Children

			const std::array <Quadrant, 4> QUADRANTS = { Quadrant::NW,Quadrant::NE,Quadrant::SE,Quadrant::SW };


			std::size_t REMAINING_ELEMENT_COUNT = currentNodeElementCount - newCountForCurrentNode;

			std::array<AABB2D, 4> childrenAABB = getChildrenAABB2D(currentAABB2D);
			if (REMAINING_ELEMENT_COUNT != 0)
			{
				for (const auto& quad : QUADRANTS)
				{
					if (REMAINING_ELEMENT_COUNT == 0)
					{
						continue;
					}

					const auto index = getArrayIndexForQuadrant(quad);
					const size_t startIndex = replacableIndex;
					size_t newCount = 0;
					for (size_t i = 0; i < REMAINING_ELEMENT_COUNT;++i)
					{
						const size_t currentIndex = startIndex + i;

						if (isPerfectlyInsideAABB2D(childrenAABB[index], m_elementAABB2Ds[currentIndex]))
						{
							std::swap(m_elements[replacableIndex], m_elements[currentIndex]);//for element
							std::swap(m_elementAABB2Ds[replacableIndex], m_elementAABB2Ds[currentIndex]);//for aabb


							++replacableIndex;
							++newCount;
						}




					}


					if (REMAINING_ELEMENT_COUNT < newCount)
					{
						assert(false && "Something went wrong");
					}

					REMAINING_ELEMENT_COUNT = REMAINING_ELEMENT_COUNT - newCount;

					//if count greater than zero add new node at quadrant
					if (newCount > 0)
					{
						Node newChildNode{};
						assert(CURRENT_NODE_ID != NULL_NODE_ID);
						newChildNode.parentNodeId = CURRENT_NODE_ID;
						newChildNode.startIndex = startIndex;
						newChildNode.count = newCount;
						newChildNode.aabb2d = childrenAABB[index];

						NodeId childNodeId = m_nodes.size();
						m_nodes.push_back(newChildNode);

						auto& updateParentNodeRef = m_nodes[CURRENT_NODE_ID];
						updateParentNodeRef.children[index] = childNodeId;



					}


				}

				//assert(REMAINING_ELEMENT_COUNT == 0 && "Left over unprocessed");
				//Next to process
				nodeIdToPoccess = getFirstValidChild(CURRENT_NODE_ID);
				++treeDepth;


			}
			else
			{


				nodeIdToPoccess = getNextValidNodeToProcess(CURRENT_NODE_ID, treeDepth);//return NULL_NODE_ID if no more remaining

			}


		}



	}










	//Query

	bool QuadTree::collectPairsViaDFS(QuadTreeTraversalState& quadTreeTraversalState, std::vector<ContactPair>& contactPairCache) const
	{
		contactPairCache.clear();

		auto& traversalStack = quadTreeTraversalState.m_currentNode;

		if (quadTreeTraversalState.isTraversalDone) [[unlikely]]
		{
			return false;
		}
		if (traversalStack.empty()) [[unlikely]]
		{
			traversalStack.push_back(0);
		}

		const auto& topNode = m_nodes[traversalStack.back()];

		//Self
		for (size_t i = 0; i < topNode.count; ++i)
		{
			const auto indexA = topNode.startIndex + i;//Index to array that stores actual IDs;

			for (size_t j = i + 1; j < topNode.count; ++j)
			{

				const auto indexB = topNode.startIndex + j;

				ContactPair contactPair;
				contactPair.idA = m_elements[indexA];
				contactPair.idB = m_elements[indexB];

				//Dont insert pairs that dont intersect
				if (!m_elementAABB2Ds[indexA].isIntersecting(m_elementAABB2Ds[indexB]))continue;

				contactPairCache.push_back(contactPair);
			}
		}


		//Parent to Current pairs
		if (!traversalStack.empty())
		{
			for (auto it = traversalStack.begin(); it != traversalStack.end() - 1; ++it)
			{
				const auto& nodeId = *it;//-1 to avoid self check
				const auto& parentNode = m_nodes[nodeId];

				for (size_t i = 0; i < parentNode.count; ++i)
				{
					const auto indexA = parentNode.startIndex + i;//Index to array that stores actual IDs;



					for (size_t j = 0; j < topNode.count; ++j)
					{

						const auto indexB = topNode.startIndex + j;

						ContactPair contactPair;
						contactPair.idA = m_elements[indexA];
						contactPair.idB = m_elements[indexB];

						//Dont insert pairs that dont intersect
						if (!m_elementAABB2Ds[indexA].isIntersecting(m_elementAABB2Ds[indexB]))continue;

						contactPairCache.push_back(contactPair);
					}

				}
			}



		}





		while (true)
		{



			if (isLeafNode(traversalStack.back()))
			{
				while (true)
				{
					//Get sibling
					const auto nextSibling = getNextValidSibling(traversalStack.back());
					if (nextSibling == NULL_NODE_ID)
					{
						//Go to parent
						traversalStack.pop_back();
						//Check if  parent valid or stack empty
						//If stack empty we have run out of siblings
						if (traversalStack.empty())
						{
							quadTreeTraversalState.isTraversalDone = true;
							return false;
							break;
						}
						//continue;//check parents sibling
					}
					else
					{
						assert(!traversalStack.empty());
						traversalStack.pop_back();
						traversalStack.push_back(nextSibling);
						break;//Go to check exit condition
					}

				}
			}
			else
			{

				//Go down one level
				traversalStack.push_back(getFirstValidChild(traversalStack.back()));
				//continue;//Go check exit condition

			}


			//Check exit conditions here
			//Exit conditions -> Node with valid count , Stack empty
			if (traversalStack.empty())
			{
				//assert(false);
				quadTreeTraversalState.isTraversalDone = true;

				return false;
				break;
			}
			if (m_nodes[traversalStack.back()].count != 0)
			{
				return true;
				break;//Exit condition met
			}

		}


		assert(false && "Dead Code excecuted");
		return false;
	}


	void QuadTree::queryArea(const AABB2D& area, std::vector<PhysicsBodyID>& cache) const
	{


		//O(n)
		for (const auto& node : m_nodes)
		{
			//If QueryArea even touches a node aabb2d get its elements
			if (isAABB2DsIntersecting(area, node.aabb2d))
			{
				const size_t count = node.count;
				if (count != 0)
				{
					const size_t startIndex = node.startIndex;

					for (size_t i = startIndex; i < startIndex + count; ++i)
					{
						cache.push_back(m_elements[i]);
					}

				}
			}

		}
	}




	//Debug

	void QuadTree::validateState() const
	{
		std::size_t count = 0;

		for (const auto& node : m_nodes)
		{
			count += node.count;
		}


		assert(count <= m_elements.size() && "Validation failed : Nodes contain more number of elements in total than available");


	}


	const std::vector<Node>& QuadTree::getAllNodes() const
	{
		return m_nodes;
	}


	//State Management
	void QuadTree::reset()
	{
		m_elements.clear();
		m_elementAABB2Ds.clear();

		m_nodes.clear();

		//m_rootAABB2D;
	}
}

