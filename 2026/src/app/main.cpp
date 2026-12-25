#include <cstdio>
#include <cstdlib>
#include <exception>
#include <memory>
#include <stdexcept>

#include "app/application.hpp"

#include <glut.h>

namespace {

// GLUT calls plain functions, so they need to find these two objects
std::unique_ptr<fpn::OculusRuntime> runtime;
std::unique_ptr<fpn::Application> application;

// Before exit(), so that the renderer is stopped in order
void quit(int code) {
    application.reset();
    runtime.reset();
    std::exit(code);
}

void onDisplay() {
    try {
        application->display();
    } catch (const std::exception& error) {
        std::fprintf(stderr, "%s\n", error.what());
        quit(EXIT_FAILURE);
    }
}

void onIdle() { glutPostRedisplay(); }

void onKey(unsigned char key, int, int) {
    constexpr unsigned char kEscape = 27;
    switch (key) {
        case kEscape:
        case 'q':
            quit(EXIT_SUCCESS);
            break;
        case 'f':
            glutFullScreen();
            break;
        case 'r':
            application->recenter();
            break;
    }
}

}  // namespace

int main(int argc, char** argv) {
    if (argc != 3) {
        std::fprintf(stderr, "Usage: %s <licence.lic> <scene.mxs>\n", argv[0]);
        return EXIT_FAILURE;
    }
    const char* licence = argv[1];
    const char* scene = argv[2];

    try {
        runtime = std::make_unique<fpn::OculusRuntime>();

        glutInit(&argc, argv);
        glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
        glutInitWindowSize(600, 400);
        glutCreateWindow("Path tracing in a headset");
        glutFullScreen();
        if (glewInit() != GLEW_OK) {
            throw std::runtime_error("Unable to start GLEW");
        }

        application = std::make_unique<fpn::Application>(licence, scene);
    } catch (const std::exception& error) {
        std::fprintf(stderr, "%s\n", error.what());
        quit(EXIT_FAILURE);
    }

    glutDisplayFunc(onDisplay);
    glutIdleFunc(onIdle);
    glutKeyboardFunc(onKey);
    glutMainLoop();
}
