#pragma once
#include <vector>
#include <physics_body.h>


namespace imperfecta
{

	class Integrator
	{

	private:

		Integrator() = delete;

	public:


		static void integrate(std::vector<PhysicsBody>& PhysicsBodies, const float dT);



	};
}