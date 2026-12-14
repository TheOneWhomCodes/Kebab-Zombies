#pragma once

enum class EnemyTypes
{
	zombie,
	speedyZombie,
	heavyZombie,
	chunkyZombie,
	speedyChunkyZombie,
	enragedZombie,
	rusherZombie,
	tankOneZombie,
	tankTwoZombie,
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
	Point2f position{};
	Vector2d direction{};
	bool aimingForPlayer{ true };
	bool isBoss{};
	bool isEnraged{};
	bool isUsingAbility{};
	utils::Texture texture{};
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
	std::string path{ "assets/zombies/zombie-normal.png" };
};
struct SpeedyZombie {
	std::string name{ "Speedy Zombie" };
	EnemyTypes identifier{ EnemyTypes::speedyZombie };
	Color4f color{ 0.05f, 0.12f, 0.35f, 1.f };
	Rectf spriteSize{};
	int worthPoints{ 3 };
	float hitboxRadius{ 15.f };
	float maxHealth{ 8.f };
	float speed{ 110.f };
	float damage{ 4.f };
	std::string path{ "assets/zombies/zombie-speedy.png" };
};
struct HeavyZombie
{
	std::string name{ "Heavy Zombie" };
	EnemyTypes identifier{ EnemyTypes::heavyZombie };
	Color4f color{ 0.35f, 0.35f, 0.35f, 1.f };
	Rectf spriteSize{};
	int worthPoints{ 6 };
	float hitboxRadius{ 25.f };
	float maxHealth{ 30.f };
	float speed{ 30.f };
	float damage{ 12.f };
	bool isBoss{ true };
	std::string path{ "assets/zombies/zombie-heavy.png" };
};

struct ChunkyZombie
{
	std::string name{ "Chunky Zombie" };
	EnemyTypes identifier{ EnemyTypes::chunkyZombie };
	Color4f color{ 0.502f, 0.502f, 0.f, 1.f };
	Rectf spriteSize{};
	int worthPoints{ 50 };
	float hitboxRadius{ 27.f };
	float maxHealth{ 200.f };
	float speed{ 65.f };
	float damage{ 30.f };
	bool isBoss{ true };
	std::string path{ "assets/zombies/zombie-chunky.png" };
};

struct SpeedyChunkyZombie
{
	std::string name{ "Speedy Chunky" };
	EnemyTypes identifier{ EnemyTypes::speedyChunkyZombie };
	Color4f color{ 0.f, 0.502f, 0.502f, 1.f };
	Rectf spriteSize{};
	int worthPoints{ 40 };
	float hitboxRadius{ 26.f };
	float maxHealth{ 160.f };
	float speed{ 110.f };
	float damage{ 40.f };
	bool isBoss{ true };
	std::string path{ "assets/zombies/zombie-speedy-chunky.png" };

};
struct EnragedZombie
{
	std::string name{ "Enraged Zombie" };
	EnemyTypes identifier{ EnemyTypes::enragedZombie };
	Color4f color{ 0.4f, 0.f, 0.f, 1.f };
	Rectf spriteSize{};
	int worthPoints{ 60 };
	float hitboxRadius{ 25.f };
	float maxHealth{ 120.f };
	float speed{ 80.f };
	float damage{ 30.f };
	bool isEnraged{ true };
	bool isBoss{ true };
	std::string path{ "assets/zombies/zombie-enraged.png" };
};

struct RusherZombie
{
	std::string name{ "Rusher" };
	EnemyTypes identifier{ EnemyTypes::rusherZombie };
	Color4f color{ 0.5f, 0.5f, 0.5f, 1.f };
	Rectf spriteSize{};
	int worthPoints{ 75 };
	float hitboxRadius{ 35.f };
	float maxHealth{ 750.f };
	float speed{ 150.f };
	float damage{ 50.f };
	bool isBoss{ true };
	std::string path{ "assets/zombies/zombie-rusher.png" };
};

struct TankOneZombie
{
	std::string name{ "Tank I" };
	EnemyTypes identifier{ EnemyTypes::tankOneZombie };
	Color4f color{ 0.502f, 0.7f, 0.f, 1.f };
	Rectf spriteSize{};
	int worthPoints{ 100 };
	float hitboxRadius{ 50.f };
	float maxHealth{ 1500.f };
	float speed{ 80.f };
	float damage{ 75.f };
	bool isBoss{ true };
	std::string path{ "assets/zombies/zombie-tank-one.png" };
};

struct TankTwoZombie
{
	std::string name{ "Tank II" };
	EnemyTypes identifier{ EnemyTypes::tankTwoZombie };
	Color4f color{ 0.22f, 0.f, 0.1f, 1.f };
	Rectf spriteSize{};
	int worthPoints{ 150 };
	float hitboxRadius{ 45.f };
	float maxHealth{ 2500.f };
	float speed{ 120.f };
	float damage{ 80.f };
	bool isBoss{ true };
	bool isEnraged{ true };
	std::string path{ "assets/zombies/zombie-tank-two.png" };
};