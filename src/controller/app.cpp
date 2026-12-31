#include "app.h"

App::App() {
    set_up_glfw();
}

App::~App() {
	for (unsigned int shader : shaders){
		glDeleteProgram(shader);
	}

	delete animSystem;
    delete motionSystem;
    delete cameraSystem;
    delete renderSystem;
    
    glfwTerminate();
}

void App::run() {
	lastTime = glfwGetTime();
	numFrames = 0;
	frameTime = 16.0f;

    while (!glfwWindowShouldClose(window)) {

        motionSystem->update(frameTime/1000.0f);
        bool should_close = cameraSystem->update(frameTime/1000.0f);
            //transformComponents, cameraID, *cameraComponent, 
		if (should_close) {
			break;
		}
		animSystem->update(frameTime); 
		renderSystem->update();
		handle_frame_timing(); 
	}
}

void App::set_up_glfw() {

    glfwInit();
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 2);
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
	glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GLFW_TRUE);
	
	window = glfwCreateWindow(windowWidth, windowHeight, "Hello Window!", NULL, NULL);
	glfwMakeContextCurrent(window);
	glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_HIDDEN);

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
		std::cout << "Couldn't load opengl" << std::endl;
		glfwTerminate();
	}
}

void App::set_up_opengl() {

    glClearColor(0.25f, 0.5f, 0.75f, 1.0f);
	//Set the rendering region to the actual screen size
	int w,h;
	glfwGetFramebufferSize(window, &w, &h);
	//(left, top, width, height)
	glViewport(0,0,w,h);

	glEnable(GL_DEPTH_TEST);
	glDepthFunc(GL_LESS);
	glEnable(GL_CULL_FACE);
    glCullFace(GL_BACK);

    shaders.push_back(make_shader(PROJECT_ROOT "/src/shaders/sky.vert",PROJECT_ROOT "/src/shaders/sky.frag"));
    shaders.push_back(make_shader(PROJECT_ROOT "/src/shaders/geometry.vert",PROJECT_ROOT "/src/shaders/main.frag"));
    shaders.push_back(make_shader(PROJECT_ROOT "/src/shaders/main.vert",PROJECT_ROOT "/src/shaders/main.frag"));
		
	glm::mat4 projection = glm::perspective(
		glm::radians(60.0f),//FOV
		float(windowWidth / windowHeight),//aspect ratio
		0.1f,//near plane
		50.0f);//far plane
    for (unsigned int& shader : shaders){

		glUseProgram(shader);
		unsigned int projLocation = glGetUniformLocation(shader, "projection");
		glUniformMatrix4fv(projLocation, 1, GL_FALSE, glm::value_ptr(projection));
	}	
}

void App::make_systems() {
	animSystem = new AnimationSystem(animComponents); 
    motionSystem = new MotionSystem(transformComponents, physicsComponents);
    cameraSystem = new CameraSystem(shaders, window, transformComponents, cameraComponent);
    renderSystem = new RenderSystem(shaders, window, transformComponents, renderComponents, animComponents);
}
void App::handle_frame_timing() {
	currentTime = glfwGetTime();
	double delta = currentTime - lastTime;

	if (delta >= 1) {
		int framerate{ std::max(1, int(numFrames / delta)) };
		std::stringstream title;
		title << "Running at " << framerate << " fps.";
		glfwSetWindowTitle(window, title.str().c_str());
		lastTime = currentTime;
		numFrames = -1;
		frameTime = float(1000.0 / framerate);
	}

	++numFrames;
}