#pragma once
#include <vector>
#include <physics_body.h>


namespace imperfecta
{

	class PhysicsWorld
	{

	private:

		std::vector<PhysicsBody> m_physicsBodies;
		std::vector<PhysicsBodyID> m_activeBodyIds;
	public:

		PhysicsWorld();


		PhysicsBodyID addPhysicsBody(PhysicsBody&& physicsBody);


		PhysicsBody& getPhysicsBody(const PhysicsBodyID physicsBodyID);
		const PhysicsBody& getPhysicsBody(const PhysicsBodyID physicsBodyID) const;


		std::vector<PhysicsBody>& getPhysicsBodies();
		const std::vector<PhysicsBody>& getPhysicsBodies() const;

		std::vector<PhysicsBodyID>& getActiveBodies();
		const std::vector<PhysicsBodyID>& getActiveBodies() const;

	};



}