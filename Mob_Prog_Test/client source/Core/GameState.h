#pragma once

class GameState
{
public:
	inline int GetCoins() { return coins; }
	inline int GetHapiness() { return hapiness; }

private:
	int coins = 100;
	int hapiness = 75;
};