#pragma once

#include "engine/pch.h"
#include "EnemyData.h"
#include "PlayerData.h"
#include "globals.h"

#pragma region gameInformation

std::string g_WindowTitle{ "DAE12E Manniues The Fried Kebab - KebabGame" };
float g_WindowWidth{ 800.f };
float g_WindowHeight{ 600.f };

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
void DamageEnemy(int enemyIndex, float damage);
void IndicateDamagedEnemy(int enemyIndex);

void CheckPlayerToEnemy();
bool DidEnemyTouchPlayer(const Point2f& enemyPosition, float hitboxRadius);
void DamagePlayer(float damage);

void AssignPlayerMovement();
void RemovePlayerMovement(SDL_Keycode& pressedKey);
void UpdatePlayerPosition(float elapsedSec);
void UpdatePlayerDirection();

void AddBulletEntry();
void ResizeBulletArray();
void RemoveBulletEntries();
void UpdateBullets(float elapsedSec);
void ProcessBulletsLifetime(float elapsedSec);

void CheckBulletCollisions();
bool CheckBulletToEnemy(int enemyIndex, int bulletIndex);

//------------------------------------------ GAMEPLAY FUNCTIONS
void AwardPlayerPoints(int points);
void UpgradePlayerDamage();
void UpgradePlayerSpeed();
void UpgradePlayerBulletSize();


//------------------------------------------ UI FUNCTIONS
void LoadUpgradeTextures();
void LoadPointsStatTexture();
void LoadDamageStatTexture();
void LoadSpeedStatTexture();
void LoadBulletSizeStatTexture();

// DRAW FUNCTIONS
void DrawMap();
void DrawEnemies();
void DrawPlayer();
void DrawBullets();

void DrawPlayerHealth();
void DisplayWave();
void DisplayStatScreen();
void DisplayUpgradeButtons();


// CLEANUP FUNCTIONS
void CleanupData();
void CleanupEnemyData();
void DeleteMapTextures();
void DeleteWaveDisplay();
void DeleteUpgradeTextures();

// COLLISION
bool IsEnemyInChunk(int enemyIndex, int chunk);
void CheckCollisions();
void CheckEnemyToEnemy(int checkCounter);
void EjectEnemyCollision(int enemy1Index, int enemy2Index);
void WallCollision();


// TEST FUNCTIONS
void KillSomeone();
void DrawPlayerDirection();
void StatePlayerHealth();
void StatePlayerPoints();
void StatePlayerStats();

#pragma endregion
