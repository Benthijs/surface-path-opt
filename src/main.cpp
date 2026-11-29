// ========================================================================
// THE OBAMIUM PROJECT: Primitive Obamium Viewer
// We choose to learn the remaining theory from the introductory
// chapter by constructing a primitive Obamium viewer.
// ========================================================================


#include <glad/glad.h> // Always import glad before GLFW
#include <GLFW/glfw3.h>
#include <iostream>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#define STB_IMAGE_IMPLEMENTATION
#include "../include/stb_image.h"
#include "../include/shader.h"
#include "../include/camera.h"

// update GLviewport on resize
void framebuffer_size_callback(GLFWwindow* window, int width, 
    int height) {
    // Tell OpenGL the new dimensions of the rendering canvas
    glViewport(0, 0, width, height); 
}

const unsigned int SCR_WIDTH = 800;
const unsigned int SCR_HEIGHT = 600;

// camera
Camera camera(glm::vec3(0.0f, 0.0f, 3.0f));
float lastX = SCR_WIDTH / 2.0f;
float lastY = SCR_HEIGHT / 2.0f;
bool firstMouse = true;

// timing
float deltaTime = 0.0f;	// time between current frame and last frame
float lastFrame = 0.0f;

void processInput(GLFWwindow *window) {
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS) {
        glfwSetWindowShouldClose(window, true);
    }
    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS) {
        camera.ProcessKeyboard(FORWARD, deltaTime);
    }
    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS) {
        camera.ProcessKeyboard(BACKWARD, deltaTime);
    }
    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS) {
        camera.ProcessKeyboard(LEFT, deltaTime);
    }
    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS) {
        camera.ProcessKeyboard(RIGHT, deltaTime);
    }
    if (glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_PRESS) {
        camera.ProcessKeyboard(UP, deltaTime);
    }
    if (glfwGetKey(window, GLFW_KEY_LEFT_SHIFT) == GLFW_PRESS) {
        camera.ProcessKeyboard(DOWN, deltaTime);
    }
}

void mouse_callback(GLFWwindow *window, double xposIn, double yposIn) {
    float xpos = static_cast<float>(xposIn);
    float ypos = static_cast<float>(yposIn);

    if (firstMouse) {
        lastX = xpos;
        lastY = ypos;
        firstMouse = false;
    }

    float xoffset = xpos - lastX;
    float yoffset = lastY - ypos; 

    lastX = xpos;
    lastY = ypos;

    camera.ProcessMouseMovement(xoffset, yoffset);
}

void scroll_callback(GLFWwindow *window, double xoffset, double yoffset) {
    camera.ProcessMouseScroll(static_cast<float>(yoffset));
}

int main() {
    // initialize GLFW
    if(!glfwInit()) {
        std::cerr << "Failed to initialize GLFW\n";
        return -1;
    }

    // Use openGL 3.3 core profile
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    // Create the OS window 
    GLFWwindow* window = glfwCreateWindow(SCR_WIDTH, SCR_HEIGHT, 
        "The Obamium Project - Obamium Viewer",
        nullptr, nullptr);

    // window creation succeeded?
    if (!window) {
        std::cerr << "Failed to create GLFW window\n";
        glfwTerminate();
        return -1;
    }

    // Bind OpenGL rendering to window
    glfwMakeContextCurrent(window);

    // change the GLFW context upon resize
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);

    // enable callback for mouse and scroll 
    glfwSetCursorPosCallback(window, mouse_callback);
    glfwSetScrollCallback(window, scroll_callback);

    // tell GLFW to capture the mouse
    glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);

    // Initialize GLAD
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        std::cout << "Failed to initialize GLAD" << std::endl;
        return -1; 
    }

    // configure global openGL state
    glEnable(GL_DEPTH_TEST);

    // Initialize the shader
    Shader pvmShader("../shaders/pvm_shader.vs",
         "../shaders/pvm_shader.fs");

    // 1. Vertices of the rectangle
    float vertices[] = {
        // positions            // texture coords

        // peak of obamium
        0.0f, 0.5f, 0.0f,       0.440f, 0.325f, // peak
        // right face
        0.5f, -0.5f, -0.5f,     (484.0f/736), (614.0f / 1040), // bottom right
        0.5f, -0.5f, 0.5f,      (645.0f / 736), (338.0f / 1040), // top right
        // and peak
        

        // front face
        0.5f, -0.5f, -0.5f,     0.658f, 0.590f, // bottom right
        -0.5f, -0.5f, -0.5f,    0.224f, 0.590f, // bottom left
        // and peak

        // left face
        -0.5f, -0.5f, -0.5f,    (165.0f /736), (59.0f / 1040), // bottom left
        -0.5f, -0.5f, 0.5f,     (486.0f/736), (59.0f / 1040), // top left
        // and peak

        // back face
        -0.5f, -0.5f, 0.5f,     (486.0f/736), (59.0f/1040), // top left
        0.5f, -0.5f, 0.5f,      (644.0f/736), (338.0f/1040), // top right

        // bottom face
        0.5f, -0.5f, 0.5f,      484.0f/736, 936.0f/1040, // top right
        0.5f, -0.5f, -0.5f,     484.0f/736, 614.0f/1040, // bottom right
        -0.5f, -0.5f, -0.5f,    165.0f/736, 614.0f/1040, // bottom left
        -0.5f, -0.5f, 0.5f,     165.0f/736, 936.0f/1040 // top left
        //0.0f, 0.5f, 0.0f,       0.440f, 0.325f//0.716f, // peak
    };
    unsigned int indices[] = {
        9, 10, 11,    // first triangle
        11, 12, 9,    // second triangle
        0, 1, 2,    // right face
        0, 3, 4,    // front face
        0, 5, 6,    // left face
        0, 7, 8    // back face
    };

    // Init the VBO, VAO, and EBO together
    unsigned int VBO, VAO, EBO;

    // assign the buffer IDs
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);
    glGenBuffers(1, &EBO);

    // bind the buffers and copy the data (if applicable)
    glBindVertexArray(VAO);

    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, 
        GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices,
        GL_STATIC_DRAW);

    // specify the layout positions
    // position attribute
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), 
        (void*)0);
    glEnableVertexAttribArray(0);
    // texture coord attribute
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), 
        (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);

    // load in the texture
    unsigned int texture;
    glGenTextures(1, &texture);
    glBindTexture(GL_TEXTURE_2D, texture);

    // set the texture wrapping 
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);

    // set texture filtering 
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, 
        GL_LINEAR_MIPMAP_LINEAR); // mipmap for texture minimization
    // both options they prefered linear over nearest here
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    // load in the image, create the texture and generate the mipmap
    int width, height, nrChannels;
    unsigned char *data = stbi_load("../assets/textures/obamium-template.jpg", &width, &height, &nrChannels, 0);

    if(data) {
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width, height, 0, GL_RGB,
            GL_UNSIGNED_BYTE, data);
        glGenerateMipmap(GL_TEXTURE_2D);
    } else {
        std::cout << "Failed to load texture" << std::endl;
        return -1;
    }
    // free data from memory
    stbi_image_free(data);

    // render loop
    while (!glfwWindowShouldClose(window)) {
        
        // frame-time
        float currentFrame = static_cast<float>(glfwGetTime());
        deltaTime = currentFrame - lastFrame;
        lastFrame = currentFrame;

        // input
        processInput(window);

        // render
        glClearColor(0.3f, 0.1f, 0.3f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        // clear the depth buffer as well!
        
        // bind texture
        glBindTexture(GL_TEXTURE_2D, texture); 

        // activate our shader
        pvmShader.use();

        // transformations
        glm::mat4 model = glm::mat4(1.0f);
        glm::mat4 view = glm::mat4(1.0f);
        glm::mat4 projection = glm::mat4(1.0f);
        
        // model is actively rotated around 0.5, 1.0, 0.0
        model = glm::rotate(model,
             glm::radians(50.0f), glm::vec3(0.5f, 1.0f, 0.0f));
        // rotate Obamium around its origin
        view = camera.GetViewMatrix();
        // then apply a translation of 3 away from lense
        projection = glm::perspective(glm::radians(camera.Zoom), 
             (float) SCR_WIDTH / (float) SCR_HEIGHT, 0.1f, 100.0f);
        // perspective projection RP^3 \to RP^2
        //projection = glm::ortho(0.0f, 800.0f, 0.0f, 600.0f, 0.1f, 1.0f);

        // matrix uniform locations
        unsigned int modelLoc = glGetUniformLocation(pvmShader.ID,
             "model");
        unsigned int viewLoc = glGetUniformLocation(pvmShader.ID,
             "view");
        // pass the matrices to the shaders
        glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
        glUniformMatrix4fv(viewLoc, 1, GL_FALSE, &view[0][0]);
        // set projection each frame but rarely changes :(
        pvmShader.setMat4("projection", projection);


        // render box
        glBindVertexArray(VAO); 
        glDrawElements(GL_TRIANGLES, 18, GL_UNSIGNED_INT, 0); 
        
        // swap buffers and poll IO
        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    // Optional: de-allocate the GPU boxes
    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &VBO);
    glDeleteBuffers(1, &EBO);

    // Cleanup and Shotdown
    glfwDestroyWindow(window); // Destroys the OS window and frees its
    // GPU/context handles. Whatver that means.
    glfwTerminate(); // Deallocates all global state initializaed by 
    // glfwInit() and unloads system drivers. Whatever that means.
    return 0;
}