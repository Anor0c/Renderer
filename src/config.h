#pragma once

#include <iostream>
#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include "glm/glm.hpp"
#include "glm/gtc/matrix_transform.hpp"
#include "glm/gtc/type_ptr.hpp"

#include <fstream>//permet d'ouvrir en reda ou en write
#include <sstream>//permet de manipuler les strings 
#include <string>//permet d'utiliser les strings dans le code

#include <vector>

std::vector<std::string> wordSplit(std::string line, std::string delimiter); 

enum class ObjectType{
    Box,
    Girl,
    Revy,
    Geometry
};

enum class AnimationType{
    None,
    Run
};