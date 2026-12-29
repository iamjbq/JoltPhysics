
#pragma once

#include <AzCore/base.h>
#include "AzCore/std/containers/vector.h"
#include "AzFramework/Physics/Collision/CollisionLayers.h"

#include <Jolt/Jolt.h>
#include <Jolt/Physics/Collision/ObjectLayer.h>
#include <Jolt/Physics/Collision/BroadPhase/BroadPhaseLayer.h>
#include <Jolt/Physics/Collision/SimShapeFilter.h>
#include <Jolt/Physics/Collision/Shape/Shape.h>

namespace AZ
{
	class ReflectContext;
}

namespace AzPhysics
{
	class CollisionGroup;
	class CollisionLayer;
	class CollisionConfiguration;
}

namespace JoltPhysics
{
	class JoltSystem;
	struct JoltSystemConfiguration;
	
	// Layer that objects can be in, determines which other objects it can collide with
	// Typically you at least want to have 1 layer for moving bodies and 1 layer for static bodies, but you can have more
	// layers if you want. E.g. you could have a layer for high detail collision (which is not used by the physics simulation
	// but only if you do collision testing).
	namespace JoltObjectLayers
	{
		static constexpr JPH::ObjectLayer NON_MOVING(0);
		static constexpr JPH::ObjectLayer MOVING(1);
		static constexpr JPH::ObjectLayer SENSOR(2); // Sensors only collide with MOVING objects
		static constexpr JPH::ObjectLayer UNUSED(3);
		static constexpr JPH::ObjectLayer NUM_LAYERS(4);
	};
	
	// Each broadPhase layer results in a separate bounding volume tree in the broad phase. You at least want to have
	// a layer for non-moving and moving objects to avoid having to update a tree full of static objects every frame.
	// You can have a 1-on-1 mapping between object layers and broadPhase layers but if you have
	// many object layers you'll be creating many broad phase trees, which is not efficient. If you want to fine tune
	// your broadPhase layers define JPH_TRACK_BROADPHASE_STATS and look at the stats reported on the TTY.
	namespace JoltBroadPhaseLayers
	{
		static constexpr JPH::BroadPhaseLayer NON_MOVING(0);
		static constexpr JPH::BroadPhaseLayer MOVING(1);
		static constexpr JPH::BroadPhaseLayer SENSOR(2);
		static constexpr JPH::BroadPhaseLayer UNUSED(3);
		static constexpr JPH::uint NUM_LAYERS(4); // This is different from the others to prevent ObjectLayer and BroadphaseLayer type collision
	};
	
	// TODO: replace with above namespaced layers
	enum class JoltBroadPhaseLayer : AZ::u8
	{
		Static,
		Dynamic,
		Query,
		Trigger,
		Character,

		ENUM_COUNT
	  };
	
    /// Class that determines if two object layers can collide
    class ObjectLayerPairFilterImpl final : public JPH::ObjectLayerPairFilter
    {
    public:
    	// (Previously) ObjectLayer structure is 1-8: BroadPhaseLayer, 9-16: CollisionLayer idx, 17-24: CollisionGroup idx
    	// (New) collision groups and layers will now be set at shape-level for use in a shape filter, and ObjectLayers with be directly mapped
        [[nodiscard]] bool ShouldCollide(const JPH::ObjectLayer inObject1, const JPH::ObjectLayer inObject2) const override
        {
	        switch (inObject1)
	        {
		        case JoltObjectLayers::NON_MOVING:
	        		return inObject2 == JoltObjectLayers::MOVING;
	        	case JoltObjectLayers::MOVING:
	        		return inObject2 == JoltObjectLayers::NON_MOVING || inObject2 == JoltObjectLayers::MOVING || inObject2 == JoltObjectLayers::SENSOR;
		        case JoltObjectLayers::SENSOR:
			        return inObject2 == JoltObjectLayers::MOVING;
	        	default:
	        		return false;
	        }
        }
    };

	// BroadPhaseLayerInterface implementation
	// This defines a mapping between object and broadPhase layers.
	class BroadPhaseLayerInterfaceImpl final : public JPH::BroadPhaseLayerInterface
	{
	public:
		BroadPhaseLayerInterfaceImpl()
		{
			// Create a 1:1 mapping of Object and Broadphase Layers. Final shape collision will be done with shape filters
			m_objectToBroadPhaseLayer[JoltObjectLayers::NON_MOVING] = JoltBroadPhaseLayers::NON_MOVING;
			m_objectToBroadPhaseLayer[JoltObjectLayers::MOVING] = JoltBroadPhaseLayers::MOVING;
			m_objectToBroadPhaseLayer[JoltObjectLayers::SENSOR] = JoltBroadPhaseLayers::SENSOR;
			m_objectToBroadPhaseLayer[JoltObjectLayers::UNUSED] = JoltBroadPhaseLayers::UNUSED;
		};

		[[nodiscard]] JPH::uint	GetNumBroadPhaseLayers() const override
		{
			return JoltBroadPhaseLayers::NUM_LAYERS;
		}

		[[nodiscard]] JPH::BroadPhaseLayer GetBroadPhaseLayer(JPH::ObjectLayer inLayer) const override
		{
			JPH_ASSERT(inLayer < JoltObjectLayers::NUM_LAYERS);
			return m_objectToBroadPhaseLayer[inLayer];
		}

	#if defined(JPH_EXTERNAL_PROFILE) || defined(JPH_PROFILE_ENABLED)
		[[nodiscard]] const char* GetBroadPhaseLayerName([[maybe_unused]] JPH::BroadPhaseLayer inLayer) const override
		{
			switch (static_cast<JoltBroadPhaseLayer::Type>(inLayer))
			{	
			case (static_cast<JoltBroadPhaseLayer::Type>(JoltBroadPhaseLayers::NON_MOVING)):
				return "NON_MOVING";

			case (static_cast<JoltBroadPhaseLayer::Type>(JoltBroadPhaseLayers::MOVING)):
				return "MOVING";

			case (static_cast<JoltBroadPhaseLayer::Type>(JoltBroadPhaseLayers::SENSOR)):
				return "SENSOR";

			case (static_cast<JoltBroadPhaseLayer::Type>(JoltBroadPhaseLayers::UNUSED)):
				return "UNUSED";
			
			default:
				return "INVALID";
			}
		}
	#endif // JPH_EXTERNAL_PROFILE || JPH_PROFILE_ENABLED
		
	private:
		JPH::BroadPhaseLayer m_objectToBroadPhaseLayer[JoltObjectLayers::NUM_LAYERS];
	};

	/// Class that determines if an object layer can collide with a broadPhase layer
	class ObjectVsBroadPhaseLayerFilterImpl final : public JPH::ObjectVsBroadPhaseLayerFilter
	{
	public:
		// ObjectVsBroadPhaseLayerFilterImpl() = default;

		[[nodiscard]] bool ShouldCollide(const JPH::ObjectLayer inLayer1, const JPH::BroadPhaseLayer inLayer2) const override
		{
			switch (inLayer1)
			{
				case JoltObjectLayers::NON_MOVING:
					return inLayer2 == JoltBroadPhaseLayers::MOVING;
				case JoltObjectLayers::MOVING:
					return inLayer2 == JoltBroadPhaseLayers::NON_MOVING || inLayer2 == JoltBroadPhaseLayers::MOVING || inLayer2 == JoltBroadPhaseLayers::SENSOR;
				case JoltObjectLayers::SENSOR:
					return inLayer2 == JoltBroadPhaseLayers::MOVING;
				case JoltObjectLayers::UNUSED:
					return false;
				default:
					return false;
			}
		}
	};
	
	class JoltPerShapeFilter : public JPH::SimShapeFilter
    	{
    	public:
			JoltPerShapeFilter();
			bool ShouldCollide(const JPH::Body& inBody1, const JPH::Shape* inShape1, const JPH::SubShapeID& inSubShapeIDOfShape1, const JPH::Body& inBody2, const JPH::Shape* inShape2, const JPH::SubShapeID& inSubShapeIDOfShape2) const override;
		
		private:
			AZStd::vector<AZ::u64>* m_collisionGroupMasks;
    	};
}
