#pragma once
#include <UI/Panel.h>
#include <UI/Label.h>
#include <UI/UiAssetsManager.h>
#include <Core/GameState.h>

class CoinsWidget : public Panel
{
public:
	CoinsWidget(const GameState& gameState, UiAssetsManager& assetsManager);
	bool Update(const Input& input) override;

private:
	const GameState& gameState;

	void Build(UiAssetsManager& assetsManager);
	Label* label = nullptr;
};