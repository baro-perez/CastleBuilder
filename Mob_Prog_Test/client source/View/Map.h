#pragma once
#include "GameInfrastructure/Camera.h"
#include "GameInfrastructure/Renderer.h"
#include "GameInfrastructure/Input.h"
#include <Config/MapConfig.h>
#include "Grid.h"

class Map
{
public:
	Map(Renderer& renderer, const MapConfig& cfg, const std::string& assetsDir);

	void Update(float dTime, const Input& input, SDL_Point viewSize, bool inputBlocked);
	void Draw(Renderer& renderer);

	inline Camera& GetCamera() { return camera; }
	inline const MapConfig& Config() const { return cfg; }

private:
	MapConfig cfg;
	TexturePtr texture;
	Camera camera;
	Grid grid;

	bool showGridLines;
	bool hasGridHover;
	int gridHoverX;
	int gridHoverY;
};
