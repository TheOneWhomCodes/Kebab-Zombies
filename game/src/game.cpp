#include "game.h"
#include <iostream>
#include "filesystem"


using namespace utils;

#pragma region gameFunctions

// Load textures and initialize other resources here.
void Start()
{
	InitializeGame();
	LoadWave();
}

// Draw your game objects here.
void Draw()
{
	ClearBackground(0.4f, 0.4f, 0.4f); // Clear the background with a default color
	DrawMap();

	if (g_GameState == GameStates::inStart)
	{
		DisplayStartScreen();
		return;
	}
	else if (g_GameState == GameStates::gameEnded)
	{
		DisplayEndScreen();
		return;
	}

	DrawEnemies();
	DrawPlayer();
	DrawBullets();

	DrawPlayerDirection();
	DrawPlayerHealth();

	DisplayWave();
	DisplayPoints();

	DisplayBossBars();

	if (g_GameState == GameStates::checkingStats )
	{
		DisplayStatScreen();
	}

	DrawCursor();
}

// Handle gameplay, movement and collisions here.
void Update(float elapsedSec)
{

	ProcessUiCooldowns(elapsedSec);
	if (g_GameState != GameStates::resumed)
	{
		return;
	}

	ProcessContinuousLeftMouse();

	AssignPlayerMovement();

	ProcessCooldowns(elapsedSec);
	ProcessSpecialEnemyCooldowns(elapsedSec);

	UpdateEnemyPositions(elapsedSec);
	UpdatePlayerPosition(elapsedSec);
	UpdateBullets(elapsedSec);

	IsWaveCleared();

	g_GameStats.timeTaken += elapsedSec;
}

// Delete textures and free other resources here.
void End()
{
	CleanupData();
}

#pragma endregion gameFunctions

#pragma region inputHandling

// Called once when a key is pressed.
void OnKeyDownEvent(SDL_Keycode key)
{

	//AssignPlayerMovement(key);

	if (key == SDLK_k)
	{
		KillSomeone();
	}
	if (key == SDLK_i)
	{
		GiveInfo();
	}

	if (key == SDLK_e)
	{
		DisableStartScreen();
	}

	if (key == SDLK_f)
	{
		ToggleStatScreen();
	}
	if (key == SDLK_g)
	{
		//Godmode toggle
		g_GodMode = !g_GodMode;
	}

}

// Called once when a key is released.
void OnKeyUpEvent(SDL_Keycode key)
{
	//RemovePlayerMovement(key);
}

// Called whenever the mouse moves.
void OnMouseMotionEvent(const SDL_MouseMotionEvent& e)
{
	g_MousePosition.x = e.x;
	g_MousePosition.y = e.y;
}

// Called once when a mouse button is pressed.
void OnMouseDownEvent(const SDL_MouseButtonEvent& e)
{
	if (g_GameState == GameStates::checkingStats)
	{
		PressedUpgradeButton();
		return;
	}

	if (e.button == SDL_BUTTON_LEFT)
	{
		g_HoldingLeftMouse = true;
		AddBulletEntry();
	}
}

// Called once when a mouse button is released.
void OnMouseUpEvent(const SDL_MouseButtonEvent& e)
{

	if (e.button == SDL_BUTTON_LEFT)
	{
		g_HoldingLeftMouse = false;
	}
}

#pragma endregion inputHandling

#pragma region myFunctionDefinitions

//------------------------------------------ IMPORTED
int GenerateRandomNumber(int min, int max) {

	int modulo{ ((max - min) + 1) };
	int randomNumber{ std::rand() % modulo + min }; // josé knows ball

	return randomNumber;
}
float GenerateRandomNumber(float min, float max, int precision) {

	//std::setprecision(precision) 

	for (int i{ 0 }; i < precision; ++i)
	{
		min *= 10;
		max *= 10;
	}

	int convertedMinimum{ static_cast<int>(min) };
	int convertedMaximum{ static_cast<int>(max) };
	int modulo{ (convertedMaximum - convertedMinimum) + 1 };

	int randomNumber{ std::rand() % modulo + convertedMinimum };
	float convertedRandomNumber{ randomNumber / 1.f };

	for (int i{ 0 }; i < precision; ++i)
	{
		convertedRandomNumber /= 10.f;
	}
	return convertedRandomNumber;

}



//------------------------------------------ RAN AT START
void InitializeGame()
{
	InitializePlayer();
	CountTotalEnemiesPerWave(); //populates the TOTAL enemy amount per wave
	LoadMapTextures();
	CreateSpawnpoints();
	LoadUpgradeTextures();
	LoadStartScreen();
	LoadCursorTexture();
	LoadAudio();
}
void InitializePlayer()
{
	g_Player.position.x = g_WindowWidth / 2;
	g_Player.position.y = g_WindowHeight / 2;

	const std::string path{ "player.png" };
	TextureFromFile(path, g_PlayerTexture);
}
void CountTotalEnemiesPerWave()
{
	for (int wave{}; wave < g_MaxWaves; ++wave)
	{
		int enemiesCounted{};
		for (int col{}; col < g_AmountEnemyTypes; ++col) // col is the enemytype in the enum
		{
			const EnemyTypes enemyType{ static_cast<EnemyTypes>(col) };

			const int indexAmountWanted{ (wave * g_AmountEnemyTypes) + col };
			const int enemiesWanted{ g_EnemyTypesPerWave[indexAmountWanted] };
			enemiesCounted += enemiesWanted;
		}
		g_TotalEnemiesPerWave[wave] = enemiesCounted;
	}

}
void CreateSpawnpoints()
{
	int spawnpointsIndex{};
	while (spawnpointsIndex < g_MaxSpawnpointsEnemies)
	{
		Point2f position{};
		const int randomIndex{ GenerateRandomNumber(0, g_GridTiles - 1) };
		const bool isIndexValid{ VerifySpawnpointIndex(randomIndex, position) };

		if (isIndexValid)
		{
			g_SpawnpointEnemies[spawnpointsIndex] = position;
			++spawnpointsIndex;
		}
	}


	
}
bool VerifySpawnpointIndex(int index, Point2f& position)
{

	const int mirrorThresholdCols{ g_GridCols - g_WallThickness };
	const int mirrorThresholdRows{ g_GridRows - g_WallThickness };

	const int currentRow{ index / g_GridCols };
	const int currentCol{ index - (currentRow * g_GridRows) };


	const bool isColWall{ currentCol < g_WallThickness || currentCol >= mirrorThresholdCols };
	const bool isRowWall{ currentRow < g_WallThickness || currentRow >= mirrorThresholdRows };

	if (!isRowWall && !isColWall)
	{
		const int mostMiddleIndex{ (((g_GridRows / 2) * g_GridCols) + g_GridCols / 2) };
		const int spawnZoneRange{ 11 }; // example row: 0 1 3 4 5 , middle is 3, then the indexes to the left and right
		// are invalid spawnpoints, because our spawnZoneRange is 2
		const int startIndexPlayerZone{ (mostMiddleIndex - spawnZoneRange) - g_GridCols };
		const int endIndexPlayerZone{ (mostMiddleIndex + spawnZoneRange) + g_GridCols };

		if (index < startIndexPlayerZone || index > endIndexPlayerZone)
		{
			position.x = (g_WindowWidth / g_GridCols) * currentCol;
			position.y = (g_WindowHeight / g_GridRows) * currentRow;

			return true;
		}

		return false;
	}
	return false;
}
void LoadMapTextures()
{
	const std::string path{ "map-v1.png" };
	const bool mapLoaded{ utils::TextureFromFile(path, g_BackgroundTexture) };
	if (!mapLoaded)
	{
		std::cout << "Failed to load texture: " << path << "\n";
	}

}
void LoadCursorTexture()
{
	//Hide Cursor
	SDL_ShowCursor(SDL_DISABLE);
	if (!TextureFromFile("cursor.png", g_CursorTexture))
	{
		std::cout << "Error loading cursor texture." << "\n";
	};
}

void LoadAudio()
{
	Mix_OpenAudio(
		44100,
		MIX_DEFAULT_FORMAT,
		1,
		1024
	);
	Mix_AllocateChannels(32);

	g_pMainTheme = Mix_LoadMUS("resources/assets/sounds/main-theme.mp3");
	g_pVictoryTheme = Mix_LoadMUS("resources/assets/sounds/victory-theme.mp3");
	Mix_PlayMusic(g_pMainTheme, -1);
	Mix_VolumeMusic(16);

	g_pLaserSFX = Mix_LoadWAV("resources/assets/sounds/laser.wav");
	g_pZombieGroanSFX = Mix_LoadWAV("resources/assets/sounds/zombie-groan.wav");
}


//------------------------------------------ CORE GAME FUNCTIONS
void IsWaveCleared()
{

	if (g_WaveEnded)
	{
		return;
	}
	//const int enemyAmount{ g_TotalEnemiesPerWave[g_CurrentWave] };

	for (int idx{}; idx < g_TotalEnemiesCurrentWave; ++idx)
	{
		if (g_pCurrentLoadedEnemies[idx].health > 0)
		{
			return;
		}
	}

	const int nextWave{ g_CurrentWave + 1 };

	// make it trigger a victory, else thingy
	if (!(nextWave >= g_MaxWaves))
	{
		const std::string waveMessage{ "The next wave is approaching.." };

		//std::cout << "Starting next wave; " << nextWave << " leaving behind wave: " << g_CurrentWave << "\n";
		g_CurrentWave = nextWave;
		g_WaveEnded = true;
		LoadWaveDisplay(waveMessage);
	}
	else
	{
		//g_GameWon = true;
		LoadEndScreen(true);
		g_GameState = GameStates::gameEnded;
	}
}
void LoadWaveDisplay(const std::string& waveText)
{

	if (g_WaveDisplay.height != 0 || g_WaveDisplay.width != 0)
	{
		DeleteWaveDisplay();
	}

	const std::string fontPath{ "wave.ttf" };
	const float fontSize{ 32.f };
	const Color4f fontColor{ 23 / 255.f, 42 / 255.f, 65 / 255.f, 1.f };

	utils::TextureFromString(waveText, fontPath, fontSize, fontColor, g_WaveDisplay);
}
void LoadWave()
{
	++g_GameStats.waveEnded; // Keep track for end screen

	//--------------------- LOAD CURRENT WAVE IN DISPLAY
	const std::string waveMessage{ "Wave: " + std::to_string(g_CurrentWave + 1) };
	LoadWaveDisplay(waveMessage);

	//--------------------- LOAD ENEMY DATA
	CleanupEnemyData();

	g_TotalEnemiesCurrentWave = g_TotalEnemiesPerWave[g_CurrentWave];

	g_pCurrentLoadedEnemies = new Enemy[g_TotalEnemiesCurrentWave]{};
	g_pCurrentSpawnedEnemies = new bool[g_TotalEnemiesCurrentWave]{};


	int indexLeftOff{ 0 };
	for (int col{}; col < g_AmountEnemyTypes; ++col) // col is the enemytype in the enum
	{
		const EnemyTypes enemyType{ static_cast<EnemyTypes>(col) };

		const int indexAmountWanted{ (g_CurrentWave * g_AmountEnemyTypes) + col };
		const int enemiesWanted{ g_EnemyTypesPerWave[indexAmountWanted] };
		indexLeftOff = CreateEnemy(g_pCurrentLoadedEnemies, enemyType, enemiesWanted, indexLeftOff);
	}


	//--------------------- LOAD ENEMY SPAWNS
	for (int idx{}; idx < g_TotalEnemiesCurrentWave;++idx)
	{
		g_pCurrentLoadedEnemies[idx].position = GetRandomPosition();
	}


}
int CreateEnemy(Enemy waveEnemyArray[], EnemyTypes givenType, int amountWanted, int startIndex)
{
	// startIndex defaults to 0!

	Enemy data{ GetEnemyData(givenType) };

	for (int i{}; i < amountWanted; ++i)
	{
		const int index{ startIndex + i };

		if (data.isBoss)
		{
			AddBossEnemy(index, data.enemyName);
			RemoveBossTag(givenType);
		}
		if (data.isEnraged)
		{
			AddSpecialEnemy(index);
		}
		waveEnemyArray[index] = data;
	}

	const int lastIndex{ startIndex + amountWanted };
	return lastIndex;
}
Enemy GetEnemyData(const EnemyTypes& givenType)
{
	Enemy data{};
	switch (givenType)
	{
	case EnemyTypes::zombie:
		data.enemyName = g_ZombieData.name;
		data.identifier = g_ZombieData.identifier;
		data.hitboxRadius = g_ZombieData.hitboxRadius;
		data.color = g_ZombieData.color;
		data.damage = g_ZombieData.damage;
		data.health = g_ZombieData.maxHealth;
		data.maxHealth = g_ZombieData.maxHealth;
		data.speed = g_ZombieData.speed;
		data.worthPoints = g_ZombieData.worthPoints;
		if (!TextureFromFile(g_ZombieData.path, data.texture))
		{
			std::cout << "Error loading texture: " << g_ZombieData.path << "\n";
		}
		break;

	case EnemyTypes::speedyZombie:
		data.enemyName = g_SpeedyZombieData.name;
		data.identifier = g_SpeedyZombieData.identifier;
		data.hitboxRadius = g_SpeedyZombieData.hitboxRadius;
		data.color = g_SpeedyZombieData.color;
		data.damage = g_SpeedyZombieData.damage;
		data.health = g_SpeedyZombieData.maxHealth;
		data.maxHealth = g_SpeedyZombieData.maxHealth;
		data.speed = g_SpeedyZombieData.speed;
		data.worthPoints = g_SpeedyZombieData.worthPoints;
		if (!TextureFromFile(g_SpeedyZombieData.path, data.texture))
		{
			std::cout << "Error loading texture: " << g_SpeedyZombieData.path << "\n";
		}
		break;
	case EnemyTypes::heavyZombie:
		data.enemyName = g_HeavyZombieData.name;
		data.identifier = g_HeavyZombieData.identifier;
		data.hitboxRadius = g_HeavyZombieData.hitboxRadius;
		data.color = g_HeavyZombieData.color;
		data.damage = g_HeavyZombieData.damage;
		data.health = g_HeavyZombieData.maxHealth;
		data.maxHealth = g_HeavyZombieData.maxHealth;
		data.speed = g_HeavyZombieData.speed;
		data.worthPoints = g_HeavyZombieData.worthPoints;
		data.isBoss = g_HeavyZombieData.isBoss;
		if (!TextureFromFile(g_HeavyZombieData.path, data.texture))
		{
			std::cout << "Error loading texture: " << g_HeavyZombieData.path << "\n";
		}
		break;

	case EnemyTypes::chunkyZombie:
		data.enemyName = g_ChunkyZombieData.name;
		data.identifier = g_ChunkyZombieData.identifier;
		data.hitboxRadius = g_ChunkyZombieData.hitboxRadius;
		data.color = g_ChunkyZombieData.color;
		data.damage = g_ChunkyZombieData.damage;
		data.health = g_ChunkyZombieData.maxHealth;
		data.maxHealth = g_ChunkyZombieData.maxHealth;
		data.speed = g_ChunkyZombieData.speed;
		data.worthPoints = g_ChunkyZombieData.worthPoints;
		data.isBoss = g_ChunkyZombieData.isBoss;
		if (!TextureFromFile(g_ChunkyZombieData.path, data.texture))
		{
			std::cout << "Error loading texture: " << g_ChunkyZombieData.path << "\n";
		}
		break;

	case EnemyTypes::speedyChunkyZombie:
		data.enemyName = g_SpeedyChunkyZombieData.name;
		data.identifier = g_SpeedyChunkyZombieData.identifier;
		data.hitboxRadius = g_SpeedyChunkyZombieData.hitboxRadius;
		data.color = g_SpeedyChunkyZombieData.color;
		data.damage = g_SpeedyChunkyZombieData.damage;
		data.health = g_SpeedyChunkyZombieData.maxHealth;
		data.maxHealth = g_SpeedyChunkyZombieData.maxHealth;
		data.speed = g_SpeedyChunkyZombieData.speed;
		data.worthPoints = g_SpeedyChunkyZombieData.worthPoints;
		data.isBoss = g_SpeedyChunkyZombieData.isBoss;
		if (!TextureFromFile(g_SpeedyChunkyZombieData.path, data.texture))
		{
			std::cout << "Error loading texture: " << g_SpeedyChunkyZombieData.path << "\n";
		}
		break;
	case EnemyTypes::enragedZombie:
		data.enemyName = g_EnragedZombieData.name;
		data.identifier = g_EnragedZombieData.identifier;
		data.hitboxRadius = g_EnragedZombieData.hitboxRadius;
		data.color = g_EnragedZombieData.color;
		data.damage = g_EnragedZombieData.damage;
		data.health = g_EnragedZombieData.maxHealth;
		data.maxHealth = g_EnragedZombieData.maxHealth;
		data.speed = g_EnragedZombieData.speed;
		data.worthPoints = g_EnragedZombieData.worthPoints;
		data.isEnraged = g_EnragedZombieData.isEnraged;
		if (!TextureFromFile(g_EnragedZombieData.path, data.texture))
		{
			std::cout << "Error loading texture: " << g_EnragedZombieData.path << "\n";
		}
		break;

	case EnemyTypes::rusherZombie:
		data.enemyName = g_RusherZombieData.name;
		data.identifier = g_RusherZombieData.identifier;
		data.hitboxRadius = g_RusherZombieData.hitboxRadius;
		data.color = g_RusherZombieData.color;
		data.damage = g_RusherZombieData.damage;
		data.health = g_RusherZombieData.maxHealth;
		data.maxHealth = g_RusherZombieData.maxHealth;
		data.speed = g_RusherZombieData.speed;
		data.worthPoints = g_RusherZombieData.worthPoints;
		data.isBoss = g_RusherZombieData.isBoss;
		if (!TextureFromFile(g_RusherZombieData.path, data.texture))
		{
			std::cout << "Error loading texture: " << g_RusherZombieData.path << "\n";
		}
		break;

	case EnemyTypes::tankOneZombie:
		data.enemyName = g_TankOneZombieData.name;
		data.identifier = g_TankOneZombieData.identifier;
		data.hitboxRadius = g_TankOneZombieData.hitboxRadius;
		data.color = g_TankOneZombieData.color;
		data.damage = g_TankOneZombieData.damage;
		data.health = g_TankOneZombieData.maxHealth;
		data.maxHealth = g_TankOneZombieData.maxHealth;
		data.speed = g_TankOneZombieData.speed;
		data.worthPoints = g_TankOneZombieData.worthPoints;
		data.isBoss = g_TankOneZombieData.isBoss;
		if (!TextureFromFile(g_TankOneZombieData.path, data.texture))
		{
			std::cout << "Error loading texture: " << g_TankOneZombieData.path << "\n";
		}
		break;
	case EnemyTypes::tankTwoZombie:
		data.enemyName = g_TankTwoZombieData.name;
		data.identifier = g_TankTwoZombieData.identifier;
		data.hitboxRadius = g_TankTwoZombieData.hitboxRadius;
		data.color = g_TankTwoZombieData.color;
		data.damage = g_TankTwoZombieData.damage;
		data.health = g_TankTwoZombieData.maxHealth;
		data.maxHealth = g_TankTwoZombieData.maxHealth;
		data.speed = g_TankTwoZombieData.speed;
		data.worthPoints = g_TankTwoZombieData.worthPoints;
		data.isBoss = g_TankTwoZombieData.isBoss;
		data.isEnraged = g_TankTwoZombieData.isEnraged;
		if (!TextureFromFile(g_TankTwoZombieData.path, data.texture))
		{
			std::cout << "Error loading texture: " << g_TankTwoZombieData.path << "\n";
		}
		break;
	default:
		break;
	}

	return data;
}
Point2f GetRandomPosition() {

	const int randomIndex{ GenerateRandomNumber(0, g_MaxSpawnpointsEnemies - 1) };
	const Point2f randomPosition{ g_SpawnpointEnemies[randomIndex] };
	return randomPosition;
}

void UpdateEnemyDirections()
{
	//const int enemyAmount{ g_TotalEnemiesPerWave[g_CurrentWave] };
	const Point2f playerPosition{ g_Player.position };

	for (int idx{}; idx < g_TotalEnemiesCurrentWave; ++idx)
	{
		Enemy& currentEnemy{ g_pCurrentLoadedEnemies[idx] };
		bool isSpawned{ g_pCurrentSpawnedEnemies[idx] };

		if (currentEnemy.health > 0 && isSpawned && currentEnemy.aimingForPlayer)
		{
			const Point2f currentEnemyCenter{ currentEnemy.position};

			float distance{ utils::GetDistance(playerPosition, currentEnemyCenter) };

			const float dX{ playerPosition.x - currentEnemyCenter.x };
			const float dY{ playerPosition.y - currentEnemyCenter.y };

			Vector2d directionVector{ dX / distance, dY / distance };
			currentEnemy.direction = directionVector;

		}
	}
}
void UpdateEnemyPositions(float elapsedSec)
{

	// iterations = how many times we correct collision per frame
	const int collisionSolves{ 4 }; // the more the better, but at cost of performance

	for (int i{}; i < collisionSolves; ++i)
	{
		Collisions();
		WallCollisions();
	}

	//const int enemyAmount{ g_TotalEnemiesPerWave[g_CurrentWave] };

	// Collision corrections are done, now update enemy move direction
	for (int idx{}; idx < g_TotalEnemiesCurrentWave; ++idx)
	{
		Enemy& currentEnemy{ g_pCurrentLoadedEnemies[idx] };
		bool isSpawned{ g_pCurrentSpawnedEnemies[idx] };

		if (currentEnemy.health > 0 && isSpawned)
		{

			UpdateEnemyDirections();

		}
	}

	// move enemies towards player
	for (int idx{}; idx < g_TotalEnemiesCurrentWave; ++idx)
	{
		const Vector2d direction{ g_pCurrentLoadedEnemies[idx].direction};
		const float speed{ g_pCurrentLoadedEnemies[idx].speed };
		
		g_pCurrentLoadedEnemies[idx].position.x += direction.x * speed * elapsedSec;
		g_pCurrentLoadedEnemies[idx].position.y += direction.y * speed * elapsedSec;
	}

}
void ProcessCooldowns(float elapsedSec)
{
	if (!g_isAllowedToSpawn)
	{
		const float updatedTimer{ g_SpawnTimer + elapsedSec };
		if (g_SpawnCooldown - updatedTimer < 0.0001f)
		{
			g_SpawnTimer = 0.f;
			g_isAllowedToSpawn = true;
			SpawnEnemies();
		}
		else
		{
		g_SpawnTimer = updatedTimer;
		}
	}
	if (g_IsPlayerInvincible)
	{
		const float updatedTimer{ g_InvincibilityTimer + elapsedSec };
		if (g_InvincibilityCooldown - updatedTimer < 0.0001f)
		{
			g_InvincibilityTimer = 0.f;
			g_IsPlayerInvincible = false;
		}
		else
		{
			g_InvincibilityTimer = updatedTimer;
		}
	}
	if (g_IsBulletFired)
	{
		ProcessBulletsLifetime(elapsedSec);
	}
	if (!g_IsAllowedToShoot)
	{
		const float updatedTimer{ g_ShootTimer + elapsedSec };
		if (g_Player.firerate - updatedTimer < 0.0001f)
		{
			g_ShootTimer = 0.f;
			g_IsAllowedToShoot = true;
		}
		else
		{
			g_ShootTimer = updatedTimer;
		}
	}
	if (g_CanPlayerRegen)
	{
		const float updatedTimer{ g_RegenTimer + elapsedSec };
		if (g_RegenerationCooldown - updatedTimer < 0.0001f)
		{
			g_RegenTimer = 0.f;
			HealPlayer(g_Player.regeneration);
		}
		else
		{
			g_RegenTimer = updatedTimer;
		}
	}

	if (g_WaveEnded)
	{
		const float updatedTimer{ g_WaveTimer + elapsedSec };
		if (g_WaveCooldown - updatedTimer < 0.0001f)
		{
			g_WaveTimer = 0.f;
			g_WaveEnded = false;
			LoadWave();
		}
		else
		{
			g_WaveTimer = updatedTimer;
		}
	}
}
void SpawnEnemies()
{
	//const int enemyAmount{ g_TotalEnemiesPerWave[g_CurrentWave] };
	int startBatchIndex{ g_NextBatchIndex };
	int amountIteration{ g_BatchAmount };

	const int enemiesLeft{ g_TotalEnemiesCurrentWave - (startBatchIndex + 1) };
	if (enemiesLeft < g_BatchAmount)
	{
		if (enemiesLeft == 0)
		{
			amountIteration = 1;
		}
		else
		{
		amountIteration = g_TotalEnemiesCurrentWave - (startBatchIndex + 1);
		}
	}

	for (int i{}; i < amountIteration; ++i)
	{
		const int index{ startBatchIndex + i };
		g_pCurrentSpawnedEnemies[index] = true;
	}
	g_NextBatchIndex = startBatchIndex + g_BatchAmount;
	g_isAllowedToSpawn = false;
}
void DamageEnemy(Enemy& enemy, float damage)
{
	//include defense
	float newHealth{ enemy.health - damage };
	if (newHealth <= 0)
	{
		newHealth = 0.f;
		const int pointsToAward{ enemy.worthPoints};
		AwardPlayerPoints(pointsToAward);
	}

	enemy.health -= damage;
	IndicateDamagedEnemy(enemy);


}
void IndicateDamagedEnemy(Enemy& enemy)
{
	Color4f currentColor{ enemy.color };
	const float healthRatio{ enemy.health / enemy.maxHealth };

	currentColor.r *= healthRatio;
	currentColor.g *= healthRatio;
	currentColor.b *= healthRatio;
	enemy.color = currentColor;
}


void DamagePlayer(float damage)
{
	if (!g_IsPlayerInvincible)
	{
		const float defensePercent{ (g_Player.defense / 100) };
		const float nerfedDamage{ damage * (1 - defensePercent) };

		const float newHealth{ g_Player.health - nerfedDamage };
		if (newHealth <= 0)
		{
			g_GameStats.damageTaken += g_Player.health;
			g_Player.health = 0.f;
			g_GameState = GameStates::gameEnded;
			LoadEndScreen(false);
			return;
		}

		g_GameStats.damageTaken += nerfedDamage;

		g_Player.health = newHealth;
		g_IsPlayerInvincible = true;
	}

}
void HealPlayer(float heal)
{
	float newHealth{ g_Player.health + heal };

	if (newHealth > g_Player.maxHealth)
	{
		newHealth = g_Player.maxHealth;
	}
	g_Player.health = newHealth;
}

void AssignPlayerMovement()
{ 

	const Uint8* pStates{ SDL_GetKeyboardState(nullptr) };

	int horizontalMovement{ 0 };
	int verticalMovement{ 0 };

	if (pStates[SDL_SCANCODE_W])
	{
		verticalMovement -= 1;
	}

	if (pStates[SDL_SCANCODE_S])
	{
		verticalMovement += 1;
	}
	if (pStates[SDL_SCANCODE_D])
	{
		horizontalMovement += 1;
	}
	if (pStates[SDL_SCANCODE_A])
	{
		horizontalMovement -= 1;
	}

	g_Player.movementDirection.x = horizontalMovement;
	g_Player.movementDirection.y = verticalMovement;


}
void UpdatePlayerPosition(float elapsedSec)
{

	if (g_Player.health <= 0)
	{
		return;
	}

	const float horizontalDisplacement{ g_Player.movementDirection.x * g_Player.speed * elapsedSec };
	const float verticalDisplacement(g_Player.movementDirection.y * g_Player.speed * elapsedSec);

	g_Player.position.x += horizontalDisplacement;
	g_Player.position.y += verticalDisplacement;

	UpdatePlayerDirection();
}
void UpdatePlayerDirection()
{ 
	
	const float dX{ g_MousePosition.x - g_Player.position.x };
	const float dY{ g_MousePosition.y - g_Player.position.y };

	const float distance{ utils::GetDistance(g_Player.position, g_MousePosition) };

	g_Player.lookDirection.x = dX / distance;
	g_Player.lookDirection.y = dY / distance;

}

void AddBulletEntry()
{
	if (!g_IsAllowedToShoot)
	{
		return;
	}

	++g_GameStats.bulletsShot; //keep track for the end screen

	g_IsAllowedToShoot = false;
	const float bulletSpeed{ 1000.f }; //why not based off the player? cause it might overshoot the target if speed becomes too great
	if (g_BulletsOnScreen >= g_MaxBulletsOnScreen)
	{
		RemoveBulletEntries();
	}
	
	Bullet& newBullet{ g_Bullets[g_BulletsOnScreen] };

	g_IsBulletFired = true;
	newBullet.damage = g_Player.bulletDamage;
	newBullet.size = g_Player.bulletSize;
	newBullet.speed = bulletSpeed;
	newBullet.position = g_Player.position;
	newBullet.movementDirection = g_Player.lookDirection;

	if (!TextureFromFile(g_BulletTexturePath, newBullet.texture))
	{
		std::cout << "Error loading texture: " << g_BulletTexturePath << "\n";
	}

	Mix_PlayChannel(-1, g_pLaserSFX, 0);
	Mix_VolumeChunk(g_pLaserSFX, 16);

	g_BulletLifetimes[g_BulletsOnScreen] = g_BulletLifetime;
	++g_BulletsOnScreen;
}
void ResizeBulletArray()
{

	//std::cout << "Resizing our bullet array! amount Bullets: " << g_BulletsOnScreen << "\n";
	Bullet helperBulletArray[g_MaxBulletsOnScreen]{};
	float helperLifetimeArray[g_MaxBulletsOnScreen]{};

	int counter{};
	for (int bulletIndex{}; bulletIndex < g_MaxBulletsOnScreen; ++bulletIndex)
	{
		if (g_BulletLifetimes[bulletIndex] > 0.1f)
		{
			helperBulletArray[counter] = g_Bullets[bulletIndex];
			helperLifetimeArray[counter] = g_BulletLifetime;
			++counter;
		}

	}


	//if (counter >= g_MaxBulletsOnScreen) //no need to resize if everythin needs to be kept burger boy
	//{
	//	return;
	//}

	for (int counterIndex{}; counterIndex < g_MaxBulletsOnScreen; ++counterIndex)
	{
		if (counterIndex < counter)
		{
			g_Bullets[counterIndex] = helperBulletArray[counterIndex];
			g_BulletLifetimes[counterIndex] = helperLifetimeArray[counterIndex];
		}
		else
		{
			g_BulletLifetimes[counterIndex] = -1.f;
		}
	}
	g_BulletsOnScreen = counter;

	//std::cout << "New amount Bullets: " << g_BulletsOnScreen << "\n";
}
void RemoveBulletEntries()
{

	for (int idx{}; idx < 20; ++idx)
	{
		g_BulletLifetimes[idx] = -1.f;
	}
	ResizeBulletArray();
}
void UpdateBullets(float elapsedSec)
{

	for (int currentBulletIndex{}; currentBulletIndex < g_MaxBulletsOnScreen; ++currentBulletIndex)
	{
		if (g_BulletLifetimes[currentBulletIndex] > 0.001f)
		{
			const float speed{ g_Bullets[currentBulletIndex].speed };
			const Vector2d movementDirection{ g_Bullets[currentBulletIndex].movementDirection };

			const float horizontalDisplacement{ movementDirection.x * speed * elapsedSec };
			const float verticalDisplacement{ movementDirection.y * speed * elapsedSec };

			g_Bullets[currentBulletIndex].position.x += horizontalDisplacement;
			g_Bullets[currentBulletIndex].position.y += verticalDisplacement;
		}
	}

}
void ProcessBulletsLifetime(float elapsedSec)
{
	bool foundBulletFired{ false };

	for (int bulletIndex{}; bulletIndex < g_MaxBulletsOnScreen; ++bulletIndex)
	{
		if (g_BulletLifetimes[bulletIndex] > 0.01f)
		{
			foundBulletFired = true;
			g_BulletLifetimes[bulletIndex] -= elapsedSec;
		}


	}
	g_IsBulletFired = foundBulletFired;
}


//------------------------------------------ GAMEPLAY FUNCTIONS
void ProcessContinuousLeftMouse()
{
	if (g_HoldingLeftMouse)
	{
		if (g_Levels.firerate >= g_MaxLevels.firerate)
		{
			AddBulletEntry();
		}


	}
}

void AwardPlayerPoints(int points)
{
	g_Player.points += points;
	LoadPointsStatTexture();
}
void UpgradePlayerDamage()
{

	const int basePrice{ g_BasePrices.damage };
	const int currentPrice{ g_CurrentPrices.damage };

	const int currentLevel{ g_Levels.damage };
	const int maxLevel{ g_MaxLevels.damage };

	if ((g_Player.points < currentPrice) || (currentLevel >= maxLevel))
	{
		return;
	}
	
	const float damageIncrease{ 6.f };

	g_Player.points -= currentPrice;
	g_Player.bulletDamage += damageIncrease;
	++g_Levels.damage;

	const int newPrice{
		basePrice + (basePrice * (currentLevel * currentLevel)) / 3
	};

	g_CurrentPrices.damage = newPrice;
	
	LoadDamageStatTexture();
	LoadPointsStatTexture();
}
void UpgradePlayerRegeneration()
{
	const int basePrice{ g_BasePrices.regeneration };
	const int currentPrice{ g_CurrentPrices.regeneration };

	const int currentLevel{ g_Levels.regeneration };
	const int maxLevel{ g_MaxLevels.regeneration };

	if ((g_Player.points < currentPrice) || currentLevel >= maxLevel)
	{
		return;
	}

	if (currentLevel == 0)
	{
		g_CanPlayerRegen = true;
	}

	const float regenIncrease{ 1.f };

	g_Player.points -= currentPrice;
	g_Player.regeneration += regenIncrease;
	++g_Levels.regeneration;

	
	const int newPrice{
	basePrice + (basePrice * (currentLevel * currentLevel) / 5)
	};

	g_CurrentPrices.regeneration = newPrice;

	LoadRegenerationStatTexture();
	LoadPointsStatTexture();

}
void UpgradePlayerThorns()
{
	const int basePrice{ g_BasePrices.thorns };
	const int currentPrice{ g_CurrentPrices.thorns };

	const int currentLevel{ g_Levels.thorns };
	const int maxLevel{ g_MaxLevels.thorns };

	if ((g_Player.points < currentPrice) || currentLevel >= maxLevel)
	{
		return;
	}

	const float thornsIncrease{ 8.f };

	g_Player.points -= currentPrice;
	g_Player.thornsDamage += thornsIncrease; 
	++g_Levels.thorns;


	const int newPrice{
		basePrice + (basePrice * (currentLevel * currentLevel)) / 3
	};

	g_CurrentPrices.thorns = newPrice;

	LoadThornsStatTexture(); 
	LoadPointsStatTexture();
}
void UpgradePlayerDefense()
{
	const int basePrice{ g_BasePrices.defense };
	const int currentPrice{ g_CurrentPrices.defense };

	const int currentLevel{ g_Levels.defense };
	const int maxLevel{ g_MaxLevels.defense };

	if ((g_Player.points < currentPrice) || currentLevel >= maxLevel)
	{
		return;
	}


	const float defenseIncrease{ 10.f };

	g_Player.points -= currentPrice;
	g_Player.defense += defenseIncrease;
	++g_Levels.defense;


	const int newPrice{
	basePrice + (basePrice * (currentLevel * currentLevel)) / 4
	};

	g_CurrentPrices.defense = newPrice;

	LoadDefenseStatTexture();
	LoadPointsStatTexture();
}
void UpgradePlayerSpeed()
{
	const int basePrice{ g_BasePrices.speed };
	const int currentPrice{ g_CurrentPrices.speed };

	const int currentLevel{ g_Levels.speed };
	const int maxLevel{ g_MaxLevels.speed };
	if ((g_Player.points < currentPrice) || currentLevel >= maxLevel)
	{
		return;
	}

	g_Player.points -= currentPrice;

	const int newPrice{
	basePrice + (basePrice * (currentLevel * currentLevel) / 3)
	};

	g_CurrentPrices.speed = newPrice;

	const float speedIncrease{ 15.f };
	g_Player.speed += speedIncrease;
	++g_Levels.speed;

	LoadSpeedStatTexture();
	LoadPointsStatTexture();
}
void UpgradePlayerBulletSize()
{
	const int basePrice{ g_BasePrices.bulletSize };
	const int currentPrice{ g_CurrentPrices.bulletSize };

	const int currentLevel{ g_Levels.bulletSize };
	const int maxLevel{ g_MaxLevels.bulletSize };
	if ((g_Player.points < currentPrice) || currentLevel >= maxLevel)
	{
		return;
	}

	g_Player.points -= currentPrice;

	const int newPrice{
	basePrice + (basePrice * (currentLevel * currentLevel)) / 4
	};

	g_CurrentPrices.bulletSize = newPrice;

	const float bulletSizeIncrease{ 2.f };
	g_Player.bulletSize += bulletSizeIncrease;
	++g_Levels.bulletSize;

	LoadBulletSizeStatTexture();
	LoadPointsStatTexture();
}
void UpgradePlayerFirerate()
{
	const int basePrice{ g_BasePrices.firerate };
	const int currentPrice{ g_CurrentPrices.firerate };

	const int currentLevel{ g_Levels.firerate };
	const int maxLevel{ g_MaxLevels.firerate };

	if ((g_Player.points < currentPrice) || currentLevel >= maxLevel)
	{
		return;
	}

	g_Player.points -= currentPrice;

	const int newPrice{
	basePrice + (basePrice * (currentLevel * currentLevel))
	};

	g_CurrentPrices.firerate = newPrice;

	const float firerateDecrease{ 0.05f };

	g_Player.firerate -= firerateDecrease;
	++g_Levels.firerate;

	LoadFirerateStatTexture();
	LoadPointsStatTexture();
}

void PressedUpgradeButton()
{

	const float positionX{ g_WindowWidth / 2 };
	const float positionY{ g_WindowHeight * 0.07f };
	const float pricePadding{ 20.f }; 
	const float statPadding{ 10.f };
	//------------------------- Must ALL be constant for Drawing!

	for (int idx{}; idx < g_AmountPlayerStats; ++idx)
	{
		const Point2f pointOne{
			positionX - (g_Stats[idx].width / 2) + g_Stats[idx].width + pricePadding,
			positionY + (g_Stats[idx].height * idx) + statPadding
		};

		const Point2f pointTwo
		{
			pointOne.x + g_UpgradeCosts[idx].width,
			pointOne.y + g_UpgradeCosts[idx].height
		};

		const bool inbetweenHorizontal{ pointOne.x <= g_MousePosition.x && g_MousePosition.x <= pointTwo.x };
		const bool inbetweenVertical{ pointOne.y <= g_MousePosition.y && g_MousePosition.y <= pointTwo.y };

		if (inbetweenHorizontal && inbetweenVertical)
		{
			UpgradePlayerStat(idx);
			//std::cout << "Pressed the button with index; " << idx << "\n";
			return;
		}
	}
}
void UpgradePlayerStat(int statIndex)
{
	const StatOrder upgradedStat{ static_cast<StatOrder>(statIndex) };

	switch (upgradedStat)
	{
	case StatOrder::damage:
		UpgradePlayerDamage();
		break;
	case StatOrder::regeneration:
		UpgradePlayerRegeneration();
		break;
	case StatOrder::thorns:
		UpgradePlayerThorns();
		break;
	case StatOrder::defense:
		UpgradePlayerDefense();
		break;
	case StatOrder::speed:
		UpgradePlayerSpeed();
		break;
	case StatOrder::firerate:
		UpgradePlayerFirerate();
		break;
	case StatOrder::bulletSize:
		UpgradePlayerBulletSize();
		break;
		 
	default:
		break;
	}
}

void AddBossEnemy(int enemyIndex, std::string& bossName)
{
	if (g_BossesSpawned >= g_MaxBossEnemies) //Renam
	{
		return;
	}

	const Color4f bossNameColor{ 1.f, 1.f, 1.f, 0.6f };
	const int fontSize{ 24 };


	if (g_BossNameTextures[g_BossesSpawned].width != 0)
	{
		utils::DeleteTexture(g_BossNameTextures[g_BossesSpawned]);
	}
	utils::TextureFromString(bossName, g_BossFont, fontSize, bossNameColor, g_BossNameTextures[g_BossesSpawned]);
	
	g_BossEnemies[g_BossesSpawned] = enemyIndex;
	++g_BossesSpawned;
}
void RemoveBossTag(EnemyTypes& givenType)
{

	switch (givenType)
	{
	case EnemyTypes::heavyZombie:
		g_HeavyZombieData.isBoss = false;
		break;

	case EnemyTypes::chunkyZombie:
		g_ChunkyZombieData.isBoss = false;
		break;

	case EnemyTypes::speedyChunkyZombie:
		g_SpeedyChunkyZombieData.isBoss = false;
		break;

	default:
		break;
	}
}	

void AddSpecialEnemy(int enemyIndex)
{

	if (g_AmountSpecialEnemies >= g_MaxSpecialEnemies)
	{
		return;
	}

	const float startCooldown{ 8.f };

	g_SpecialEnemies[g_AmountSpecialEnemies] = enemyIndex;
	g_CooldownsSpecialEnemies[g_AmountSpecialEnemies] = startCooldown;

	++g_AmountSpecialEnemies;

}
void ProcessSpecialEnemyCooldowns(float elapsedSec)
{

	if (g_AmountSpecialEnemies <= 0)
	{
		return;
	}

	for (int idx{}; idx < g_AmountSpecialEnemies; ++idx)
	{
		const int enemyIndex{ g_SpecialEnemies[idx] };
		if (enemyIndex != -1)
		{
			bool isEnemySpawned{ g_pCurrentSpawnedEnemies[enemyIndex] };
			if (isEnemySpawned)
			{
				float& cooldownSpecialEnemy{ g_CooldownsSpecialEnemies[idx] };
				if (cooldownSpecialEnemy > 0.0001f)
				{
					cooldownSpecialEnemy -= elapsedSec;
				}
				else
				{	
					Enemy& currentSpecialEnemy{ g_pCurrentLoadedEnemies[enemyIndex] };

					const bool toggledAbility{ !currentSpecialEnemy.isUsingAbility };
					currentSpecialEnemy.isUsingAbility = toggledAbility;

					ActivateSpecialEnemyAbility(currentSpecialEnemy);
					g_CooldownsSpecialEnemies[idx] = g_SpecialEnemyCooldown;

					
			
				}

			}

			
		}
	}
}
void ActivateSpecialEnemyAbility(Enemy& givenEnemy)
{
	if (givenEnemy.isEnraged) // Now check what special ability they have!
	{
		ToggleEnragedZombie(givenEnemy);
	}
}

void ToggleEnragedZombie(Enemy& givenEnemy)
{
	const float damageMultiplier{ 2.f };
	const float speedMultiplier{ 3.f };
	if (givenEnemy.isUsingAbility)
	{
		givenEnemy.damage *= damageMultiplier;
		givenEnemy.speed *= speedMultiplier;
		givenEnemy.aimingForPlayer = false;
	}
	else
	{
		givenEnemy.damage /= damageMultiplier;
		givenEnemy.speed /= speedMultiplier;
		givenEnemy.aimingForPlayer = true;
	}
}

//------------------------------------------ UI FUNCTIONS
void ToggleStatScreen()
{
	if (g_GameState == GameStates::inStart || g_GameState == GameStates::gameEnded)
	{
		return;
	}

	if (g_GameState == GameStates::resumed)
	{
		g_GameState = GameStates::checkingStats;
	}
	else
	{
		g_GameState = GameStates::resumed;
	}
	
}
void DisableStartScreen()
{
	if (g_GameState == GameStates::inStart)
	{
		g_GameState = GameStates::resumed;
	}
}
void ProcessUiCooldowns(float elapsedSec)
{
	if (g_GameState == GameStates::inStart)
	{
		const float updatedTimer{ g_FlashPlayButtonTimer + elapsedSec };
		if (g_FlashPlayButtonCooldown - updatedTimer < 0.0001f)
		{
			g_FlashPlayButtonTimer = 0.f;
			g_CanFlashPlayButton = !g_CanFlashPlayButton;
		}
		else
		{
			g_FlashPlayButtonTimer = updatedTimer;
		}

	}
}

void LoadPointsStatTexture()
{
	const std::string fontName{ "wave.ttf" };
	const float fontSize{ 30.f };
	const Color4f pointsColor{ 0.5f, 0.6f, 0.f, 1.f };

	if (g_PointsTexture.width != 0)
	{
		utils::DeleteTexture(g_PointsTexture);
	}

	const std::string pointsMessage{ "Points: " + std::to_string(static_cast<int>(g_Player.points)) };
	utils::TextureFromString(pointsMessage, fontName, fontSize, pointsColor, g_PointsTexture);

}
void LoadUpgradeTextures()
{
	LoadPointsStatTexture();
	LoadDamageStatTexture();
	LoadRegenerationStatTexture();
	LoadThornsStatTexture();
	LoadDefenseStatTexture();
	LoadSpeedStatTexture();
	LoadBulletSizeStatTexture();
	LoadFirerateStatTexture();
}
void LoadDamageStatTexture()
{

	const int currentLevel{ g_Levels.damage };
	const int maxLevel{ g_MaxLevels.damage };


	const int currentPrice{ g_CurrentPrices.damage };
	const int statValue{ static_cast<int>(g_Player.bulletDamage) };
	
	const Color4f damageColor{ 0.8f, 0.f, 0.f, 1.f };
	const Color4f priceColor{ 0.13f, 0.55f, 0.34f, 1.f };

	std::string statMessage{ };
	std::string priceMessage{ };
	statMessage.reserve(50);

	const int textureIndex{ static_cast<int>(StatOrder::damage) };

	if (g_Stats[textureIndex].width != 0)
	{
		utils::DeleteTexture(g_Stats[textureIndex]);
		utils::DeleteTexture(g_UpgradeCosts[textureIndex]);
		g_UpgradeCosts[textureIndex].width = 0;
	}

	std::string level{"MAX"};
	if (currentLevel < maxLevel)
	{
		level = std::to_string(currentLevel);

		const std::string price{ std::to_string(currentPrice) };
		priceMessage = "Cost: " + price;
		utils::TextureFromString(priceMessage, g_StatsFont, g_FontSize, g_PriceColor, g_UpgradeCosts[textureIndex]);
	}

	const std::string stat{ std::to_string(statValue) };
	statMessage += "LVL " + level;
	statMessage += " Damage: " + stat;

	utils::TextureFromString(statMessage, g_StatsFont, g_FontSize, damageColor, g_Stats[textureIndex]);
}
void LoadRegenerationStatTexture()
{
	const Color4f regenColor{ 0.4f, 0.f, 0.4f, 1.f };

	const int currentLevel{ g_Levels.regeneration };
	const int maxLevel{ g_MaxLevels.regeneration };


	const int currentPrice{ g_CurrentPrices.regeneration };
	const int statValue{ static_cast<int>(g_Player.regeneration) };


	std::string statMessage{};
	std::string priceMessage{};

	const int textureIndex{ static_cast<int>(StatOrder::regeneration) };

	statMessage.reserve(50);
	if (g_Stats[textureIndex].width != 0)
	{
		utils::DeleteTexture(g_Stats[textureIndex]);
		utils::DeleteTexture(g_UpgradeCosts[textureIndex]);
		g_UpgradeCosts[textureIndex].width = 0;
	}

	std::string level{ "MAX" };
	if (currentLevel < maxLevel)
	{
		level = std::to_string(static_cast<int>(currentLevel));
		const std::string price{ std::to_string(currentPrice) };

		priceMessage = "Cost: " + price;
		utils::TextureFromString(priceMessage, g_StatsFont, g_FontSize, g_PriceColor, g_UpgradeCosts[textureIndex]);
	}

	const std::string stat{ std::to_string(statValue) };

	statMessage += "LVL " + level;
	statMessage += " Regeneration: " + stat;
	

	utils::TextureFromString(statMessage, g_StatsFont, g_FontSize, regenColor, g_Stats[textureIndex]);

}
void LoadThornsStatTexture()
{
	const Color4f thornsColor{ 0.4f, 0.6f, 0.2f, 1.f };

	const int currentLevel{ g_Levels.thorns };
	const int maxLevel{ g_MaxLevels.thorns };


	const int currentPrice{ g_CurrentPrices.thorns };
	const int statValue{ static_cast<int>(g_Player.thornsDamage) };

	std::string statMessage{};
	std::string priceMessage{};

	statMessage.reserve(50);
	const int textureIndex{ static_cast<int>(StatOrder::thorns) };

	if (g_Stats[textureIndex].width != 0)
	{
		utils::DeleteTexture(g_Stats[textureIndex]);
		utils::DeleteTexture(g_UpgradeCosts[textureIndex]);
		g_UpgradeCosts[textureIndex].width = 0;
	}

	std::string level{ "MAX" };
	if (currentLevel < maxLevel)
	{
		level = std::to_string(currentLevel);
		const std::string price{ std::to_string(currentPrice) };

		priceMessage = "Cost: " + price;
		utils::TextureFromString(priceMessage, g_StatsFont, g_FontSize, g_PriceColor, g_UpgradeCosts[textureIndex]);
	}

	const std::string stat{ std::to_string(statValue) };

	statMessage += "LVL " + level;
	statMessage += " Thorns: " + stat;

	utils::TextureFromString(statMessage, g_StatsFont, g_FontSize, thornsColor, g_Stats[textureIndex]);
}
void LoadDefenseStatTexture()
{
	const Color4f defenseColor{ 0.3f, 0.3f, 0.3f, 1.f };

	const int currentLevel{ g_Levels.defense };
	const int maxLevel{ g_MaxLevels.defense };


	const int currentPrice{ g_CurrentPrices.defense };
	const int statValue{ static_cast<int>(g_Player.defense) };

	std::string statMessage{};
	std::string priceMessage{};

	statMessage.reserve(50);
	const int textureIndex{ static_cast<int>(StatOrder::defense) };

	if (g_Stats[textureIndex].width != 0)
	{
		utils::DeleteTexture(g_Stats[textureIndex]);
		utils::DeleteTexture(g_UpgradeCosts[textureIndex]);
		g_UpgradeCosts[textureIndex].width = 0;
	}

	std::string level{ "MAX" };
	if (currentLevel < maxLevel)
	{
		level = std::to_string(currentLevel);
		const std::string price{ std::to_string(currentPrice) };

		priceMessage = "Cost: " + price;
		utils::TextureFromString(priceMessage, g_StatsFont, g_FontSize, g_PriceColor, g_UpgradeCosts[textureIndex]);
	}
	const std::string stat{ std::to_string(statValue) };

	statMessage += "LVL " + level;
	statMessage += " Defense: " + stat + "%";

	utils::TextureFromString(statMessage, g_StatsFont, g_FontSize, defenseColor, g_Stats[textureIndex]);
}
void LoadSpeedStatTexture()
{
	
	const Color4f speedColor{ 0.f, 0.f, 0.7f, 1.f };

	const int currentLevel{ g_Levels.speed };
	const int maxLevel{ g_MaxLevels.speed };


	const int currentPrice{ g_CurrentPrices.speed };
	const int statValue{ static_cast<int>(g_Player.speed) };

	std::string statMessage{};
	std::string priceMessage{};

	statMessage.reserve(50);
	const int textureIndex{ static_cast<int>(StatOrder::speed) };
	if (g_Stats[textureIndex].width != 0)
	{
		utils::DeleteTexture(g_Stats[textureIndex]);
		utils::DeleteTexture(g_UpgradeCosts[textureIndex]);
		g_UpgradeCosts[textureIndex].width = 0;
	}

	std::string level{ "MAX" };
	if (currentLevel < maxLevel)
	{
		level = std::to_string(currentLevel);

		const std::string price{ std::to_string(currentPrice) };

		priceMessage = "Cost: " + price;
		utils::TextureFromString(priceMessage, g_StatsFont, g_FontSize, g_PriceColor, g_UpgradeCosts[textureIndex]);
	}

	const std::string stat{ std::to_string(statValue) };

	statMessage += "LVL " + level;
	statMessage += " Speed: " + stat;
	
	utils::TextureFromString(statMessage, g_StatsFont, g_FontSize, speedColor, g_Stats[textureIndex]);

}
void LoadFirerateStatTexture()
{
	const Color4f firerateColor{ 0.4f, 0.4f, 0.1f, 1.f };

	const int currentLevel{ g_Levels.firerate };
	const int maxLevel{ g_MaxLevels.firerate };


	const int currentPrice{ g_CurrentPrices.firerate };
	const float statValue{ g_Player.firerate };

	std::string statMessage{};
	std::string priceMessage{};

	const int textureIndex{ static_cast<int>(StatOrder::firerate)};
	statMessage.reserve(50);

	if (g_Stats[textureIndex].width != 0)
	{
		utils::DeleteTexture(g_Stats[textureIndex]);
		utils::DeleteTexture(g_UpgradeCosts[textureIndex]);
		g_UpgradeCosts[textureIndex].width = 0;
	}
	
	std::string level{ "MAX" };
	if (currentLevel < maxLevel)
	{
		level = std::to_string(currentLevel);
		const std::string price{ std::to_string(currentPrice) };

		priceMessage = "Cost: " + price;
		utils::TextureFromString(priceMessage, g_StatsFont, g_FontSize, g_PriceColor, g_UpgradeCosts[textureIndex]);
	}
	
	std::string stat{ std::to_string(statValue)};

	const int precision{ 4 };
	stat.resize(precision);

	statMessage += "LVL " + level;
	statMessage += " Firerate: " + stat;

	utils::TextureFromString(statMessage, g_StatsFont, g_FontSize, firerateColor, g_Stats[textureIndex]);

}
void LoadBulletSizeStatTexture()
{
	const Color4f bulletSizeColor{ 0.8f, 0.4f, 0.f, 1.f };

	const int currentLevel{ g_Levels.bulletSize };
	const int maxLevel{ g_MaxLevels.bulletSize };


	const int currentPrice{ g_CurrentPrices.bulletSize };
	const int statValue{ static_cast<int>(g_Player.bulletSize) };

	std::string statMessage{};
	std::string priceMessage{};

	const int textureIndex{ static_cast<int>(StatOrder::bulletSize) };
	statMessage.reserve(50);
	if (g_Stats[textureIndex].width != 0)
	{
		utils::DeleteTexture(g_Stats[textureIndex]);
		utils::DeleteTexture(g_UpgradeCosts[textureIndex]);
		g_UpgradeCosts[textureIndex].width = 0;
	}

	std::string level{ "MAX" };
	if (currentLevel < maxLevel)
	{
		level = std::to_string(currentLevel);
		const std::string price{ std::to_string(currentPrice) };

		priceMessage = "Cost: " + price;
		utils::TextureFromString(priceMessage, g_StatsFont, g_FontSize, g_PriceColor, g_UpgradeCosts[textureIndex]);
	}

	const std::string stat{ std::to_string(statValue) };

	statMessage += "LVL " + level;
	statMessage += " Bullet Size: " + stat;

	utils::TextureFromString(statMessage, g_StatsFont, g_FontSize, bulletSizeColor, g_Stats[textureIndex]);
}

void LoadStartScreen()
{
	const std::string titlePath{ "assets/screens/Title.png" };
	const std::string playPath{ "assets/screens/Play.png" };
	
	utils::TextureFromFile(titlePath, g_TitleScreen);
	utils::TextureFromFile(playPath, g_PlayButton);
}
void LoadEndScreen(bool playerWon)
{
	const int fontSize{ 40 };
	const std::string fontName{ "wave.ttf" };

	std::string endMessage{};
	Color4f messageColor{};
	endMessage.reserve(9); // "You died." is the largest thing it'll be
	if (playerWon)
	{
		endMessage = "You won!";
		messageColor = Color4f{ 0.6f, 0.6f, 0.f, 1.f };
	}
	else
	{
		endMessage = "You died.";
		messageColor = Color4f{ 0.6f, 0.f, 0.f, 1.f };
	}

	utils::TextureFromString(endMessage, fontName, fontSize, messageColor, g_EndScreenMessage);

	// Add logistic stats after like Kills: , Bullets Shot: Damage Taken:
	// Would be cool
	Mix_PlayMusic(g_pVictoryTheme, -1);
	Mix_VolumeMusic(25);

	LoadGameStatistics();


}
void LoadGameStatistics()
{
	const Color4f statColor{ 0.f, 0.f, 0.f, 1.f };
	for (int i{}; i < g_AmountGameStats; ++i)
	{
		TypeGameStatistics statType{ static_cast<TypeGameStatistics>(i) };
		int statValue{};
		std::string message{};
		message.reserve(100);

		GetGameStat(statType, statValue, message);
		message += std::to_string(statValue);

		utils::TextureFromString(message, g_StatsFont, g_FontSize, statColor, g_GameStatisticTextures[i]);
	}
}
void GetGameStat(TypeGameStatistics& givenType, int& value, std::string& beginMessage)
{
	switch (givenType)
	{
	case TypeGameStatistics::damageTaken:
		value = static_cast<int>(g_GameStats.damageTaken);
		beginMessage = "Damage Taken: ";
		break;
	case TypeGameStatistics::timeTaken:
		value = static_cast<int>(g_GameStats.timeTaken);
		beginMessage = "Time Taken (in seconds): ";
		break;
	case TypeGameStatistics::waveEnded:
		value = g_GameStats.waveEnded;
		beginMessage = "Ended at wave: ";
		break;
	case TypeGameStatistics::bulletsShot:
		value = g_GameStats.bulletsShot;
		beginMessage = "Amount of bullets shot: ";
		break;
	}
}


//------------------------------------------ DRAW
void DrawEnemies()
{
	if (g_pCurrentLoadedEnemies == nullptr)
	{
		return;
	}

	const float hitboxWidth{4.f};
	//const int enemyAmount{ g_TotalEnemiesPerWave[g_CurrentWave]};

	for (int idx{}; idx < g_TotalEnemiesCurrentWave; ++idx)
	{
		if (g_pCurrentSpawnedEnemies[idx])
		{
			const Enemy& enemy{ g_pCurrentLoadedEnemies[idx] };
			if (enemy.health > 0.001f)
			{
				const float angleAdjust{ g_Pi / 2 };
				const RotRectf enemyRect
				{
					enemy.position,
					enemy.hitboxRadius * 1.5f,
					enemy.hitboxRadius * 1.5f,
					atan2f(enemy.direction.y, enemy.direction.x) - angleAdjust
				};
				DrawRotatingTexture(enemy.texture, enemyRect);

				 
				//SetColor(enemy.color);
				//DrawEllipse(enemy.position, enemy.hitboxRadius, enemy.hitboxRadius, hitboxWidth);

			}
		}

	}
}
void DrawMap() {


	const Rectf destinationRect
	{
		0.f,
		0.f,
		g_WindowWidth,
		g_WindowHeight
	};

	DrawTexture(g_BackgroundTexture, destinationRect);

}
void DrawPlayer()
{

	if (g_Player.health <= 0)
	{
		return;
	}

	const float textureScaler{ 2.f };

	const RotRectf playerRect
	{
		g_Player.position,
		g_Player.hitboxRadius * textureScaler,
		g_Player.hitboxRadius * textureScaler,
		atan2f(g_Player.lookDirection.y, g_Player.lookDirection.x) - g_Pi / 2
	};

	DrawRotatingTexture(g_PlayerTexture, playerRect);

	//const float lineWidth{ 4.f };

	//SetColor(g_Player.color);
	//DrawEllipse(
	//	g_Player.position,
	//	g_Player.hitboxRadius,
	//	g_Player.hitboxRadius,
	//	lineWidth
	//);
}
void DrawBullets()
{
	const Color4f bulletColor{ 1.f, 0.4f, 0.f, 0.7f };
	
	SetColor(bulletColor);

	for (int currentBulletIndex{}; currentBulletIndex < g_MaxBulletsOnScreen; ++currentBulletIndex)
	{
		if (g_BulletLifetimes[currentBulletIndex] > 0.001f)
		{
			const Bullet& bullet{ g_Bullets[currentBulletIndex] };

			const float angleAdjustment{ -g_Pi / 2 };
			
			const RotRectf bulletRect
			{
				bullet.position,
				bullet.size * 10,
				bullet.size * 10,
				atan2f(bullet.movementDirection.y, bullet.movementDirection.x) + angleAdjustment
			};

			DrawRotatingTexture(bullet.texture, bulletRect);

			//if (g_ShowHitbox)
			//{
			//	DrawEllipse(
			//		bullet.position,
			//		bullet.size,
			//		bullet.size
			//	);
			//}
		}
	}
}
void DisplayWave()
{
	const Point2f drawPosition{
		0.f,
		g_WindowHeight * 0.01f
	};
	utils::DrawTexture(g_WaveDisplay, drawPosition);
}
void DrawPlayerHealth()
{
	const Color4f healthColor{ 0.8f, 0.f, 0.f, 1.f };
	const Color4f backgroundColor{ 0.2f, 0.2f, 0.2f, 1.f };
	const Color4f outlineColor{ 0.8f, 0.8f, 0.8f, 1.f };
	const float outlineFatness{ 2.f };

	const float width{ g_WindowHeight * 0.6f };
	const float height{ g_WindowHeight * 0.05f };

	const Point2f drawPosition{
		g_WindowWidth / 2 - width / 2,
		g_WindowHeight * 0.925f
	};

	float fillWidth{ (g_Player.health / g_Player.maxHealth) * width };

	if (fillWidth < 0.001f)
	{
		fillWidth = 0.f;
	}

	// Background of the bar:
	SetColor(backgroundColor);
	FillRect(
		drawPosition,
		width,
		height
	);
	// Main healthBar
	SetColor(healthColor);
	FillRect(
		drawPosition,
		fillWidth,
		height
	);

	// Outline
	SetColor(outlineColor);
	DrawRect(
		drawPosition,
		width,
		height,
		outlineFatness
	);

}
void DisplayStatScreen()
{
	const float positionX{g_WindowWidth / 2};
	const float positionY{ g_WindowHeight * 0.07f };

	const float pricePadding{ 20.f }; // Must be constant for mouseDetection
	const float statPadding{ 10.f };
	for (int idx{}; idx < g_AmountPlayerStats; ++idx)
	{
		Point2f drawPosition{
			positionX - g_Stats[idx].width / 2,
			positionY + (g_Stats[idx].height * idx) + statPadding
		};
		utils::DrawTexture(g_Stats[idx], drawPosition);

		if (g_UpgradeCosts[idx].width != 0)
		{
			drawPosition.x += g_Stats[idx].width + pricePadding;
			utils::DrawTexture(g_UpgradeCosts[idx], drawPosition);
		}
	}

}
void DisplayPoints()
{
	const Point2f drawPosition{
	g_WindowWidth * 0.75f,
	g_WindowHeight * 0.01f
	};
	utils::DrawTexture(g_PointsTexture, drawPosition);
}
void DisplayBossBars()
{
	const Color4f healthColor{ 0.6f, 0.4f, 0.8f, 0.6f };
	const Color4f backgroundColor{ 0.2f, 0.2f, 0.2f, 0.6f };
	const Color4f outlineColor{ 0.8f, 0.8f, 0.8f, 0.6f };

	const float outlineFatness{ 2.f };
	const float width{ g_WindowHeight * 0.6f };
	const float height{ g_WindowHeight * 0.05f };

	const float bossUiPadding{ 20.f };
	const Point2f basePosition{
		g_WindowWidth / 2 - width / 2,
		g_WindowHeight * 0.05f
	};

	int validBossEnemies{};
	for (int bossIndex{}; bossIndex < g_MaxBossEnemies; ++bossIndex)
	{
		const int enemyIndex{ g_BossEnemies[bossIndex] };

		if (enemyIndex != -1)
		{
			
			const float health{ g_pCurrentLoadedEnemies[enemyIndex].health };

			if (health > 0.001f && g_pCurrentSpawnedEnemies[enemyIndex])
			{
				const float maxHealth{ g_pCurrentLoadedEnemies[enemyIndex].maxHealth };

				const float fillWidth{ (health / maxHealth) * width };
				Point2f drawPosition{
					basePosition.x,
					basePosition.y + (height + bossUiPadding) * validBossEnemies
				};

				// Background of the bar:
				SetColor(backgroundColor);
				FillRect(
					drawPosition,
					width,
					height
				);
				// Main healthBar
				SetColor(healthColor);
				FillRect(
					drawPosition,
					fillWidth,
					height
				);

				// Outline
				SetColor(outlineColor);
				DrawRect(
					drawPosition,
					width,
					height,
					outlineFatness
				);

				// Boss Name
				const float offsetX{ (width / 2) - g_BossNameTextures[validBossEnemies].width / 2 };
				const float offsetY{ g_BossNameTextures[validBossEnemies].height * 0.2f };
				drawPosition.x += offsetX;
				drawPosition.y -= offsetY;

				utils::DrawTexture(
					g_BossNameTextures[bossIndex],
					drawPosition
				);

				++validBossEnemies;
			}
		}

	}
}
void DisplayStartScreen()
{
	const float titleWidth{ g_WindowWidth * 0.4f };
	const float playWidth{ g_WindowWidth * 0.3f };

	const float titleHeight{ g_WindowHeight * 0.2f };
	const float playHeight{ g_WindowHeight * 0.06f };

	Rectf titleDestRect
	{
		(g_WindowWidth - titleWidth) / 2,
		g_WindowHeight * 0.1f,
		titleWidth,
		titleHeight
	};
	Rectf playDestRect
	{
		(g_WindowWidth - playWidth) / 2,
		g_WindowHeight * 0.5f,
		playWidth,
		playHeight
	};


	utils::DrawTexture(g_TitleScreen, titleDestRect);

	if (g_CanFlashPlayButton)
	{
		utils::DrawTexture(g_PlayButton, playDestRect);
	}

	//DrawLine(
	//	(g_WindowWidth - titleWidth) / 2 + titleWidth / 2,
	//	g_WindowHeight * 0.1f,
	//	(g_WindowWidth - playWidth) / 2 + playWidth / 2,
	//	g_WindowHeight * 0.5f
	//);

}
void DisplayEndScreen()
{
	const Point2f drawPosition{
		(g_WindowWidth - g_EndScreenMessage.width) / 2,
		(g_WindowHeight - g_EndScreenMessage.height) * 0.1f
	};
	utils::DrawTexture(g_EndScreenMessage, drawPosition);

	const Point2f baseDrawPosition{
			0.f,
			g_WindowHeight * 0.3f
	};

	const float uiPadding{ 5.f };

	for (int statIdx{}; statIdx < g_AmountGameStats; ++statIdx)
	{
		Point2f statDrawPosition{
			baseDrawPosition.x,
			baseDrawPosition.y + (g_GameStatisticTextures[statIdx].height + uiPadding) * statIdx
		};
		
		utils::DrawTexture(g_GameStatisticTextures[statIdx], statDrawPosition);
	}


}
void DrawCursor()
{
	const float cursorWidth{ 40.f };
	Rectf cursorRect
	{
		g_MousePosition.x - cursorWidth / 2,
		g_MousePosition.y - cursorWidth / 2,
		cursorWidth,
		cursorWidth
	};
	DrawTexture(g_CursorTexture, cursorRect);
}


//------------------------------------------ CLEANUP FUNCTIONS
void CleanupData()
{
	CleanupEnemyData();
	DeleteMapTextures();
	DeleteWaveDisplay();

	DeletePointsDisplay();
	DeleteUpgradeTextures();
	DeleteTexture(g_CursorTexture);

	DeleteStartScreenTextures();
	DeleteEndScreenTextures();

	CleanupAudio();
}
void CleanupEnemyData()
{
	if (g_pCurrentLoadedEnemies != nullptr)
	{
		delete[] g_pCurrentLoadedEnemies;
		g_pCurrentLoadedEnemies = nullptr;
	}

	if (g_pCurrentSpawnedEnemies != nullptr)
	{
		g_SpawnTimer = 0.f;
		g_NextBatchIndex = 0;
		delete[] g_pCurrentSpawnedEnemies;
		g_pCurrentSpawnedEnemies = nullptr;
	}

	ResetBossEnemies();
	ResetSpecialEnemies();
	DeleteEnemyTexture();

}
void DeletePlayerTexture()
{
	utils::DeleteTexture(g_PlayerTexture);
}
void DeleteBulletTexture()
{
	for (int idx{}; idx < g_MaxBulletsOnScreen; ++idx)
	{
		utils::DeleteTexture(g_Bullets[idx].texture);
	}
}
void DeleteEnemyTexture()
{
	if (g_pCurrentLoadedEnemies != nullptr)
	{
		for (int idx{}; idx < g_MaxEnemies; ++idx)
		{
			DeleteTexture(g_pCurrentLoadedEnemies[idx].texture);
		}
	}
}
void DeleteMapTextures() 
{
	DeleteTexture(g_BackgroundTexture);
}
void DeleteWaveDisplay()
{
	utils::DeleteTexture(g_WaveDisplay);
}
void DeletePointsDisplay()
{
	utils::DeleteTexture(g_PointsTexture);
}
void DeleteUpgradeTextures()
{
	for (int idx{}; idx < g_AmountPlayerStats; ++idx)
	{
		utils::DeleteTexture(g_Stats[idx]);
		utils::DeleteTexture(g_UpgradeCosts[idx]);
	}
}
void ResetBossEnemies()
{
	for (int idx{}; idx < g_MaxBossEnemies; ++idx)
	{
		g_BossEnemies[idx] = -1; //Makin' this invalid cause yuh
	}
	g_BossesSpawned = 0;
}
void ResetSpecialEnemies()
{
	for (int idx{}; idx < g_MaxSpecialEnemies; ++idx)
	{
		g_SpecialEnemies[idx] = -1; //Makin' this invalid cause yuh
		g_CooldownsSpecialEnemies[idx] = 0.f;
	}
	g_AmountSpecialEnemies = 0;
}
void DeleteStartScreenTextures()
{
	utils::DeleteTexture(g_TitleScreen);
	utils::DeleteTexture(g_PlayButton);
}
void DeleteEndScreenTextures()
{
	utils::DeleteTexture(g_EndScreenMessage);
}

void CleanupAudio()
{
	Mix_FreeMusic(g_pMainTheme);
	g_pMainTheme = nullptr;

	Mix_FreeChunk(g_pLaserSFX);
	g_pLaserSFX = nullptr;

	Mix_FreeChunk(g_pZombieGroanSFX);
	g_pZombieGroanSFX = nullptr;

	Mix_CloseAudio();

}

//------------------------------------------ COLLISION
void Collisions()
{
	// go chunk by chunk and solve collision enemy to enemy
	for (int chunk{}; chunk < g_CollisionChunks; ++chunk)
	{
		int enemiesToCheckCounter{};
		int arrEnemiesToCheck[g_MaxEnemies]{};

		// which enemy is in current chunk -> put enemy index in g_enemiesToCheck and add to counter(max)
		for (int enemyIndex{}; enemyIndex < g_TotalEnemiesCurrentWave; ++enemyIndex)
		{
			const Enemy enemy{ g_pCurrentLoadedEnemies[enemyIndex] };

			// check if enemy is spawned and alive
			if (enemy.health > 0.001f && g_pCurrentSpawnedEnemies[enemyIndex])
			{
				// check if enemy is in chunk
				if (IsObjectInChunk(enemy.position, enemy.hitboxRadius, chunk))
				{
					arrEnemiesToCheck[enemiesToCheckCounter] = enemyIndex;
					++enemiesToCheckCounter;
				}
			}
		}

		// check if bullets are hitting enemies and reduce enemy health
		SolveBulletCollisions(arrEnemiesToCheck, chunk, enemiesToCheckCounter);

		// check if enemies in tempArray are colliding and solve
		CheckEnemyToEnemyCollisions(arrEnemiesToCheck, enemiesToCheckCounter);

		// if player is in this chunk, solve player-enemy collisions
		if (IsObjectInChunk(g_Player.position, g_Player.hitboxRadius, chunk) && !g_GodMode)
		{
			for (int enemiesToCheckIdx{}; enemiesToCheckIdx < enemiesToCheckCounter; ++enemiesToCheckIdx)
			{
				const int enemyIdx{ arrEnemiesToCheck[enemiesToCheckIdx] };
				Enemy& enemy{ g_pCurrentLoadedEnemies[enemyIdx] };

				Player& player{ g_Player };

				if (AreEllipsesOverlapping(enemy.position, enemy.hitboxRadius, player.position, player.hitboxRadius))
				{
					SolveEnemyCollisions(player, enemy);
					
					if (!g_IsPlayerInvincible)
					{
					DamageEnemy(enemy, g_Player.thornsDamage);
					}

					DamagePlayer(enemy.damage);
				}
			}
		}
	}
}
void WallCollisions()
{
	
	//Check every enemy if they're in a wall and solve
	for (int idx{}; idx < g_TotalEnemiesCurrentWave; ++idx)
	{
		Enemy& enemy{ g_pCurrentLoadedEnemies[idx] };
		bool didEnemyCollide{};
		SolveWallCollisions(enemy.position, enemy.hitboxRadius, didEnemyCollide);

		if (didEnemyCollide)
		{
			if (enemy.isEnraged && enemy.isUsingAbility)
			{
				enemy.isUsingAbility = !enemy.isUsingAbility; // We toggle it from true to false
				ToggleEnragedZombie(enemy);
			}
		}

	}

	//Check if player is in a wall and solve
	if (!g_GodMode)
	{
		SolveWallCollisions(g_Player.position, g_Player.hitboxRadius);
	}
}
void SolveWallCollisions(Point2f& pos, float radius)
{
	bool unneededInfo{};
	SolveWallCollisions(pos, radius, unneededInfo);
}
void SolveWallCollisions(Point2f& pos, float radius, bool& collided)
{
	const float leftBorder{ (g_WindowWidth / g_GridCols) * g_WallThickness };
	const float rightBorder{ g_WindowWidth - leftBorder };

	const float topBorder{ (g_WindowHeight / g_GridRows) * g_WallThickness };
	const float bottomBorder{ g_WindowHeight - topBorder };

	if (pos.x - radius < leftBorder) //check leftside to border
	{
		collided = true;
		pos.x = leftBorder + radius;
	}
	else if (pos.x + radius > rightBorder) //check rightside to border
	{
		collided = true;
		pos.x = rightBorder - radius;
	}
	if (pos.y - radius < topBorder)	//check top to border
	{
		collided = true;
		pos.y = topBorder + radius;
	}
	else if (pos.y + radius > bottomBorder) //check bottom to border
	{
		collided = true;
		pos.y = bottomBorder - radius;
	}
}
bool IsObjectInChunk(const Point2f& pos, float radius, int chunk)
{
	const int chunkRow{ chunk % g_CollisionCols };
	const int chunkCol{ chunk / g_CollisionRows };

	const float chunkWidth{ g_WindowWidth / g_CollisionCols };
	const float chunkHeight{ g_WindowHeight / g_CollisionRows };

	const Point2f currentChunk
	{
		chunkCol * chunkWidth,
		chunkRow * chunkHeight
	};


	// Is object to left or to the right of chunk?
	const bool isInChunkX{ 
		pos.x - radius > (currentChunk.x + chunkWidth) || pos.x + radius < currentChunk.x };

	// is object above or below chunk?
	const bool isInChunkY{ 
		pos.y - radius > (currentChunk.y + chunkHeight) || pos.y + radius < currentChunk.y };

	// not to the left or right? and not above or below? return true (object is in chunk)
	return (!isInChunkX && !isInChunkY);

}
void CheckEnemyToEnemyCollisions(int pTempArray[], int checkCounter)
{
	//const int enemyAmount{ g_TotalEnemiesPerWave[g_CurrentWave] };

	//loop through enemies one by one
	for (int enemyToCheckIndex1{}; enemyToCheckIndex1 < checkCounter; ++enemyToCheckIndex1)
	{
		//loop through enemies to compare to enemy1
		for (int enemyToCheckIndex2{}; enemyToCheckIndex2 < checkCounter; ++enemyToCheckIndex2)
		{
			//check to see if they are not the same enemy
			if (enemyToCheckIndex1 != enemyToCheckIndex2)
			{
				const int enemy1Index{ pTempArray[enemyToCheckIndex1] };
				const int enemy2Index{ pTempArray[enemyToCheckIndex2] };

				Enemy& enemy1{ g_pCurrentLoadedEnemies[enemy1Index] };
				Enemy& enemy2{ g_pCurrentLoadedEnemies[enemy2Index] };

				// Are enemies Alive?
				if (!(enemy1.health < 0.001f || enemy2.health < 0.001f))
				{
					//Check if hitboxes are overlapping
					if (AreEllipsesOverlapping(enemy1.position, enemy1.hitboxRadius, enemy2.position, enemy2.hitboxRadius))
					{
						//Solve by seperating enemies
						SolveEnemyCollisions(enemy1, enemy2);
					}
				}
			}
		}

	}
}
void SolveEnemyCollisions(Enemy& enemy1, Enemy& enemy2)
{
	//Sum of the radius of both enemies (this is how far apart enemies must be from each other)
	const float sumRadii{ enemy1.hitboxRadius + enemy2.hitboxRadius };

	//Vector from enemy1 to enemy2 - gives us 1 direction and length
	Vector2d vector{ enemy2.position.x - enemy1.position.x, enemy2.position.y - enemy1.position.y };

	float length{ sqrtf(vector.x * vector.x + vector.y * vector.y) };

	//Normlize vector and subtract their current distance with the distand they must have
	Vector2d newVector{ vector.x / length, vector.y / length };
	const float newLength{ (sumRadii - GetDistance(enemy1.position, enemy2.position)) / 2 };
	newVector = Vector2d{ newVector.x * newLength, newVector.y * newLength };

	//Add vector to second enemy position
	enemy2.position.x += newVector.x;
	enemy2.position.y += newVector.y;

	//Add opposite direction vector for first enemy
	enemy1.position.x += -newVector.x;
	enemy1.position.y += -newVector.y;

}
void SolveEnemyCollisions(Player& player, Enemy& enemy)
{
	const float sumRadii{ player.hitboxRadius + enemy.hitboxRadius };

	Vector2d vector{ enemy.position.x - player.position.x, enemy.position.y - player.position.y };

	float length{ sqrtf(vector.x * vector.x + vector.y * vector.y) };

	Vector2d newVector{ vector.x / length, vector.y / length };
	const float newLength{ (sumRadii - GetDistance(player.position, enemy.position)) };
	newVector = Vector2d{ newVector.x * newLength, newVector.y * newLength };

	enemy.position.x += newVector.x;
	enemy.position.y += newVector.y;
}
void SolveBulletCollisions(int tempArray[], int chunk, int checkCounter)
{
	int bulletCounter{};
	int arrBulletsInChunk[g_MaxBulletsOnScreen]{};

	// Create Temporary Array with bullets in current chunk
	for (int bulletsToCheckIdx{}; bulletsToCheckIdx < g_MaxBulletsOnScreen; ++bulletsToCheckIdx)
	{
		if (g_BulletLifetimes[bulletsToCheckIdx] > 0.001f)
		{
			Bullet bullet{ g_Bullets[bulletsToCheckIdx] };
			if (IsObjectInChunk(bullet.position, bullet.size, chunk))
			{
				arrBulletsInChunk[bulletCounter] = bulletsToCheckIdx;
				++bulletCounter;
			}
		}
	}

	// Check if bullets in current chunk collide with enemies in current chunk
	for (int enemiesToCheckIdx{}; enemiesToCheckIdx < checkCounter; ++enemiesToCheckIdx)
	{	
		for (int bulletsToCheckIdx{}; bulletsToCheckIdx < bulletCounter; ++bulletsToCheckIdx)
		{
			const int enemyIdx{ tempArray[enemiesToCheckIdx] };
			Enemy& enemy{ g_pCurrentLoadedEnemies[enemyIdx] };

			const int bulletIdx{ arrBulletsInChunk[bulletsToCheckIdx] };
			Bullet& bullet{ g_Bullets[bulletIdx] };

			if (AreEllipsesOverlapping(enemy.position, enemy.hitboxRadius, bullet.position, bullet.size))
			{
				DamageEnemy(enemy, bullet.damage);
				g_BulletLifetimes[bulletIdx] = -1.f;
			}
		}
	}
}
 

//------------------------------------------ TEST 
void KillSomeone()
{

	//const int enemyAmount{ g_TotalEnemiesPerWave[g_CurrentWave] };

	for (int idx{}; idx < g_TotalEnemiesCurrentWave; ++idx)
	{
		g_pCurrentLoadedEnemies[idx].health = 0.f;
	}
}
void DrawPlayerDirection()
{
	if (g_Player.health <= 0)
	{
		return;
	}

	const float vectorLength{ 40.f };
	const Color4f vectorColor{ 0.8f, 0.f, 0.f, 0.7f };

	const Vector2d vector{ g_Player.lookDirection.x * vectorLength, g_Player.lookDirection.y * vectorLength };

	const Point2f endPoint{ g_Player.position.x + vector.x, g_Player.position.y + vector.y };

	SetColor(vectorColor);
	DrawLine(
		g_Player.position,
		endPoint,
		2.f
	);


}
void StatePlayerHealth()
{
	std::cout << "Player health rn is: " << g_Player.health << "\n";
};
void StatePlayerPoints()
{
	std::cout << "Player points rn is: " << g_Player.points << "\n";
};
void StatePlayerStats()
{
	std::cout << "Damage: " << g_Player.bulletDamage << " lvl:" << g_Levels.damage << "\n";
	std::cout << "Speed: " << g_Player.speed << " lvl:" << g_Levels.speed << "\n";
	std::cout << "Bullet Size: " << g_Player.bulletSize << " lvl:" << g_Levels.bulletSize << "\n";
}

//------------------------------------------ The mandatory thingy
void GiveInfo()
{
	std::cout
		<< "Welcome to Kebab Zombies! \n"
		<< "The goal of this game is to make it to end. \n"
		<< "There are around 30 waves of enemies and they get stronger as you go on!\n"
		<< "But feat not, you can also upgrade yourself too! Read below how\n"
		<< "============================================================================\n"
		<< "CONTROLS:\n"
		<< "To move you can use WASD on qwerty or ZQSD on azerty,\n"
		<< "To shoot you must click your Left Mouse Button,\n"
		<< "To access your upgrade menu press F\n"
		<< "============================================================================\n"
		<< "UPGRADES:\n"
		<< "The stats you can pick to upgrade; \n"
		<< "Damage: yeah how much damage you deal \n"
		<< "Regeneration: how much health you gain after 1.5 seconds\n"
		<< "Thorns: how much damage you deal when you yourself get damaged (aka uno reverse card lol)\n"
		<< "Defense: how much damage dealt to you is reduced, in percent!\n"
		<< "Speed: how fast you go per second, in pixel per second!\n"
		<< "Firerate: how fast you can shoot, has special property read below!!\n"
		<< "Bullet Size: how big your bullet is, yes this can get comically large lol\n"
		<< "============================================================================\n"
		<< "SPECIAL PROPERTIES:\n"
		<< "When maxing out firerate, instead of needing to click each time to shoot, you can instead hold the shoot button, wooo\n"
		<< "Some enemies have special abilities that you might encounter, so stay on guard!\n\n\n";
		

}

#pragma endregion