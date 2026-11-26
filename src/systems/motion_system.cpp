#include "motion_system.h"

MotionSystem::MotionSystem(ComponentSet<TransformComponent>& inTransforms, ComponentSet<PhysicsComponent>& inPhysics) : transforms(inTransforms), physics(inPhysics)
    {
    }

void MotionSystem::update(float dt) {
    
    for (size_t i = 0; i < physics.entities.size(); ++i){
        
        uint32_t& entity = physics.entities[i];
        PhysicsComponent& physicsComponent = physics.components[i];
        TransformComponent& transform = transforms.get_component(entity);

        transform.position += physicsComponent.velocity * dt;
        transform.eulers += physicsComponent.eulerVelocity * dt;
        if (transform.eulers.z > 360) {
            transform.eulers.z -= 360;
        }
    }
}
