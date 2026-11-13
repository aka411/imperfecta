#include <physics_world.h>


namespace imperfecta
{


	PhysicsWorld::PhysicsWorld()
	{

	}

	PhysicsBodyID PhysicsWorld::addPhysicsBody(PhysicsBody&& physicsBody)
	{
		PhysicsBodyID physicsBodyID = m_physicsBodies.size();
		m_physicsBodies.push_back(std::move(physicsBody));
		m_activeBodyIds.push_back(physicsBodyID);
		return physicsBodyID;
	}

	PhysicsBody& PhysicsWorld::getPhysicsBody(const PhysicsBodyID physicsBodyID)
	{
		assert(physicsBodyID < m_physicsBodies.size() && "Invalid PhysicsBodyID used");
		return m_physicsBodies[physicsBodyID];
	}

	const PhysicsBody& PhysicsWorld::getPhysicsBody(const PhysicsBodyID physicsBodyID) const
	{
	
		return const_cast<PhysicsWorld*>(this)->getPhysicsBody(physicsBodyID);
	}


	std::vector<PhysicsBody>& PhysicsWorld::getPhysicsBodies()
	{
		return m_physicsBodies;
	}

	const std::vector<PhysicsBody>& PhysicsWorld::getPhysicsBodies() const
	{
		return m_physicsBodies;
	}

	std::vector<PhysicsBodyID>& PhysicsWorld::getActiveBodies()
	{
		return m_activeBodyIds;
	}

	const std::vector<PhysicsBodyID>& PhysicsWorld::getActiveBodies() const
	{
		return m_activeBodyIds;
	}


	AABB2D PhysicsWorld::getWorldAABB2D() const
	{
		return m_worldAABB2D;
	}

	void PhysicsWorld::setWorldAABB2D(const AABB2D& aabb2d)
	{
		m_worldAABB2D = aabb2d;
	}
}