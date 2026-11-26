#pragma once 
#include "../config.h"
#include "../components/animation_component.h"
#include "../components/component_set.h"

class AnimationSystem{
public : 
    AnimationSystem(ComponentSet<AnimationComponent>& inAnimations);
    void update(float deltaTime); 
private:
    ComponentSet<AnimationComponent>& animations;
};