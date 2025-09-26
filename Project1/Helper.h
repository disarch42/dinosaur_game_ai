#pragma once
#include "SFML/Graphics.hpp"
#include <iostream>

#include <cmath> // For std::exp
const double pi = 3.14159265358979323846;
// game frame count per second. if high might allow more accurate things for faster speeds & make the high score bigger. increases the training time though.
const float trainingFramePerSecond = 30.0f;
const float trainingDeltaTime = 1.0f / trainingFramePerSecond;


const float gameFramePerSecond = 30.0f;
const float deltaTime = 1.0f / gameFramePerSecond;

float Clamp(float min, float max, float v);
float Lerp(float a, float b, float t);

struct Vector4f {
public:
	float x, y, z, w;
	Vector4f(float x0, float y0, float z0, float w0)
	{
		x = x0;
		y = y0;
		z = z0;
		w = w0;
	}

	Vector4f(sf::Vector3f v)
	{
		x = v.x;
		y = v.y;
		z = v.z;
		w = 1.0f;
	}
};
struct Matrix2X2
{
public:
	float x1, x2;
	float y1, y2;

	Matrix2X2(float x01 = 0, float x02 = 0, float y01 = 0, float y02 = 0)
	{
		x1 = x01;
		x2 = x02;
		y1 = y01;
		y2 = y02;
	}
};
struct Matrix3X3
{
public:
	float x1, x2, x3;
	float y1, y2, y3;
	float z1, z2, z3;

	Matrix3X3(float x01 = 0, float x02 = 0, float x03 = 0,
		float y01 = 0, float y02 = 0, float y03 = 0,
		float z01 = 0, float z02 = 0, float z03 = 0)
	{
		x1 = x01;
		x2 = x02;
		x3 = x03;
		y1 = y01;
		y2 = y02;
		y3 = y03;
		z1 = z01;
		z2 = z02;
		z3 = z03;
	}

	sf::Vector3f MultiplyVector3(const sf::Vector3f vec3)
	{
		return sf::Vector3f(
			vec3.x * x1 + vec3.y * x2 + vec3.z * x3,
			vec3.x * y1 + vec3.y * y2 + vec3.z * y3,
			vec3.x * z1 + vec3.y * z2 + vec3.z * z3);
	}
	sf::Vector2f MultiplyVector2(const sf::Vector2f vec2)
	{
		sf::Vector3f result = MultiplyVector3(sf::Vector3f(vec2.x, vec2.y, 1.0f));
		return sf::Vector2f(result.x, result.y);
	}
};
struct Matrix4X4
{
public:
	float x1, x2, x3, x4;
	float y1, y2, y3, y4;
	float z1, z2, z3, z4;
	float w1, w2, w3, w4;

	Matrix4X4(float x01 = 0, float x02 = 0, float x03 = 0, float x04 = 0,
		float y01 = 0, float y02 = 0, float y03 = 0, float y04 = 0,
		float z01 = 0, float z02 = 0, float z03 = 0, float z04 = 0,
		float w01 = 0, float w02 = 0, float w03 = 0, float w04 = 0)
	{
		x1 = x01;
		x2 = x02;
		x3 = x03;
		x4 = x04;

		y1 = y01;
		y2 = y02;
		y3 = y03;
		y4 = y04;

		z1 = z01;
		z2 = z02;
		z3 = z03;
		z4 = z04;

		w1 = w01;
		w2 = w02;
		w3 = w03;
		w4 = w04;
	}
	Vector4f MultiplyVector4(const Vector4f vec4)
	{
		return Vector4f(
			vec4.x * x1 + vec4.y * x2 + vec4.z * x3 + vec4.w * x4,
			vec4.x * y1 + vec4.y * y2 + vec4.z * y3 + vec4.w * y4,
			vec4.x * z1 + vec4.y * z2 + vec4.z * z3 + vec4.w * z4,
			vec4.x * w1 + vec4.y * w2 + vec4.z * w3 + vec4.w * w4);
	}
	sf::Vector3f MultiplyVector3(const sf::Vector3f vec3)
	{
		Vector4f result = MultiplyVector4(Vector4f(vec3.x, vec3.y, vec3.z, 1.0f));
		return sf::Vector3f(result.x, result.y, result.z);
	}
};
// a = the matrix on the left,  b = the matrix on the right

Matrix3X3 MultiplyMatrix3X3(Matrix3X3 a, Matrix3X3 b);
Matrix4X4 MultiplyMatrix4X4(Matrix4X4 a, Matrix4X4 b);

//very unoptimized, bad, uses functions instead of operators. works though
class CustomSizeMatrix
{
public:
	CustomSizeMatrix()
	{
		data = nullptr;
		cols = 0;
		rows = 0;
	}
	CustomSizeMatrix(const CustomSizeMatrix& other)
	{
		rows = other.rows;
		cols = other.cols;
		data = new float[rows * cols];
		std::copy(other.data, other.data + rows * cols, data);
	}
	CustomSizeMatrix& operator=(const CustomSizeMatrix& other)
	{
		// Check for self-assignment
		if (this == &other) {
			return *this;
		}
		
		// Free the old memory
		delete[] data;

		// Allocate new memory and copy data
		rows = other.rows;
		cols = other.cols;
		data = new float[rows * cols];
		std::copy(other.data, other.data + rows * cols, data);

		return *this;
	}

	CustomSizeMatrix(int mrows, int mcols)
	{
		data = new float[mrows * mcols];
		rows = mrows;
		cols = mcols;
	}
	~CustomSizeMatrix()
	{
		if (data != nullptr)
		{
			delete[] data;
		}
	}

	// Inside CustomSizeMatrix class
	void ApplySigmoid()
	{
		for (int i = 0; i < rowCount() * columnCount(); ++i)
		{
			data[i] = 1.0f / (1.0f + std::exp(-data[i]));
		}
	}
	void ApplyReLU()
	{
		for (int i = 0; i < rowCount() * columnCount(); ++i)
		{
			if (data[i] < 0)
			{
				data[i] = 0;
			}
		}
	}
	float rowCount() { return rows; }
	float columnCount() { return cols; }
	float GetData(int row, int col)
	{
		if (row > rows - 1 || col > cols - 1)
		{
			std::cout << "out of bounds get data" << std::endl;
		}
		return data[row*cols + col];
	}
	float GetData(int index)
	{
		if (index < 0 || index > rows*cols-1)
		{
			std::cout << "out of bounds get data" << std::endl;
		}
		return data[index];
	}
	void SetData(int row, int col, float value)
	{
		if (row > rows - 1 || col > cols - 1)
		{
			std::cout << "out of bounds set data" << std::endl;
		}
		data[row * cols + col] = value;
	}
	void SetData(int index, float value)
	{
		if (index < 0 || index > rows * cols - 1)
		{
			std::cout << "out of bounds set data" << std::endl;
		}
		data[index] = value;
	}
	void ClampMatrixOutput1()
	{
		for (size_t i = 0; i < rows*cols; i++)
		{
			data[i] = Clamp(-1, 1, data[i]);
		}
	}
	void SetIdentity()
	{
		int lower = rows < cols ? rows : cols;

		for (size_t i = 0; i < rows*cols; i++)
		{
			data[i] =0;
		}
		for (size_t i = 0; i < lower; i++)
		{
			SetData(i, i, 1.0f);
		}
	}
	void DebugMatrix()
	{
		std::cout << std::endl;
		for (size_t i = 0; i < rows; i++)
		{
			for (size_t j = 0; j < cols; j++)
			{
				if (j != 0)
				{
					std::cout << ", ";
				}
				std::cout << GetData(i, j);
			}
			std::cout << std::endl;
		}
		std::cout << std::endl;
	}
	// sets all data a value between -range, range.
	void SetAllDataRandom(float range)
	{
		for (size_t i = 0; i < rows * cols; i++)
		{
			float rand = static_cast<float>(std::rand()) / RAND_MAX;
			rand -= 0.5f;
			rand *= 2 * range;
			data[i] = rand;
		}
	}

	// adds all data a value between -range, range. made to add random behaviour to neural networks
	void MutateAllData(float range, float mutationChance)
	{
		for (size_t i = 0; i < rows*cols; i++)
		{
			if (((float)rand() / (float)RAND_MAX) < mutationChance)
			{
				float randm = static_cast<float>(std::rand()) / RAND_MAX;
				randm -= 0.5f;
				randm *= 2 * range;
				data[i] += randm;
			}
		}
	}
private:
	float* data;
	int rows, cols;
	
};


CustomSizeMatrix MultiplyMatrixCustomSize(CustomSizeMatrix& leftMatrix, CustomSizeMatrix& rightMatrix);

void DrawLine(sf::Vector2f a, sf::Vector2f b, sf::RenderWindow& window, sf::Color col = sf::Color::White);

void DrawLine(sf::Vector3f a, sf::Vector3f b, sf::RenderWindow& window, sf::Color col = sf::Color::White);



class RectShape {
public:
	float width = 10;
	float height = 10;
	float depth = 10;
	sf::Vector3f eulerAngles;
	//sf::Vector2f scale = sf::Vector2f(1, 1);
	sf::Vector3f position;
	sf::Color color;
	void Render(sf::RenderWindow& window, Matrix4X4 cameraMatrix)
	{

		sf::Vector3f a = sf::Vector3f(+(width / 2), +(height / 2), 0);
		sf::Vector3f b = sf::Vector3f(+(width / 2), -(height / 2), 0);
		sf::Vector3f c = sf::Vector3f(-(width / 2), +(height / 2), 0);
		sf::Vector3f d = sf::Vector3f(-(width / 2), -(height / 2), 0);
		float rad = (eulerAngles.x * pi) / 180;
		float tc = cos(rad);
		float ts = sin(rad);
		Matrix4X4 matrixXaxis = Matrix4X4(
			1, 0, 0, 0,
			0, tc, -ts, 0,
			0, ts, tc, 0,
			0, 0, 0, 1
		);
		rad = (eulerAngles.y * pi) / 180;
		tc = cos(rad);
		ts = sin(rad);
		Matrix4X4 matrixYaxis = Matrix4X4(
			tc, 0, ts, 0,
			0, 1, 0, 0,
			-ts, 0, tc, 0,
			0, 0, 0, 1
		);
		rad = (eulerAngles.z * pi) / 180;
		tc = cos(rad);
		ts = sin(rad);
		Matrix4X4 matrixZaxis = Matrix4X4(
			tc, -ts, 0, 0,
			ts, tc, 0, 0,
			0, 0, 1, 0,
			0, 0, 0, 1
		);
		Matrix4X4 translationMatrix = Matrix4X4(
			1.0f, 0, 0, position.x + cameraMatrix.x4,
			0, 1.0f, 0, position.y + cameraMatrix.y4,
			0, 0, 1.0f, position.z + cameraMatrix.z4,
			0, 0, 0, 1.0f
		);
		Matrix4X4 resultMatrix = MultiplyMatrix4X4(translationMatrix, MultiplyMatrix4X4(matrixZaxis, MultiplyMatrix4X4(matrixYaxis, matrixXaxis)));

		//!!find out why scale should be like this.
		//Matrix4X4 matrix = Matrix3X3(tc * scale.x, -ts * scale.y, position.x, ts * scale.x, tc * scale.y, position.y, 0, 0, 1.0f);
		a = resultMatrix.MultiplyVector3(a);
		b = resultMatrix.MultiplyVector3(b);
		c = resultMatrix.MultiplyVector3(c);
		d = resultMatrix.MultiplyVector3(d);

		DrawLine(a, b, window, color);
		DrawLine(b, d, window, color);
		DrawLine(d, c, window, color);
		DrawLine(c, a, window, color);
	}
};
class PrismShape {
public:
	float width = 10;
	float height = 10;
	float depth = 10;
	sf::Vector3f eulerAngles;
	//sf::Vector2f scale = sf::Vector2f(1, 1);
	sf::Vector3f position;
	sf::Color color;
	void Render(sf::RenderWindow& window, Matrix4X4 cameraMatrix)
	{

		sf::Vector3f a = sf::Vector3f(+(width / 2), +(height / 2), +(depth / 2));
		sf::Vector3f b = sf::Vector3f(+(width / 2), -(height / 2), +(depth / 2));
		sf::Vector3f c = sf::Vector3f(-(width / 2), +(height / 2), +(depth / 2));
		sf::Vector3f d = sf::Vector3f(-(width / 2), -(height / 2), +(depth / 2));

		sf::Vector3f e = sf::Vector3f(+(width / 2), +(height / 2), -(depth / 2));
		sf::Vector3f f = sf::Vector3f(+(width / 2), -(height / 2), -(depth / 2));
		sf::Vector3f g = sf::Vector3f(-(width / 2), +(height / 2), -(depth / 2));
		sf::Vector3f h = sf::Vector3f(-(width / 2), -(height / 2), -(depth / 2));
		float rad = (eulerAngles.x * pi) / 180;
		float tc = cos(rad);
		float ts = sin(rad);
		Matrix4X4 matrixXaxis = Matrix4X4(
			1, 0, 0, 0,
			0, tc, -ts, 0,
			0, ts, tc, 0,
			0, 0, 0, 1
		);
		rad = (eulerAngles.y * pi) / 180;
		tc = cos(rad);
		ts = sin(rad);
		Matrix4X4 matrixYaxis = Matrix4X4(
			tc, 0, ts, 0,
			0, 1, 0, 0,
			-ts, 0, tc, 0,
			0, 0, 0, 1
		);
		rad = (eulerAngles.z * pi) / 180;
		tc = cos(rad);
		ts = sin(rad);
		Matrix4X4 matrixZaxis = Matrix4X4(
			tc, -ts, 0, 0,
			ts, tc, 0, 0,
			0, 0, 1, 0,
			0, 0, 0, 1
		);
		Matrix4X4 translationMatrix = Matrix4X4(
			1.0f, 0, 0, position.x + cameraMatrix.x4,
			0, 1.0f, 0, position.y + cameraMatrix.y4,
			0, 0, 1.0f, position.z + cameraMatrix.z4,
			0, 0, 0, 1.0f
		);
		Matrix4X4 resultMatrix = MultiplyMatrix4X4(translationMatrix, MultiplyMatrix4X4(matrixZaxis, MultiplyMatrix4X4(matrixYaxis, matrixXaxis)));

		//!!find out why scale should be like this.
		//Matrix4X4 matrix = Matrix3X3(tc * scale.x, -ts * scale.y, position.x, ts * scale.x, tc * scale.y, position.y, 0, 0, 1.0f);
		a = resultMatrix.MultiplyVector3(a);
		b = resultMatrix.MultiplyVector3(b);
		c = resultMatrix.MultiplyVector3(c);
		d = resultMatrix.MultiplyVector3(d);
		e = resultMatrix.MultiplyVector3(e);
		f = resultMatrix.MultiplyVector3(f);
		g = resultMatrix.MultiplyVector3(g);
		h = resultMatrix.MultiplyVector3(h);

		DrawLine(a, b, window, color);
		DrawLine(b, d, window, color);
		DrawLine(d, c, window, color);
		DrawLine(c, a, window, color);


		DrawLine(e, f, window, color);
		DrawLine(f, h, window, color);
		DrawLine(h, g, window, color);
		DrawLine(g, e, window, color);

		DrawLine(a, e, window, color);
		DrawLine(b, f, window, color);
		DrawLine(c, g, window, color);
		DrawLine(d, h, window, color);
	}
};

PrismShape* CreatePrism(float w, float h, float d, sf::Vector3f pos, sf::Color color = sf::Color::White);
RectShape* CreateRect(float w, float h, sf::Vector3f pos, sf::Color color = sf::Color::White);
