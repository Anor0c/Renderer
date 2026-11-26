#pragma once
#include "../config.h"

class TextureFactory {

public:

    void start_texture_array(int layers); 
    void load_into_array(const char* filepath, float layer); 
    unsigned int finalize_texture_array(); 
    unsigned int build_cubemap(std::vector<const char*> filenames); 

private: 

    unsigned int texture; 

};