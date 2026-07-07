#pragma once
#include <physics_world.h>
#include "jacobian.h"



namespace imperfecta
{



	class ProjectedGaussSeidelSolver
	{

	private:

		static float getLambda(const JacobianRow& jacobianRow, const KinamaticProperties& kA, const KinamaticProperties& kB);

	public:



		static void solve(PhysicsWorld& physicsWorld, JacobianRow* jacobianRow, const uint64_t rowCount);

	};



}