#pragma once

#include "SFML/Graphics.hpp"
#include "Game.hpp"

namespace sf { class RenderWindow; }

class Entity
{
	public:
		Game&	g = *Game::instance;

		std::shared_ptr<sf::Sprite> sprite = 0;

		// Base coordinates
		int	cellX = 0;
		int	cellY = 0;
		float offsetX = 0;
		float offsetY = 0;

		// Movements
		float directionX = 0.f;
		float directionY = 0.f;
		float gravity = 80.f;

		bool isFacingRight = true;
		bool isDead = false;

		bool waitToDie = false;
		int frame = 0;
		float animTimer = 0.f;
		float animSpeed = 0.1f;

	public:
		Entity(std::shared_ptr<sf::Sprite> sprite);

		virtual void update(double dt) = 0;
		virtual bool im() = 0;
		virtual void dies();

		void setPosPixel(float px, float py);
		void setPosGrid(float cx, float cy);
		void syncPos();
		void setGravity(bool on);
		void draw(sf::RenderWindow& win);

		sf::Vector2i	getPosGrid();
};