#pragma once

struct Player
{
	Color4f color{ 1.f, 0.4f, 0.7f, 1.f };
	int points{0};
	float bulletDamage{ 8.f };
	float thornsDamage{};
	float defense{}; // In percent
	float speed{ 120.f };
	float bulletSize{ 10.f };
	float firerate{ 0.4f };
	float regeneration{}; //GEDA
	float maxHealth{ 100.f };
	float health{ maxHealth };
	float hitboxRadius{ 20.f };
	Rectf spriteSize{};
	Point2f position{ };
	Vector2d movementDirection{};
	Vector2d lookDirection{};
};


enum class StatOrder
{
	damage,
	regeneration,
	thorns,
	defense,
	speed,
	firerate,
	bulletSize,
	size
};

struct UpgradePrices //base prices
{
	int damage{ 80 };
	int regeneration{ 200 };
	int thorns{ 50 };
	int defense{ 50 };
	int speed{ 50 };
	int firerate{ 75 };
	int bulletSize{ 40 };
};

struct UpgradeLevels
{
	int damage{};
	int regeneration{};
	int thorns{};
	int defense{};
	int speed{};
	int firerate{};
	int bulletSize{};
};

enum class TypeGameStatistics
{
	damageTaken,
	timeTaken,
	waveEnded,
	bulletsShot,
	size
};

struct GameStatistics
{
	float damageTaken{};
	float timeTaken{};
	int waveEnded{};
	int bulletsShot{};
	;
};

struct Bullet
{
	float damage{};
	float speed{};
	float size{};
	Point2f position{};
	Vector2d movementDirection{};
	utils::Texture texture{};
};

