#include "render_system.h"
#include "../factories/mesh_factory.h"
#include "../factories/texture_factory.h"

RenderSystem::RenderSystem(std::vector<unsigned int>& inShaders, GLFWwindow* window, 
        ComponentSet<TransformComponent> &inTransforms,
        ComponentSet<RenderComponent> &inRenderables,
        ComponentSet<AnimationComponent> &inAnimations)  : 
        shaders(inShaders),
        transforms(inTransforms),
        renderables(inRenderables),
        animations(inAnimations){
    this->window = window;


    glUseProgram(shaders[0]);
    glUniform1i(glGetUniformLocation(shaders[0], "sky"), 1);
    glUseProgram(shaders[1]);
    glUniform1i(glGetUniformLocation(shaders[1], "material"), 0);
    glUniform1i(glGetUniformLocation(shaders[1], "sky"), 1);
    glUseProgram(shaders[2]);
    glUniform1i(glGetUniformLocation(shaders[2], "material"), 0);
    glUniform1i(glGetUniformLocation(shaders[2], "sky"), 1);
    modelLocation = glGetUniformLocation(shaders[2], "model");
    textures.resize(2); //2 texture2dArray, un pour la geometrie, l'autre pour les objets individuels
    VAOs.resize(2);
    VBOs.resize(2);
    EBOs.resize(2);
    build_sky(); 
    build_models();
    build_geometry();

}

RenderSystem::~RenderSystem()
{
    glDeleteVertexArrays(VAOs.size(),VAOs.data()); 
    glDeleteBuffers(VBOs.size(),VBOs.data()); 
    glDeleteBuffers(EBOs.size(),EBOs.data()); 
    glDeleteTextures(textures.size(),textures.data()); 
}
    

void RenderSystem::build_models()
{
    MeshFactory meshFactory; 
    TextureFactory textureFactory; 
    
    //crée le cube
    ObjectType currentObjectType = ObjectType::Box; 
    AnimationType currentAnimType = AnimationType::None; 
    glm::mat4 preTransform = glm::mat4(1.0f); 
    preTransform = glm::scale(preTransform, {0.5f, 0.5f,0.5f}); 
    
    meshFactory.start_obj_mesh(); 
    
    offsets[currentObjectType][currentAnimType] = meshFactory.offset; 
    meshFactory.append_obj_mesh(PROJECT_ROOT"/mesh/cube.obj", preTransform, 0.0f); 
    elementCounts[currentObjectType] = meshFactory.elementCount; 
    meshFactory.elementCount = 0; 
    //StaticMesh mesh = meshFactory.build_obj_mesh(); 
    
    //Crée la Revy qui court
    currentObjectType = ObjectType::Revy; 
    currentAnimType = AnimationType::Run; 
    
    //meshFactory.start_obj_mesh(); 
    
    preTransform = glm::mat4(1.0f); 
    preTransform = glm::rotate(preTransform, glm::radians(180.0f), {0.0f, 0.0f,1.0f});

    
    std::stringstream filepath; 
    std::string built_filepath; 
    offsets[currentObjectType][currentAnimType] = meshFactory.offset; 
    for (size_t i =0; i<19; i++){
        filepath.str(""); //clear le filepath
        filepath<<PROJECT_ROOT<<"/mesh/Revy_run_0000";
        if(i<=9){
            filepath << "0"; 
        } 
        filepath<<i<<".obj"; 
        built_filepath = filepath.str(); 
        
        meshFactory.append_obj_mesh(built_filepath.c_str(), preTransform,1.0f);  
        if(i==0){
            elementCounts[currentObjectType] = meshFactory.elementCount; 
            meshFactory.elementCount = 0; 
        }
    }
    meshFactory.elementCount = 0; 
    //mesh = meshFactory.build_obj_mesh(); 
    //VAOs[currentObjectType][currentAnimType] = mesh.VAO; 
    //VBOs[currentObjectType][currentAnimType] = mesh.VBO; 
    //elementCounts[currentObjectType] = mesh.EBO/19;//vu qu'on load toue les frames d'un seul coup, il faut diviser par le nombre de frames 
    
    //crée la fille 
    currentObjectType = ObjectType::Girl; 
    currentAnimType = AnimationType::None; 
    preTransform = glm::mat4(1.0f); 
    preTransform = glm::translate(preTransform, {3.0f,5.0f, 1.0f}); 
    preTransform = glm::rotate(preTransform, glm::radians(90.0f), {1.0f, 0.0f,0.0f});
    preTransform = glm::rotate(preTransform, glm::radians(90.0f), {0.0f, 1.0f,0.0f});
    
    offsets[currentObjectType][currentAnimType] = meshFactory.offset; 
    meshFactory.append_obj_mesh(PROJECT_ROOT"/mesh/girl.obj", preTransform,2.0f);
    StaticMesh mesh = meshFactory.build_obj_mesh(); 
    VAOs[1] = mesh.VAO; 
    VBOs[1] = mesh.VBO; 
    EBOs[1] = mesh.EBO; 
    elementCounts[currentObjectType] = meshFactory.elementCount;
    meshFactory.elementCount=0;  
    
    
    textureFactory.start_texture_array(3); 
    textureFactory.load_into_array(PROJECT_ROOT"/texture/Wowaka.png", 0.0f); 
    textureFactory.load_into_array(PROJECT_ROOT"/texture/Revy_Final.png", 1.0f); 
    textureFactory.load_into_array(PROJECT_ROOT"/texture/stargirl.png", 2.0f); 
    textures[1] = textureFactory.finalize_texture_array(); 
}

void RenderSystem::build_geometry()
{
    MeshFactory meshFactory; 
    TextureFactory textureFactory; 

    ObjectType objectType = ObjectType::Geometry; 
    AnimationType animType = AnimationType::None; 
    meshFactory.start_obj_mesh(); 
    //ground
    glm::mat4 preTransform = glm::mat4(1.0); 
    preTransform = glm::scale(preTransform, {2.0f,2.0f,2.0f}); 
    meshFactory.append_obj_mesh(PROJECT_ROOT"/mesh/ground.obj", preTransform, 0.0f);


    //west wall
    preTransform = glm::mat4(1.0); 
    preTransform = glm::translate(preTransform, {-10.0f,0.0f,0.0f}); 
    meshFactory.append_obj_mesh(PROJECT_ROOT"/mesh/wall.obj", preTransform, 1.0f);

    //east wall
    preTransform = glm::mat4(1.0); 
    preTransform = glm::translate(preTransform, {10.0f,0.0f,0.0f}); 
    meshFactory.append_obj_mesh(PROJECT_ROOT"/mesh/wall.obj", preTransform, 1.0f);
    
    //north wall
    preTransform = glm::mat4(1.0); 
    preTransform = glm::rotate(preTransform, glm::radians(90.0f), {0.0f, 0.0f, 1.0f}); 
    preTransform = glm::translate(preTransform, {10.0f,0.0f,0.0f}); 
    meshFactory.append_obj_mesh(PROJECT_ROOT"/mesh/wall.obj", preTransform, 1.0f);
    
    //south wall
    preTransform = glm::mat4(1.0); 
    preTransform = glm::rotate(preTransform, glm::radians(90.0f), {0.0f, 0.0f, 1.0f}); 
    preTransform = glm::translate(preTransform, {-10.0f,0.0f,0.0f}); 
    meshFactory.append_obj_mesh(PROJECT_ROOT"/mesh/wall.obj", preTransform, 1.0f);
 
    //northwest corner
    preTransform = glm::mat4(1.0); 
    preTransform = glm::translate(preTransform, {10.0f,10.0f,0.0f}); 
    meshFactory.append_obj_mesh(PROJECT_ROOT"/mesh/corner.obj", preTransform, 2.0f);
     
    //southhwest corner
    preTransform = glm::mat4(1.0); 
    preTransform = glm::translate(preTransform, {-10.0f,10.0f,0.0f}); 
    meshFactory.append_obj_mesh(PROJECT_ROOT"/mesh/corner.obj", preTransform, 2.0f);
     
    //northeast corner
    preTransform = glm::mat4(1.0); 
    preTransform = glm::translate(preTransform, {10.0f,-10.0f,0.0f}); 
    meshFactory.append_obj_mesh(PROJECT_ROOT"/mesh/corner.obj", preTransform, 2.0f);
     
    //southeast corner
    preTransform = glm::mat4(1.0); 
    preTransform = glm::translate(preTransform, {-10.0f,-10.0f,0.0f}); 
    meshFactory.append_obj_mesh(PROJECT_ROOT"/mesh/corner.obj", preTransform, 2.0f);
 
    //tree1
    preTransform = glm::mat4(1.0); 
    preTransform = glm::translate(preTransform, {1.0f,5.0f,0.0f}); 
    meshFactory.append_obj_mesh(PROJECT_ROOT"/mesh/tree.obj", preTransform, 3.0f);
     
    //tree2
    preTransform = glm::mat4(1.0); 
    preTransform = glm::translate(preTransform, {-8.0f,3.0f,0.0f}); 
    meshFactory.append_obj_mesh(PROJECT_ROOT"/mesh/tree.obj", preTransform, 3.0f);
    elementCounts[objectType] = meshFactory.elementCount; 

    StaticMesh mesh = meshFactory.build_obj_mesh();
    VAOs[0] = mesh.VAO;  
    VBOs[0] = mesh.VBO;  
    EBOs[0] = mesh.EBO;  
 

    textureFactory.start_texture_array(4); 
    textureFactory.load_into_array(PROJECT_ROOT"/texture/GrassAndDirt_S.jpg", 0.0f); 
    textureFactory.load_into_array(PROJECT_ROOT"/texture/brick.jpeg", 1.0f); 
    textureFactory.load_into_array(PROJECT_ROOT"/texture/red_brick.jpg", 2.0f); 
    textureFactory.load_into_array(PROJECT_ROOT"/texture/Tree_Texture.png", 3.0f); 
    textures[0] = textureFactory.finalize_texture_array(); 

}
void RenderSystem::build_sky()
{
    TextureFactory textureFactory; 

    skyTexture = textureFactory.build_cubemap({
    PROJECT_ROOT"/texture/sky_front.png", 
    PROJECT_ROOT"/texture/sky_back.png", 
    PROJECT_ROOT"/texture/sky_left.png", 
    PROJECT_ROOT"/texture/sky_right.png", 
    PROJECT_ROOT"/texture/sky_top.png", 
    PROJECT_ROOT"/texture/sky_bottom.png"});
}
void RenderSystem::update() {
    
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
   
    glUseProgram(shaders[0]); 
    glDisable(GL_DEPTH_TEST); 
    glActiveTexture(GL_TEXTURE1); 
    glBindTexture(GL_TEXTURE_CUBE_MAP, skyTexture);
    glDrawArrays(GL_TRIANGLES, 0, 6); 
    glEnable(GL_DEPTH_TEST); 
   
    //Static geometry
    glUseProgram(shaders[1]); 
    glActiveTexture(GL_TEXTURE0); 
    glBindTexture(GL_TEXTURE_2D_ARRAY, textures[0]); 
    glBindVertexArray(VAOs[0]);
    glDrawElements(GL_TRIANGLES, elementCounts[ObjectType::Geometry], GL_UNSIGNED_INT, 0); 

    //le reste 
    glUseProgram(shaders[2]); 
    glActiveTexture(GL_TEXTURE0); 
    glBindTexture(GL_TEXTURE_2D_ARRAY, textures[1]); 
    glBindVertexArray(VAOs[1]); 
    for (size_t i = 0; i < renderables.entities.size(); i++){

        uint32_t entity = renderables.entities[i]; 
        RenderComponent& renderable = renderables.components[i]; 
        TransformComponent& transform = transforms.get_component(entity); 

        glm::mat4 model = glm::mat4(1.0f);
        model = glm::translate(model, transform.position);
        model = glm::rotate(model, glm::radians(transform.eulers.z), { 0.0f, 0.0f, 1.0f });
        glUniformMatrix4fv(modelLocation, 1, GL_FALSE, glm::value_ptr(model));
        unsigned int elementCount = elementCounts[renderable.objectType]; 
        size_t frame = 0; 
        if(renderable.animType != AnimationType::None){
            //lancer l'animation
            AnimationComponent animation = animations.get_component(entity); 
            frame = static_cast<size_t>(animation.frame); 
        }
        unsigned int offset = sizeof(unsigned int) * (offsets[renderable.objectType][renderable.animType] + frame * elementCount); 
        glDrawElements(GL_TRIANGLES, elementCount, GL_UNSIGNED_INT, (void*)(offset)); 
    }
    
    glfwSwapBuffers(window);
}
