#include "Grid.h"
#include <algorithm>
#include <cmath>

Grid::Grid(const MapConfig& cfg)
{
	tileW = cfg.grid.tileWidth;
	tileH = cfg.grid.tileHeight;
	width = cfg.grid.gridWidth;
	height = cfg.grid.gridHeight;
	const float hTileW = tileW * 0.5f, hTileH = tileH * 0.5f;

	// Centre the diamond on the map.
	originX = (cfg.width - (height + width) * hTileW) * 0.5f +
		width * hTileW + cfg.grid.offsetX;
	originY = (cfg.height - (height + width) * hTileH) * 0.5f +
		cfg.grid.offsetY;
}

SDL_FPoint Grid::GridToWorld(float gx, float gy) const
{
	return { (gx - gy) * tileW * 0.5f + originX,
			 (gx + gy) * tileH * 0.5f + originY };
}

bool Grid::WorldToGrid(SDL_FPoint w, int& gx, int& gy) const
{
	// = gx - gy
	float u = (w.x - originX) / (tileW * 0.5f);
	// = gx + gy
	float v = (w.y - originY) / (tileH * 0.5f);
	gx = (int)std::floor((u + v) * 0.5f);
	gy = (int)std::floor((v - u) * 0.5f);
	return InBounds(gx, gy);
}

void Grid::Draw(Renderer& r, const Camera& camera,
	bool showLines, bool hasHover, int hx, int hy,
	SDL_Color fillColor, SDL_Color lineColor) const
{
	auto g2s = [&](float gx, float gy)
		{
			return camera.WorldToScreen(GridToWorld(gx, gy));
		};

	if (showLines)
	{
		for (int i = 0; i <= height; ++i)
		{
			r.DrawLine(g2s((float)i, 0), g2s((float)i, (float)width), lineColor);
		}

		for (int j = 0; j <= width; ++j)
		{
			r.DrawLine(g2s(0, (float)j), g2s((float)height, (float)j), lineColor);
		}
	}

	if (hasHover)
	{
		SDL_FPoint quad[4] = { 
			g2s((float)hx, (float)hy),             // top
			g2s((float)hx + 1, (float)hy),         // right
			g2s((float)hx + 1, (float)hy + 1),     // bottom
			g2s((float)hx, (float)hy + 1) };       // left
		r.FillQuad(quad, fillColor);
	}
}