#include "IBL.h"
#include "Shader.h"
#include "Mesh.h"
#include "../stb_image.h"
#include <glm/gtc/matrix_transform.hpp>
#include <cmath>
#include <iostream>

EnviromentMap::EnviromentMap(std::string hdrPath, Mesh* cubeMesh,Mesh* quadMesh,
    Shader* shEquirectToCube,
    Shader* shIrradiance,
    Shader* shPrefilterGGX,
    Shader* shBRDF)
    : hdrPath_(std::move(hdrPath)), cube_(cubeMesh),
    shEqToCube_(shEquirectToCube), shIrr_(shIrradiance),
    shPref_(shPrefilterGGX), shBRDF_(shBRDF),quadMesh_(quadMesh)
{
    capProj_ = glm::perspective(glm::radians(90.0f), 1.f, 0.1f, 10.0f);
    buildCaptureViews_();
}

EnviromentMap::~EnviromentMap() { destroy(); }

bool EnviromentMap::create(int envSize, int irrSize, int prefSize, int brdfSize)
{
    if (!loadHDR_()) return false;

    // Env cubemap
    if (envCubemap_) glDeleteTextures(1, &envCubemap_);
    glGenTextures(1, &envCubemap_);
    glBindTexture(GL_TEXTURE_CUBE_MAP, envCubemap_);
    for (int i = 0; i < 6; ++i)
        glTexImage2D(GL_TEXTURE_CUBE_MAP_POSITIVE_X + i, 0, GL_RGB16F,
            envSize, envSize, 0, GL_RGB, GL_FLOAT, nullptr);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_R, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    setupCaptureFBO_(envSize, envSize);
    equirectToCubemap_(envSize);

    // Irradiance
    if (irradianceMap_) glDeleteTextures(1, &irradianceMap_);
    glGenTextures(1, &irradianceMap_);
    glBindTexture(GL_TEXTURE_CUBE_MAP, irradianceMap_);
    for (int i = 0; i < 6; ++i)
        glTexImage2D(GL_TEXTURE_CUBE_MAP_POSITIVE_X + i, 0, GL_RGB16F,
            irrSize, irrSize, 0, GL_RGB, GL_FLOAT, nullptr);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_R, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    setupCaptureFBO_(irrSize, irrSize);
    makeIrradiance_(irrSize);

    // Prefilter (z mipami)
    if (prefilterMap_) glDeleteTextures(1, &prefilterMap_);
    glGenTextures(1, &prefilterMap_);
    glBindTexture(GL_TEXTURE_CUBE_MAP, prefilterMap_);
    for (int i = 0; i < 6; ++i)
        glTexImage2D(GL_TEXTURE_CUBE_MAP_POSITIVE_X + i, 0, GL_RGB16F,
            prefSize, prefSize, 0, GL_RGB, GL_FLOAT, nullptr);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_R, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glGenerateMipmap(GL_TEXTURE_CUBE_MAP); // alokacja mipchainu

    makePrefilter_(prefSize);

    // BRDF LUT (2D)
    if (brdfLUT_) glDeleteTextures(1, &brdfLUT_);
    glGenTextures(1, &brdfLUT_);
    glBindTexture(GL_TEXTURE_2D, brdfLUT_);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RG16F, brdfSize, brdfSize, 0, GL_RG, GL_FLOAT, nullptr);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    setupCaptureFBO_(brdfSize, brdfSize);
    makeBRDFLUT_(brdfSize);

    destroyCaptureFBO_();
    glBindTexture(GL_TEXTURE_2D, 0);
    glBindTexture(GL_TEXTURE_CUBE_MAP, 0);
    return true;
}

void EnviromentMap::destroy()
{
    if (hdrTex_)        glDeleteTextures(1, &hdrTex_), hdrTex_ = 0;
    if (envCubemap_)    glDeleteTextures(1, &envCubemap_), envCubemap_ = 0;
    if (irradianceMap_) glDeleteTextures(1, &irradianceMap_), irradianceMap_ = 0;
    if (prefilterMap_)  glDeleteTextures(1, &prefilterMap_), prefilterMap_ = 0;
    if (brdfLUT_)       glDeleteTextures(1, &brdfLUT_), brdfLUT_ = 0;
    destroyCaptureFBO_();
}

void EnviromentMap::bindForPBR(int unitIrr, int unitPref, int unitLUT) const
{
    glActiveTexture(GL_TEXTURE0 + unitIrr);
    glBindTexture(GL_TEXTURE_CUBE_MAP, irradianceMap_);
    glActiveTexture(GL_TEXTURE0 + unitPref);
    glBindTexture(GL_TEXTURE_CUBE_MAP, prefilterMap_);
    glActiveTexture(GL_TEXTURE0 + unitLUT);
    glBindTexture(GL_TEXTURE_2D, brdfLUT_);
}

// priv
bool EnviromentMap::loadHDR_()
{
    stbi_set_flip_vertically_on_load(true);
    int w, h, n;
    float* data = stbi_loadf(hdrPath_.c_str(), &w, &h, &n, 0);
    if (!data) { std::cerr << "Failed to load HDR: " << hdrPath_ << "\n"; return false; }

    if (hdrTex_) glDeleteTextures(1, &hdrTex_);
    glGenTextures(1, &hdrTex_);
    glBindTexture(GL_TEXTURE_2D, hdrTex_);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB16F, w, h, 0, GL_RGB, GL_FLOAT, data);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    stbi_image_free(data);
    return true;
}

void EnviromentMap::setupCaptureFBO_(int w, int h)
{
    if (!captureFBO_) glGenFramebuffers(1, &captureFBO_);
    if (!captureRBO_) glGenRenderbuffers(1, &captureRBO_);
    glBindFramebuffer(GL_FRAMEBUFFER, captureFBO_);
    glBindRenderbuffer(GL_RENDERBUFFER, captureRBO_);
    glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH_COMPONENT24, w, h);
    glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_RENDERBUFFER, captureRBO_);
    glViewport(0, 0, w, h);
}

void EnviromentMap::destroyCaptureFBO_()
{
    if (captureRBO_) glDeleteRenderbuffers(1, &captureRBO_), captureRBO_ = 0;
    if (captureFBO_) glDeleteFramebuffers(1, &captureFBO_), captureFBO_ = 0;
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
}

void EnviromentMap::buildCaptureViews_()
{
    capView_[0] = glm::lookAt(glm::vec3(0, 0, 0), glm::vec3(1, 0, 0), glm::vec3(0, -1, 0));
    capView_[1] = glm::lookAt(glm::vec3(0, 0, 0), glm::vec3(-1, 0, 0), glm::vec3(0, -1, 0));
    capView_[2] = glm::lookAt(glm::vec3(0, 0, 0), glm::vec3(0, 1, 0), glm::vec3(0, 0, 1));
    capView_[3] = glm::lookAt(glm::vec3(0, 0, 0), glm::vec3(0, -1, 0), glm::vec3(0, 0, -1));
    capView_[4] = glm::lookAt(glm::vec3(0, 0, 0), glm::vec3(0, 0, 1), glm::vec3(0, -1, 0));
    capView_[5] = glm::lookAt(glm::vec3(0, 0, 0), glm::vec3(0, 0, -1), glm::vec3(0, -1, 0));
}

void EnviromentMap::equirectToCubemap_(int size)
{
    glBindFramebuffer(GL_FRAMEBUFFER, captureFBO_);
    shEqToCube_->use();
    shEqToCube_->setInt("equirectangularMap", 0);
    shEqToCube_->setMat4("projection", capProj_);

    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, hdrTex_);

    for (int i = 0; i < 6; ++i) {
        shEqToCube_->setMat4("view", capView_[i]);
        glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0,
            GL_TEXTURE_CUBE_MAP_POSITIVE_X + i, envCubemap_, 0);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        cube_->draw();
    }
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
}

void EnviromentMap::makeIrradiance_(int size)
{
    glBindFramebuffer(GL_FRAMEBUFFER, captureFBO_);
    glBindRenderbuffer(GL_RENDERBUFFER, captureRBO_);
    glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH_COMPONENT24, size, size);
    glViewport(0, 0, size, size);

    shIrr_->use();
    shIrr_->setInt("environmentMap", 0);
    shIrr_->setMat4("projection", capProj_);
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_CUBE_MAP, envCubemap_);

    for (int i = 0; i < 6; ++i) {
        shIrr_->setMat4("view", capView_[i]);
        glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0,
            GL_TEXTURE_CUBE_MAP_POSITIVE_X + i, irradianceMap_, 0);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        cube_->draw();
    }
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
}

void EnviromentMap::makePrefilter_(int baseSize)
{
    glBindFramebuffer(GL_FRAMEBUFFER, captureFBO_);
    const int maxMip = int(std::floor(std::log2(float(baseSize)))) + 1;

    shPref_->use();
    shPref_->setInt("environmentMap", 0);
    shPref_->setMat4("projection", capProj_);
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_CUBE_MAP, envCubemap_);

    for (int mip = 0; mip < maxMip; ++mip) {
        int mipW = int(baseSize * std::pow(0.5, mip));
        int mipH = mipW;

        glBindRenderbuffer(GL_RENDERBUFFER, captureRBO_);
#include <glad/glad.h>
        glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH_COMPONENT24, mipW, mipH);
        glViewport(0, 0, mipW, mipH);

        float roughness = (maxMip > 1) ? float(mip) / float(maxMip - 1) : 0.0f;
        shPref_->setFloat("roughness", roughness);

        for (int i = 0; i < 6; ++i) {
            shPref_->setMat4("view", capView_[i]);
            glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0,
                GL_TEXTURE_CUBE_MAP_POSITIVE_X + i, prefilterMap_, mip);
            glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
            cube_->draw();
        }
    }
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
}

void EnviromentMap::makeBRDFLUT_(int size)
{
    glBindFramebuffer(GL_FRAMEBUFFER, captureFBO_);
    glBindRenderbuffer(GL_RENDERBUFFER, captureRBO_);
    glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH_COMPONENT24, size, size);
    glViewport(0, 0, size, size);

    shBRDF_->use();
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, brdfLUT_, 0);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    quadMesh_->draw();

    glBindFramebuffer(GL_FRAMEBUFFER, 0);
}

