#include "Helper.h"


Matrix3X3 MultiplyMatrix3X3(Matrix3X3 a, Matrix3X3 b)
{
	sf::Vector3f c1 = a.MultiplyVector3(sf::Vector3f(b.x1, b.y1, b.z1));
	sf::Vector3f c2 = a.MultiplyVector3(sf::Vector3f(b.x2, b.y2, b.z2));
	sf::Vector3f c3 = a.MultiplyVector3(sf::Vector3f(b.x3, b.y3, b.z3));
	return Matrix3X3(
		c1.x, c2.x, c3.x,
		c1.y, c2.y, c3.y,
		c1.z, c2.z, c3.z
	);
}

Matrix4X4 MultiplyMatrix4X4(Matrix4X4 a, Matrix4X4 b)
{
	Vector4f c1 = a.MultiplyVector4(Vector4f(b.x1, b.y1, b.z1, b.w1));
	Vector4f c2 = a.MultiplyVector4(Vector4f(b.x2, b.y2, b.z2, b.w2));
	Vector4f c3 = a.MultiplyVector4(Vector4f(b.x3, b.y3, b.z3, b.w3));
	Vector4f c4 = a.MultiplyVector4(Vector4f(b.x4, b.y4, b.z4, b.w4));

	return Matrix4X4(
		c1.x, c2.x, c3.x, c4.x,
		c1.y, c2.y, c3.y, c4.y,
		c1.z, c2.z, c3.z, c4.z,
		c1.w, c2.w, c3.w, c4.w
	);
}
CustomSizeMatrix MultiplyMatrixCustomSize(CustomSizeMatrix& leftMatrix, CustomSizeMatrix& rightMatrix)
{

	CustomSizeMatrix result(leftMatrix.rowCount(), rightMatrix.columnCount());
	if (leftMatrix.columnCount() != rightMatrix.rowCount())
	{
		std::cout << "cant multiply these matrices" << std::endl;
		// cant multiply
		return result;
	}
	for (size_t i = 0; i < leftMatrix.rowCount(); i++)
	{
		for (size_t j = 0; j < rightMatrix.columnCount(); j++)
		{
			float sum = 0;
			for (size_t k = 0; k < leftMatrix.columnCount(); k++)
			{
				sum += leftMatrix.GetData(i, k) * rightMatrix.GetData(k, j);
			}
			result.SetData(i, j, sum);
		}
	}
	return result;
}

void DrawLine(sf::Vector2f a, sf::Vector2f b, sf::RenderWindow& window, sf::Color col)
{
	sf::Vertex line[2];
	line[0].position = a;
	line[0].color = col;
	line[1].position = b;
	line[1].color = col;

	window.draw(line, 2, sf::PrimitiveType::Lines, sf::RenderStates::Default);
}

void DrawLine(sf::Vector3f a, sf::Vector3f b, sf::RenderWindow& window, sf::Color col)
{
	sf::Vertex line[2];
	line[0].position = sf::Vector2f(a.x, a.y);
	line[0].color = col;
	line[1].position = sf::Vector2f(b.x, b.y);
	line[1].color = col;

	window.draw(line, 2, sf::PrimitiveType::Lines, sf::RenderStates::Default);
}
float Clamp(float min, float max, float v)
{
	if (v > max) { v = max; }
	if (v < min) { v = min; }
	return v;
}
float Lerp(float a, float b, float t)
{
	t = Clamp(0, 1, t);
	return a * (1 - t) + b * t;
}
PrismShape* CreatePrism(float w, float h, float d, sf::Vector3f pos, sf::Color color)
{
	PrismShape* prism = new PrismShape();
	prism->height = h;
	prism->width = w;
	prism->depth = d;
	prism->position = pos;
	//rect->scale = scale;
	prism->color = color;
	return prism;
}

RectShape* CreateRect(float w, float h, sf::Vector3f pos, sf::Color color)
{
	RectShape* rect = new RectShape();
	rect->height = h;
	rect->width = w;
	rect->color = color;
	rect->position = pos;
	return rect;
}