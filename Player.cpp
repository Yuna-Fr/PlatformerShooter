#include <imgui.h>
#include "Player.hpp"
#include "Enemy.hpp"

Player::Player(std::shared_ptr<sf::Sprite> sprite, float x, float y) : Entity(sprite)
{
	sprite->setTextureRect(sf::IntRect(0, 0, FRAME_WIDTH, FRAME_HEIGHT));
	sprite->setScale(SCALE, SCALE);
	sprite->setOrigin(FRAME_WIDTH * 0.5, 25);

	setPosGrid(x, y);
	offsetY = 0.99f;
	syncPos();

	animSpeed = 0.08f;
}

void Player::update(double dt)
{
	if (isDead) return;

	double normaliziedDt = dt * 60.0f;

	if (!waitToDie && inputX != 0) // Get Input direction
	{
		isFacingRight = (inputX > 0) ? true : false;
		sprite->setScale(isFacingRight ? abs(SCALE) : -abs(SCALE), SCALE);
		directionX += inputX * normaliziedDt;
	}

	directionX += recoil;
	directionY += gravity * dt;

	directionX *= pow(frx, normaliziedDt);
	directionY *= pow(fry, normaliziedDt);
	recoil *= pow(frx, normaliziedDt);

	offsetX += directionX * dt;
	offsetY += directionY * dt;

	animate(dt);

	if (waitToDie) return;
	
	// Horizontal Movements
	if (offsetX > 1.0f || offsetX < 0.0f)
	{
		bool directionRight = (offsetX > 1.0f) ? true : false;
		int nextCx = directionRight ? cellX + 1 : cellX;

		if (g.hasCollision(nextCx + offsetX, cellY + offsetY) || g.hasCollision(nextCx + offsetX, cellY + offsetY - 1))
		{
			directionX = 0;
			offsetX = directionRight ? 0.99f : 0;
		}
		else
		{
			setGravity(true);

			if (directionRight)
			{
				cellX++;
				offsetX--;
			}
			else
			{
				cellX--;
				offsetX++;
			}
		}
	}

	// Vertical Movements
	if (directionY > 0)
	{
		bool hitGround = false;
		int currentCell = static_cast<int>(std::floor(cellX + offsetX));

		// if pos is between 2 cells, test the second one (to not fall through on an edge)
		if (cellX + offsetX != currentCell) 
		{
			int secondCell = currentCell + 1;
			hitGround = g.hasCollision(currentCell, cellY + offsetY) || g.hasCollision(secondCell, cellY + offsetY);
		}
		else
			hitGround = g.hasCollision(currentCell, cellY + offsetY);

		if (hitGround)
		{
			setGravity(false);
			jumping = false;
			directionY = 0;
			offsetY = 0.99f;
		}
		else if (offsetY > 1)
		{
			setGravity(true);
			cellY++;
			offsetY--;
		}
	}
	else if (directionY < 0) // Jump, No collision test to be able to jump through platforms
	{
		setGravity(true);

		while (offsetY < 0)
		{
			cellY--;
			offsetY++;
		}
	}

	syncPos();
}

#pragma region InputCallbacks

void Player::shoot()
{
	if (!shooting) 
	{
		g.spawnPlayerBullet(cellX + offsetX, cellY, isFacingRight);
		shooting = true;
	}

	recoil = isFacingRight ? -RECOIL_FORCE : RECOIL_FORCE;
}

void Player::jump()
{
	if (jumping) return;

	directionY -= 35;
	jumping = true;
	setGravity(true);
}

#pragma endregion

void Player::animate(float dt)
{
	int start;
	int end;
	
	animTimer += dt;

	if (animTimer >= animSpeed)
	{
		animTimer = 0.f;

		// Dies
		if (waitToDie)
		{
			animSpeed = 0.08f;
			start = DIE_S;
			end = DIE_E;
		}
		// Shoot
		else if (shooting) 
		{
			animSpeed = 0.04f;
			start = SHOOT_S;
			end = SHOOT_E;
		}
		// Idle in air
		else if (jumping)
		{
			animSpeed = 0.2f;
			start = IDLE_S;
			end = IDLE_E;
		}
		// Walk
		else if (std::abs(directionX) > 0.01f)
		{
			animSpeed = 0.08f;
			start = WALK_S;
			end = WALK_E;
		}
		// Idle
		else
		{
			animSpeed = 0.2f;
			start = IDLE_S;
			end = IDLE_E;
		}

		if (frame < start || frame >= end)
			frame = start;
		else if (frame <= end + 1)
			frame++;

		if (shooting && frame == SHOOT_E) shooting = false;
		else if (waitToDie && frame == DIE_E) isDead = true;
		
		sprite->setTextureRect({ frame * FRAME_WIDTH, 0, FRAME_WIDTH, FRAME_HEIGHT });
	}
}

bool Player::im()
{
	using namespace ImGui;

	bool chg = false;

	Value("isFacingRight", isFacingRight);
	Value("jumping", jumping);
	Value("cx", cellX);
	Value("cy", cellY);

	Value("rx", offsetX);
	Value("ry", offsetY);

	sf::Vector2i pix = getPosGrid();
	chg |= DragInt2("pix x/pix y", &pix.x, 1.0f, -2000, 2000);
	if (chg)
		setPosPixel(pix.x, pix.y);

	chg |= DragInt2("cx/cy", &cellX, 1.0f, -2000, 2000);

	sf::Vector2f coo = { cellX + offsetX, cellY + offsetY };
	bool chgCoo = DragFloat2("coo grid x/y", &coo.x, 1.0f, -2000, 2000);
	if (chgCoo)
		setPosGrid(coo.x, coo.y);

	chg |= DragFloat2("dx/dy", &directionX, 0.01f, -20, 20);
	chg |= DragFloat2("frx/fry", &frx, 0.001f, 0, 1);
	chg |= DragFloat("gravy/fry", &gravity, 0.001f, -2, 2);

	if (Button("reset"))
	{
		cellX = 3;
		cellY = 54;
		offsetX = 0.5f;
		offsetY = 0.99f;

		directionX = directionY = 0;
		jumping = false;
	}

	return chg || chgCoo;
}