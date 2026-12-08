#pragma once

struct Player
{
	Color4f color{ 1.f, 0.4f, 0.7f, 1.f };
	int points{};
	float maxHealth{ 100.f };
	float health{ maxHealth };
	float speed{ 120.f };
	float hitboxRadius{ 20.f };
	Rectf spriteSize{};
	Point2f position{ };
	Vector2d movementDirection{};
	Vector2d lookDirection{};
	float bulletDamage{ 8.f };
	float bulletSize{ 10.f };
	float firerate{ 0.15f };
};

struct UpgradePrices //base prices
{
	int damage{100};
	int bulletSize{50};
	int speed{30};
};

struct UpgradeLevels
{
	int damage{};
	int bulletSize{};
	int speed{};
};

struct Bullet
{
	float damage{};
	float speed{};
	float size{};
	Point2f position{};
	Vector2d movementDirection{};
};

