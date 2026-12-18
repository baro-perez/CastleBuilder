#pragma once
#include "GameInfrastructure/Renderer.h"
#include "Map.h"
#include <Hud/Hud.h>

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
	inline void SetHighlighted(bool value) { highlighted = value; }
	inline const Building& GetBuilding() const { return building; }

private:
	const Building& building;
	const Camera& camera;
	const Map& map;
	TexturePtr texture;
	int postX = -1, posY = -1;
	int spriteW = 0, spriteH = 0;
	bool highlighted = false;
};