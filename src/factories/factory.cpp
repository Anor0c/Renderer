#include "factory.h"

Factory::Factory(
        ComponentSet<PhysicsComponent>& inPhysicsComponents,
        ComponentSet<RenderComponent>& inRenderComponents,
        ComponentSet<TransformComponent>& inTransformComponents,
        ComponentSet<AnimationComponent>& inAnimationComponents,
        ComponentSet<CameraComponent>& inCameraComponents):
physicsComponents(inPhysicsComponents),
renderComponents(inRenderComponents),
transformComponents(inTransformComponents),
animationComponents(inAnimationComponents), 
cameraComponents(inCameraComponents) {
}

Factory::~Factory() {
}


void Factory::make_camera(glm::vec3 position, glm::vec3 eulers) {
    
    TransformComponent transform;
    transform.position = position;
    transform.eulers = eulers;
    
    transformComponents.insert(entities_made, transform);

    CameraComponent camera = CameraComponent({}); 
    cameraComponents.insert(entities_made++, camera); 
}

void Factory::make_cube(glm::vec3 position, glm::vec3 eulers, 
    glm::vec3 eulerVelocity) {
        
    TransformComponent transform;
    transform.position = position;
    transform.eulers = eulers;
    transformComponents.insert(entities_made, transform);
    
    PhysicsComponent physics;
    physics.velocity = {0.0f, 0.0f, 0.0f};
    physics.eulerVelocity = eulerVelocity;
    physicsComponents.insert(entities_made, physics);
    
    RenderComponent render; 
    render.objectType = ObjectType::Box; 
    render.animType = AnimationType::None; 
    renderComponents.insert(entities_made++, render);
}
    
void Factory::make_girl(glm::vec3 position, glm::vec3 eulers) {
        
    TransformComponent transform;
    transform.position = position;
    transform.eulers = eulers;
    transformComponents.insert(entities_made, transform);
    
    glm::mat4 preTransform = glm::mat4(1.0f); 
    preTransform = glm::rotate(preTransform, glm::radians(90.0f), {1.0f, 0.0f,0.0f}); 
    preTransform = glm::rotate(preTransform, glm::radians(90.0f), {0.0f, 1.0f,0.0f}); 
    
    RenderComponent render ;
    render.objectType = ObjectType::Girl; 
    render.animType = AnimationType::None; 
    renderComponents.insert(entities_made++, render);
}

void Factory::make_revy(glm::vec3 position, glm::vec3 eulers){
    TransformComponent transform;
    transform.position = position;
    transform.eulers = eulers;
    transformComponents.insert(entities_made, transform);
    
    
    AnimationComponent anim; 
    anim.frame = 0; 
    anim.speed = .2f; 
    anim.frameCount = 19; 
    animationComponents.insert(entities_made, anim); 
    
    RenderComponent render ;
    render.objectType = ObjectType::Revy; 
    render.animType = AnimationType::Run; 
    renderComponents.insert(entities_made++, render);
}