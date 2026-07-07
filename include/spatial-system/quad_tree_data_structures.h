#pragma once
#include <cstdint>
#include <limits>


namespace imperfecta
{


	using NodeId = uint32_t;
	using ChildIndex = uint8_t;

	constexpr NodeId NULL_NODE_ID = std::numeric_limits<NodeId>::max();
	constexpr ChildIndex NULL_CHILD_INDEX = std::numeric_limits<ChildIndex>::max();

}