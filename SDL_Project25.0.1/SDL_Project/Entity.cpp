#include "Entity.h"

Entity::Entity(): // this is an initializer list
	surface(nullptr), 
	texture(nullptr), 
	angleDeg(0.0f), 
	mass(1.0f),
	r(1.0f)
{
}

Entity::~Entity() {
	SDL_FreeSurface(surface);
	SDL_DestroyTexture(texture);
	surface = nullptr;
	texture = nullptr;
}


void Entity::SetImage(const char* filename, SDL_Renderer* renderer) {
	surface = IMG_Load(filename);
	if (surface == nullptr) {
		std::cerr << "Did you spell the file right?" << std::endl;
	}
	texture = SDL_CreateTextureFromSurface(renderer, surface);
}

void Entity::ApplyForce(Vec3 force)
{
	acc.x = force.x / mass; 
	acc.y = force.y / mass; 
	acc.z = force.z / mass;
}

void Entity::Update(float deltaTime)
{
	pos.x += vel.x * deltaTime + 0.5f * acc.x * (deltaTime * deltaTime);
	pos.y += vel.y * deltaTime + 0.5f * acc.y * (deltaTime * deltaTime);
	//pos.print("POSITION VECTOR");
	vel.x += acc.x * deltaTime;
	vel.y += acc.y * deltaTime;
}
