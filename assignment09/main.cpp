
#include "GLM/gtc/type_ptr.hpp"
#include <glad/gl.h>

#include "learnopengl/shader_4722.h"
#include "cs4722/view.h"
#include "cs4722/artifact.h"
#include "cs4722/window.h"
#include "cs4722/buffer_utilities.h"
#include "callbacks.h"


static cs4722::View *the_view;
static Shader *shader;
static std::vector<cs4722::Artifact*> artifact_list;




void init()
{
    the_view = new cs4722::View();
    the_view->setCameraPosition(glm::vec3(0, 0, 2.5));
    shader = new Shader("vertex_shader.glsl","fragment_shader.glsl");
    shader->use();


    glEnable(GL_DEPTH_TEST);


    auto transform = new cs4722::Transformation;
    transform->multiplyScale(glm::vec3(1));
    transform->multiplyRotation(glm::radians(90.0), glm::vec3(1,1,1));
    auto* artf = new cs4722::Artifact(transform);
    artf->theShape = new cs4722::Block;
    artifact_list.push_back(artf);



    cs4722::initBuffers(shader->ID, artifact_list, "b_position", "b_color");
}


void render()
{
    auto view_transform = glm::lookAt(the_view->cameraPosition,
                                      the_view->cameraPosition + the_view->cameraForward,
                                      the_view->cameraUp);
    auto projection_transform = glm::infinitePerspective(the_view->perspectiveFOVY,
                                                         the_view->perspectiveAspect, the_view->perspectiveNear);
    auto vp_transform = projection_transform * view_transform;

    for (auto artf : artifact_list) {
        auto model_transform =  artf->worldTransformation->getMatrix();
        auto transform = vp_transform * model_transform;
        shader->setMat4("u_transform", transform);
        glDrawArrays(GL_TRIANGLES, artf->theShape->bufferStart, artf->theShape->bufferSize);
    }
}



int main()
{
    glfwInit();

    cs4722::setOpenglVersion(3,3);
        glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);  // Required on macOS

    GLFWwindow *window = cs4722::setupWindow("A Scene",.9, 16.0/9.0);

    gladLoadGL(glfwGetProcAddress);

    init();

    the_view->perspectiveAspect = static_cast<float>(cs4722::getAspectRatio(window));

    glfwSetWindowUserPointer(window, the_view);


    glfwSetKeyCallback(window, general_key_callback);
    glfwSetCursorPosCallback(window, move_callback);
	
    while (!glfwWindowShouldClose(window))
    {
        glClearBufferfv(GL_COLOR, 0, cs4722::X11::gray50.asFloatArray());
        glClear(GL_DEPTH_BUFFER_BIT);

        render();
        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glfwDestroyWindow(window);

    glfwTerminate();
}
