#include "WeakAIBase.h"
#include "../FightGroups/DefensiveFightGroup.h"
#include "../FightGroups/OffensiveFightGroup.h"
#include "../AIHelper.h"
#include "../AIPlayer.h"
#include "HFL/Source/HFL.h"
#include "OP2Helper/OP2Helper.h"
#include "Outpost2DLL/Outpost2DLL.h"
#include <memory>
#include <vector>
#include "AIBaseShared.h"
#include "../FightGroups/BaseOffensiveFightGroupManager.h"


std::size_t GetDefensiveTankCount();
std::vector<Unit> defensiveVehicleFactories;
std::vector<Unit> weakAiBuildings;
MAP_RECT offensiveTankStagingArea(80 + X_, 135 + Y_, 89 + X_, 145 + Y_);
std::unique_ptr<BaseOffensiveFightGroupManager> offensiveFightGroups;

void UpdateWeakAIBase()
{
	offensiveFightGroups->Update();
}

void AllowWeakAIBaseAttack()
{
	offensiveFightGroups->EnableAttack();
}

void BuildAIBase(PlayerNum aiPlayerNum, LOCATION initBaseLoc)
{
	LOCATION currentLoc = initBaseLoc;
	Unit unit;

	CreateAIBuilding(unit, mapCommandCenter, initBaseLoc, aiPlayerNum, weakAiBuildings);

	currentLoc.x = initBaseLoc.x + 5;
	Unit structureFactory;
	CreateAIBuilding(structureFactory, map_id::mapStructureFactory, currentLoc, aiPlayerNum, weakAiBuildings);

	currentLoc.x = initBaseLoc.x + 2;
	currentLoc.y = initBaseLoc.y - 4;
	CreateAIBuilding(unit, mapResidence, currentLoc, aiPlayerNum, weakAiBuildings);

	currentLoc.x = initBaseLoc.x - 2;
	CreateAIBuilding(unit, mapAgridome, currentLoc, aiPlayerNum, weakAiBuildings);

	currentLoc.x = initBaseLoc.x - 6;
	CreateAIBuilding(unit, mapDIRT, currentLoc, aiPlayerNum, weakAiBuildings);

	currentLoc.x = initBaseLoc.x + 5;
	CreateAIBuilding(unit, mapMedicalCenter, currentLoc, aiPlayerNum, weakAiBuildings);

	currentLoc.x = initBaseLoc.x - 5;
	currentLoc.y = initBaseLoc.y;
	Unit commonSmelter;
	CreateAIBuilding(commonSmelter, mapCommonOreSmelter, currentLoc, aiPlayerNum, weakAiBuildings);

	Unit commonSmelter3;
	currentLoc.x = initBaseLoc.x - 15;
	CreateAIBuilding(commonSmelter3, mapCommonOreSmelter, currentLoc, aiPlayerNum, weakAiBuildings);

	currentLoc.x = initBaseLoc.x - 10;
	Unit commonSmelter2;
	CreateAIBuilding(commonSmelter2, mapCommonOreSmelter, currentLoc, aiPlayerNum, weakAiBuildings);

	currentLoc.y = initBaseLoc.y + 4;
	Unit commonMine;
	TethysGame::CreateBeacon(map_id::mapMiningBeacon, currentLoc.x, currentLoc.y, BeaconTypes::OreTypeCommon, Yield::Bar2, Variant::Variant3);
	CreateAIBuilding(commonMine, mapCommonOreMine, currentLoc, aiPlayerNum, weakAiBuildings);

	currentLoc.x = initBaseLoc.x;
	currentLoc.y = initBaseLoc.y + 5;
	Unit defenseVehicleFactory;
	CreateAIBuilding(defenseVehicleFactory, map_id::mapVehicleFactory, currentLoc, aiPlayerNum, weakAiBuildings);
	defensiveVehicleFactories.push_back(defenseVehicleFactory);

	offensiveFightGroups = std::make_unique<BaseOffensiveFightGroupManager>(
		GetAIIndex(),
		HumanPlayerCount(),
		std::vector<TargetTankCount>{ {mapLynx, mapMicrowave, 5} },
		offensiveTankStagingArea
	);

	currentLoc.y = initBaseLoc.y + 9;
	Unit offenseVehicleFactory;

	for (int i = 0; i < HumanPlayerCount() - 1; ++i)
	{
		CreateAIBuilding(offenseVehicleFactory, mapVehicleFactory, currentLoc, aiPlayerNum, weakAiBuildings);
		offensiveFightGroups->AddFightGroup({ offenseVehicleFactory });
		currentLoc.y += + 4;
	}

	currentLoc.x = initBaseLoc.x - 15;
	currentLoc.y = initBaseLoc.y + 16;
	CreateAIBuilding(unit, mapTokamak, currentLoc, aiPlayerNum, weakAiBuildings);

	currentLoc.x += + 3;
	CreateAIBuilding(unit, mapTokamak, currentLoc, aiPlayerNum, weakAiBuildings);

	currentLoc.x += +3;
	CreateAIBuilding(unit, mapTokamak, currentLoc, aiPlayerNum, weakAiBuildings);

	CreatePlymouthGuardPostCluster(LOCATION(88 + X_, 125 + Y_), weakAiBuildings);
	CreatePlymouthGuardPostCluster(LOCATION(68 + X_, 118 + Y_), weakAiBuildings);
	CreatePlymouthGuardPostCluster(LOCATION(80 + X_, 118 + Y_), weakAiBuildings);
	CreatePlymouthGuardPostCluster(LOCATION(87 + X_, 133 + Y_), weakAiBuildings);
	CreatePlymouthGuardPostCluster(LOCATION(82 + X_, 152 + Y_), weakAiBuildings);
	CreatePlymouthGuardPostCluster(LOCATION(73 + X_, 158 + Y_), weakAiBuildings);
	CreatePlymouthGuardPostCluster(LOCATION(85 + X_, 143 + Y_), weakAiBuildings);
	CreatePlymouthGuardPostCluster(LOCATION(62 + X_, 161 + Y_), weakAiBuildings);

	CreateTubeLine(initBaseLoc + LOCATION(0, -3), initBaseLoc + LOCATION(0, -1));
	CreateTubeLine(initBaseLoc + LOCATION(0, 1), initBaseLoc + LOCATION(0, 5));
	CreateTubeLine(initBaseLoc + LOCATION(-2, 0), initBaseLoc + LOCATION(-1, 0));
	CreateTubeLine(initBaseLoc + LOCATION(1, 0), initBaseLoc + LOCATION(3, 0));

	BuildingGroup buildingGroup;
	SetupBuildingGroup(buildingGroup, structureFactory, defenseVehicleFactory, weakAiBuildings, aiPlayerNum, BuildingGroupOptions{ 1, 1 });
	RecordBuildings(buildingGroup);

	MAP_RECT miningIdleRect(initBaseLoc.x - 4, initBaseLoc.y, initBaseLoc.x + 6, initBaseLoc.y + 4);
	MiningGroup miningGroup;
	SetupMiningGroup(miningGroup, commonMine, commonSmelter, 2, aiPlayerNum);
	SetupMiningGroup(miningGroup, commonMine, commonSmelter2, 2, aiPlayerNum);
	SetupMiningGroup(miningGroup, commonMine, commonSmelter3, 2, aiPlayerNum);

	MAP_RECT guardedRect(68 + X_, 122 + Y_, 85 + X_, 140 + Y_);

	const std::vector<TargetTankCount> targetTanks{
		TargetTankCount{map_id::mapLynx, map_id::mapMicrowave, GetDefensiveTankCount()},
		TargetTankCount{map_id::mapLynx, map_id::mapESG, GetDefensiveTankCount()},
		TargetTankCount{map_id::mapLynx, map_id::mapEMP, GetDefensiveTankCount()},
		TargetTankCount{map_id::mapLynx, map_id::mapRPG, GetDefensiveTankCount()},
		TargetTankCount{map_id::mapLynx, map_id::mapStickyfoam, GetDefensiveTankCount()}
	};

	DefensiveFightGroup defensiveFightGroup(aiPlayerNum, HumanPlayerCount());

	defensiveFightGroup.Initialize(guardedRect, defensiveVehicleFactories);
	defensiveFightGroup.Populate(targetTanks);

	AddGameMessage(offensiveFightGroups->DebugMessage().c_str());
}

std::size_t GetDefensiveTankCount()
{
	int humanPlayerCount = HumanPlayerCount();
	switch (humanPlayerCount)
	{
	case 2: {
		return 3;
	}
	case 3: {
		return 5;
	}
	default: {
		return 8;
	}
	}
}

void RecordBuildings(BuildingGroup& buildingGroup)
{
	RecordBuildingConst(buildingGroup, LOCATION(74 + X_, 125 + Y_), mapAgridome, mapNone);
	RecordBuildingConst(buildingGroup, LOCATION(78 + X_, 125 + Y_), mapResidence, mapNone);
	RecordBuildingConst(buildingGroup, LOCATION(81 + X_, 125 + Y_), mapMedicalCenter, mapNone);
	RecordBuildingConst(buildingGroup, LOCATION(70 + X_, 125 + Y_), mapDIRT, mapNone);
	RecordBuildingConst(buildingGroup, LOCATION(66 + X_, 128 + Y_), mapDIRT, mapNone);
}
