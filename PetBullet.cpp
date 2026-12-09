#include "PetBullet.hpp"
#include "Enemy.hpp"
#include "C.hpp"

PetBullet::PetBullet(std::shared_ptr<sf::Sprite> sprite, float x, float y, const std::shared_ptr<Enemy>& target) : Entity(sprite)
{
	sprite->setTextureRect(IntRect(0, 0, FRAME_WIDTH, FRAME_HEIGHT));
	sprite->setScale(SCALE, SCALE);
	sprite->setOrigin(0, FRAME_HEIGHT);

	targetEnemy = target;
	setPosGrid(x, y);
	offsetY = 0.99f;
	syncPos();
}

void PetBullet::update(double dt)
{
	if (isDead) return;

	if (waitToDie) 
	{
		animate(dt);
		return;
	}

	auto enemy = targetEnemy.lock();
	if (!enemy)
	{
		waitToDie = true;
		return;
	}

	Vector2<int> targetPos = enemy->getPosGrid();

	if (targetPos.x == cellX && targetPos.y == cellY)
	{
		directionX = directionY = 0.0f;
		return;
	}

	directionX = (targetPos.x > cellX) ? SPEED : (targetPos.x < cellX ? -SPEED : 0.0f);
	directionY = (targetPos.y > cellY) ? SPEED : (targetPos.y < cellY ? -SPEED : 0.0f);

	offsetY += directionY * dt;
	offsetX += directionX * dt;

	if (offsetX > 1.0f) {
		offsetX--;
		cellX++;
	}
	else if (offsetX < 0.0f) {
		offsetX++;
		cellX--;
	}

	if (offsetY > 2.0f) {
		offsetY--;
		cellY++;
	}
	else if (offsetY < -1.0f) {
		offsetY++;
		cellY--;
	}

	float bx = (cellX + offsetX) * C::GRID_SIZE;
	float by = (cellY + offsetY) * C::GRID_SIZE;

	float tx = (enemy->cellX + enemy->offsetX) * C::GRID_SIZE;
	float ty = (enemy->cellY + enemy->offsetY) * C::GRID_SIZE;

	float angle = std::atan2((ty - by), (tx - bx)) * 180.f / 3.14f;

	sprite->setRotation(angle);

	syncPos();
}

bool PetBullet::im() { return false; }

void PetBullet::animate(float dt)
{
	animTimer += dt;

	if (animTimer >= animSpeed)
	{
		animTimer = 0.f;
		frame = frame + 1;
		sprite->setTextureRect({ frame * FRAME_WIDTH, 0, FRAME_WIDTH, FRAME_HEIGHT });

		if (frame == FRAME_COUNT)
			isDead = true;
	}
}