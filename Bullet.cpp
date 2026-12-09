#include "Bullet.hpp"

Bullet::Bullet(std::shared_ptr<sf::Sprite> sprite, float x, float y, bool faceRight) : Entity(sprite)
{
	isFacingRight = faceRight;

	sprite->setTextureRect(IntRect(0, 0, FRAME_WIDTH, FRAME_HEIGHT));
	sprite->setScale(isFacingRight ? abs(SCALE) : -abs(SCALE), SCALE);
	sprite->setOrigin(0, FRAME_HEIGHT);

	setPosGrid(x, y);
	offsetY = 0.99f;
	syncPos();
}

void Bullet::update(double dt)
{
	if (isDead) return;

	if (waitToDie)
	{
		animate(dt);
		return;
	}

	directionX = (isFacingRight ? SPEED : -SPEED);
	offsetX += directionX * dt;

	if (offsetX > 1.0f || offsetX < 0.0f)
	{
		int nextCx = isFacingRight ? cellX + 1 : cellX - 1;
		float nextRx = isFacingRight ? offsetX - 1.f : offsetX + 1.f;

		if (g.hasCollision(nextCx + offsetX, cellY) || g.hasCollision(nextCx + offsetX, cellY - 1.f))
		{
			directionX = 0;
			waitToDie = true;
		}
		else
		{
			cellX = nextCx;
			offsetX = nextRx;
		}
	}

	syncPos();
}

bool Bullet::im() { return false; }

void Bullet::animate(float dt)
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