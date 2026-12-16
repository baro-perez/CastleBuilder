#pragma once
#include <UI/Panel.h>
#include <Core/GameState.h>

class ExpMeter : public Panel
{
public:
	ExpMeter(const GameState& gameState);

private:
	const GameState& gameState;
};