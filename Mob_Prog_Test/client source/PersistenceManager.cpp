#include "PersistenceManager.h"
#include <Config/BuildingDef.h>
#include <filesystem>
#include <functional>
#include <memory>
#include <pugixml.hpp>
#include <string>
#include <Utils.h>

PersistenceManager::PersistenceManager(
		GameState& gameState,
		const Catalog& catalog,
		std::string savePath) :
	gameState(gameState),
	catalog(catalog),
	savePath(savePath),
	placeSubscriptionId(gameState.OnPlacedBuilding.Subscribe(
		std::bind(&PersistenceManager::OnPlaceBuilding, this,
			std::placeholders::_1,
			std::placeholders::_2,
			std::placeholders::_3)
	)),
	deleteSubscriptionId(gameState.OnDeletingBuilding.Subscribe(
		std::bind(&PersistenceManager::OnDeleteBuilding, this,
			std::placeholders::_1,
			std::placeholders::_2,
			std::placeholders::_3)
	))
{}

bool PersistenceManager::Save()
{
	// Write to a temp file and swap it in, so a crash mid-write can't corrupt the save.
	const std::string tempPath = savePath + ".tmp";
	if (!doc.save_file(tempPath.c_str(), "\t", pugi::format_default, pugi::encoding_utf8))
	{
		std::printf("Could not write save file '%s'.\n", tempPath.c_str());
		return false;
	}

	std::error_code error;
	std::filesystem::rename(tempPath, savePath, error);   // replaces an existing file
	if (error)
	{
		std::printf("Could not replace save file '%s': %s\n",
			savePath.c_str(), error.message().c_str());
		return false;
	}
	return true;
}

void PersistenceManager::ReloadFromFile()
{
	// Silence to prevent saving while loading
	silenced = true;

	doc.reset();
	const pugi::xml_parse_result result = doc.load_file(savePath.c_str());
	if (!result)
	{
		// A missing file is normal on the first run; a corrupt one is kept as a backup.
		if (result.status != pugi::status_file_not_found)
		{
			std::printf("Save file '%s' is unreadable (%s); starting empty.\n",
				savePath.c_str(), result.description());
			std::error_code error;
			std::filesystem::copy_file(savePath, savePath + ".bak",
				std::filesystem::copy_options::overwrite_existing, error);
		}
		doc.reset();
	}

	pugi::xml_node root = GetRoot();
	bool dirty = false;

	const auto& buildingsRoot = root.child("buildings");
	const auto& playerState = root.child("playerState");
	gameState.GetUserProfile().SetState(
		playerState.attribute("coins").as_int(),
		playerState.attribute("happiness").as_int(),
		playerState.attribute("exp").as_int(),
		playerState.attribute("level").as_int());

	for (const auto& node : buildingsRoot)
	{
		bool ok = false;
		std::string id = std::string(node.name());
		if (!node.attribute("x").empty() && !node.attribute("y").empty())
		{
			int posX = node.attribute("x").as_int();
			int posY = node.attribute("y").as_int();

			if (const auto& def = catalog.FindDef(id))
			{
				try
				{
					ok = gameState.CreateBuilding(posX, posY, def, true) != nullptr;
				}
				catch (const std::exception& ex)
				{
					std::fprintf(stderr, "Failure to place read building: '%s'.\n", ex.what());
					ok = false;
				}
			}
		}

		if (!ok)
		{
			// Unknown item, bad position or overlap (e.g. the config changed): drop it.
			std::fprintf(stderr, "Skipping invalid saved building '%s'.\n", id.c_str());
			root.remove_child(node);
			dirty = true;
		}
	}

	silenced = false;
}

void PersistenceManager::OnPlaceBuilding(int posX, int posY, const Building & building)
{
	if (silenced)
	{
		return;
	}

	pugi::xml_node root = GetRoot();
	SetPlayerProfile(root);

	auto buildingsRoot = Utils::EnsureChild(root, "buildings");
	if (pugi::xml_node stale = FindBuilding(buildingsRoot, posX, posY))
	{
		// shouldn't happen, but stops duplicates
		buildingsRoot.remove_child(stale); 
	}

	pugi::xml_node node = buildingsRoot.append_child(building.GetConfig().id.c_str());
	node.append_attribute("x") = posX;
	node.append_attribute("y") = posY;

	Save();
}

void PersistenceManager::SetPlayerProfile(pugi::xml_node& root)
{
	auto playerState = Utils::EnsureChild(root, "playerState");
	const auto profile = gameState.GetUserProfile();

	Utils::EnsureAttribute(playerState, "coins") = profile.GetCoins();
	Utils::EnsureAttribute(playerState, "happiness") = profile.GetHappiness();
	Utils::EnsureAttribute(playerState, "exp") = profile.GetExp();
	Utils::EnsureAttribute(playerState, "level") = profile.GetLevel();
}

void PersistenceManager::OnDeleteBuilding(int posX, int posY, const Building& building)
{
	if (silenced)
	{
		return;
	}

	pugi::xml_node root = GetRoot();
	SetPlayerProfile(root);
	auto buildingsRoot = Utils::EnsureChild(root, "buildings");
	if (pugi::xml_node node = FindBuilding(buildingsRoot, posX, posY))
	{
		buildingsRoot.remove_child(node);
	}
	Save();
}

pugi::xml_node PersistenceManager::GetRoot()
{
	pugi::xml_node root = doc.child("UserProfile");
	if (!root)
	{
		root = doc.append_child("UserProfile");
		root.append_attribute("version") = 1;
	}
	return root;
}

pugi::xml_node PersistenceManager::FindBuilding(pugi::xml_node buildingsRoot, int posX, int posY)
{
	for (pugi::xml_node node : buildingsRoot)
	{
		if (node.attribute("x").as_int(-1) == posX && node.attribute("y").as_int(-1) == posY)
		{
			return node;
		}
	}
	return pugi::xml_node();
}