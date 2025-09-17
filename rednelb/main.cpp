#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include "classes/Window.h"
#include "classes/UIManager.h"
#include <imgui/imgui.h>
#include <iostream>
#include "classes/InspectorPanel.h"
#include "classes/ScenePanel.h"
#include "classes/StatsPanel.h"
#include "classes/MenuPanel.h"
#include "classes/SceneViewport.h"
#include "classes/OrbitalCamera.h"
#include <glm/gtc/type_ptr.hpp>
#include "classes/Shader.h"
#include "classes/Grid.h"
#include "classes/Mesh.h"
#include "classes/IBL.h"
#include "classes/Material.h"
import MeshGen;

const unsigned int SCR_WIDTH = 800;
const unsigned int SCR_HEIGHT = 600;
const glm::vec3 backgroundColor = glm::vec3(0.12, 0.12, 0.12);
int main()
{
    Window::Config cfg;
    cfg.width = SCR_WIDTH;
    cfg.height = SCR_HEIGHT;
    cfg.title = "rednelb";
    cfg.gl_major = 4;
    cfg.gl_minor = 6;
    cfg.vsync = false;
    Window w(cfg);
    UIManager ui;
    ui.init(w.raw());
    auto* scenePanel = ui.addPanel<ScenePanel>();
    auto* inspector = ui.addPanel<InspectorPanel>();
    auto* stats = ui.addPanel<StatsPanel>();
    auto* menu = ui.addPanel<MenuPanel>();
    // glad: load all OpenGL function pointers/
    glm::vec3 lightCenter(0.0f, 2.0f, 0.0f);         
    float      lightRadius = 10.0f;                 
    float      lightHeight = 0.0f;                    
    float      lightAngularSpeed = glm::radians(30.0f);

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
    {
        std::cout << "Failed to initialize GLAD" << std::endl;
        return -1;
    }
    SceneViewport sceneViewport;
    w.onKey = [&w](int key, int scancode, int action, int mods) {
        if (key == GLFW_KEY_ESCAPE && action == GLFW_PRESS) {
            w.requestClose();
        }
        };
    MeshData sphereCPU = uvSphere(32, 64, 1.0f);
    MeshData cubeCPU = genCube();
    MeshData quadCPU = genQuad();
    MeshData gizmoCPU = genGizmo(0.5f);
    Mesh sphere;
    Mesh cube;
    Mesh quad;
    Mesh gizmo;
    sphere.upload(sphereCPU);
    cube.upload(cubeCPU);
    quad.upload(quadCPU);
    gizmo.upload(gizmoCPU);
    OrbitalCamera cam({ 0,0,0 }, 5.0f, 50.0f, SCR_WIDTH, SCR_HEIGHT);
    sceneViewport.create(800, 600, true);
    Shader shad("dependencies/shaders/pbrt_v.glsl", "dependencies/shaders/pbrt_f.glsl");
    Shader cubeMap("dependencies/shaders/cubeMap_v.glsl", "dependencies/shaders/cubeMap_f.glsl");
    Shader grid_shader("dependencies/shaders/grid_v.glsl", "dependencies/shaders/grid_f.glsl");
    Shader axes_shader("dependencies/shaders/axes_v.glsl", "dependencies/shaders/axes_f.glsl");
    Shader background_shader("dependencies/shaders/background_v.glsl", "dependencies/shaders/background_f.glsl");
    Shader irradiance_shader("dependencies/shaders/background_v.glsl", "dependencies/shaders/irradiance_convolution_f.glsl");
    Shader prefilterShader("dependencies/shaders/background_v.glsl", "dependencies/shaders/prefilter_f.glsl");
    Shader brdfShader("dependencies/shaders/brdf_v.glsl", "dependencies/shaders/brdf_f.glsl");
    Shader lightShader("dependencies/shaders/light_v.glsl", "dependencies/shaders/light_f.glsl");
    Grid grid(grid_shader, backgroundColor);
    Material gold("dependencies/textures/gold/albedo.png", "dependencies/textures/gold/metallic.png",
        "dependencies/textures/gold/normal.png","dependencies/textures/gold/roughness.png");
    Material iron("dependencies/textures/iron/albedo.png", "dependencies/textures/iron/metallic.png",
        "dependencies/textures/iron/normal.png","dependencies/textures/iron/roughness.png");
    Material plastic("dependencies/textures/plastic/albedo.png", "dependencies/textures/plastic/metallic.png",
        "dependencies/textures/plastic/normal.png","dependencies/textures/plastic/roughness.png");
    Material titanium("dependencies/textures/titanium/albedo.png", "dependencies/textures/titanium/metallic.png",
        "dependencies/textures/titanium/normal.png","dependencies/textures/titanium/roughness.png");
    std::vector<Material> mats;
    auto cosmos = std::make_unique<EnviromentMap>("dependencies/textures/hdr/nebula.hdr", &cube, &quad, &cubeMap, &irradiance_shader, &prefilterShader, &brdfShader);
    auto loft = std::make_unique<EnviromentMap>("dependencies/textures/hdr/loft.hdr", &cube, &quad, &cubeMap, &irradiance_shader, &prefilterShader, &brdfShader);
    auto restaurant = std::make_unique<EnviromentMap>("dependencies/textures/hdr/restaurant.hdr", &cube, &quad, &cubeMap, &irradiance_shader, &prefilterShader, &brdfShader);

    cosmos->create(512, 32, 128, 512);
    loft->create(512, 32, 128, 512);
    restaurant->create(512, 32, 128, 512);
    std::vector<EnviromentMap*> envs = { cosmos.get(), loft.get() , restaurant.get()};
    mats.push_back(iron);
    mats.push_back(gold);
    mats.push_back(plastic);
    mats.push_back(titanium);
    w.onKey = [&w](int key, int, int action, int) {
        if (key == GLFW_KEY_ESCAPE && action == GLFW_PRESS) w.requestClose();
        };

    w.onMouseButton = [&cam, scenePanel](int button, int action, int) {
        if (!scenePanel->isHovered()) return;
        if (button == GLFW_MOUSE_BUTTON_MIDDLE) {
            cam.set_mmb((action == GLFW_PRESS));
            cam.set_first(true);
        }
        };

    w.onMouseMove = [&cam, &w, scenePanel](double xpos, double ypos) {
        if (!scenePanel->isHovered()) { cam.set_lastX(xpos); cam.set_lastY(ypos); return; }
        if (cam.get_first()) {
            cam.set_lastX(xpos);
            cam.set_lastY(ypos);
            cam.set_first(false);
        }
        if (!cam.get_mmb_clicked()) {
            cam.set_lastX(xpos);
            cam.set_lastY(ypos);
            return;
        }
        double dx = xpos - cam.get_lastX();
        double dy = ypos - cam.get_lastY();
        cam.set_lastX(xpos);
        cam.set_lastY(ypos);
        bool shift = w.keyDown(GLFW_KEY_LEFT_SHIFT);
        if (shift) cam.pan(float(dx), float(dy));
        else       cam.orbit(float(dx), float(dy));
        };

    w.onScroll = [&cam, scenePanel](float, float yoff) {
        if (!scenePanel->isHovered()) return;
        cam.dolly(yoff);
        };
    shad.use();
    shad.setInt("irradianceMap", 0);
    shad.setInt("prefilterMap", 1);
    shad.setInt("brdfLUT", 2);
    shad.setInt("albedoMap", 3);
    shad.setInt("normalMap", 4);
    shad.setInt("metallicMap", 5);
    shad.setInt("roughnessMap", 6);
    shad.setInt("aoMap", 7);
	float t = 0;
    while (!w.shouldClose())
    {
        ui.beginFrame();
        ImVec2 avail = scenePanel->contentSize();
        int W = std::max(1, (int)avail.x);
        int H = std::max(1, (int)avail.y);
        sceneViewport.resize(W, H);
        sceneViewport.bind();
        glEnable(GL_DEPTH_TEST);
        glEnable(GL_TEXTURE_CUBE_MAP_SEAMLESS);
        glClearColor(backgroundColor.x, backgroundColor.y, backgroundColor.z, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        glViewport(0, 0, sceneViewport.width(), sceneViewport.height());
        cam.setViewport(sceneViewport.width(), sceneViewport.height());
        // DRAW SPHERES
        shad.use();
        mats[inspector->selected_mat].apply();
        glm::mat4 view = cam.view();
        shad.setMat4("view", view);
        shad.setVec3("camPos", cam.position());
        shad.setMat4("projection", cam.projection());
		envs[inspector->selected_env]->bindForPBR(0, 1, 2);
        glm::mat4 model = glm::translate(glm::mat4(1.0f), glm::vec3(0,2,0));
		shad.setMat4("model", model);
		shad.setMat3("normalMatrix", glm::transpose(glm::inverse(glm::mat3(model))));
		sphere.draw();
        glm::vec3 lightPosition;
        if (inspector->orbit_light)
			t +=w.tick();
		lightPosition = glm::vec3(
			lightCenter.x + lightRadius * std::cos(lightAngularSpeed * t),
			lightCenter.y + lightHeight,
			lightCenter.z + lightRadius * std::sin(lightAngularSpeed * t)
		);
        shad.setVec3("lightPosition", lightPosition);
        shad.setVec3("lightColor", inspector->getLightColor());
        model = glm::translate(model, lightPosition);
        model = glm::scale(model, glm::vec3(0.2, 0.2, 0.2));
        lightShader.use();
        lightShader.setMat4("model", model);
        lightShader.setMat4("view", cam.view());
        lightShader.setMat4("projection", cam.projection());
        lightShader.setVec3("lightColor", inspector->getLightColor());
        sphere.draw();
        background_shader.use();
        glActiveTexture(GL_TEXTURE0);
		glBindTexture(GL_TEXTURE_CUBE_MAP, envs[inspector->selected_env]->enviromentCubemap());
        background_shader.setMat4("view", view);
        background_shader.setMat4("projection", cam.projection());
        glDepthFunc(GL_LEQUAL);
        cube.draw();
        glDepthFunc(GL_LESS);
        // DRAW SPHERES
        glBindVertexArray(0);
        if (menu->getDrawGrid()) {
            glEnable(GL_POLYGON_OFFSET_FILL);
            glPolygonOffset(1, 1);
            glEnable(GL_BLEND);
            glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
            glDepthMask(GL_FALSE);
            grid.draw(cam.position(), glm::mat4(1.0f), cam.view(), cam.projection());
            glDepthMask(GL_TRUE);
        }
        if (menu->getDrawWorldGizmo()) {
            axes_shader.use();
            axes_shader.setMat4("model", glm::mat4(1.0f));
            axes_shader.setMat4("view", cam.view());
            axes_shader.setMat4("projection", cam.projection());
            gizmo.draw(GL_LINES);
        }
        sceneViewport.unbind();
        scenePanel->setSceneTexture(sceneViewport.colorTex());
        stats->smooth(w.tick());
        ui.drawPanels();
        ui.endFrame();
        w.swap();
        w.poll();
    }
    ui.shutdown();
    sceneViewport.destroy();
    return 0;
}
