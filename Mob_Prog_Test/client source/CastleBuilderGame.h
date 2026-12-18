#include "GameInfrastructure/IGame.h"
#include <GameInfrastructure/Camera.h>
#include <View/Map.h>
#include <Config/Catalog.h>
#include <Config/MapConfig.h>
#include <Hud/Hud.h>
#include <Core/GameState.h>
#include <View/IGameController.h>
#include <ControllerModeSwitch.h>
#include <PersistenceManager.h>
#include <ActionList.h>

class CastleBuilderGame : public IGame
{
public:
	CastleBuilderGame(Renderer& renderer, Input& input, 
		std::string assetsDir,
		MapConfig&& mapConfig);
	void Update(float dTime) override;
	void Render() override;
	inline Camera& GetCamera() { return camera; }

private:
	MapConfig mapConfig;
	Renderer& renderer;
	Input& input;
	std::string assetsDir;

	std::unique_ptr<Map> map;
	std::unique_ptr<Hud> hud;
	GhostController* ghostControllerPtr;
	ControllerModeSwitch modeSwitch;

	Catalog catalog;
	UserProfile userProfile;
	GameState gameState;
	Camera camera;
	PersistenceManager persistenceManager;

	std::vector<std::unique_ptr<IGameController>> controllers;

	ActionList lateUpdate;

	void OpenShop();
};