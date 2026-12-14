#pragma once

enum class GameStates
{
	inStart,
	resumed,
	gameEnded,
	checkingStats
};


//------------- CONFIG DATA
GameStates g_GameState{ GameStates::inStart };
float g_FlashPlayButtonCooldown{ 0.5f };

Mix_Music* g_pMainTheme{};
Mix_Music* g_pVictoryTheme{};
Mix_Chunk* g_pLaserSFX{};
Mix_Chunk* g_pZombieGroanSFX{};

utils::Texture g_CursorTexture{};
Player g_Player{};
utils::Texture g_PlayerTexture{};
float g_InvincibilityCooldown{ 0.5f };
float g_RegenerationCooldown{ 1.5f };
bool g_GodMode{};
const bool g_ShowHitbox{ true };

float g_BulletLifetime{ 3.f };
const int g_MaxBulletsOnScreen{ 100 };

const std::string g_StatsFont{ "wave.ttf" };
const Color4f g_PriceColor{ 0.13f, 0.55f, 0.34f, 1.f };
const int g_FontSize{ 30 };

const std::string g_BossFont{ "Oswald-Regular.ttf" };
const std::string g_BulletTexturePath{ "bullet.png" };

UpgradePrices g_BasePrices{}; //These are used as the reference base prices
UpgradePrices g_CurrentPrices{}; // The actual required price

UpgradeLevels g_Levels{};
UpgradeLevels g_MaxLevels{ //Damage, Regeneration, thorns, Defense, Speed, Firerate, bulletsize
	10,
	4,
	10,
	7,
	10,
	6,
	5
};

GameStatistics g_GameStats{};

Zombie g_ZombieData{};
SpeedyZombie g_SpeedyZombieData{};
HeavyZombie g_HeavyZombieData{};

ChunkyZombie g_ChunkyZombieData{};
SpeedyChunkyZombie g_SpeedyChunkyZombieData{};
EnragedZombie g_EnragedZombieData{};

RusherZombie g_RusherZombieData{};
TankOneZombie g_TankOneZombieData{};
TankTwoZombie g_TankTwoZombieData{};

const int g_MaxEnemies{ 150 };
const int g_MaxSpecialEnemies{ 50 };
const float g_SpecialEnemyCooldown{ 5.f };

const int g_MaxWaves{ 30 };
const float g_WaveCooldown{ 2.5f };

int g_BatchAmount{ 1 }; // the logic for taking less than more ain't optimized!
const float g_SpawnCooldown{ 0.1f };
const int g_AmountEnemyTypes{ static_cast<int>(EnemyTypes::size) };

int g_EnemyTypesPerWave[g_AmountEnemyTypes * g_MaxWaves]{
// Zombie, Speedy, Heavy, Chunky, Speedy Chunky, Enraged, Rusher, Tank I, Tank II
	1, 1, 0, 0, 0, 0, 0, 0, 0, //wave 1
	3, 3, 0, 0, 0, 0, 0, 0, 0,
	5, 3, 1, 0, 0, 0, 0, 0, 0,
	7, 3, 1, 0, 0, 0, 0, 0, 0,

	0, 10, 2, 0, 0, 0, 0, 0, 0,//wave 5
	0, 0, 3, 0, 0, 0, 0, 0, 0,
	10, 20, 0, 0, 0, 0, 0, 0, 0,
	10, 10, 4, 0, 0, 0, 0, 0, 0,
	10, 10, 10, 0, 0, 0, 0, 0, 0,

	5, 5, 2, 1, 0, 0, 0, 0, 0, // wave 10
	0, 0, 20, 0, 0, 0, 0, 0, 0,
	10, 10, 5, 0, 0, 0, 0, 0, 0,
	8, 6, 20, 2, 0, 0, 0, 0, 0,
	5, 3, 15, 3, 0, 0, 0, 0, 0,

	10, 0, 0, 0, 2, 0, 0, 0, 0, // wave 15
	5, 5, 10, 1, 0, 0, 0, 0, 0,
	30, 10, 5, 0, 0, 5, 0, 0, 0,
	10, 10, 50, 0, 1, 0, 0, 0, 0,
	0, 0, 0, 2, 0, 6, 0, 0, 0,

	// Zombie, Speedy, Heavy, Chunky, Speedy Chunky, Enraged, Rusher, Tank I, Tank II
	0, 0, 10, 1, 2, 0, 1, 0, 0, // wave 20
	15, 15, 20, 1, 0, 0, 0, 0, 0,
	20, 20, 0, 0, 2, 4, 0, 0, 0,
	0, 15, 5, 1, 3, 3, 3, 0, 0,
	10, 10, 0, 1, 1, 12, 0, 0, 0,

	0, 10, 0, 3, 0, 0, 0, 1, 0, // wave 25
	20, 20, 0, 0, 0, 0, 2, 0, 0,
	0, 0, 10, 2, 0, 10, 0, 1, 1,
	0, 0, 5, 2, 5, 5, 0, 0, 0,
	0, 25, 0, 2, 0, 15, 0, 0, 0,

	0, 0, 0, 10, 5, 5, 1, 1, 2,// wave 30


};

int g_TotalEnemiesPerWave[g_MaxWaves]{};
int g_TotalEnemiesCurrentWave{};
// amount of enemytypes with the amount of waves
// ROW 1: 10, 4 -> Wave 1, met 10 zombies 4 speedy zombies

const int g_GridCols{ 11 };
const int g_GridRows{ 11 };
const int g_GridTiles{ g_GridCols * g_GridRows };
const int g_WallThickness{ 1 }; //Index size,   wallColIndex{ 1 };, wallRowIndex{ 1 };

utils::Texture g_BackgroundTexture{};

//const Point2f g_StatScreenDimensions{ 200.f, 400.f };
const int g_AmountPlayerStats{ static_cast<int>(StatOrder::size)};
utils::Texture g_Stats[g_AmountPlayerStats]{};
utils::Texture g_UpgradeCosts[g_AmountPlayerStats]{}; // Points stat doesn't have an "upgrade cost"
utils::Texture g_PointsTexture{};

const int g_MaxSpawnpointsEnemies{ 20 };
Point2f g_SpawnpointEnemies[g_MaxSpawnpointsEnemies]{};

const int g_CollisionCols{ 4 }; //is this even used? :sob: - yes -> o okay thanks pookie pie
const int g_CollisionRows{ 4 };
const int g_CollisionChunks{ g_CollisionRows * g_CollisionCols };


//------------- USABLE DATA
//bool g_GameLost{ false };
//bool g_GameWon{ false };

int g_CurrentWave{};
utils::Texture g_WaveDisplay{};
float g_WaveTimer{};
bool g_WaveEnded{ false };

Enemy* g_pCurrentLoadedEnemies{ nullptr };

int g_NextBatchIndex{};
float g_SpawnTimer{};
bool g_isAllowedToSpawn{ false };
bool* g_pCurrentSpawnedEnemies{ nullptr };

int g_AmountSpecialEnemies{};
int g_SpecialEnemies[g_MaxSpecialEnemies]{};
float g_CooldownsSpecialEnemies[g_MaxSpecialEnemies]{};

Point2f g_MousePosition{};
bool g_HoldingLeftMouse{ false };


bool g_IsPlayerInvincible{ false };
float g_InvincibilityTimer{};

bool g_IsAllowedToShoot{ true };
float g_ShootTimer{};

bool g_CanPlayerRegen{ false };
float g_RegenTimer{};

Bullet g_Bullets[g_MaxBulletsOnScreen]{};
float g_BulletLifetimes[g_MaxBulletsOnScreen]{};

int g_BulletsOnScreen{};
bool g_IsBulletFired{ false };

int g_BossesSpawned{}; // Rename this variable to something better..
const int g_MaxBossEnemies{ 4 };
int g_BossEnemies[g_MaxBossEnemies]{};
utils::Texture g_BossNameTextures[g_MaxBossEnemies]{};

utils::Texture g_TitleScreen{};
utils::Texture g_PlayButton{};
bool g_CanFlashPlayButton{ };
float g_FlashPlayButtonTimer{};

utils::Texture g_EndScreenMessage{};

const int g_AmountGameStats{ static_cast<int>(TypeGameStatistics::size) };
utils::Texture g_GameStatisticTextures[g_AmountGameStats]{};



