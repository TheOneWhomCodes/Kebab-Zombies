#pragma once

#include "engine/pch.h"
#include "EnemyData.h"
#include "PlayerData.h"
#include "globals.h"

#pragma region gameInformation

std::string g_WindowTitle{ "Kebab-Zombies by LuaDevs (Ismail El Ouadi & Jose Vizoso Rocha)" };
float g_WindowWidth{ 800.f };
float g_WindowHeight{ 800.f };

#pragma endregion gameInformation

#pragma region myStructs

#pragma endregion

#pragma region myVariables

// check globals.h for globals

#pragma endregion

#pragma region gameFunctions
void Start();
void Draw();
void Update(float elapsedSec);
void End();
#pragma endregion gameFunctions

#pragma region inputHandling
void OnKeyDownEvent(SDL_Keycode key);
void OnKeyUpEvent(SDL_Keycode key);
void OnMouseMotionEvent(const SDL_MouseMotionEvent& e);
void OnMouseDownEvent(const SDL_MouseButtonEvent& e);
void OnMouseUpEvent(const SDL_MouseButtonEvent& e);
#pragma endregion inputHandling

#pragma region myFunctionDeclarations
// IMPORTED
int GenerateRandomNumber(int min, int max);
float GenerateRandomNumber(float min, float max, int precision = 1 );

// START FUNCTIONS
void InitializeGame();
void InitializePlayer();
void CountTotalEnemiesPerWave();
void CreateSpawnpoints();
bool VerifySpawnpointIndex(int index, Point2f& position);
void LoadMapTextures();
void LoadCursorTexture();
void LoadAudio();




//------------------------------------------ CORE GAME FUNCTIONS
void IsWaveCleared();
void LoadWaveDisplay(const std::string& waveText);
void LoadWave();
int CreateEnemy(Enemy waveEnemyArray[], EnemyTypes givenType, int amountWanted, int startIndex = 0);
Enemy GetEnemyData(const EnemyTypes& givenType);
Point2f GetRandomPosition();

void UpdateEnemyDirections();
void UpdateEnemyPositions(float elapsedSec);
void ProcessCooldowns(float elapsedSec);
void SpawnEnemies();

void DamagePlayer(float damage);
void HealPlayer(float heal);

void DamageEnemy(Enemy& enemy, float damage);
void IndicateDamagedEnemy(Enemy& enemy);

void AssignPlayerMovement();
void RemovePlayerMovement(SDL_Keycode& pressedKey);
void UpdatePlayerPosition(float elapsedSec);
void UpdatePlayerDirection();

void AddBulletEntry();
void ResizeBulletArray();
void RemoveBulletEntries();
void UpdateBullets(float elapsedSec);
void ProcessBulletsLifetime(float elapsedSec);

//std::tgamma(n+1); keep it in mind pal


//------------------------------------------ GAMEPLAY FUNCTIONS
void ProcessContinuousLeftMouse();

void AwardPlayerPoints(int points);
void UpgradePlayerDamage();
void UpgradePlayerRegeneration();
void UpgradePlayerThorns();
void UpgradePlayerDefense();
void UpgradePlayerSpeed();
void UpgradePlayerBulletSize();
void UpgradePlayerFirerate();

void PressedUpgradeButton();
void UpgradePlayerStat(int statIndex);

void AddBossEnemy(int enemyIndex, std::string& bossName);
void RemoveBossTag(EnemyTypes& givenType);

void AddSpecialEnemy(int enemyIndex);
void ProcessSpecialEnemyCooldowns(float elapsedSec);

void ActivateSpecialEnemyAbility(Enemy& givenEnemy);
void ToggleEnragedZombie(Enemy& givenEnemy);



//------------------------------------------ UI FUNCTIONS
void ToggleStatScreen();
void DisableStartScreen();
void ProcessUiCooldowns(float elapsedSec);

void LoadPointsStatTexture();
void LoadUpgradeTextures();
void LoadDamageStatTexture();
void LoadRegenerationStatTexture();
void LoadThornsStatTexture();
void LoadDefenseStatTexture();
void LoadSpeedStatTexture();
void LoadBulletSizeStatTexture();
void LoadFirerateStatTexture();

void LoadStartScreen();
void LoadEndScreen(bool playerWon);

void LoadGameStatistics();
void GetGameStat(TypeGameStatistics& givenType, int& value, std::string& beginMessage);

// DRAW FUNCTIONS
void DrawMap();
void DrawEnemies();
void DrawPlayer();
void DrawBullets();

void DrawPlayerHealth();
void DisplayWave();
void DisplayStatScreen();
void DisplayPoints();
void DisplayBossBars();
void DisplayStartScreen();
void DisplayEndScreen();

void DrawCursor();


// CLEANUP FUNCTIONS
void CleanupData();
void CleanupEnemyData();
void DeletePlayerTexture();
void DeleteBulletTexture();
void DeleteEnemyTexture();
void DeleteMapTextures();
void DeleteWaveDisplay();
void DeletePointsDisplay();
void DeleteUpgradeTextures();
void ResetBossEnemies();
void ResetSpecialEnemies();
void DeleteStartScreenTextures();
void DeleteEndScreenTextures();
void CleanupAudio();

// COLLISION
void Collisions();
bool IsObjectInChunk(const Point2f& pos, float radius, int chunk);
void CheckEnemyToEnemyCollisions(int pTempArray[], int enemiesToCheckCounter);
void SolveEnemyCollisions(Enemy& enemy1, Enemy& enemy2);
void SolveEnemyCollisions(Player& player, Enemy& enemy);
void WallCollisions();
void SolveWallCollisions(Point2f& pos, float radius);
void SolveWallCollisions(Point2f& pos, float radius, bool& collided);
void SolveBulletCollisions(int tempArray[], int chunk, int checkCounter);


// TEST FUNCTIONS
void KillSomeone();
void DrawPlayerDirection();
void StatePlayerHealth();
void StatePlayerPoints();
void StatePlayerStats();

//------------------------------------------ The mandatory thingy
void GiveInfo();

#pragma endregion
