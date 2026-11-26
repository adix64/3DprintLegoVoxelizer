# Textured Mesh Voxelizer

An interactive **C++ / OpenGL** tool that converts textured 3D meshes into colored voxel models, with adjustable voxel size and layer-by-layer inspection.

![Textured source mesh converted into a colored voxel model and inspected layer by layer](media/voxelizer-demo.gif)

[Watch the 720p MP4](media/voxelizer-demo.mp4) · [Original project reel at 00:14](https://youtu.be/3E-BnPaOCNs?t=14)

## Features

- Load a textured OBJ mesh through Assimp.
- Sample texture colors for the voxelized surface.
- Adjust voxel size and inspect the result in an interactive 3D viewport.
- Toggle between the textured source and voxel model.
- Inspect individual layers or reveal the model cumulatively from the bottom up.
- Orbit, pan and zoom the camera using an ImGui interface and keyboard shortcuts.

## Implementation

The application integrates mesh loading, texture sampling, vertical layer organization, rendering and interactive controls. Its voxelization core uses the bundled MIT-licensed [`voxelizer.h`](Source/Component/voxelizer.h) by Karim Naaji. See that file for its copyright and license notice.

The technology stack is C++, OpenGL, GLSL, Dear ImGui, Assimp, GLFW, GLM, stb and FreeType. The code also retains the original engine/framework structure.

This prototype visualizes colored voxels and construction layers. Physical brick packing, structural validation and manufacturing are outside its current scope; legacy mesh export is inactive. This is an independent project, without LEGO Group affiliation.

## Build and run

The current Windows solution builds with **Visual Studio 2026 Community**, the **v145 C++ toolset**, and **Windows SDK 10.0.26100.0**.

1. Open `Visual Studio/LegoVOXELS.sln`.
2. Select **Release / x64** and build.
3. Start the project. The debugger working directory is configured to the repository root.

The executable is written to `x64/Release/LegoVoxels.exe`, with runtime DLLs copied beside it. When launching the executable directly, set its working directory to the repository root so it can find `Assets` and `Shaders`.

The included sample is selected in `Source/AnthropometrySystem/MeshVoxelizer.cpp`.

## Controls

| Control | Action |
| --- | --- |
| Alt + left drag | Orbit |
| Alt + right drag | Dolly |
| Alt + middle drag | Pan |
| Mouse wheel | Zoom |
| V | Toggle textured source and voxel result |
| B | Toggle cumulative layer build |
| Up / Down | Select layer |
| A | Toggle automatic orbit |
| U | Toggle interface |
| Escape | Exit |

The interface also exposes voxel size, layer selection and layer colors.

## Demo recording

The GIF and video show the actual application rendering the bundled sample on an NVIDIA RTX 3060. The sequence shows the source mesh, the voxel result, a cumulative layer build and a final orbit. Titles are added during video encoding.

For repeatable capture, create an empty frames directory and run this command from the repository root:

```powershell
.\x64\Release\LegoVoxels.exe --portfolio-demo --capture-dir C:\path\to\frames
```

The application writes 360 OpenGL framebuffer images as `frame-0000.ppm` through `frame-0359.ppm`, at 1280 by 720 pixels, for 12 seconds of playback at 30 fps. This mode records the renderer without capturing the desktop.

## Portfolio refresh

The refresh retargets the Windows build, restores the source/voxel toggle, fixes mesh index assembly and texture orientation, and guards voxel size, texture sampling and layer boundaries. It adds camera framing, presentation shortcuts and deterministic framebuffer capture. The upstream voxelization algorithm is preserved.
