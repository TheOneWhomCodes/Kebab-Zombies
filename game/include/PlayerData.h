#pragma once

struct Player
{
	Color4f color{ 1.f, 0.4f, 0.7f, 1.f };
	int points{};
	float bulletDamage{ 8.f };
	float thornsDamage{};
	float defense{}; // In percent
	float speed{ 120.f };
	float bulletSize{ 10.f };
	float firerate{ 0.15f };
	float lifesteal{};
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
	lifesteal,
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
	int lifesteal{ 300 };
	int thorns{ 50 };
	int defense{ 200 };
	int speed{ 50 };
	int firerate{ 150 };
	int bulletSize{ 150 };
};

struct UpgradeLevels
{
	int damage{};
	int lifesteal{};
	int thorns{};
	int defense{};
	int speed{};
	int firerate{};
	int bulletSize{};
};

struct Bullet
{
	float damage{};
	float speed{};
	float size{};
	Point2f position{};
	Vector2d movementDirection{};
};

