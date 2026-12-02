#include <physics_body.h>

namespace imperfecta
{



	PhysicsBody::PhysicsBody(BodyCreationSettings& bodyCreationSettings):
		m_physicalProperties(bodyCreationSettings.physicalProperties),
		m_kinamaticProperties(bodyCreationSettings.kinamaticProperties),
		m_shape(bodyCreationSettings.getShape()),
		m_broadPhaseAABB(bodyCreationSettings.getAABB2D())
	{
		update(m_kinamaticProperties.position, m_kinamaticProperties.orientation);
	}





	AABB2D PhysicsBody::getWorldAABB2D() const
	{
		return m_broadPhaseAABB.getWorldSpaceAABB2D(m_kinamaticProperties.position);
	}

	Shape& PhysicsBody::getShape()
	{
		return *m_shape;
	}

	const Shape& PhysicsBody::getShape() const
	{
		return *m_shape;
	}


	KinamaticProperties& PhysicsBody::getKinamaticProperties()
	{
		return m_kinamaticProperties;
	}

	const KinamaticProperties& PhysicsBody::getKinamaticProperties() const
	{
		return m_kinamaticProperties;
	}


	PhysicalProperties& PhysicsBody::getPhysicalProperties()
	{
		return m_physicalProperties;
	}

	const PhysicalProperties& PhysicsBody::getPhysicalProperties() const
	{
		return m_physicalProperties;
	}



	
	void PhysicsBody::update(const glm::vec3& position, const glm::quat orientation)
	{
		//m_broadPhaseAABB.update(position);
		m_kinamaticProperties.position = position;
		m_kinamaticProperties.orientation = orientation;
		m_shape->update(m_kinamaticProperties.position, m_kinamaticProperties.orientation);
	}

	void PhysicsBody::update(const glm::vec3& position)
	{
		m_kinamaticProperties.position = position;
		//m_broadPhaseAABB.update(m_kinamaticProperties.position);
		m_shape->update(m_kinamaticProperties.position, m_kinamaticProperties.orientation);

	}


	void PhysicsBody::update()
	{
		update(m_kinamaticProperties.position, m_kinamaticProperties.orientation);
	}

}