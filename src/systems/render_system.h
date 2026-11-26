#pragma once
#include "../config.h"
#include "../components/transform_component.h"
#include "../components/render_component.h"
#include "../components/animation_component.h"
#include "../components/component_set.h"

#include <unordered_map>


class RenderSystem {
public:

    RenderSystem(std::vector<unsigned int>& shaders, GLFWwindow* window, 
        ComponentSet<TransformComponent> &inTransforms,
        ComponentSet<RenderComponent> &inRenderables,
        ComponentSet<AnimationComponent> &inAnimations);
    ~RenderSystem(); 
    
    void update(); 
    
private:

        void build_models();
        void build_geometry();
        void build_sky(); 

    std::vector<unsigned int> VAOs;
    std::vector<unsigned int> VBOs;
    std::vector<unsigned int> EBOs;
    
    std::vector<unsigned int>& shaders;
    std::unordered_map<ObjectType, unsigned int> elementCounts;
    std::unordered_map<ObjectType,std::unordered_map<AnimationType, unsigned int>> offsets; 
    std::vector<unsigned int> textures;


    unsigned int modelLocation;
    unsigned int skyTexture; 
    GLFWwindow* window;

    ComponentSet<TransformComponent> &transforms;
    ComponentSet<RenderComponent> &renderables;
    ComponentSet<AnimationComponent> &animations;
};