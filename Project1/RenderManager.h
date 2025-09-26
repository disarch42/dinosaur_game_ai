#pragma once
#include "Helper.h"
#include <vector>
// how this works is you send what you want to render in update each frame.
class RenderManager 
{
public:
	struct RectRenderInstruction
	{
		float width;
		float height;
		sf::Vector3f position;
		sf::Vector3f eulerAngles;
		sf::Color color;
		RectRenderInstruction(float sW, float sH, sf::Vector3f sP, sf::Vector3f sE, sf::Color sC)
		{
			width = sW;
			height = sH;
			position = sP;
			eulerAngles = sE;
			color = sC;
		}
	};


	static RenderManager* current;
	RenderManager()
	{
		RenderManager::current = this;
	}
	std::vector<RectShape*> rectShapes;
	std::vector<RectRenderInstruction> rectRenderInstructions;
	void RenderRect(RectShape* rect)
	{
		rectShapes.push_back(rect);
	}
	void EndRender(sf::RenderWindow& window, Matrix4X4 cameraMatrix)
	{
		for (size_t i = 0; i < rectShapes.size(); i++)
		{
			rectShapes[i]->Render(window, cameraMatrix);
		}
		for (size_t i = 0; i < rectRenderInstructions.size(); i++)
		{
			ApplyRectRenderInstruction(window, cameraMatrix, rectRenderInstructions[i]);
		}
		rectRenderInstructions.clear();
		rectShapes.clear();
	}
	void RenderRectWithoutInstance(float width, float height, sf::Vector2f position=sf::Vector2f(0,0), sf::Color color=sf::Color::White)
	{
		rectRenderInstructions.push_back(RectRenderInstruction(width, height, sf::Vector3f(position.x, position.y, 0), sf::Vector3f(0, 0, 0), color));
	}

private:
	void ApplyRectRenderInstruction(sf::RenderWindow& window, Matrix4X4 cameraMatrix, RectRenderInstruction rect)
	{

		sf::Vector3f a = sf::Vector3f(+(rect.width / 2), +(rect.height / 2), 0);
		sf::Vector3f b = sf::Vector3f(+(rect.width / 2), -(rect.height / 2), 0);
		sf::Vector3f c = sf::Vector3f(-(rect.width / 2), +(rect.height / 2), 0);
		sf::Vector3f d = sf::Vector3f(-(rect.width / 2), -(rect.height / 2), 0);
		float rad = (rect.eulerAngles.x * pi) / 180;
		float tc = cos(rad);
		float ts = sin(rad);
		Matrix4X4 matrixXaxis = Matrix4X4(
			1, 0, 0, 0,
			0, tc, -ts, 0,
			0, ts, tc, 0,
			0, 0, 0, 1
		);
		rad = (rect.eulerAngles.y * pi) / 180;
		tc = cos(rad);
		ts = sin(rad);
		Matrix4X4 matrixYaxis = Matrix4X4(
			tc, 0, ts, 0,
			0, 1, 0, 0,
			-ts, 0, tc, 0,
			0, 0, 0, 1
		);
		rad = (rect.eulerAngles.z * pi) / 180;
		tc = cos(rad);
		ts = sin(rad);
		Matrix4X4 matrixZaxis = Matrix4X4(
			tc, -ts, 0, 0,
			ts, tc, 0, 0,
			0, 0, 1, 0,
			0, 0, 0, 1
		);
		//std::printf(std::to_string(rect.position.y).c_str());
		Matrix4X4 translationMatrix = Matrix4X4(
			1.0f, 0, 0, rect.position.x + cameraMatrix.x4,
			0, 1.0f, 0, rect.position.y + cameraMatrix.y4,
			0, 0, 1.0f, rect.position.z + cameraMatrix.z4,
			0, 0, 0, 1.0f
		);
		Matrix4X4 resultMatrix = MultiplyMatrix4X4(translationMatrix, MultiplyMatrix4X4(matrixZaxis, MultiplyMatrix4X4(matrixYaxis, matrixXaxis)));

		//!!find out why scale should be like this.
		//Matrix4X4 matrix = Matrix3X3(tc * scale.x, -ts * scale.y, position.x, ts * scale.x, tc * scale.y, position.y, 0, 0, 1.0f);
		a = resultMatrix.MultiplyVector3(a);
		b = resultMatrix.MultiplyVector3(b);
		c = resultMatrix.MultiplyVector3(c);
		d = resultMatrix.MultiplyVector3(d);

		DrawLine(a, b, window, rect.color);
		DrawLine(b, d, window, rect.color);
		DrawLine(d, c, window, rect.color);
		DrawLine(c, a, window, rect.color);
	}
};