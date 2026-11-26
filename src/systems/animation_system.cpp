#include "animation_system.h"

AnimationSystem::AnimationSystem(ComponentSet<AnimationComponent>& inAnimations): animations(inAnimations)
    {
    }

void AnimationSystem::update( float deltaTime)
    {

        for (AnimationComponent& animation : animations.components){
            animation.frame +=animation.speed* deltaTime/16.667f; 

            if(animation.frame>= animation.frameCount){
                animation.frame-=animation.frameCount; 
            }
        }
    }