#include <vector>
#include "Helper.h"
#include "RenderManager.h"
#include "DinosaurGame.h"
#include <iostream>

float DinosaurGame::GetGameVelocity(float dt)
{
	return Lerp(500.0f, 1000, GetGameTime(dt)/30.0f);
}
// return true if survived in this frame. return false if dead.


DinosaurGame::DinosaurGameStateUpdate DinosaurGame::UpdateGameState(bool jumpInput, bool crouchInput, float dt)
{
	bool dead = false;
	float pointUpdate = 0;

	// apply player input
	float gravityMult = 2;
	playerCrouchingThisFrame = false;
	if (crouchInput)
	{
		gravityMult = 5;
		if (playerYPos <= 0)
		{
			playerCrouchingThisFrame = true;
		}
	}
	if (jumpInput)
	{
		if (playerYPos <= 0)
		{
			playerYVelocity = 800;
		}
		gravityMult = 0.75f;
	}
	if (jumpInput && crouchInput)
	{
		gravityMult = 2;
	}

	playerYPos += playerYVelocity * dt;
	for (int i = obstacles.size()-1; i >= 0; i--)
	{
		float prevDistance = obstacles[i].distance;
		obstacles[i].distance -= dt * GetGameVelocity(dt);
		if (obstacles[i].distance < 0 && prevDistance >= 0)
		{
			switch (obstacles[i].obstacleType)
			{
			case AirObstacle:
				if (playerYPos > 100)
				{
					dead = true;
				}
				break;
			case GroundObstacle:
				if (playerYPos < 100)
				{
					dead = true;
				}
				break;
			case CrouchObstacle:
				if (!playerCrouchingThisFrame)
				{
					dead = true;
				}
				break;
			default:
				break;
			}

			if (!dead) 
			{ 
				pointUpdate += 50; 
			}
		}
		if (obstacles[i].distance < 0)
		{
			obstacles.erase(obstacles.begin() + i);
		}
	}
	// physics
	playerYVelocity -= 2000 * dt * gravityMult;
	if (playerYPos < 0)
	{
		if (playerYVelocity < 0)
		{
			playerYVelocity = 0;
		}
		playerYPos = 0;
	}

	//create obstacles
	if ( (GetGameTime(dt)-lastObstacleCreatedTime) > Lerp(0.9f, 0.4f, GetGameTime(dt)/30.0f))
	{
		DinosaurGame::ObstacleType obsType;

		srand(static_cast<unsigned>(seed+gameFrame));

		int num = rand() % 3;
		//std::cout << num << std::endl;
		if (num == 0)
		{
			obsType = DinosaurGame::ObstacleType::AirObstacle;
		}
		else if (num == 1)
		{
			obsType = DinosaurGame::ObstacleType::CrouchObstacle;
		}
		else
		{
			obsType = DinosaurGame::ObstacleType::GroundObstacle;
		}
		obstacles.push_back(Obstacle(obsType));
		lastObstacleCreatedTime = GetGameTime(dt);
	}
	//std::cout << "frame:" << gameFrame << "  time:" << GetGameTime() << std::endl;

	gameFrame++;
	
	// if on ground & not doing anything, add points
	if (playerYPos <= 0 && !playerCrouchingThisFrame)
	{
		pointUpdate += 10*dt;
	}
	// if on air, still add some points but not as much
	if (playerYPos > 5)
	{
		pointUpdate += 5 * dt;
	}
	if (crouchInput && jumpInput)
	{
		pointUpdate -= 20 * dt;
	}
	if (dead)
	{
		pointUpdate -= 100;
	}

	return DinosaurGameStateUpdate(pointUpdate, dead);
}

void DinosaurGame::RenderGame(sf::Vector2f gamePosition)
{
	//the game border rect
	RenderManager::current->RenderRectWithoutInstance(1000, 500, sf::Vector2f(gamePosition.x, gamePosition.y), sf::Color::White);

	//player
	float playerHeight = playerCrouchingThisFrame ? 50 : 100;
	RenderManager::current->RenderRectWithoutInstance(100, playerHeight, sf::Vector2f(gamePosition.x-350, gamePosition.y+250- (playerHeight/2) - playerYPos - 1), sf::Color::Blue);

	for (size_t i = 0; i < obstacles.size(); i++)
	{
		//obstacles have low width while rendering to display we dont use area checks and rather use distance checks when checking collision.
		float renderPosX = gamePosition.x - 350 + obstacles[i].distance;
		float height=0;
		float renderPosY =gamePosition.y;
		switch (obstacles[i].obstacleType)
		{
		case AirObstacle:
			height = 300;
			renderPosY = gamePosition.y - 250 + 150;
			break;
		case GroundObstacle:
			height = 100;
			renderPosY = gamePosition.y + 250 - 50;
			break;
		case CrouchObstacle:
			height = 420;
			renderPosY = gamePosition.y - 250 + 210;
			break;
		}
		RenderManager::current->RenderRectWithoutInstance(10, height, sf::Vector2f(renderPosX, renderPosY), sf::Color::Red);
	}
}