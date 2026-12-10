#pragma once

enum class EnemyTypes
{
	zombie,
	speedyZombie,
	heavyZombie,
	chunkyZombie,
	enragedZombie,
	rusherZombie,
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
	int worthPoints{};
	float maxHealth{};
	float health{};
	float speed{};
	float damage{};
	float hitboxRadius{};
	Rectf spriteSize{}; 
	Point2f position{};
	Vector2d direction{};
	bool aimingForPlayer{ true };
	bool isBoss{};
	bool isEnraged{};
	bool isUsingAbility{};
};

struct Zombie {
	std::string name{ "Zombie" };
	EnemyTypes identifier{ EnemyTypes::zombie };
	Color4f color{ 0.180f, 0.800f, 0.443f, 1.f };
	Rectf spriteSize{};
	int worthPoints{ 5 };
	float hitboxRadius{ 20.f };
	float maxHealth{ 10.f };
	float speed{ 40.f }; //40 og
	float damage{ 8.f };
};
struct SpeedyZombie {
	std::string name{ "Speedy Zombie" };
	EnemyTypes identifier{ EnemyTypes::speedyZombie };
	Color4f color{ 0.05f, 0.12f, 0.35f, 1.f };
	Rectf spriteSize{};
	int worthPoints{ 3 };
	float hitboxRadius{ 15.f };
	float maxHealth{ 8.f };
	float speed{ 80.f };
	float damage{ 4.f };
};
struct HeavyZombie
{
	std::string name{ "Heavy Zombie" };
	EnemyTypes identifier{ EnemyTypes::heavyZombie };
	Color4f color{ 0.35f, 0.35f, 0.35f, 1.f };
	Rectf spriteSize{};
	int worthPoints{ 15 };
	float hitboxRadius{ 30.f };
	float maxHealth{ 30.f };
	float speed{ 30.f };
	float damage{ 12.f };
	bool isBoss{ true };
};

struct ChunkyZombie
{
	std::string name{ "Chunky Zombie" };
	EnemyTypes identifier{ EnemyTypes::chunkyZombie };
	Color4f color{ 0.502f, 0.502f, 0.f, 1.f };
	Rectf spriteSize{};
	int worthPoints{ 125 };
	float hitboxRadius{ 25.f };
	float maxHealth{ 300.f };
	float speed{ 65.f };
	float damage{ 30.f };
	bool isBoss{ true };
};

struct EnragedZombie
{
	std::string name{ "Enraged Zombie" };
	EnemyTypes identifier{ EnemyTypes::enragedZombie };
	Color4f color{ 0.4f, 0.f, 0.f, 1.f };
	Rectf spriteSize{};
	int worthPoints{ 50 };
	float hitboxRadius{ 25.f };
	float maxHealth{ 60.f };
	float speed{ 50.f };
	float damage{ 20.f };
	bool isEnraged{ true };
};

struct RusherZombie
{
	std::string name{ "Rusher" };
	EnemyTypes identifier{ EnemyTypes::rusherZombie };
	Color4f color{ 0.5f, 0.5f, 0.5f, 1.f };
	Rectf spriteSize{};
	int worthPoints{ 150 };
	float hitboxRadius{ 35.f };
	float maxHealth{ 500.f };
	float speed{ 150.f };
	float damage{ 50.f };
	bool isBoss{ true };
};