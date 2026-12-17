#pragma once
#include <UI/Panel.h>
#include <UI/UiAssetsManager.h>
#include <Core/GameState.h>
#include <UI/ProgressBar.h>

class ExpMeter : public Panel
{
public:
	ExpMeter(const GameState& gameState, UiAssetsManager& assetsManager);
	bool Update(const Input& input) override;

private:
	const GameState& gameState;

	void Build(UiAssetsManager& assetsManager);

	ProgressBar* progressBar = nullptr;
};