#include "BuildingView.h"
#include <Core/Building.h>

BuildingView::BuildingView(
	const Building& building, int postX, int posY,
	const Map& map, Renderer& renderer,
	const Camera& camera,
	const std::string& assetsDir) :
	building(building), postX(postX), posY(posY), map(map), camera(camera)
{
	const auto& buildingConfig = building.GetConfig();
	const auto& mapConfig = map.GetConfig();
	texture = renderer.LoadTextureOrPlaceholder(
		assetsDir + "img/" + buildingConfig.image,
		(int)mapConfig.grid.tileWidth,
		(int)mapConfig.grid.tileHeight);

	if (SDL_QueryTexture(texture.get(), nullptr, nullptr, &spriteW, &spriteH) != 0)
	{
		throw std::runtime_error(SDL_GetError());
	}
}

void BuildingView::Draw(Renderer& renderer)
{
	SDL_FPoint tl = camera.GetDisplacement();
	auto z = camera.GetZoomFactor();
	auto worldPos = map.GetGrid().GridToWorld(postX, posY);

	auto modColor = map.GetConfig().grid.selectedBuildingColor;
	float highlightStrength = highlighted ? modColor.a / 255.0f : 0.0f;
	modColor.a = 0xFF;

	renderer.DrawTexture(texture.get(),
		SDL_FRect{
			tl.x + (worldPos.x - spriteW * .5f) * z,
			tl.y + (worldPos.y - spriteH * .5f) * z,
			(float)spriteW* z,
			(float)spriteH* z },
			modColor, highlightStrength);
}
