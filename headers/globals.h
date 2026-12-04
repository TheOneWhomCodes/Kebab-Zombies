#pragma once


//------------- CONFIG DATA
Player g_Player{};
float g_InvincibilityCooldown{ 0.5f };

Zombie g_ZombieData{};
SpeedyZombie g_SpeedyZombieData{};

const int g_MaxEnemies{ 200 };
const int g_MaxWaves{ 11 };

int g_BatchAmount{ 1 }; // the logic for taking less than more ain't optimized!
const float g_SpawnCooldown{ 0.1f };
const int g_AmountEnemyTypes{ static_cast<int>(EnemyTypes::size) };
int g_EnemyTypesPerWave[g_AmountEnemyTypes * g_MaxWaves]{
	1, 1, //wave 1
	8, 2,
	12, 7,
	15, 10,
	0, 20, //wave 5
	5, 10,
	25, 25,
	30, 5,
	30, 30,
	50, 50, // wave 10
	100, 100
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

const int g_CollisionCols{ 4 };
const int g_CollisionRows{ 4 };
const int g_CollisionChunks{ g_CollisionRows * g_CollisionCols };
int g_EnemiesToCheck[g_MaxEnemies]{};


//------------- USABLE DATA
int g_CurrentWave{};
Enemy* g_pCurrentLoadedEnemies{ nullptr };

int g_NextBatchIndex{};
float g_SpawnTimer{};
bool g_isAllowedToSpawn{ false };
bool* g_pCurrentSpawnedEnemies{ nullptr };


Point2f g_MousePosition{};
const int g_PlayerSpawnIndex{ (((g_GridRows / 2) * g_GridCols) + g_GridCols / 2) }; // setup player data func needed

bool g_IsPlayerInvincible{ false };
bool g_IndicatedPlayerDamage{ false };

float g_InvincibilityTimer{};