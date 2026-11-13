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

		NodeId parentNodeId{ NULL_NODE_ID };

		NodeId children[4] =
		{
 NULL_NODE_ID, NULL_NODE_ID,
 NULL_NODE_ID, NULL_NODE_ID
		};


		uint32_t startIndex{ 0 };
		uint32_t count{ 0 };

		AABB2D aabb2d{};
	};

	class QuadTree
	{

	private:

		std::vector<PhysicsBodyID> m_elements;
		std::vector<AABB2D> m_elementAABB2Ds;



		std::vector<Node> m_nodes;

		
		size_t MAX_TREE_DEPTH{ 10 };
		size_t MAX_ELEMENTS_PER_QUADRANT{ 4 };


		AABB2D m_rootAABB2D;

		// AABB2D Helpers

		static bool isVectorInsideAABB2D(const AABB2D& AABB2D, const glm::vec2& vector);
		static bool isAABB2DsIntersecting(const AABB2D& parentAABB2D, const AABB2D& testAABB2D);
		static bool isPerfectlyInsideOneOfQuadrant(const AABB2D& parentAABB2D, const AABB2D& testAABB2D);
		static bool isPerfectlyInsideAABB2D(const AABB2D& parentAABB2D, const AABB2D& testAABB2D);

		//Tree Buidling Helpers

		static AABB2D getAABB2DForQuadrant(const Quadrant quadrant, const AABB2D& parentAABB2D);
		static std::array<AABB2D, 4> getChildrenAABB2D(const AABB2D& parentAABB2D);

		static uint8_t getArrayIndexForQuadrant(const Quadrant quadrant);


		NodeId getNextValidNodeToProcess(const NodeId nodeId, std::size_t& treeDepth) const;


		//Tree traversal
		NodeId getNextValidSibling(const NodeId currentChild) const;
		NodeId getFirstValidChild(const NodeId nodeId) const;



		//DFS Helpers
		bool isLeafNode(const NodeId nodeId) const;

		//Traversal Helpers
		void doDFS() const;
		void doSideStep() const;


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

		bool collectPairsViaDFS(QuadTreeTraversalState& quadTreeTraversalState, std::vector<ContactPair>& contactPairCache) const;
		void queryArea(const AABB2D& area, std::vector<PhysicsBodyID>& cache) const;


		//Debug
		void validateState() const;
		const std::vector<Node>& getAllNodes() const;
		
		//State Management
		void reset();
	};





}