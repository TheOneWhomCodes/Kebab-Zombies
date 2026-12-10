#pragma once

struct Player
{
	Color4f color{ 1.f, 0.4f, 0.7f, 1.f };
	int points{};
	float bulletDamage{ 8.f };
	float speed{ 120.f };
	float bulletSize{ 10.f };
	float firerate{ 0.15f };
	float maxHealth{ 100.f };
	float health{ maxHealth };
	float hitboxRadius{ 20.f };
	Rectf spriteSize{};
	Point2f position{ };
	Vector2d movementDirection{};
	Vector2d lookDirection{};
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

