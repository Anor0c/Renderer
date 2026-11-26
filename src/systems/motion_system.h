#pragma once
#include "../config.h"
#include "../components/transform_component.h"
#include "../components/physics_component.h"
#include "../components/component_set.h"
#include <unordered_map>
class MotionSystem {
public:
    MotionSystem(ComponentSet<TransformComponent> &inTransforms,ComponentSet<PhysicsComponent> &inVelocities);
    void update(float dt);
private:
    ComponentSet<TransformComponent> &transforms;
    ComponentSet<PhysicsComponent> &physics;

};