#include "Scene0.h"
#include <SDL.h>
#include <SDL_image.h>
#include <MMath.h>
#include <iostream>
#include "Entity.h"


Scene0::Scene0(SDL_Window* sdlWindow_){
	window = sdlWindow_;
	renderer = nullptr;
	ball = nullptr;
	xAxis = 30.0f;
	yAxis = 15.0f;
	IMG_Init(IMG_INIT_PNG);
}

Scene0::~Scene0(){
	IMG_Quit();
}

bool Scene0::OnCreate() {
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
	
	ball = new Entity();
	ball->pos = Vec3(5.0f, 10.0f, 0.0f);
	ball->SetImage("textures/ball.png", renderer);

	flappyBird = new Entity();
	flappyBird->pos = Vec3(2.0f, 5.0f, 0.0f);
	// Set the bird's mass.
	flappyBird->mass = 2.0f;
	flappyBird->SetImage("textures/flappyBird.png", renderer);
	

	// Calculate initial velocity components from speed and launch angle.
	float speed = 30.0f;
	float degrees = 27.0f;
	float iVelX = speed * cos(degrees * 3.141592f / 180.0f);
	float iVelY = speed * sin(degrees * 3.141592f / 180.0f);

	flappyBird->vel.x = iVelX;
	flappyBird->vel.y = iVelY;


	cliff = new Entity();
	cliff->pos = Vec3(2.0f, 5.0f, 0.0f);
	cliff->SetImage("textures/cliff.png", renderer); 

	return true;
}

void Scene0::OnDestroy() {

	if (renderer) {
		SDL_DestroyRenderer(renderer);
		renderer = nullptr;
	}

	delete ball;
	ball = nullptr;

}

void Scene0::HandleEvents(const SDL_Event& event)
{
	switch (event.type) {
	case SDL_KEYDOWN:
		// Change angle of the ball
		if (event.key.keysym.scancode == SDL_SCANCODE_O) {
			ball->angleDeg -= 10.0f;
		}
		if (event.key.keysym.scancode == SDL_SCANCODE_P) {
			ball->angleDeg += 10.0f;
		}
		break;

	default:
		break;
	}
}


void Scene0::Update(const float deltaTime) {
	Vec3 gravityForce = flappyBird->mass * Vec3(0.0f, -9.8f, 0.0f);
	Vec3 windForce = Vec3(0.0f , 0.0f, -30.0f);
	Vec3 dragforce = -0.2 * flappyBird->vel;
	Vec3 totalforce = gravityForce + dragforce + windForce;
	
	flappyBird->ApplyForce(totalforce);
	flappyBird->Update(deltaTime);

	//old messed up code below
	//flappyBird->acc = Vec3(0.0f, 0.0f, 0.0f); 
	//// Apply gravity force (F = mass * gravity).wind and drag force F_drag = -dragCoeff * velocity. here
	//flappyBird->ApplyForce(Vec3(0.0f, flappyBird->mass * -9.8f, 0.0f));    // Gravity
	//flappyBird->ApplyForce(Vec3(flappyBird->mass * -30.0f, 0.0f, 0.0f));      // Wind
	//float dragCoeff = 0.2f;
	//Vec3 dragForce(-dragCoeff * flappyBird->vel.x, -dragCoeff * flappyBird->vel.y, 0.0f);
	//flappyBird->ApplyForce(dragForce); 

	//Vec3 netAcceleration = flappyBird->acc; //declaring netacc to flappys acc

	//// Update position using the updated velocity.
	/*flappyBird->pos.x += flappyBird->vel.x * deltaTime;
	flappyBird->pos.y += flappyBird->vel.y * deltaTime;

	flappyBird->pos.x += flappyBird->vel.x * deltaTime;
	flappyBird->pos.y += flappyBird->vel.y * deltaTime;*/



}

void Scene0::Render() const {
	SDL_RenderClear(renderer);

	// Display the ball object on the screen
	Vec3 screenCoords = projectionMatrix * ball->pos;
	SDL_Rect square;
	square.x = static_cast<int>(screenCoords.x);
	square.y = static_cast<int>(screenCoords.y);
	square.w = ball->GetSurface()->w;
	square.h = ball->GetSurface()->h;
	SDL_RenderCopyEx(renderer, ball->GetTexture(), nullptr, &square, ball->angleDeg, nullptr, SDL_FLIP_NONE);
	

	screenCoords = projectionMatrix * cliff->pos;
	square.x = static_cast<int>(screenCoords.x);
	square.y = static_cast<int>(screenCoords.y);
	square.w = cliff->GetSurface()->w;
	square.h = cliff->GetSurface()->h;
	SDL_RenderCopyEx(renderer, cliff->GetTexture(), nullptr, &square, cliff->angleDeg, nullptr, SDL_FLIP_NONE);

	// Display the flappy bird object on the screen
	screenCoords = projectionMatrix * flappyBird->pos;
	square.x = static_cast<int>(screenCoords.x);
	square.y = static_cast<int>(screenCoords.y);
	square.w = flappyBird->GetSurface()->w * flappyBirdScale; // we will scale the bird 
	square.h = flappyBird->GetSurface()->h * flappyBirdScale;
	SDL_RenderCopyEx(renderer, flappyBird->GetTexture(), nullptr, &square, flappyBird->angleDeg, nullptr, SDL_FLIP_NONE);

	// Update the screen
	SDL_RenderPresent(renderer);


}