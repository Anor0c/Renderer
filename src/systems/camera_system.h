#pragma once

#include "../config.h"
#include "../components/camera_component.h"
#include "../components/transform_component.h"
#include "../components/component_set.h"
#include <unordered_map>
class CameraSystem {
public:

    CameraSystem(std::vector<unsigned int>& inShaders,
         GLFWwindow* window, 
         ComponentSet<TransformComponent>& inTransforms, 
         ComponentSet<CameraComponent>& inCameras);
    
    bool update(float dt);

        
    
private:


    std::vector<unsigned int>& shaders; 
    std::vector<unsigned int> viewLocation; 
    std::vector<unsigned int> posLocation; 
    unsigned int forwardsLocation;
    unsigned int rightLocation;
    unsigned int upLocation;
    const glm::vec3 global_up = {0.0f, 0.0f, 1.0f};
    GLFWwindow* window;
    float dx, dy; 

    ComponentSet<TransformComponent>& transforms;
    ComponentSet<CameraComponent>& cameras;
};