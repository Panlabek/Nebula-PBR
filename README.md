# 🌌 Nebula PBR

**Nebula PBR** is an interactive preview engine built in **C++ / OpenGL**, showcasing a modern **Physically Based Rendering (PBR)** pipeline with **Cook–Torrance BRDF** and **environment-based image-based lighting (IBL)**.  
It is designed as a compact, hands-on renderer to explore PBR workflows, HDR environment lighting, and shader programming.

---

## ✨ Features

- **Physically Based Rendering**
  - Cook–Torrance BRDF implementation for realistic light–material interaction.
  - Supports multiple PBR textures: albedo, normal, metallic, roughness, AO (optional).

- **Image-Based Lighting (IBL)**
  - Irradiance convolution for diffuse lighting.
  - Prefiltered environment maps for glossy reflections.
  - BRDF integration LUT for energy-conserving specular.

- **Materials**
  - Gold, Iron, Plastic, Titanium — switchable at runtime via UI.

- **Environment Maps**
  - Multiple HDR cubemaps (Cosmos, Loft, Restaurant) for immersive lighting.
  - Runtime environment switching.

- **Rendering Utilities**
  - Orbital camera for intuitive scene navigation.
  - Procedural mesh generation: UV-sphere, cube, quad, world gizmo.
  - Dynamic orbiting light source with customizable HDR RGB.
  - Grid and world-axis overlays.

- **UI & Framework**
  - Built with **GLFW** + **Dear ImGui**.
  - Panels for material/environment selection, statistics, and debug controls.

---

## 📸 Preview

<p align="center">
  <img src="photos/preview2.png" width="600"><br>
  <em>Iron material with Cosmos HDR environment</em>
</p>

<p align="center">
  <img src="photos/preview3.png" width="600"><br>
  <em>Titanium material with Restaurant HDR environment</em>
</p>