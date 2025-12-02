#include "Scene1.h"
#include <SDL.h>
#include <SDL_image.h>
#include <MMath.h>
#include <iostream>
#include "Entity.h"


Scene1::Scene1(SDL_Window* sdlWindow_){
	window = sdlWindow_;
	renderer = nullptr;
	star1 = nullptr;
	xAxis = 60.0f;
	yAxis = 30.0f;
	IMG_Init(IMG_INIT_PNG);
}

Scene1::~Scene1(){
	IMG_Quit();
}

bool Scene1::OnCreate() {
	// Create a project matrix that moves positions from physics/world space 
	// to screen/pixel space
	int w, h;
	SDL_GetWindowSize(window,&w,&h);
	Matrix4 ndc = MMath::viewportNDC(w, h);
	Matrix4 ortho = MMath::orthographic(0.0f, xAxis, 0.0f, yAxis, -1.0f, 1.0f);
	projectionMatrix = ndc * ortho;

	//Create screen renderer
	renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
	if (!renderer) {
		std::cerr << "SDL_Error: " << SDL_GetError() << std::endl;
		return false;
	}
	//Initialize renderer color (black)
	SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);


	star1 = new Entity();
	star1->pos = Vec3(5.0f, 10.0f, 0.0f);
	star1->mass = 150.0;
	star1->SetImage("textures/star1.png", renderer);

	star2 = new Entity();
	star2->pos = Vec3(15.0f,25.0f, 0.0f);
	star2->mass = 100.0f;
	star2->SetImage("textures/star2.png", renderer);

	planet = new Entity();
	planet->pos = Vec3(10.0f, 20.0f, 0.0f);
	// Set the set the inital velocity for the planet so that it does a figure 8
	planet->mass = 1.0f;
	planet->SetImage("textures/planet.png", renderer);
	

	background = new Entity();
	background->pos = Vec3(0.0f, 30.0f, 0.0f);
	background->SetImage("textures/background.jpg", renderer); 
	// Calculate initial velocity components from speed and launch angle.
	//float iVelX = speed * cos(degrees * 3.141592f / 180.0f);
	//float iVelY = speed * sin(degrees * 3.141592f / 180.0f);

	planet->vel.x = 2.89; //giving my little planet a little push
	planet->vel.y = -0.5275;

	return true;
}

void Scene1::OnDestroy() {

	if (renderer) {
		SDL_DestroyRenderer(renderer);
		renderer = nullptr;
	}

	delete star1;
	star1 = nullptr;

}

void Scene1::HandleEvents(const SDL_Event& event)
{
	switch (event.type) {
	case SDL_KEYDOWN:
		if (event.key.keysym.scancode == SDL_SCANCODE_O) {
			star1->angleDeg -= 10.0f;
		}
		if (event.key.keysym.scancode == SDL_SCANCODE_P) {
			star1->angleDeg += 10.0f;
		}
		break;

	default:
		break;
	}
}


	void Scene1::Update(const float deltaTime) {
		const float G = 1.0f;

		// STEP 1: Direction vectors from planet to stars
		Vec3 PS1 = star1->pos - planet->pos;
		Vec3 PS2 = star2->pos - planet->pos;

		// STEP 2: Calculate distances using Pythagoras
		float r1 = sqrt(PS1.x * PS1.x + PS1.y * PS1.y);
		float r2 = sqrt(PS2.x * PS2.x + PS2.y * PS2.y);

		// STEP 3: Gravitational force magnitudes
		float fg1_mag = (G * planet->mass * star1->mass) / (r1 * r1);
		float fg2_mag = (G * planet->mass * star2->mass) / (r2 * r1);

		// STEP 4: Normalize vectors
		Vec3 PS1_normalize = PS1 / r1;
		Vec3 PS2_normalize = PS2 / r2;

		// STEP 5: Force vectors due to each star
		Vec3 Fg1 = fg1_mag * PS1_normalize;
		Vec3 Fg2 = fg2_mag * PS2_normalize;

		// STEP 6: Net gravitational force
		Vec3 netForce = Fg1 + Fg2;

		// STEP 7: Apply net force to the planet and update its velocity and position
		Vec3 acceleration = netForce / planet->mass; // F = m * a => a = F / m
		planet->vel += acceleration * deltaTime;     // Update velocity
		planet->pos += planet->vel * deltaTime;      // Update position
}

void Scene1::Render() const {
	SDL_RenderClear(renderer);

	Vec3 screenCoords;
	SDL_Rect square;
	screenCoords = projectionMatrix * background->pos;
	square.x = static_cast<int>(screenCoords.x);
	square.y = static_cast<int>(screenCoords.y);
	square.w = background->GetSurface()->w;
	square.h = background->GetSurface()->h;
	SDL_RenderCopyEx(renderer, background->GetTexture(), nullptr, &square, background->angleDeg, nullptr, SDL_FLIP_NONE);

	screenCoords = projectionMatrix * star1->pos;
	square.x = static_cast<int>(screenCoords.x);
	square.y = static_cast<int>(screenCoords.y);
	square.w = star1->GetSurface()->w * star1Scale;
	square.h = star1->GetSurface()->h * star1Scale;
	SDL_RenderCopyEx(renderer, star1->GetTexture(), nullptr, &square, star1->angleDeg, nullptr, SDL_FLIP_NONE);
	square.y = square.h / 2;
	square.x = square.w / 2;

	screenCoords = projectionMatrix * planet->pos;
	square.x = static_cast<int>(screenCoords.x);
	square.y = static_cast<int>(screenCoords.y);
	square.w = planet->GetSurface()->w * planetScale;
	square.h = planet->GetSurface()->h * planetScale;
	SDL_RenderCopyEx(renderer, planet->GetTexture(), nullptr, &square, planet->angleDeg, nullptr, SDL_FLIP_NONE);
	square.y = square.h / 2;
	square.x = square.w / 2; 

	screenCoords = projectionMatrix * star2->pos;
	square.x = static_cast<int>(screenCoords.x);
	square.y = static_cast<int>(screenCoords.y);
	square.w = star2->GetSurface()->w * star2Scale;
	square.h = star2->GetSurface()->h * star2Scale;
	SDL_RenderCopyEx(renderer, star2->GetTexture(), nullptr, &square, star2->angleDeg, nullptr, SDL_FLIP_NONE);
	square.y = square.h / 2;
	square.x = square.w / 2;
	// Update the screen
	SDL_RenderPresent(renderer);


}