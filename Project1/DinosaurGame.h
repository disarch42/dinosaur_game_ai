#pragma once

class DinosaurGame
{
public:
	int seed;
	DinosaurGame(int gseed)
	{
		ResetGame(seed);
	}

	enum ObstacleType
	{
		// obstacle that is on ground, dinosaur needs to jump
		GroundObstacle = 0,
		// obstacle that is on air, dinosaur shouldnt jump
		AirObstacle = 1,
		// obstacle that blocks, dinosaur should crouch
		CrouchObstacle = 2
	};
	struct Obstacle
	{
	public:
		ObstacleType obstacleType;
		float distance;
		Obstacle(ObstacleType oType)
		{
			obstacleType = oType;
			distance = 700;
		}
	};
	struct DinosaurGameStateUpdate
	{
	public:
		bool dead;
		float pointUpdate;
		DinosaurGameStateUpdate(float pUpdate, bool isDead)
		{
			dead = isDead;
			pointUpdate = pUpdate;
		}
	};

	void ResetGame(float newSeed)
	{
		seed = newSeed;
		gameFrame = 0;
		obstacles.clear();
		playerYVelocity = 0;
		playerYPos = 0;
		lastObstacleCreatedTime = 0;
		playerCrouchingThisFrame = false;
	}

	std::vector<Obstacle> obstacles;
	float playerYVelocity;
	float playerYPos;
	int gameFrame = 0;
	float lastObstacleCreatedTime = 0;
	//I know this looks very stupid, but dt is constant, so it works.
	float GetGameTime(float dt)
	{
		return gameFrame * dt;
	}
	bool playerCrouchingThisFrame;

	DinosaurGameStateUpdate UpdateGameState(bool jumpInput, bool crouchInput, float dt);
	void RenderGame(sf::Vector2f gamePosition);
	float GetGameVelocity(float dt);



	float GetNeuronValueFromObstacleType(ObstacleType t)
	{
		switch (t)
		{
			//requires jumping
		case DinosaurGame::GroundObstacle:
			return 1.0f;
			break;
			//you die if you jump
		case DinosaurGame::AirObstacle:
			return 0.0f;
			break;
			//have to crouch
		case DinosaurGame::CrouchObstacle:
			return -1.0f;
			break;
		default:
			break;
		}
	}

	// get input matrix for neural network. Inputs:
	// 1-player ypos, 2-player y velocity, 
	// 3-nearest obstacle type, 4-nearest obstacle dist,
	// 5-second nearest obstacle type, 6-second nearest obstacle dist
	// 7- game velocity
	// for obstacle type: 0.0f = crouch, .5f = air, 1.0f = ground 
	CustomSizeMatrix* GetInputMatrix(float dt)
	{
		CustomSizeMatrix* matrix= new CustomSizeMatrix(7, 1);
		matrix->SetData(0, 0, playerYPos / 100.0f);
		matrix->SetData(1, 0, playerYVelocity / 700.0f);


		float nearestObstacleDist=1;
		float nearestObstacleType=0;
		float sNearestObstacleDist=1;
		float sNearestObstacleType=0;

		int secondSmallestDistObstacle = -1;
		float secondSmallestDist = 99999.9f;
		int smallestDistObstacle = -1;
		float smallestDist = 99999.0f;
		for (size_t i = 0; i < obstacles.size(); i++)
		{
			if (obstacles[i].distance < smallestDist)
			{
				secondSmallestDist = smallestDist;
				secondSmallestDistObstacle = smallestDistObstacle;

				smallestDist = obstacles[i].distance;
				smallestDistObstacle = i;
			}
			else if (obstacles[i].distance < secondSmallestDist)
			{
				secondSmallestDist = obstacles[i].distance;
				secondSmallestDistObstacle = i;
			}
		}

		if (smallestDistObstacle != -1) {
			nearestObstacleDist = obstacles[smallestDistObstacle].distance / 700.0f;
			nearestObstacleType = GetNeuronValueFromObstacleType(obstacles[smallestDistObstacle].obstacleType);
		}

		if (secondSmallestDistObstacle != -1) {
			sNearestObstacleDist = obstacles[secondSmallestDistObstacle].distance / 700.0f;
			sNearestObstacleType = GetNeuronValueFromObstacleType(obstacles[secondSmallestDistObstacle].obstacleType);
		}

		matrix->SetData(2, 0, nearestObstacleType);
		matrix->SetData(3, 0, nearestObstacleDist);
		matrix->SetData(4, 0, sNearestObstacleType);
		matrix->SetData(5, 0, sNearestObstacleDist);
		//normalize to 0-1
		matrix->SetData(6, 0, (GetGameVelocity(dt)-500.0f)/500.0f);
		//matrix.DebugMatrix();
		return matrix;
	}
};