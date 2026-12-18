#pragma once
#include "GameInfrastructure/Renderer.h"
#include "Map.h"

class Building;

class BuildingView
{
public:
	BuildingView(
		const Building& building,
		int postX,
		int posY,
		const Map& map,
		Renderer& renderer,
		const Camera& camera,
		const std::string& assetsDir);

	void Draw(Renderer& renderer);

private:
	const Building& building;
	const Camera& camera;
	const Map& map;
	int postX, posY;
	int spriteW, spriteH;
	TexturePtr texture;
};