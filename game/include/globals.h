#pragma once


//------------- CONFIG DATA
Player g_Player{};
float g_InvincibilityCooldown{ 0.5f };

float g_BulletLifetime{ 5.f };
const int g_MaxBulletsOnScreen{ 100 };

UpgradePrices g_BasePrices{}; //These are used as the reference base prices
UpgradePrices g_CurrentPrices{}; // The actual required price

UpgradeLevels g_Levels{};
UpgradeLevels g_MaxLevels{ //Damage, BulletSize, Speed
	10,
	6,
	10
};


Zombie g_ZombieData{};
SpeedyZombie g_SpeedyZombieData{};
HeavyZombie g_HeavyZombieData{};

const int g_MaxEnemies{ 200 };
const int g_MaxWaves{ 11 };

int g_BatchAmount{ 1 }; // the logic for taking less than more ain't optimized!
const float g_SpawnCooldown{ 0.1f };
const int g_AmountEnemyTypes{ static_cast<int>(EnemyTypes::size) };
int g_EnemyTypesPerWave[g_AmountEnemyTypes * g_MaxWaves]{
	1, 1, 0, //wave 1
	3, 3, 0,
	5, 3, 1,
	7, 3, 1,
	0, 10, 2,//wave 5
	0, 0, 10,
	5, 15, 0,
	10, 20, 3,
	50, 5, 0,
	25, 25, 5, // wave 10
	50, 50, 20
};

int g_TotalEnemiesPerWave[g_MaxWaves]{};
int g_TotalEnemiesCurrentWave{};
// amount of enemytypes with the amount of waves
// ROW 1: 10, 4 -> Wave 1, met 10 zombies 4 speedy zombies

const int g_GridCols{ 11 };
const int g_GridRows{ 11 };
const int g_GridTiles{ g_GridCols * g_GridRows };
const int g_WallThickness{ 1 }; //Index size,   wallColIndex{ 1 };, wallRowIndex{ 1 };
utils::Texture g_Map[g_GridTiles]{}; //uhh temp, make one BIG static background

const int g_MaxSpawnpointsEnemies{ 20 };
Point2f g_SpawnpointEnemies[g_MaxSpawnpointsEnemies]{};

const int g_CollisionCols{ 4 }; //is this even used? :sob:
const int g_CollisionRows{ 4 };
const int g_CollisionChunks{ g_CollisionRows * g_CollisionCols };
int g_EnemiesToCheck[g_MaxEnemies]{};


//------------- USABLE DATA

bool g_GameLost{ false };
bool g_GameWon{ false };

int g_CurrentWave{};
Enemy* g_pCurrentLoadedEnemies{ nullptr };

int g_NextBatchIndex{};
float g_SpawnTimer{};
bool g_isAllowedToSpawn{ false };
bool* g_pCurrentSpawnedEnemies{ nullptr };


Point2f g_MousePosition{};
//const int g_PlayerSpawnIndex{ (((g_GridRows / 2) * g_GridCols) + g_GridCols / 2) }; // setup player data func needed

bool g_IsPlayerInvincible{ false };
float g_InvincibilityTimer{};

bool g_IsAllowedToShoot{ true };
float g_ShootTimer{};

Bullet g_Bullets[g_MaxBulletsOnScreen]{};
float g_BulletLifetimes[g_MaxBulletsOnScreen]{};

int g_BulletsOnScreen{};
bool g_IsBulletFired{ false };


