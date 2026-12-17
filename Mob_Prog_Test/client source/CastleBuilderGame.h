#include "GameInfrastructure/IGame.h"
#include "View/Map.h"
#include "Config/MapConfig.h"
#include "Hud/Hud.h"
#include <Core/GameState.h>

class CastleBuilderGame : public IGame
{
public:
	CastleBuilderGame(Renderer& renderer, Input& input, 
		std::string assetsDir, const MapConfig& mapConfig);
	void Update(float dTime) override;
	void Render() override;

private:
	Renderer& renderer;
	Input& input;
	std::string assetsDir;

	std::unique_ptr<Map> map;
	std::unique_ptr<Hud> hud;

	UserProfile userProfile;
	GameState gameState;
};