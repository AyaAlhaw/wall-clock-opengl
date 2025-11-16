

#include <iostream>
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <learnopengl/shader_m.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <vector>
#include <cmath>
#include "Polygon.cpp"

using namespace glm;

int width = 1000;
int height = 1000;

vec3 cameraPos = vec3(0.0f, 2.0f, 15.0f);
vec3 cameraFront = vec3(0.0f, 0.0f, -1.0f);
vec3 cameraUp = vec3(0.0f, 1.0f, 0.0f);

void processInput(GLFWwindow* window)
{
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);
    const float cameraSpeed = 0.02f;
    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
        cameraPos += cameraSpeed * cameraFront;
    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
        cameraPos -= cameraSpeed * cameraFront;
    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
        cameraPos -= normalize(cross(cameraFront, cameraUp)) * cameraSpeed;
    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
        cameraPos += normalize(cross(cameraFront, cameraUp)) * cameraSpeed;
    if (glfwGetKey(window, GLFW_KEY_UP) == GLFW_PRESS)
        cameraPos += cross(cameraFront, normalize(cross(cameraFront, cameraUp))) * cameraSpeed;
    if (glfwGetKey(window, GLFW_KEY_DOWN) == GLFW_PRESS)
        cameraPos -= cross(cameraFront, normalize(cross(cameraFront, cameraUp))) * cameraSpeed;
    if (glfwGetKey(window, GLFW_KEY_LEFT) == GLFW_PRESS) {
        mat4 rotationMatrix = glm::rotate(mat4(1.0f), 0.001f, vec3(0.0f, 1.0f, 0.0f));
        vec4 rotatedVectorHomogeneous = rotationMatrix * vec4(cameraFront, 1.0f);
        cameraFront = vec3(rotatedVectorHomogeneous);
    }
    if (glfwGetKey(window, GLFW_KEY_RIGHT) == GLFW_PRESS) {
        mat4 rotationMatrix = glm::rotate(mat4(1.0f), 0.001f, vec3(0.0f, -1.0f, 0.0f));
        vec4 rotatedVectorHomogeneous = rotationMatrix * vec4(cameraFront, 1.0f);
        cameraFront = vec3(rotatedVectorHomogeneous);
    }
}

std::vector<glm::vec3> generateCircle(float radius, int segments) {
    std::vector<glm::vec3> vertices;
    // Center for triangle fan
    vertices.push_back(glm::vec3(0.0f, 0.0f, 0.0f));

    for (int i = 0; i <= segments; i++) {
        float angle = 2.0f * glm::pi<float>() * i / segments;
        float x = radius * cos(angle);
        float y = radius * sin(angle);
        vertices.push_back(glm::vec3(x, y, 0.0f));
    }
    return vertices;
}




std::vector<Polygon> createSpherePolygons(float radius, int stacks, int sectors, vec3 color) {
    std::vector<Polygon> polys;

    for (int i = 0; i < stacks; ++i) {

        float phi1 = glm::pi<float>() * float(i) / float(stacks);
        float phi2 = glm::pi<float>() * float(i + 1) / float(stacks);

        float y1 = radius * cos(phi1);
        float r1 = radius * sin(phi1);

        float y2 = radius * cos(phi2);
        float r2 = radius * sin(phi2);

        for (int j = 0; j < sectors; ++j) {
            float theta1 = 2.0f * glm::pi<float>() * float(j) / float(sectors);
            float theta2 = 2.0f * glm::pi<float>() * float(j + 1) / float(sectors);


            vec3 v1 = vec3(r1 * cos(theta1), y1, r1 * sin(theta1));
            vec3 v2 = vec3(r1 * cos(theta2), y1, r1 * sin(theta2));
            vec3 v3 = vec3(r2 * cos(theta2), y2, r2 * sin(theta2));
            vec3 v4 = vec3(r2 * cos(theta1), y2, r2 * sin(theta1));


            std::vector<vec3> quad = { v1, v2, v3, v4 };
            polys.push_back(Polygon(quad, color));
        }
    }


    return polys;
}int main()
{
    glfwInit();
    GLFWwindow* window = glfwCreateWindow(width, height, "Lecture 3", NULL, NULL);
    glfwMakeContextCurrent(window);
    gladLoadGLLoader((GLADloadproc)glfwGetProcAddress);

    glEnable(GL_DEPTH_TEST);

    Shader ourShader("./shaders/vs/L3.vs", "./shaders/fs/L3.fs");


    //brown rec
    std::vector<vec3> vertices1 = {};
    vertices1.push_back(vec3(1.0f, 0.0f, 0.0f));
    vertices1.push_back(vec3(0.0f, 0.0f, 0.0f));
    vertices1.push_back(vec3(0.0f, 3.0f, 0.0f));
    vertices1.push_back(vec3(1.0f, 3.0f, 0.0f));
    Polygon Polygon1 = Polygon(vertices1, vec3(0.37f, 0.22f, 0.08f));

    std::vector<vec3> vertices2 = {};
    vertices2.push_back(vec3(1.0f, 0.0f, 0.0f));
    vertices2.push_back(vec3(1.0f, 3.0f, 0.0f));
    vertices2.push_back(vec3(1.0f, 3.0f, 1.0f));
    vertices2.push_back(vec3(1.0f, 0.0f, 1.0f));
    Polygon Polygon2 = Polygon(vertices2, vec3(0.30f, 0.18f, 0.06f));

    std::vector<vec3> vertices3 = {};
    vertices3.push_back(vec3(0.0f, 0.0f, 0.0f));
    vertices3.push_back(vec3(0.0f, 3.0f, 0.0f));
    vertices3.push_back(vec3(0.0f, 3.0f, 1.0f));
    vertices3.push_back(vec3(0.0f, 0.0f, 1.0f));
    Polygon Polygon3 = Polygon(vertices3, vec3(0.30f, 0.18f, 0.06f));


    std::vector<vec3> vertices4 = {};
    vertices4.push_back(vec3(0.0f, 0.0f, 1.0f));
    vertices4.push_back(vec3(0.0f, 3.0f, 1.0f));
    vertices4.push_back(vec3(1.0f, 3.0f, 1.0f));
    vertices4.push_back(vec3(1.0f, 0.0f, 1.0f));
    Polygon Polygon4 = Polygon(vertices4, vec3(0.37f, 0.22f, 0.08f));

    std::vector<vec3> vertices5 = {};
    vertices5.push_back(vec3(0.0f, 3.0f, 0.0f));
    vertices5.push_back(vec3(0.0f, 3.0f, 1.0f));
    vertices5.push_back(vec3(1.0f, 3.0f, 1.0f));
    vertices5.push_back(vec3(1.0f, 3.0f, 0.0f));
    Polygon Polygon5 = Polygon(vertices5, vec3(0.37f, 0.22f, 0.08f));

    std::vector<vec3> vertices6 = {};
    vertices6.push_back(vec3(0.0f, 0.0f, 0.0f));
    vertices6.push_back(vec3(0.0f, 0.0f, 1.0f));
    vertices6.push_back(vec3(1.0f, 0.0f, 1.0f));
    vertices6.push_back(vec3(1.0f, 0.0f, 0.0f));
    Polygon Polygon6 = Polygon(vertices6, vec3(0.37f, 0.22f, 0.08f));

    //circle

    std::vector<vec3> ballVertices2 = generateCircle(0.90f, 50);
    Polygon whiteCircle = Polygon(ballVertices2, vec3(1.0f, 1.0f, 1.0f));


    //brown cube
    std::vector<vec3> cubeSurface1 = {};
    cubeSurface1.push_back(vec3(1.95f, 0.0f, 0.0f));
    cubeSurface1.push_back(vec3(0.0f, 0.0f, 0.0f));
    cubeSurface1.push_back(vec3(0.0f, 1.95f, 0.0f));
    cubeSurface1.push_back(vec3(1.95f, 1.95f, 0.0f));
    Polygon Cube1 = Polygon(cubeSurface1, vec3(0.37f, 0.22f, 0.08f));

    std::vector<vec3> cubeSurface2 = {};
    cubeSurface2.push_back(vec3(1.95f, 0.0f, 0.0f));
    cubeSurface2.push_back(vec3(1.95f, 1.95f, 0.0f));
    cubeSurface2.push_back(vec3(1.95f, 1.95f, 1.95f));
    cubeSurface2.push_back(vec3(1.95f, 0.0f, 1.95f));
    Polygon Cube2 = Polygon(cubeSurface2, vec3(0.30f, 0.18f, 0.06f));

    std::vector<vec3> cubeSurface3 = {};
    cubeSurface3.push_back(vec3(0.0f, 0.0f, 0.0f));
    cubeSurface3.push_back(vec3(0.0f, 1.95f, 0.0f));
    cubeSurface3.push_back(vec3(0.0f, 1.95f, 1.95f));
    cubeSurface3.push_back(vec3(0.0f, 0.0f, 1.95f));
    Polygon Cube3 = Polygon(cubeSurface3, vec3(0.30f, 0.18f, 0.06f));

    std::vector<vec3> cubeSurface4 = {};
    cubeSurface4.push_back(vec3(0.0f, 0.0f, 1.95f));
    cubeSurface4.push_back(vec3(0.0f, 1.95f, 1.95f));
    cubeSurface4.push_back(vec3(1.95f, 1.95f, 1.95f));
    cubeSurface4.push_back(vec3(1.95f, 0.0f, 1.95f));
    Polygon Cube4 = Polygon(cubeSurface4, vec3(0.37f, 0.22f, 0.08f));

    std::vector<vec3> cubeSurface5 = {};
    cubeSurface5.push_back(vec3(0.0f, 1.95f, 0.0f));
    cubeSurface5.push_back(vec3(0.0f, 1.95f, 1.95f));
    cubeSurface5.push_back(vec3(1.95f, 1.95f, 1.95f));
    cubeSurface5.push_back(vec3(1.95f, 1.95f, 0.0f));
    Polygon Cube5 = Polygon(cubeSurface5, vec3(0.37f, 0.22f, 0.08f));



    std::vector<vec3> cubeSurface6 = {};
    cubeSurface6.push_back(vec3(0.0f, 0.0f, 0.0f));
    cubeSurface6.push_back(vec3(0.0f, 0.0f, 1.95f));
    cubeSurface6.push_back(vec3(1.95f, 0.0f, 1.95f));
    cubeSurface6.push_back(vec3(1.95f, 0.0f, 0.0f));
    Polygon Cube6 = Polygon(cubeSurface6, vec3(0.37f, 0.22f, 0.08f));

    //small rect1
    std::vector<vec3> UpsmallRec1 = {};
    UpsmallRec1.push_back(vec3(1.4f, 0.0f, 0.0f));
    UpsmallRec1.push_back(vec3(0.0f, 0.0f, 0.0f));
    UpsmallRec1.push_back(vec3(0.0f, 0.3f, 0.0f));
    UpsmallRec1.push_back(vec3(1.4f, 0.3f, 0.0f));
    Polygon SmallRecUp1 = Polygon(UpsmallRec1, vec3(0.37f, 0.22f, 0.08f));

    std::vector<vec3> UpsmallRec2 = {};
    UpsmallRec2.push_back(vec3(1.4f, 0.0f, 0.0f));
    UpsmallRec2.push_back(vec3(1.4f, 0.3f, 0.0f));
    UpsmallRec2.push_back(vec3(1.4f, 0.3f, 1.4f));
    UpsmallRec2.push_back(vec3(1.4f, 0.0f, 1.4f));
    Polygon SmallRecUp2 = Polygon(UpsmallRec2, vec3(0.30f, 0.18f, 0.06f));

    std::vector<vec3> UpsmallRec3 = {};
    UpsmallRec3.push_back(vec3(0.0f, 0.0f, 0.0f));
    UpsmallRec3.push_back(vec3(0.0f, 0.3f, 0.0f));
    UpsmallRec3.push_back(vec3(0.0f, 0.3f, 1.4f));
    UpsmallRec3.push_back(vec3(0.0f, 0.0f, 1.4f));
    Polygon SmallRecUp3 = Polygon(UpsmallRec3, vec3(0.30f, 0.18f, 0.06f));

    std::vector<vec3> UpsmallRec4 = {};
    UpsmallRec4.push_back(vec3(0.0f, 0.0f, 1.4f));
    UpsmallRec4.push_back(vec3(0.0f, 0.3f, 1.4f));
    UpsmallRec4.push_back(vec3(1.4f, 0.3f, 1.4f));
    UpsmallRec4.push_back(vec3(1.4f, 0.0f, 1.4f));
    Polygon SmallRecUp4 = Polygon(UpsmallRec4, vec3(0.37f, 0.22f, 0.08f));

    std::vector<vec3> UpsmallRec5 = {};
    UpsmallRec5.push_back(vec3(0.0f, 0.3f, 0.0f));
    UpsmallRec5.push_back(vec3(0.0f, 0.3f, 1.4f));
    UpsmallRec5.push_back(vec3(1.4f, 0.3f, 1.4f));
    UpsmallRec5.push_back(vec3(1.4f, 0.3f, 0.0f));
    Polygon SmallRecUp5 = Polygon(UpsmallRec5, vec3(0.37f, 0.22f, 0.08f));

    std::vector<vec3> UpsmallRec6 = {};
    UpsmallRec6.push_back(vec3(0.0f, 0.0f, 0.0f));
    UpsmallRec6.push_back(vec3(0.0f, 0.0f, 1.4f));
    UpsmallRec6.push_back(vec3(1.4f, 0.0f, 1.4f));
    UpsmallRec6.push_back(vec3(1.4f, 0.0f, 0.0f));
    Polygon SmallRecUp6 = Polygon(UpsmallRec6, vec3(0.37f, 0.22f, 0.08f));


    //small rec 2
    std::vector<vec3> DownsmallRec1 = {};
    DownsmallRec1.push_back(vec3(1.4f, 0.0f, 0.0f));
    DownsmallRec1.push_back(vec3(0.0f, 0.0f, 0.0f));
    DownsmallRec1.push_back(vec3(0.0f, 0.3f, 0.0f));
    DownsmallRec1.push_back(vec3(1.4f, 0.3f, 0.0f));
    Polygon SmallRecDown1 = Polygon(DownsmallRec1, vec3(0.37f, 0.22f, 0.08f));

    std::vector<vec3> DownsmallRec2 = {};
    DownsmallRec2.push_back(vec3(1.4f, 0.0f, 0.0f));
    DownsmallRec2.push_back(vec3(1.4f, 0.3f, 0.0f));
    DownsmallRec2.push_back(vec3(1.4f, 0.3f, 1.4f));
    DownsmallRec2.push_back(vec3(1.4f, 0.0f, 1.4f));
    Polygon SmallRecDown2 = Polygon(DownsmallRec2, vec3(0.30f, 0.18f, 0.06f));

    std::vector<vec3> DownsmallRec3 = {};
    DownsmallRec3.push_back(vec3(0.0f, 0.0f, 0.0f));
    DownsmallRec3.push_back(vec3(0.0f, 0.3f, 0.0f));
    DownsmallRec3.push_back(vec3(0.0f, 0.3f, 1.4f));
    DownsmallRec3.push_back(vec3(0.0f, 0.0f, 1.4f));
    Polygon SmallRecDown3 = Polygon(DownsmallRec3, vec3(0.30f, 0.18f, 0.06f));

    std::vector<vec3> DownsmallRec4 = {};
    DownsmallRec4.push_back(vec3(0.0f, 0.0f, 1.4f));
    DownsmallRec4.push_back(vec3(0.0f, 0.3f, 1.4f));
    DownsmallRec4.push_back(vec3(1.4f, 0.3f, 1.4f));
    DownsmallRec4.push_back(vec3(1.4f, 0.0f, 1.4f));
    Polygon SmallRecDown4 = Polygon(DownsmallRec4, vec3(0.37f, 0.22f, 0.08f));

    std::vector<vec3> DownsmallRec5 = {};
    DownsmallRec5.push_back(vec3(0.0f, 0.3f, 0.0f));
    DownsmallRec5.push_back(vec3(0.0f, 0.3f, 1.4f));
    DownsmallRec5.push_back(vec3(1.4f, 0.3f, 1.4f));
    DownsmallRec5.push_back(vec3(1.4f, 0.3f, 0.0f));
    Polygon SmallRecDown5 = Polygon(DownsmallRec5, vec3(0.37f, 0.22f, 0.08f));



    std::vector<vec3> DownsmallRec6 = {};
    DownsmallRec6.push_back(vec3(0.0f, 0.0f, 0.0f));
    DownsmallRec6.push_back(vec3(0.0f, 0.0f, 1.4f));
    DownsmallRec6.push_back(vec3(1.4f, 0.0f, 1.4f));
    DownsmallRec6.push_back(vec3(1.4f, 0.0f, 0.0f));
    Polygon SmallRecDown6 = Polygon(DownsmallRec6, vec3(0.37f, 0.22f, 0.08f));


    //gold 
    std::vector<vec3> thinRec1 = {};
    thinRec1.push_back(vec3(0.3f, 0.0f, 0.0f));
    thinRec1.push_back(vec3(0.0f, 0.0f, 0.0f));
    thinRec1.push_back(vec3(0.0f, 1.0f, 0.0f));
    thinRec1.push_back(vec3(0.3f, 1.0f, 0.0f));
    Polygon ThinRec1 = Polygon(thinRec1, vec3(1.0f, 0.702f, 0.008f));


    std::vector<vec3> thinRec2 = {};
    thinRec2.push_back(vec3(0.3f, 0.0f, 0.0f));
    thinRec2.push_back(vec3(0.3f, 1.0f, 0.0f));
    thinRec2.push_back(vec3(0.3f, 1.0f, 0.3f));
    thinRec2.push_back(vec3(0.3f, 0.0f, 0.3f));
    Polygon ThinRec2 = Polygon(thinRec2, vec3(1.0f, 0.702f, 0.008f));

    std::vector<vec3> thinRec3 = {};
    thinRec3.push_back(vec3(0.0f, 0.0f, 0.0f));
    thinRec3.push_back(vec3(0.0f, 1.0f, 0.0f));
    thinRec3.push_back(vec3(0.0f, 1.0f, 0.3f));
    thinRec3.push_back(vec3(0.0f, 0.0f, 0.3f));
    Polygon ThinRec3 = Polygon(thinRec3, vec3(1.0f, 0.702f, 0.008f));

    std::vector<vec3> thinRec4 = {};
    thinRec4.push_back(vec3(0.0f, 1.0f, 0.3f));
    thinRec4.push_back(vec3(0.0f, 1.0f, 0.3f));
    thinRec4.push_back(vec3(0.3f, 1.0f, 0.3f));
    thinRec4.push_back(vec3(0.3f, 1.0f, 0.3f));
    Polygon ThinRec4 = Polygon(thinRec4, vec3(1.0f, 0.702f, 0.008f));

    std::vector<vec3> thinRec5 = {};
    thinRec5.push_back(vec3(0.0f, 1.0f, 0.0f));
    thinRec5.push_back(vec3(0.0f, 1.0f, 0.3f));
    thinRec5.push_back(vec3(0.3f, 1.0f, 0.3f));
    thinRec5.push_back(vec3(0.3f, 1.0f, 0.0f));
    Polygon ThinRec5 = Polygon(thinRec5, vec3(1.0f, 0.702f, 0.008f));

    std::vector<vec3> thinRec6 = {};
    thinRec6.push_back(vec3(0.0f, 0.0f, 0.0f));
    thinRec6.push_back(vec3(0.0f, 0.0f, 0.3f));
    thinRec6.push_back(vec3(0.3f, 0.0f, 0.3f));
    thinRec6.push_back(vec3(0.3f, 0.0f, 0.0f));
    Polygon ThinRec6 = Polygon(thinRec6, vec3(1.0f, 0.702f, 0.008f));

    float goldRadius = 0.35f;
    int stacks = 20;
    int sectors = 24;
    vec3 goldColor = vec3(1.0f, 0.702f, 0.008f);
    std::vector<Polygon> goldSpherePolys = createSpherePolygons(goldRadius, stacks, sectors, goldColor);

    ourShader.use();

    mat4 projection = mat4(1.0f);
    projection = perspective(radians(45.0f), (float)width / (float)height, 0.1f, 100.0f);
    ourShader.setMat4("projection", projection);

    //small center circle
    std::vector<vec3> centerCircleVerts = generateCircle(0.06f, 40);
    Polygon centerCircle(centerCircleVerts, vec3(0.0f, 0.0f, 0.0f)); // black

    // Clock hands 
    // Hour hand
    std::vector<vec3> hourHandVertsFront = {
        vec3(-0.05f, 0.0f, 0.0f),
        vec3(0.05f, 0.0f, 0.0f),
        vec3(0.05f, 0.5f, 0.0f),
        vec3(-0.05f, 0.5f, 0.0f)
    };

    std::vector<vec3> hourHandVertsBack = {
        vec3(-0.05f, 0.0f, 0.05f),
        vec3(0.05f, 0.0f, 0.05f),
        vec3(0.05f, 0.5f, 0.05f),
        vec3(-0.05f, 0.5f, 0.05f)
    };

    std::vector<Polygon> hourHand3D = {
        Polygon(hourHandVertsFront, vec3(0.2f,0.2f,0.2f)),
        Polygon(hourHandVertsBack, vec3(0.2f,0.2f,0.2f)),
        Polygon({hourHandVertsFront[0], hourHandVertsFront[1], hourHandVertsBack[1], hourHandVertsBack[0]}, vec3(0.2f,0.2f,0.2f)),
        Polygon({hourHandVertsFront[2], hourHandVertsFront[3], hourHandVertsBack[3], hourHandVertsBack[2]}, vec3(0.2f,0.2f,0.2f)),
        Polygon({hourHandVertsFront[1], hourHandVertsFront[2], hourHandVertsBack[2], hourHandVertsBack[1]}, vec3(0.2f,0.2f,0.2f)),
        Polygon({hourHandVertsFront[3], hourHandVertsFront[0], hourHandVertsBack[0], hourHandVertsBack[3]}, vec3(0.2f,0.2f,0.2f))
    };


    // Minute hand 
    std::vector<vec3> minuteHandVertsFront = {
        vec3(-0.03f, 0.0f, 0.0f),
        vec3(0.03f, 0.0f, 0.0f),
        vec3(0.03f, 0.7f, 0.0f),
        vec3(-0.03f, 0.7f, 0.0f)
    };

    std::vector<vec3> minuteHandVertsBack = {
        vec3(-0.03f, 0.0f, 0.05f),
        vec3(0.03f, 0.0f, 0.05f),
        vec3(0.03f, 0.7f, 0.05f),
        vec3(-0.03f, 0.7f, 0.05f)
    };

    std::vector<Polygon> minuteHand3D = {
        Polygon(minuteHandVertsFront, vec3(0.0f,0.0f,0.0f)),
        Polygon(minuteHandVertsBack, vec3(0.0f,0.0f,0.0f)),
        Polygon({minuteHandVertsFront[0], minuteHandVertsFront[1], minuteHandVertsBack[1], minuteHandVertsBack[0]}, vec3(0.0f,0.0f,0.0f)),
        Polygon({minuteHandVertsFront[2], minuteHandVertsFront[3], minuteHandVertsBack[3], minuteHandVertsBack[2]}, vec3(0.0f,0.0f,0.0f)),
        Polygon({minuteHandVertsFront[1], minuteHandVertsFront[2], minuteHandVertsBack[2], minuteHandVertsBack[1]}, vec3(0.0f,0.0f,0.0f)),
        Polygon({minuteHandVertsFront[3], minuteHandVertsFront[0], minuteHandVertsBack[0], minuteHandVertsBack[3]}, vec3(0.0f,0.0f,0.0f))
    };

    // Seconds hand 
    std::vector<vec3> secondHandVertsFront = {
        vec3(-0.01f, 0.0f, 0.0f),
        vec3(0.01f, 0.0f, 0.0f),
        vec3(0.01f, 0.8f, 0.0f),
        vec3(-0.01f, 0.8f, 0.0f)
    };

    std::vector<vec3> secondHandVertsBack = {
        vec3(-0.01f, 0.0f, 0.03f),
        vec3(0.01f, 0.0f, 0.03f),
        vec3(0.01f, 0.8f, 0.03f),
        vec3(-0.01f, 0.8f, 0.03f)
    };

    std::vector<Polygon> secondHand3D = {
        Polygon(secondHandVertsFront, vec3(1.0f, 0.0f, 0.0f)),
        Polygon(secondHandVertsBack,  vec3(1.0f, 0.0f, 0.0f)),
        Polygon({secondHandVertsFront[0], secondHandVertsFront[1], secondHandVertsBack[1], secondHandVertsBack[0]}, vec3(1.0f, 0.0f, 0.0f)),
        Polygon({secondHandVertsFront[2], secondHandVertsFront[3], secondHandVertsBack[3], secondHandVertsBack[2]}, vec3(1.0f, 0.0f, 0.0f)),
        Polygon({secondHandVertsFront[1], secondHandVertsFront[2], secondHandVertsBack[2], secondHandVertsBack[1]}, vec3(1.0f, 0.0f, 0.0f)),
        Polygon({secondHandVertsFront[3], secondHandVertsFront[0], secondHandVertsBack[0], secondHandVertsBack[3]}, vec3(1.0f, 0.0f, 0.0f))
    };


    while (!glfwWindowShouldClose(window))
    {
        processInput(window);

        glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        mat4 view = mat4(1.0f);
        view = translate(view, vec3(0.0f, 0.0f, -4.0f));
        view = lookAt(cameraPos, cameraPos + cameraFront, cameraUp);
        ourShader.setMat4("view", view);
        mat4 transformation = mat4(1.0f);

        transformation = rotate(transformation, (float)glfwGetTime(), vec3(1.0f, 1.0f, 0.0f));
        Polygon1.draw(ourShader);
        Polygon2.draw(ourShader);
        Polygon3.draw(ourShader);
        Polygon4.draw(ourShader);
        Polygon5.draw(ourShader);
        Polygon6.draw(ourShader);


        // White ball 
        mat4 ballTransform2 = mat4(1.0f);
        ballTransform2 = translate(ballTransform2, vec3(0.5f, 3.0f, 1.3f));
        whiteCircle.transformation(ballTransform2);
        whiteCircle.draw(ourShader);


        //small black ticks
        for (int i = 0; i < 12; i++) {
            float angle = glm::radians(30.0f * i);
            float outerR = 0.90f;
            float innerR = 0.80f;

            float x1 = outerR * cos(angle);
            float y1 = outerR * sin(angle);
            float x2 = innerR * cos(angle);
            float y2 = innerR * sin(angle);

            std::vector<vec3> tickVertices = {
                vec3(x1 - 0.01f * sin(angle), y1 + 0.01f * cos(angle), 0.0f),
                vec3(x1 + 0.01f * sin(angle), y1 - 0.01f * cos(angle), 0.0f),
                vec3(x2 + 0.01f * sin(angle), y2 - 0.01f * cos(angle), 0.0f),
                vec3(x2 - 0.01f * sin(angle), y2 + 0.01f * cos(angle), 0.0f)
            };
            Polygon tick = Polygon(tickVertices, vec3(0.0f, 0.0f, 0.0f));

            mat4 tickTransform = mat4(1.0f);
            tickTransform = translate(tickTransform, vec3(0.5f, 3.0f, 1.31f));
            tick.transformation(tickTransform);
            tick.draw(ourShader);
        }

        //  Pendulum
        float t = glfwGetTime();
        float angle = sin(t) * glm::radians(20.0f);

        mat4 pendulumPivot = mat4(1.0f);
        pendulumPivot = translate(pendulumPivot, vec3(0.46f, 1.94f, 1.2f));
        pendulumPivot = rotate(pendulumPivot, angle, vec3(0.0f, 0.0f, 1.0f));

        // Gold rectangle 
        mat4 rodTransform = pendulumPivot;
        rodTransform = translate(rodTransform, vec3(-0.15f, -1.0f, -0.1f));

        ThinRec1.transformation(rodTransform);
        ThinRec2.transformation(rodTransform);
        ThinRec3.transformation(rodTransform);
        ThinRec4.transformation(rodTransform);
        ThinRec5.transformation(rodTransform);
        ThinRec6.transformation(rodTransform);
        ThinRec1.draw(ourShader);
        ThinRec2.draw(ourShader);
        ThinRec3.draw(ourShader);
        ThinRec4.draw(ourShader);
        ThinRec5.draw(ourShader);
        ThinRec6.draw(ourShader);

        //brown cube
        mat4 cubeTransform = mat4(1.0f);
        cubeTransform = translate(cubeTransform, vec3(-0.46f, 2.02f, -0.7f));

        Cube1.transformation(cubeTransform);
        Cube2.transformation(cubeTransform);
        Cube3.transformation(cubeTransform);
        Cube4.transformation(cubeTransform);
        Cube5.transformation(cubeTransform);
        Cube6.transformation(cubeTransform);

        Cube1.draw(ourShader);
        Cube2.draw(ourShader);
        Cube3.draw(ourShader);
        Cube4.draw(ourShader);
        Cube5.draw(ourShader);
        Cube6.draw(ourShader);

        // small rec
        mat4 smallRec1Transform = mat4(1.0f);
        smallRec1Transform = translate(smallRec1Transform, vec3(-0.21f, 1.75f, 0.0f));

        SmallRecUp1.transformation(smallRec1Transform);
        SmallRecUp2.transformation(smallRec1Transform);
        SmallRecUp3.transformation(smallRec1Transform);
        SmallRecUp4.transformation(smallRec1Transform);
        SmallRecUp5.transformation(smallRec1Transform);
        SmallRecUp6.transformation(smallRec1Transform);

        SmallRecUp1.draw(ourShader);
        SmallRecUp2.draw(ourShader);
        SmallRecUp3.draw(ourShader);
        SmallRecUp4.draw(ourShader);
        SmallRecUp5.draw(ourShader);
        SmallRecUp6.draw(ourShader);

        // small rec
        mat4 smallRec2Transform = mat4(1.0f);
        smallRec2Transform = translate(smallRec2Transform, vec3(-0.21f, 0.0f, 0.0f));

        SmallRecDown1.transformation(smallRec2Transform);
        SmallRecDown2.transformation(smallRec2Transform);
        SmallRecDown3.transformation(smallRec2Transform);
        SmallRecDown4.transformation(smallRec2Transform);
        SmallRecDown5.transformation(smallRec2Transform);
        SmallRecDown6.transformation(smallRec2Transform);

        SmallRecDown1.draw(ourShader);
        SmallRecDown2.draw(ourShader);
        SmallRecDown3.draw(ourShader);
        SmallRecDown4.draw(ourShader);
        SmallRecDown5.draw(ourShader);
        SmallRecDown6.draw(ourShader);



        // Gold ball
        mat4 ballTransform = pendulumPivot;
        ballTransform = translate(ballTransform, vec3(0.0f, -1.31f, 0.0f));
        for (auto& poly : goldSpherePolys) {
            poly.transformation(ballTransform);
            poly.draw(ourShader);
        }


        // Clock hands rotation
        float timeNow = glfwGetTime();

        mat4 centerTransform = mat4(1.0f);
        centerTransform = translate(centerTransform, vec3(0.5f, 3.0f, 1.375f));
        centerCircle.transformation(centerTransform);
        centerCircle.draw(ourShader);

        mat4 hourTransform = mat4(1.0f);
        hourTransform = translate(hourTransform, vec3(0.5f, 3.0f, 1.32f));
        hourTransform = rotate(hourTransform, -timeNow * glm::radians(0.008333f), vec3(0.0f, 0.0f, 1.0f));
        for (auto& poly : hourHand3D) {
            poly.transformation(hourTransform);
            poly.draw(ourShader);
        }

        mat4 minuteTransform = mat4(1.0f);
        minuteTransform = translate(minuteTransform, vec3(0.5f, 3.0f, 1.31f));
        minuteTransform = rotate(minuteTransform, -timeNow * glm::radians(0.1f), vec3(0.0f, 0.0f, 1.0f));
        for (auto& poly : minuteHand3D) {
            poly.transformation(minuteTransform);
            poly.draw(ourShader);
        }

        mat4 secondTransform = mat4(1.0f);
        secondTransform = translate(secondTransform, vec3(0.5f, 3.0f, 1.30f));
        secondTransform = rotate(secondTransform, -timeNow * glm::radians(6.0f), vec3(0.0f, 0.0f, 1.0f));

        for (auto& poly : secondHand3D) {
            poly.transformation(secondTransform);
            poly.draw(ourShader);
        }


        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glfwTerminate();
    return 0;
}