#include "../factories/texture_factory.h"
#include "../stb_image.h"

void TextureFactory::start_texture_array(int layers)
{
    glGenTextures(1, &texture);
    glBindTexture(GL_TEXTURE_2D_ARRAY, texture);
    glTexStorage3D(GL_TEXTURE_2D_ARRAY, 1, GL_RGBA8, 1024, 1024, layers);
}

void TextureFactory::load_into_array(const char* filepath, float layer)
{
      int width, height, channels;
    stbi_set_flip_vertically_on_load(true);
	unsigned char* data = stbi_load(filepath, &width, &height, &channels, STBI_rgb_alpha);
	
    //load data
    glTexSubImage3D(GL_TEXTURE_2D_ARRAY, 0,
        0, 0,layer, //offset x, y, z
        width, height, 1, //taille x, y, z
        GL_RGBA, GL_UNSIGNED_BYTE, data);

    //free data
	stbi_image_free(data);

}

unsigned int TextureFactory::finalize_texture_array()
{
        //Configure sampler
    glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_WRAP_S, GL_REPEAT);
	glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_WRAP_T, GL_REPEAT);
	glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_WRAP_R, GL_REPEAT);
	glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_MIN_FILTER, GL_NEAREST_MIPMAP_LINEAR);
	glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glGenerateMipmap(GL_TEXTURE_2D_ARRAY);

    return texture;
}

unsigned int TextureFactory::build_cubemap(std::vector<const char*> filenames)
{
    //create cubemap
    glGenTextures(1, &texture);
    glBindTexture(GL_TEXTURE_CUBE_MAP, texture); // ici on  bind le type de texture a notre adresse 
    glTexStorage2D(GL_TEXTURE_CUBE_MAP, 1, GL_RGBA8, 1024,1024); // ici c'est une allocation de la taille de la texture 
    
    //load les textures 
    stbi_set_flip_vertically_on_load(true); 
    for(int i = 0; i<6; i++){
        int width, height, channels; 
        unsigned char* data = stbi_load(filenames[i], &width, &height, &channels, STBI_rgb_alpha);
        glTexSubImage2D(//on donne l'image loadeée par stbi a opengl 
            GL_TEXTURE_CUBE_MAP_POSITIVE_X + i,// la macro est une adresse mémoire, et on fait +1 a chaque loop pour mettre les images les unes apres les autres 
            0,
            0,0, width, height,//XY offset et XY size
            GL_RGBA, GL_UNSIGNED_BYTE, data); 
        stbi_image_free(data); 
    }
    return texture;
}
