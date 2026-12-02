#pragma once
#include <limits>

namespace imperfecta
{

	inline constexpr float POSITIVE_FLOAT_MAX = std::numeric_limits<float>::max();
	inline constexpr float NEGATIVE_FLOAT_MAX = std::numeric_limits<float>::lowest();
	inline constexpr float MACHINE_EPSILON_FLOAT = std::numeric_limits<float>::epsilon();

}



