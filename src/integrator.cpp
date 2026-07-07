#include <integrator.h>
#include <glm/gtc/quaternion.hpp>

namespace imperfecta
{




	void Integrator::integrate(std::vector<PhysicsBody>& PhysicsBodies, const float dT)
	{


		for (auto& body : PhysicsBodies)
		{
		

			auto& kinamaticProperties = body.getKinamaticProperties();

			if (kinamaticProperties.kinamaticType == KinamaticType::STATIC)
			{
				continue;
			}

			//Linear Part
			kinamaticProperties.linearVelocity = kinamaticProperties.linearVelocity + kinamaticProperties.linearAcceleration * dT;
			kinamaticProperties.position = kinamaticProperties.position + kinamaticProperties.linearVelocity * dT;

			//Angular Part
			kinamaticProperties.angularVelocity = kinamaticProperties.angularVelocity + kinamaticProperties.angularAcceleration * dT;

			glm::quat angularVelQuat = {0.0f,kinamaticProperties.angularVelocity};
			glm::quat quatDer = 0.5f * kinamaticProperties.orientation * angularVelQuat;
			kinamaticProperties.orientation = kinamaticProperties.orientation + quatDer * dT;

			kinamaticProperties.orientation = glm::normalize(kinamaticProperties.orientation);


			//Update inertia tensor
			auto& physicalProperties = body.getPhysicalProperties();
			const auto R = glm::mat3_cast(kinamaticProperties.orientation);
			physicalProperties.inverseInertiaTensorWorld = R * physicalProperties.inverseInertiaTensorLocal * glm::transpose(R);


			//Reset Accelerations
			kinamaticProperties.linearAcceleration = glm::vec3{ 0.0f };
			kinamaticProperties.angularAcceleration = glm::vec3{ 0.0f };


			body.update();
		}

	}



}