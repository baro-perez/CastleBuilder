#include "GameInfrastructure/IGame.h"
#include "Map/Map.h"
#include "Hud/Hud.h"

class CastleBuilderGame : public IGame
{
public:
	CastleBuilderGame(Renderer& renderer, Input& input, 
		std::string assetsDir, const MapConfig& cfg);
	void Update() override;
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