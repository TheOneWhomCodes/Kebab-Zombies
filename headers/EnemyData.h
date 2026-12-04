#pragma once

enum class EnemyTypes
{
	Zombie,
	SpeedyZombie,
	size
};

struct Vector2d
{
	float x;
	float y;
};

struct Enemy // to add a property, add it in structs; Enemy, your type, datakeeper, funcs: GetData, CreateEnemy
{
	std::string enemyName{};
	EnemyTypes identifier{};
	Color4f color{};
	float maxHealth{};
	float health{};
	float speed{};
	float damage{};
	float hitboxRadius{};
	Rectf spriteSize{}; 
	Point2f position{};
	Vector2d direction{};
};

struct Zombie {
	std::string name{ "Zombie" };
	EnemyTypes identifier{ EnemyTypes::Zombie };
	Color4f color{ 0.180f, 0.800f, 0.443f, 1.f };
	Rectf spriteSize{};
	float hitboxRadius{ 20.f };
	float maxHealth{ 10.f };
	float speed{ 35.f };
	float damage{ 8.f };
};
struct SpeedyZombie {
	std::string name{ "SpeedyZombie" };
	EnemyTypes identifier{ EnemyTypes::SpeedyZombie };
	Color4f color{ 0.05f, 0.12f, 0.35f, 1.f };
	Rectf spriteSize{};
	float hitboxRadius{ 15.f };
	float maxHealth{ 8.f };
	float speed{ 50.f };
	float damage{ 4.f };
};