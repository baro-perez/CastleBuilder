#include "GameInfrastructure/IGame.h"
#include "Map.h"

class CastleBuilderGame : public IGame
{
public:
	CastleBuilderGame(Renderer* renderer, Input* input);
	void Update() override;
	void Render() override;

private:
	Renderer* renderer;
	Input* input;
	std::string assetsDir;

	std::unique_ptr<Map> map;
};