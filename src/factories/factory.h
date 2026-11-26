#pragma once
#include "../config.h"
#include "../components/camera_component.h"
#include "../components/physics_component.h"
#include "../components/animation_component.h"
#include "../components/transform_component.h"
#include "../components/render_component.h"
#include "../components/component_set.h"

class Factory {

public:
    Factory(
        ComponentSet<PhysicsComponent>& inPhysicsComponents,
        ComponentSet<RenderComponent>& inRenderComponents,
        ComponentSet<TransformComponent>& inTransformComponents,
        ComponentSet<AnimationComponent>& inAnimationComponents,
        ComponentSet<CameraComponent>& inCameraComponents);
    
    ~Factory();

    void make_camera(glm::vec3 position, glm::vec3 eulers);

    void make_cube(glm::vec3 position, glm::vec3 eulers, glm::vec3 eulerVelocity);
    void make_girl(glm::vec3 position, glm::vec3 eulers);
    void make_revy(glm::vec3 position, glm::vec3 eulers); 


private:

    unsigned int entities_made = 0;

    ComponentSet<PhysicsComponent>& physicsComponents;
    ComponentSet<RenderComponent>& renderComponents;
    ComponentSet<TransformComponent>& transformComponents;
    ComponentSet<AnimationComponent>& animationComponents;
    ComponentSet<CameraComponent>& cameraComponents;

};