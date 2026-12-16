#pragma once
#include <UI/Panel.h>
#include <Core/GameState.h>

class CoinsWidget : public Panel
{
public:
	CoinsWidget(const GameState& gameState);

private:
	const GameState& gameState;
};