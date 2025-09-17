#pragma once
#include "Shader.h"
#include "Mesh.h"

class EnviromentMap
{
public:
	EnviromentMap(std::string hdrPath, Mesh* cubeMesh,Mesh* quadMesh,
		Shader* shEquirectToCube,
		Shader* shIrradiance,
		Shader* shPrefilterGGX,
		Shader* shBRDF);
	~EnviromentMap();
	bool create(int envSize = 512, int irrSize = 32, int prefSize = 128, int brdfSize = 512);
	void destroy();
	void bindForPBR(int unitIrr, int unitPref, int unitLUT) const;
	unsigned int enviromentCubemap() const { return envCubemap_; }
	unsigned int irradianceMap() const { return irradianceMap_; }
	unsigned int prefilterMap() const { return prefilterMap_; }
private:
	bool loadHDR_();
	void setupCaptureFBO_(int w, int h);
	void destroyCaptureFBO_();
	void equirectToCubemap_(int size);
	void makeIrradiance_(int size);
	void makePrefilter_(int size);
	void makeBRDFLUT_(int size);

	void buildCaptureViews_();
private:
	std::string hdrPath_;
	Mesh* cube_;
	Mesh* quadMesh_;
	Shader* shEqToCube_;
	Shader* shIrr_;
	Shader* shPref_;
	Shader* shBRDF_;
	unsigned int hdrTex_ = 0;
	unsigned int envCubemap_ = 0;
	unsigned int irradianceMap_ = 0;
	unsigned int prefilterMap_ = 0;
	unsigned int brdfLUT_ = 0;
	unsigned int captureFBO_ = 0, captureRBO_ = 0;
	glm::mat4 capProj_;
	glm::mat4 capView_[6];
};
