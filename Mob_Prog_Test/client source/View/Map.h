#pragma once
#include "GameInfrastructure/Camera.h"
#include "GameInfrastructure/Renderer.h"
#include <Config/MapConfig.h>
#include "Grid.h"

class Map
{
public:
	Map(
		Renderer& renderer, 
		const Camera& camera,
		const MapConfig& cfg,
		const std::string& assetsDir);
	void Draw(Renderer& renderer);

	inline const MapConfig& GetConfig() const { return mapConfig; }
	inline const Grid& GetGrid() const { return grid; }

private:
	MapConfig mapConfig;
	TexturePtr texture;
	const Camera& camera;
	Grid grid;
};
