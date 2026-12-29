
#pragma once

#include <AzFramework/Physics/Shape.h>
#include <AzFramework/Physics/ShapeConfiguration.h>
#include <AzCore/std/smart_ptr/enable_shared_from_this.h>
#include <AzCore/std/smart_ptr/shared_ptr.h>

#include <AzFramework/Physics/Collision/CollisionGroups.h>
#include <AzFramework/Physics/Collision/CollisionLayers.h>

#include <Scene/JoltScene.h>

#include <Jolt/Jolt.h>
#include <Jolt/Physics/Collision/Shape/Shape.h>

namespace Physics
{
    class Material;
}

namespace JoltPhysics
{
    class Material;
    
    //! Shape configuration class for cylinder, not provided by AzPhysics
    class CylinderShapeConfiguration : public Physics::ShapeConfiguration
    {
    public:
        AZ_CLASS_ALLOCATOR(CylinderShapeConfiguration, AZ::SystemAllocator);
        AZ_RTTI(CylinderShapeConfiguration, "{CF57C837-CD4B-4DF4-84AB-D893CA246564}", ShapeConfiguration);
        static void Reflect(AZ::ReflectContext* context);
        
        CylinderShapeConfiguration(
            float height = Physics::ShapeConstants::DefaultCylinderHeight,
            float radius = Physics::ShapeConstants::DefaultCylinderRadius,
            const AZ::Vector3& scale = Physics::ShapeConstants::DefaultScale,
            AZ::u8 subdivisionCount = Physics::ShapeConstants::DefaultCylinderSubdivisionCount
            );
            

        Physics::ShapeType GetShapeType() const override { return Physics::ShapeType::Cylinder; }
        AZStd::shared_ptr<ShapeConfiguration> Clone() const override
        {
            return AZStd::make_shared<CylinderShapeConfiguration>(*this);
        }
        
        // AZ::Capsule ToCylinder(const AZ::Transform& transform = AZ::Transform::CreateIdentity()) const;
        
        float m_height = Physics::ShapeConstants::DefaultCapsuleHeight;
        float m_radius = Physics::ShapeConstants::DefaultCapsuleRadius;
        AZ::u8 m_subdivisionCount = Physics::ShapeConstants::DefaultCylinderSubdivisionCount;

        // private:
        //     void OnHeightChanged();
        //     void OnRadiusChanged();
    };

    class Shape
        : public Physics::Shape
        , public AZStd::enable_shared_from_this<Shape>
    {
    public:
        AZ_CLASS_ALLOCATOR(Shape, AZ::SystemAllocator, 0);
        AZ_RTTI(Shape, "{92AC6CAF-4C88-4BFF-B2EF-D2C1F740918D}", Physics::Shape)

        Shape(const Physics::ColliderConfiguration& colliderConfiguration, const Physics::ShapeConfiguration& configuration);
        explicit Shape(JPH::Shape* nativeShape); // TODO: Add collider configuration for layers and groups
        virtual ~Shape();

        Shape(Shape&& shape) noexcept ;
        Shape& operator=(Shape&& shape) noexcept ;
        Shape(const Shape& shape) = delete;
        Shape& operator=(const Shape& shape) = delete;

        // Physics::Shape overrides...
        void SetMaterial(const AZStd::shared_ptr<Physics::Material>& material) override;
        AZStd::shared_ptr<Physics::Material> GetMaterial() const override;
        Physics::MaterialId GetMaterialId() const override;
        void SetCollisionLayer(const AzPhysics::CollisionLayer& layer) override;
        AzPhysics::CollisionLayer GetCollisionLayer() const override;
        void SetCollisionGroup(const AzPhysics::CollisionGroup& group) override;
        AzPhysics::CollisionGroup GetCollisionGroup() const override;
        void SetName(const char* name) override;
        void SetLocalPose(const AZ::Vector3& offset, const AZ::Quaternion& rotation) override;
        AZStd::pair<AZ::Vector3, AZ::Quaternion> GetLocalPose() const override;
        float GetRestOffset() const override;
        float GetContactOffset() const override;
        void SetRestOffset(float restOffset) override;
        void SetContactOffset(float contactOffset) override;
        void* GetNativePointer() override;
        const void* GetNativePointer() const override;
        AZ::Crc32 GetTag() const override;
        void AttachedToActor(void* actor) override;
        void DetachedFromActor() override;
        AzPhysics::SceneQueryHit RayCast(const AzPhysics::RayCastRequest& worldSpaceRequest, const AZ::Transform& worldTransform) override;
        AzPhysics::SceneQueryHit RayCastLocal(const AzPhysics::RayCastRequest& localSpaceRequest) override;
        AZ::Aabb GetAabb(const AZ::Transform& worldTransform) const override;
        AZ::Aabb GetAabbLocal() const override;
        AZStd::shared_ptr<Physics::ShapeConfiguration> GetShapeConfiguration() const override;
        void GetGeometry(AZStd::vector<AZ::Vector3>& vertices, AZStd::vector<AZ::u32>& indices, const AZ::Aabb* optionalBounds = nullptr) const override;

        bool GetIsTrigger() const;
        void SetInternalPhysicsSystem(JPH::PhysicsSystem* inSystem);

    private:
        void BindMaterialsWithJoltShape();
        void ExtractMaterialsFromJoltShape();
        JoltPhysics::JoltScene* GetScene();
        void ReleaseJoltShape(JPH::Shape* shape);
        
        using JoltShapeUniquePtr = AZStd::unique_ptr<JPH::Shape, AZStd::function<void(JPH::Shape*)>>; // TODO: make this JPH::Ref<JPH::Shape>

        Shape() = default;

        JoltShapeUniquePtr m_joltShape;
        AZStd::vector<AZStd::shared_ptr<JoltPhysics::Material>> m_materials;
        AzPhysics::CollisionLayer m_collisionLayer;
        AzPhysics::CollisionGroup m_collisionGroup;
        bool m_isTrigger;
        AZStd::shared_ptr<Physics::ShapeConfiguration> m_shapeConfiguration;
        AZ::Crc32 m_tag;
        JPH::PhysicsSystem* m_attachedSystem = nullptr;
        JPH::Body* m_attachedBody = nullptr;
    };
} // JoltPhysics
