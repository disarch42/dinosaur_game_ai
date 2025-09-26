#include <stdio.h>
#include <vector>
#include <sstream>
#include <string>
#include <iostream>

#include "SFML/Graphics.hpp"
#include "Helper.h"
#include "RenderManager.h"
#include "ReinforcementLearning.h"
int NeuralNetwork::Network::lastuid = 0;

class Camera
{
public:
	sf::Vector3f position;

	Matrix4X4 GetCameraMatrix()
	{
		return Matrix4X4(
			1.0f, 0, 0, -position.x,
			0, 1.0f, 0, -position.y,
			0, 0, 1.0f, -position.z,
			0, 0, 0, 1.0f
		);

	}

};
Camera* gameCamera = new Camera();

DinosaurGame* dinoGame = nullptr;
float points = 0;
NeuralNetwork::Network* initialNetwork;

void Start()
{
}
void Update()
{	
	sf::Vector2f movementDirection=sf::Vector2f(0,0);
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Scancode::W))
	{
		movementDirection.y -= 1;
	}
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Scancode::S))
	{
		movementDirection.y += 1;
	}
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Scancode::A))
	{
		movementDirection.x -= 1;
	}
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Scancode::D))
	{
		movementDirection.x += 1;
	}
	if (movementDirection != sf::Vector2f(0, 0))
	{
		movementDirection = movementDirection.normalized();
	}
	gameCamera->position = sf::Vector3f( gameCamera->position.x + movementDirection.x * 1200.0f * deltaTime, gameCamera->position.y + movementDirection.y * 1200.0f*deltaTime, gameCamera->position.z);
	//if (!dinoGame->UpdateGameState(sf::Keyboard::isKeyPressed(sf::Keyboard::Scancode::Up), sf::Keyboard::isKeyPressed(sf::Keyboard::Scancode::Down)))

	CustomSizeMatrix* inpMatrix = dinoGame->GetInputMatrix(deltaTime);
	CustomSizeMatrix m = initialNetwork->RunNetwork(inpMatrix);
	inpMatrix->DebugMatrix();
	//std::cout << "jump input:" << m.GetData(0, 0) << " crouch input:" << m.GetData(1, 0) << std::endl;
	DinosaurGame::DinosaurGameStateUpdate stateUpdate = dinoGame->UpdateGameState(m.GetData(0, 0)>0.5f, m.GetData(1, 0)>0.5f, deltaTime);
	points += stateUpdate.pointUpdate;
	if (stateUpdate.dead)
	{
		dinoGame->ResetGame(rand());
		std::cout << "DEAD! RESTARTING. POINTS:" <<  points << std::endl;
		points = 0;
	}
}
void Render()
{
	dinoGame->RenderGame(sf::Vector2f(0,0));
}

#define INITIALIZENETWORK

const bool READWEIGHTS = false;
const bool APPLYTRAINING = true;

const float TRAININGITERATIONS = 500;
const bool WRITEWEIGHTS = true;


int main()
{
	srand(static_cast<unsigned int>(time(nullptr)));
	RenderManager* renderManager = new RenderManager();
	RenderManager::current = renderManager;

	DinosaurGameReinforcedLearning* reinforcedLearning = new DinosaurGameReinforcedLearning();
	if (READWEIGHTS)
	{
		initialNetwork = new NeuralNetwork::Network("weights.txt");
	}
	else
	{
		initialNetwork = reinforcedLearning->CreateInitialNetwork(true);
	}
	// unfortunately no visualization while training.
	if (APPLYTRAINING)
	{
		initialNetwork = reinforcedLearning->RunTraining(initialNetwork, TRAININGITERATIONS);
		if (WRITEWEIGHTS)
		{
			initialNetwork->SaveNetwork("weights.txt");
		}
	}

	dinoGame = new DinosaurGame(rand());
	gameCamera->position = sf::Vector3f(-625, -400, 0);


	sf::RenderWindow window(sf::VideoMode({ 1200, 800 }), "test");
	window.setFramerateLimit(gameFramePerSecond);
	Start();
	while (window.isOpen())
	{
		Update();
		//this is to process the events.
		while (const std::optional event = window.pollEvent())
		{
			if (event->is<sf::Event::Closed>())
			{
				window.close();
			}
		}
		window.clear();
		Render();
		renderManager->EndRender(window, gameCamera->GetCameraMatrix());
		window.display();
	}
	return 0;
}