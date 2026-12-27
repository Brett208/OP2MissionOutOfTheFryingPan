#pragma once

#include "Outpost2DLL/Outpost2DLL.h"
#include "../FightGroups/OffensiveFightGroup.h"
#include <vector>

void SetupDefensiveFightGroups(PlayerNum aiPlayerNum, const std::vector<Unit> vehicleFactories, 
	MAP_RECT perimeterRect, MAP_RECT interiorRect);

void SetupOffensiveFightGroups(PlayerNum aiPlayerNum, const std::vector<Unit> vehicleFactories,
	MAP_RECT perimeterRect, OffensiveFightGroup& offensiveFightGroup);
