#include "config.h"
#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"  

std::vector<std::string> wordSplit(std::string line, std::string delimiter){
    std::vector<std::string> splitLine; 

    size_t position = 0; 
    std::string token; 
    while ((position = line.find(delimiter)) != std::string::npos){//set position au prochain delimiteur trouvé + check  si ce n'est pas la fin du string
        token = line.substr(0,position); //token est tous les caracteres avant le delimiter
        splitLine.push_back(token); //on ajoute le token au vecteur Splitline
        line.erase(0, position + delimiter.size()); // on efface le token () tout ce qu'il  y a avant la position, et le delimiter, qui peut etre une suite de caracteres. 
    }
    splitLine.push_back(line); // ajoute un dernier token si la ligne ne se finit pas avec un delimiter

    return splitLine; 
}