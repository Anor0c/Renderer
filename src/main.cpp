#include "config.h"
#include "controller/app.h"

#include "components/camera_component.h"
#include "components/physics_component.h"
#include "components/render_component.h"
#include "components/transform_component.h"

#include "factories/factory.h"
#include <unordered_map>


//#include "LinearAlgebra.h"





int main() {

	App* app = new App();
	Factory* factory = new Factory(app->physicsComponents, app->renderComponents, app->transformComponents, app->animComponents, app->cameraComponent);

	//factory->make_cube({3.0f, 0.0f, 1.0f}, {0.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 100.0f});

	factory->make_girl({10.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 180.0f}); 

	factory->make_revy({5.0f, 1.0f, 0.0f}, {0.0f, 0.0f, 270.0f}); 

	factory->make_camera({0.0f, 0.0f, 1.0f}, {0.0f, 0.0f,0.0f});


	app->set_up_opengl();
	app->make_systems();

	app->run();

	//delete factory;
	delete app;
	return 0;
}




