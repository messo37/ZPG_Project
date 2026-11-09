#define GLAD_GL_IMPLEMENTATION
#include <glad/gl.h>
#include <application/Application.h>
#include <transformations/CompositeTest.h>

int main(void) 
{
    runCompositeTest();

    Application app;
    app.initialize();

    app.createShaders();
    app.createModels();
    app.createTextures();
    app.createScenes();

    app.run();

    return 0;
}