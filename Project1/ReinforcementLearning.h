#pragma once
#include "Helper.h"
#include "DinosaurGame.h"
#include "iostream"
#include "fstream"
#include <numeric>
#include <algorithm> 
#include <future>
#include <vector>
#include "random"
class NeuralNetwork
{
public:
	class HiddenLayer
	{
	public:
		int neuronAmount;
		int prevLayerNeuronAmount;
		CustomSizeMatrix& GetMatrix()
		{
			return matrix;
		}
		HiddenLayer(const HiddenLayer& other)
		{
			neuronAmount = other.neuronAmount;
			prevLayerNeuronAmount = other.prevLayerNeuronAmount;
			matrix = other.matrix;
		}
		HiddenLayer(int lNeuronAmount, int lPrevNeuronAmount, bool setDataRandom)
		{
			neuronAmount = lNeuronAmount;
			prevLayerNeuronAmount = lPrevNeuronAmount;
			matrix = CustomSizeMatrix(neuronAmount, lPrevNeuronAmount);
			if (setDataRandom)
			{
				std::random_device rd;
				std::mt19937 gen(rd());
				// Standard deviation for He initialization
				double stddev = std::sqrt(2.0 / prevLayerNeuronAmount);
				std::normal_distribution<> d(0, stddev); // Mean 0, calculated stddev

				for (int i = 0; i < matrix.rowCount() * matrix.columnCount(); ++i)
				{
					matrix.SetData(i, d(gen));
				}
			}
		}
		void DebugSize()
		{
			std::cout << matrix.rowCount() << "X" << matrix.columnCount();
		}
		CustomSizeMatrix matrix;

	};

	struct HiddenLayerPlan
	{
	public:
		int neuronAmount;
		HiddenLayerPlan(int nAmount)
		{
			neuronAmount = nAmount;
		}
	};

	class Network
	{
	public:
		static int lastuid;
		int inputNeuronAmount;
		std::vector<HiddenLayer*> hiddenLayers;
		int uid;
		//call this after adding input, hidden and output layers. the last hidden layer is considered output layer.
		Network(std::vector<HiddenLayerPlan>& plan, int inpNeuronAmount, bool debug)
		{
			lastuid++;
			uid = lastuid;
			ClearHiddenLayers();
			inputNeuronAmount = inpNeuronAmount;
			hiddenLayers.push_back(new HiddenLayer(plan[0].neuronAmount, inpNeuronAmount, true));
			hiddenLayers[0]->prevLayerNeuronAmount = inpNeuronAmount;
			for (size_t i = 1; i < plan.size(); i++)
			{
				hiddenLayers.push_back(new HiddenLayer(plan[i].neuronAmount, hiddenLayers[hiddenLayers.size() - 1]->neuronAmount, true));
			}
			//std::cout << hiddenLayers[0]->matrix.GetData(0,0);
			if (debug)
			{
				for (size_t i = 0; i < hiddenLayers.size(); i++)
				{
					std::cout << "layer " << i << ", layer size:";
					hiddenLayers[i]->DebugSize();
					std::cout << std::endl;
				}
			}
		}
		Network(const Network& other)
		{
			lastuid++;
			uid = lastuid;
			inputNeuronAmount = other.inputNeuronAmount;
			hiddenLayers = std::vector<HiddenLayer*>();
			for (size_t i = 0; i < other.hiddenLayers.size(); i++)
			{
				hiddenLayers.push_back(new HiddenLayer(*other.hiddenLayers[i]));
			}
		}
		Network(std::string path)
		{
			LoadNetwork(path);
		}
		~Network()
		{
			ClearHiddenLayers();
		}
		void ClearHiddenLayers()
		{
			for (size_t i = 0; i < hiddenLayers.size(); i++)
			{
				delete hiddenLayers[i];
			}
			hiddenLayers.clear();
		}

		// randomize neural network values by adding all neuron weights a random value between -range, range
		void MutateNetwork(float range, float mutationChance)
		{
			for (size_t i = 0; i < hiddenLayers.size(); i++)
			{
				//std::cout << range << std::endl;
				hiddenLayers[i]->GetMatrix().MutateAllData(range, mutationChance);
			}
		}
		CustomSizeMatrix RunNetwork(CustomSizeMatrix* input)
		{
			if (input->columnCount() != 1 && input->columnCount() != inputNeuronAmount)
			{
				std::cout << "incorrect input size." << std::endl;
				return CustomSizeMatrix(0, 0);
			}
			if (hiddenLayers.size() <= 0)
			{
				std::cout << "no hidden layers" << std::endl;
				return CustomSizeMatrix(0, 0);
			}
			CustomSizeMatrix result = MultiplyMatrixCustomSize(hiddenLayers[0]->GetMatrix(), *input);
			result.ApplyReLU();
			for (size_t i = 1; i < hiddenLayers.size(); i++)
			{
				result = MultiplyMatrixCustomSize(hiddenLayers[i]->GetMatrix(), result);
				if (i < hiddenLayers.size() - 1)
				{
					result.ApplyReLU();
				}
			}
			result.ApplySigmoid();
			return result;
		}


		//save logic:
		//input neuron amount
		//hidden layer 0 matrix size
		//hidden layer 0 matrix
		//hidden layer 1 matrix size
		//hidden layer 1 matrix...
		void SaveNetwork(std::string path)
		{
			std::ofstream outFile(path);
			if (!outFile.is_open())
			{
				std::cout << "Can't open weights!" << std::endl;
				return;
			}
			outFile << inputNeuronAmount << std::endl;
			for (size_t i = 0; i < hiddenLayers.size(); i++)
			{
				outFile << hiddenLayers[i]->matrix.rowCount() << "X" << hiddenLayers[i]->matrix.columnCount() << std::endl;
				
				outFile << hiddenLayers[i]->matrix.GetData(0);
				for (size_t j = 1; j < hiddenLayers[i]->matrix.rowCount() * hiddenLayers[i]->matrix.columnCount(); j++)
				{
					
					outFile << "," << hiddenLayers[i]->matrix.GetData(j);
				}
				outFile << std::endl;
			}
			outFile.close();
		}
		void LoadNetwork(std::string path)
		{
			std::cout << "hey";
			std::ifstream inFile(path);
			if (!inFile.is_open())
			{
				std::cout << "Can't open weights!" << std::endl;
				return;
			}
			

			std::string line;
			int currentLine=-1;
			while (std::getline(inFile, line))
			{
				currentLine++;
				if (currentLine == 0)
				{
					inputNeuronAmount = std::stoi(line);
					continue;
				}
				
				// if shows matrix size
				if (currentLine % 2 == 1)
				{
					size_t xPos = line.find('X');
					int rows = std::stoi(line.substr(0, xPos));
					int cols = std::stoi(line.substr(xPos + 1));
					hiddenLayers.push_back(new HiddenLayer(rows, cols, false));
					std::cout << "rows:" << rows << " cols:" << cols << std::endl;
				}
				else
				{
					std::stringstream ss(line);
					std::string token;
					int currentIndex=0;
					int currentLayer = hiddenLayers.size() - 1;
					
					while (std::getline(ss, token, ',')) 
					{
						hiddenLayers[currentLayer]->matrix.SetData(currentIndex, std::stof(token));
						currentIndex++;
						std::cout << "currentIndex: " << currentIndex << "value:" << token << std::endl;

					}
				}
			}

		}

	};
};


class DinosaurGameReinforcedLearning
{
public:
	struct AITrainingInstance
	{
		DinosaurGame* game;
		NeuralNetwork::Network* network;

		// neural network with highest points is choosen
		float points;
		AITrainingInstance(NeuralNetwork::Network* nw, DinosaurGame* gm)
		{
			game = gm;
			network = nw;
			points = 0;
		}
		~AITrainingInstance()
		{
			delete network;
			delete game;
		}
	};
	NeuralNetwork::Network* CreateInitialNetwork(bool debug)
	{
		std::vector<NeuralNetwork::HiddenLayerPlan> hiddenLayerPlans;
		// inputs:  1-player ypos, 2-player y velocity, 
		// 3-nearest obstacle type, 4-nearest obstacle dist,
		// 5-second nearest obstacle type, 6-second nearest obstacle dist
		

		//hidden layers
		hiddenLayerPlans.push_back(NeuralNetwork::HiddenLayerPlan(48));
		hiddenLayerPlans.push_back(NeuralNetwork::HiddenLayerPlan(24));

		//the output layer
		hiddenLayerPlans.push_back(NeuralNetwork::HiddenLayerPlan(2));


		return new NeuralNetwork::Network(hiddenLayerPlans, 7, debug);
	}
	//returns points
	float RunGame(DinosaurGame* game, NeuralNetwork::Network* network)
	{
		float points = 0;
		int a = 0;
		while (true)
		{
			// output 0 = jump, output 1 = crouch
			CustomSizeMatrix* inpMatrix = game->GetInputMatrix(trainingDeltaTime);
			CustomSizeMatrix output = network->RunNetwork(inpMatrix);
			delete inpMatrix;
			DinosaurGame::DinosaurGameStateUpdate stateUpdate = game->UpdateGameState(output.GetData(0, 0) > 0.5f, output.GetData(1, 0) > 0.5f, trainingDeltaTime);
			points += stateUpdate.pointUpdate;
			a++;
			//equal to 40 secs. if survived more than 40 secs, still end.
			if (stateUpdate.dead || a >= 2400)
			{
				return points;
			}
		}
		return points;
	}

	struct IteratedNeuralNetwork {
	public:
		NeuralNetwork::Network* network;
		float point;
		IteratedNeuralNetwork(NeuralNetwork::Network* n, float p)
		{
			network = n;
			point = p;
		}
		~IteratedNeuralNetwork()
		{
			delete network;
		}
	};
	NeuralNetwork::Network* RunTraining(NeuralNetwork::Network* initialNetwork, int iterations)
	{
		const int gamePerIteration = 3;
		const int elitePopulation = 8;
		const int mutationPerElite = 3;
		const int addToElitesAmount = 1;
		DinosaurGame* game = new DinosaurGame(0);
		
		std::vector<IteratedNeuralNetwork*> elites;
		elites.push_back(new IteratedNeuralNetwork(initialNetwork, -1000));
		std::vector<int> seeds(gamePerIteration);

		float highPoint=0;

		std::vector<IteratedNeuralNetwork*> iterationNetworks;
		for (size_t i = 0; i < iterations; i++)
		{

			//discard elites when too many
			if (elites.size() > elitePopulation)
			{
				for (size_t j = 0; j < gamePerIteration; j++)
				{
					seeds[j] = rand();
				}

				for (size_t j = 0; j < elites.size(); j++)
				{
					float point = 0;
					for (size_t k = 0; k < gamePerIteration; k++)
					{
						game->ResetGame(seeds[k]);
						point+=RunGame(game, elites[j]->network);
					}
					elites[j]->point =point;
				}

				std::sort(elites.begin(), elites.end(), [](const IteratedNeuralNetwork* a, const IteratedNeuralNetwork* b) {
					return a->point > b->point;
					});
				for (size_t j = elitePopulation; j < elites.size(); j++)
				{
					delete elites[j];
				}
				elites.erase(elites.begin() + elitePopulation, elites.end());
			}

			for (size_t j = 0; j < gamePerIteration; j++)
			{
				seeds[j] = rand();
			}
			//mutate elites to create iterations, and run them. get the best performing few, and add them to elites.
			for (size_t j = 0; j < 3; j++)
			{
				iterationNetworks.push_back(new IteratedNeuralNetwork(CreateInitialNetwork(false),-1000));
			}
			//elites[0].network->hiddenLayers[0]->matrix.SetData(0,1);
			//std::cout << "hey";
			for (size_t j = 0; j < elites.size(); j++)
			{
				for (size_t k = 0; k < mutationPerElite; k++)
				{
					//std::cout << "yo" << k;

					float progress = (float)i / (float)iterations;
					// Linearly interpolate from a high value to a low value
					float mutationRange = 0.01f - (progress * 0.005f); // e.g., from 0.1 down to 0.02
					float mutationChance = 0.2f - (progress * 0.15f);  // e.g., from 0.5 down to 0.1

					NeuralNetwork::Network* newNetwork = new NeuralNetwork::Network(*elites[j]->network);
					newNetwork->MutateNetwork(mutationRange, mutationChance);
					IteratedNeuralNetwork* newIteratedNeuralNetwork = new IteratedNeuralNetwork(newNetwork, -1000);
					iterationNetworks.push_back(newIteratedNeuralNetwork);
				}
			}
			//std::cout << "hey1";
			//std::cout << "elites size: " << elites.size() << std::endl;

			for (size_t j = 0; j < gamePerIteration; j++)
			{
				seeds[j] = rand();
			}

			std::vector<std::future<float>> futures;
			futures.reserve(iterationNetworks.size());

			for (auto& iteratedNetwork : iterationNetworks)
			{
				futures.push_back(std::async(std::launch::async, [this, iteratedNetwork, seeds]() {

					// Each thread MUST create its own game instance to prevent data races.
					DinosaurGame localGame(0);
					float totalPoints = 0.0f;

					// Run the game for each seed.
					for (int seed : seeds)
					{
						localGame.ResetGame(seed);
						totalPoints += this->RunGame(&localGame, iteratedNetwork->network);
					}

					return totalPoints;
					}));
			}
			for (size_t j = 0; j < iterationNetworks.size(); j++)
			{
				iterationNetworks[j]->point = futures[j].get();
			}
			std::sort(iterationNetworks.begin(), iterationNetworks.end(), [](const IteratedNeuralNetwork* a, const IteratedNeuralNetwork* b) {
				return a->point > b->point;
				});
			

			for (size_t j = 0; j < addToElitesAmount; j++)
			{
				elites.push_back(iterationNetworks[j]);
			}

			std::cout << "Iteration number: " << i << " Highest point: " << iterationNetworks[0]->point << std::endl;
			for (size_t j = addToElitesAmount; j < iterationNetworks.size(); j++)
			{
				delete iterationNetworks[j];
			}
			//iterationNetworks.erase(iterationNetworks.begin() + addToElitesAmount, iterationNetworks.end());

			iterationNetworks.clear();
		}
		delete game;
		return elites[0]->network;
	}
};