#include <imgui.h>
#include "Enemy.hpp"

Enemy::Enemy(std::shared_ptr<sf::Sprite> sprite, float x, float y) : Entity(sprite)
{
	sprite->setTextureRect(sf::IntRect(0, 0, FRAME_WIDTH, FRAME_HEIGHT));
	sprite->setScale(SCALE, SCALE);
	sprite->setOrigin(FRAME_WIDTH / 2, FRAME_HEIGHT - 2.f);

	setPosGrid(x, y);
	offsetY = 0.99f;
	syncPos();
}

void Enemy::update(double dt)
{
    directionX = (isFacingRight ? SPEED : -SPEED);
    directionY += gravity * dt;

	offsetX += directionX * dt;
    offsetY += directionY * dt;

    // Horizontal Movements
    if (offsetX > 1.0f || offsetX < 0.0f) 
    {
        int nextCx = isFacingRight ? cellX + 1 : cellX - 1;
        float nextRx = isFacingRight ? offsetX - 1.f : offsetX + 1.f;

        if (g.hasCollision(nextCx + offsetX, cellY) || g.hasCollision(nextCx + offsetX, cellY - 1.f))
        {
            directionX = 0;
            offsetX = isFacingRight ? 0.99f : 0;
            isFacingRight = !isFacingRight;
            sprite->setScale(isFacingRight ? abs(SCALE) : -abs(SCALE), SCALE);
        }
        else
        {
            setGravity(true);
            cellX = nextCx;
            offsetX = nextRx;
        }
    }

	if ((directionY > 0)) // if is falling
	{
		if (g.hasCollision(cellX + offsetX, cellY + offsetY))
		{
			setGravity(false);
			offsetY = 0.99f;
			directionY = 0;
		}
		else
		{
			setGravity(true);
			if (offsetY > 1)
			{
				offsetY--;
				cellY++;
			}
		}
	}

	syncPos();
	animate(dt);
}

void Enemy::animate(float dt)
{
	animTimer += dt;

	if (animTimer >= animSpeed)
	{
		animTimer = 0.f;
		frame = (frame + 1) % FRAME_COUNT;
		sprite->setTextureRect({ 0, frame * FRAME_HEIGHT, FRAME_WIDTH, FRAME_HEIGHT });
	}
}

bool Enemy::im()
{
    using namespace ImGui;

    Value("cx", cellX);
    Value("rx", offsetX);
    Value("cy", cellY);
    Value("ry", offsetY);
	Value("Enemy directionRight", isFacingRight);

    return true;
}

void Enemy::dies()
{
	Entity::dies();
	isDead = true;
}
