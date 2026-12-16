#pragma once
#include <SDL.h>
#include "Config/MapConfig.h"
#include "../GameInfrastructure/Camera.h"
#include "../GameInfrastructure/Renderer.h"

// Diamond (2:1) isometric grid laid over the map, centred on it.
// Tile (gx, gy) is identified by its TOP corner; grid x runs down-right,
// grid y runs down-left.
class Grid
{
public:
	Grid(const MapConfig& cfg);

	int GetHeight() const { return height; }
	int GetWidth() const { return width; }

	inline bool InBounds(int gx, int gy) const
	{
		return gx >= 0 && gy >= 0 && gx < height && gy < width;
	}

	// World position of grid corner (gx, gy). Tile (gx, gy)'s top vertex is corner (gx, gy).
	SDL_FPoint GridToWorld(float gx, float gy) const;

	// Tile under a world point. Returns false if it is outside the grid.
	bool WorldToGrid(SDL_FPoint world, int& gx, int& gy) const;

	void Draw(Renderer& r, const Camera& cam, bool showLines,
		bool hasHover, int hoverX, int hoverY,
		SDL_Color fillColor, SDL_Color lineColor)
		const;

private:
	// size in grid space
	int width, height;

	// size of each tile
	float tileW, tileH;

	// world position of the top vertex of tile (0,0)
	float originX, originY;
};