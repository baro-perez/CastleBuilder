#pragma once
#include "IGameController.h"
#include <functional>
#include <stdexcept>
#include <Core/GameState.h>
#include <GameInfrastructure/Renderer.h>
#include <GameInfrastructure/Input.h>
#include <GameInfrastructure/Camera.h>
#include <View/Grid.h>
#include <Config/MapConfig.h>

class GhostController : public IGameController
{
public:
	enum GhostState { None, NoHover, HoverValid, HoverInvalid };

	inline GhostController(
		const Input& input,
		const Camera& camera,
		const Grid& grid,
		const MapConfig& mapConfig) :
		input(input),
		gameState(gameState),
		camera(camera),
		grid(grid),
		mapConfig(mapConfig)
	{}

	virtual void DrawImpl(Renderer& renderer) override;

	Uint8 ghostAlpha = 192;

	inline void StartGhost(
		TexturePtr&& sprite,
		std::function<void(int, int)> onCommit = nullptr,
		std::function<bool(int, int)> validate = nullptr)
	{
		ghostState = NoHover;
		ghostSprite = std::move(sprite);
		validateGhost = validate;
		onCommitGhost = onCommit;

		if (SDL_QueryTexture(this->ghostSprite.get(), nullptr, nullptr, &ghostW, &ghostH) != 0)
		{
			throw std::runtime_error(SDL_GetError());
		}
	}

protected:
	virtual void UpdateImpl(float dTime, bool inputBlockedByUI) override;

private:
	GameState& gameState;
	const Input& input;

	int gridHoverX = -1;
	int gridHoverY = -1;

	const Camera& camera;
	const Grid& grid;
	const MapConfig& mapConfig;

	GhostState ghostState = GhostState::None;
	TexturePtr ghostSprite = 0;

	// Sprite size
	int ghostW = 0, ghostH = 0;

	// callbacks
	std::function<bool(int, int)> validateGhost = 0;
	std::function<void(int, int)> onCommitGhost = 0;
};