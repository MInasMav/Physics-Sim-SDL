#pragma once
#include <SDL.h>
#include <Matrix.h>
#include "Scene.h"
#include "Entity.h"

using namespace MATH;
class Scene1 : public Scene {
private:
	SDL_Window *window;
	float xAxis;
	float yAxis;

	Matrix4 projectionMatrix;
	SDL_Renderer* renderer;

	Entity* star1;
	Entity* star2;
	Entity* planet;
	Entity* background;

	float star2Scale = 0.4;
	float star1Scale = 0.2;
	float planetScale = 0.2f; // a scale to make the texture smaller or larger
	float backgroundScale = 2.0f;

public:
	Scene1(SDL_Window* sdlWindow);
	~Scene1();
	bool OnCreate() override;
	void OnDestroy() override;
	void HandleEvents(const SDL_Event& event) override;
	void Update(const float time) override;
	void Render() const override;
};