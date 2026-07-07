#include <constraint-solver/pgs_solver.h>



namespace imperfecta
{





	float ProjectedGaussSeidelSolver::getLambda(const JacobianRow& jacobianRow,const KinamaticProperties& kA, const KinamaticProperties& kB)
	{
		


			if (jacobianRow.effectiveInverseMass <= 0.0f)
			{
				return 0.0f;
			}

			const auto& vA = kA.linearVelocity;
			const auto& vB = kB.linearVelocity;


			const auto& wA = kA.angularVelocity;
			const auto& wB = kB.angularVelocity;

			const auto& cLA = jacobianRow.jLinearA;
			const auto& cLB = jacobianRow.jLinearB;

			const auto& cWA = jacobianRow.jAngularA;
			const auto& cWB = jacobianRow.jAngularB;


		// J * V 
		float JV = glm::dot(cLA, vA) +
			glm::dot(cWA, wA) +
			glm::dot(cLB, vB) +
			glm::dot(cWB, wB);


		



	
		const float lambda = (jacobianRow.b - JV) / jacobianRow.effectiveInverseMass;


		return lambda;
	}





	void ProjectedGaussSeidelSolver::solve(PhysicsWorld& physicsWorld, JacobianRow* jacobianRow, const uint64_t rowCount)
	{

		for (int step = 0; step < 2; ++step)
		{



			for (uint64_t i = 0; i < rowCount; ++i)
			{

				auto& constraintRow = jacobianRow[i];


				auto& bodyA = physicsWorld.getPhysicsBody(constraintRow.physicsBodyIDA);
				auto& bodyB = physicsWorld.getPhysicsBody(constraintRow.physicsBodyIDB);

				auto& kinmaticA = bodyA.getKinamaticProperties();
				const auto& physicalPropertiesA = bodyA.getPhysicalProperties();

				auto& kinmaticB = bodyB.getKinamaticProperties();
				const auto& physicalPropertiesB = bodyB.getPhysicalProperties();




				const float oldLambda = constraintRow.accumulatedLambda;
				const float correctiveLambda = getLambda(constraintRow, kinmaticA, kinmaticB);

				
				constraintRow.accumulatedLambda += correctiveLambda;

				const float newLambda = std::max(0.0f, constraintRow.accumulatedLambda);
				
				const float deltaLambda =  newLambda - oldLambda;






				kinmaticB.linearVelocity += constraintRow.jLinearB * (physicalPropertiesB.inverseMass * deltaLambda);
				kinmaticB.angularVelocity += constraintRow.jAngularB * (physicalPropertiesB.inverseInertiaTensorWorld * deltaLambda);

				kinmaticA.linearVelocity += constraintRow.jLinearA * (physicalPropertiesA.inverseMass * deltaLambda);
				kinmaticA.angularVelocity += constraintRow.jAngularA * (physicalPropertiesA.inverseInertiaTensorWorld * deltaLambda);
				

			}





		}


	}



}