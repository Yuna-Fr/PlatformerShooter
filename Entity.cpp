#include "Entity.hpp"
#include "C.hpp"

Entity::Entity(std::shared_ptr<sf::Sprite> _sprite) : sprite(_sprite) {}

void Entity::dies()
{
	waitToDie = true;
}

void Entity::setPosPixel(float pixelX, float pixelY)
{
	cellX = pixelX / C::GRID_SIZE;
	cellY = pixelY / C::GRID_SIZE;

	offsetX = (pixelX - (cellX * C::GRID_SIZE)) / (float)C::GRID_SIZE;
	offsetY = (pixelY - (cellY * C::GRID_SIZE)) / (float)C::GRID_SIZE;

	syncPos();
}

void Entity::setPosGrid(float _cx, float _cy)
{
	cellX = (int)_cx;
	offsetX = _cx - cellX;

	cellY = (int)_cy;
	offsetY = _cy - cellY;

	syncPos();
}

void Entity::syncPos() 
{
	sf::Vector2f pos = { (cellX + offsetX) * C::GRID_SIZE, (cellY + offsetY) * C::GRID_SIZE };
	sprite->setPosition(pos);
}

void Entity::setGravity(bool on)
{
	if (on && gravity == 80 || !on && gravity == 0)
		return;

	gravity = on ? 80 : 0;
}

void Entity::draw(sf::RenderWindow& win)
{
	if (sprite)
		win.draw(*sprite);
}

sf::Vector2i Entity::getPosGrid()
{
	return sf::Vector2i((cellX + offsetX), (cellY + offsetY));
}