
#include <JoltPhysics/Utils.h>
#include <System/CollisionLayerFilters.h>
#include <System/JoltSystem.h>

#include "Jolt/Physics/Collision/Shape/BoxShape.h"
#include "Jolt/Physics/Collision/Shape/CompoundShape.h"


namespace JoltPhysics
{
    JoltPerShapeFilter::JoltPerShapeFilter()
    {
        if (JoltSystem* system = GetJoltSystem())
        {
            m_collisionGroupMasks = system->GetCollisionMasks();
        }
        else
        {
            AZ_Error("ObjectLayerPairFilterImpl", false, "Failed to set collision masks")
        }
    }
    
    bool JoltPerShapeFilter::ShouldCollide(
        [[maybe_unused]] const JPH::Body& inBody1, const JPH::Shape* inShape1, [[maybe_unused]] const JPH::SubShapeID& inSubShapeIDOfShape1,
        [[maybe_unused]] const JPH::Body& inBody2, const JPH::Shape* inShape2, [[maybe_unused]] const JPH::SubShapeID& inSubShapeIDOfShape2
        ) const
    {
        if (inShape1 == nullptr || inShape2 == nullptr)
        {
            AZ_Warning("JoltPerShapeFilter", false, "One or both shapes were null.")
            return false;
        }
        
        JPH::SubShapeID remainder;
        JPH::uint64 userData1 = inShape1->GetLeafShape(inSubShapeIDOfShape1, remainder)->GetUserData();
        JPH::uint64 userData2 = inShape2->GetLeafShape(inSubShapeIDOfShape2, remainder)->GetUserData();
        
        const AZ::u64 collisionLayer1 = 1ULL << static_cast<AZ::u8>(userData1);
        const AZ::u64 collisionLayer2 = 1ULL << static_cast<AZ::u8>(userData2);     
        
        if (m_collisionGroupMasks != nullptr)
            {
                AZ::u64 collisionMask1 = m_collisionGroupMasks->at(static_cast<AZ::u8>(userData1 >> 8));
                AZ::u64 collisionMask2 = m_collisionGroupMasks->at(static_cast<AZ::u8>(userData2 >> 8));
            
                return collisionMask1 & collisionLayer2 && collisionMask2 & collisionLayer1;
            }
				
        AZ_Warning("JoltPerShapeFilter", false, "JoltSystem pointer was null.")
				    
        return false;
    }
}
