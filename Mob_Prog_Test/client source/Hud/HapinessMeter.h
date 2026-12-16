#pragma once
#include <UI/Panel.h>
#include <Core/GameState.h>

class HapinessMeter : public Panel
{
public:
	HapinessMeter(const GameState& gameState);

private:
	const GameState& gameState;
};