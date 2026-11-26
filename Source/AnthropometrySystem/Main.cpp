#include <ctime>
#include <iostream>

using namespace std;

#include <Core/Engine.h>

#include "MeshVoxelizer.h"

int main(int argc, char **argv)
{
	srand((unsigned int)time(NULL));
	bool portfolioDemo = false;
	std::string captureDirectory;
	for (int i = 1; i < argc; ++i) {
		if (std::string(argv[i]) == "--portfolio-demo") portfolioDemo = true;
		if (std::string(argv[i]) == "--capture-dir" && i + 1 < argc) captureDirectory = argv[++i];
	}
	if (portfolioDemo && captureDirectory.empty()) {
		std::cerr << "--portfolio-demo requires --capture-dir <existing-directory>" << std::endl;
		return 2;
	}

	// Create a window property structure
	WindowProperties wp;
	wp.resolution = glm::ivec2(1280, 720);
	wp.name = "Mesh Voxelizer | Alex Dinu";
	wp.visible = !portfolioDemo;
	wp.vSync = !portfolioDemo;

	// Init the Engine and create a new window with the defined properties
	WindowObject* window = Engine::Init(wp);

	// Create a new 3D world and start running it
	MeshVoxelizer *world = new MeshVoxelizer();
	if (portfolioDemo) world->ConfigurePortfolioDemo(captureDirectory);
	world->Init();
	world->Run();

	// Signals to the Engine to release the OpenGL context
	Engine::Exit();

	return 0;
}