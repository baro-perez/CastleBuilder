#pragma once
#include <UI/Panel.h>
#include <UI/ProgressBar.h>
#include <UI/UIAssetsManager.h>
#include <Core/GameState.h>

class HapinessMeter : public Panel
{
public:
	HapinessMeter(const GameState& gameState, UiAssetsManager& assetsManager);
	bool Update(const Input& input) override;

private:
	const GameState& gameState;

	ProgressBar* progressBar = nullptr;

	void Build(UiAssetsManager& assetsManager);

};