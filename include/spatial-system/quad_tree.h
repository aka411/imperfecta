#pragma once
#include <cstdint>
#include <spatial-system/quad_tree_data_structures.h>
#include <collision-system/geometry.h>
#include <vector>
#include <array>

#include <spatial-system/quad_tree_traversal_state.h>
#include <physics_body.h>

namespace imperfecta
{

	enum class Quadrant : uint8_t
	{
		NW = 0,
		NE = 1,
		SE = 2,
		SW = 3
	};




	struct Node
	{

		NodeId parentNodeId = NULL_NODE_ID;

		NodeId children[4] =
		{
 NULL_NODE_ID, NULL_NODE_ID,
 NULL_NODE_ID, NULL_NODE_ID
		};


		uint32_t startIndex = 0;
		uint32_t count = 0;

		AABB2D aabb2d;
	};

	class QuadTree
	{

	private:

		std::vector<PhysicsBodyID> m_elements;
		std::vector<AABB2D> m_elementAABB2Ds;

		//Optimization more memory usage
		//This is for later redesign
		//std::vector<size_t> m_lightObjectIndex;//move this around


		std::vector<Node> m_nodes;

		//
		 size_t MAX_TREE_DEPTH = 8;
		 size_t MAX_ELEMENTS_PER_QUADRANT = 4;


		AABB2D m_rootAABB2D;

	private:


		static bool isVectorInsideAABB2D(const AABB2D&AABB2D, const glm::vec2& vector);
		static bool isInAABB2D(const AABB2D& parentAABB2D, const AABB2D& testAABB2D);
		static bool isPerfectlyInsideOneOfQuadrant(const AABB2D& parentAABB2D, const AABB2D& testAABB2D);
		static bool isPerfectlyInsideAABB2D(const AABB2D& parentAABB2D, const AABB2D& testAABB2D);

		//Tree Buidling Helpers
		
		static AABB2D getAABB2DForQuadrant(const Quadrant quadrant, const AABB2D parentAABB2D);

		static std::array<AABB2D, 4> getChildrenAABB2D(const AABB2D& parentAABB2D);

		static uint8_t getArrayIndexForQuadrant(const Quadrant quadrant);

		void swapElements(const size_t a, const size_t b);
		void swapElementsAABB2D(const size_t a, const size_t b);

		//Tree traversal
		NodeId getNextValidSibling(const NodeId currentChild) const;

		NodeId getNextValidNodeToProcess(const NodeId nodeId,std::size_t& treeDepth) const;
		NodeId getFirstValidChild(const NodeId nodeId) const;



		//DFS Helpers


		bool isLeafNode(const NodeId nodeId) const;
		NodeId goDownDFS(const NodeId nodeId) const;


		void setNextState(QuadTreeTraversalState& traversalState, const NodeId currentLeafNodeId) const;
		NodeId doDFS(std::vector<PhysicsBodyID>& cache, const NodeId nodeId) const;

	public:



		QuadTree() = default;

		//Data Filling Logic
		void setMaxTreeDepth(const size_t maxTreeDepth);
		void setMaxElementsPerQuadrant(const size_t maxElementsPerQuadrant);

		void setRootAABB2D(const AABB2D& rootAABB2D);

		//
		void addBody(const PhysicsBodyID physicsBodyID);
		void addBodyAABB2D(const AABB2D& aabb2d);




		void buildTree();


		//Query

		bool collectViaDFS(QuadTreeTraversalState& quadTreeTraversalState, std::vector<PhysicsBodyID>& cache) const;


		//Debug
		void validateState() const;
		const std::vector<Node>& getAllNodes() const;
		static void validateIterator(const QuadTreeTraversalState& quadTreeTraversalState, const std::vector<PhysicsBodyID>& cache);

		//State Management
		void reset();
	};





}