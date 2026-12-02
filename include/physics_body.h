#pragma once
#include <memory>
#include <collision-system/shape.h>
#include <glm/ext/quaternion_float.hpp>


namespace imperfecta
{





	using  PhysicsBodyID = size_t;

	constexpr PhysicsBodyID INVALID_PHYSICS_BODY_ID = std::numeric_limits<size_t>::max();


	enum class KinamaticType
	{
		STATIC,
		DYNAMIC
	};




	struct KinamaticProperties
	{
		KinamaticType kinamaticType = KinamaticType::DYNAMIC;

		// COM
		glm::vec3 position{ 0.0f,0.0f,0.0f };
		glm::quat orientation = glm::identity<glm::quat >();


		glm::vec3 linearVelocity = { 0.0f,0.0f,0.0f };
		glm::vec3 angularVelocity = { 0.0f,0.0f,0.0f };


		glm::vec3 linearAcceleration = { 0.0f,0.0f,0.0f };
		glm::vec3 angularAcceleration = { 0.0f,0.0f,0.0f };


	};




	struct PhysicalProperties
	{

		//Physical Properties

		float      inverseMass = 1.0f;	// 1 kg^-1


		glm::mat3 inverseInertiaTensorLocal = glm::identity<glm::mat3>();	//local coordinate system
		glm::mat3 inverseInertiaTensorWorld = glm::identity<glm::mat3>();	//orientation * inverseInertiaTensorLocal -> inverseInertiaTensorWorld(per system run)



		//glm::vec3  inverseInertiaDiagonal; // D^-1 , this was supposed to be a precomputed principle axsis


	};





	class BodyCreationSettings
	{

	private:


		//BroadPhase Bounds
		AABB2D m_aabb2d;

		//Narrow phase
		std::unique_ptr<Shape> m_shape;


	public:



		PhysicalProperties physicalProperties;
		KinamaticProperties kinamaticProperties;


	public:

		glm::vec3 m_offset{0.0f,0.0f,0.0f};

		BodyCreationSettings(std::unique_ptr<Shape>&& shape, const AABB2D& aabb2d)
			:
			m_shape(std::move(shape)),
			m_aabb2d(aabb2d)
		{
			
		}

		std::unique_ptr<Shape>&& getShape()
		{
			return std::move(m_shape);
		}

		AABB2D getAABB2D() const
		{
			return m_aabb2d;
		}


	};








	class PhysicsBody
	{

	private:

		PhysicsBodyID m_physicsBodyID = INVALID_PHYSICS_BODY_ID;

		//BroadPhase
		AABB2D m_broadPhaseAABB;

		//Narrow phase
		std::unique_ptr<Shape> m_shape;

		KinamaticProperties m_kinamaticProperties;
		PhysicalProperties m_physicalProperties;


	public:


		PhysicsBody(BodyCreationSettings& bodyCreationSettings);
		PhysicsBody() = default;

		PhysicsBody(const PhysicsBody&) = delete;
		PhysicsBody& operator=(const PhysicsBody&) = delete;

		
		PhysicsBody(PhysicsBody&&) = default;
		PhysicsBody& operator=(PhysicsBody&&) = default;

		AABB2D getWorldAABB2D() const;

		Shape& getShape();
		const Shape& getShape() const;

		KinamaticProperties& getKinamaticProperties();
		const KinamaticProperties& getKinamaticProperties() const;

		PhysicalProperties& getPhysicalProperties();
		const PhysicalProperties& getPhysicalProperties() const;


		void update(const glm::vec3& position, const glm::quat orientation);
		void update(const glm::vec3& position);

		void update();




	};


}