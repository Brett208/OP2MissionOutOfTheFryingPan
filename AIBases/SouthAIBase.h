#pragma once
#include "Outpost2DLL/Outpost2DLL.h"
#include "../FightGroups/OffensiveFightGroup.h"
#include <vector>

void BuildSouthAIBase(PlayerNum aiPlayerNum, LOCATION commandCenterLoc, LOCATION structureFactoryLoc, OffensiveFightGroup& offensiveFightGroup);
void CreateMiddleGuardPostClusters(const LOCATION& center, std::vector<Unit>& southBuildings);
