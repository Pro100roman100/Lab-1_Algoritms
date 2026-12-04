#pragma once
#include "particle_system.h"

class WaterFountain : public DefaultParticle {
public:
	WaterFountain(Vector3 position) : DefaultParticle(position, "resources/water_splash.png", .15f) {
		emiter.minVel = 9.f;
		emiter.maxVel = 14.f;
		emiter.coneAngleDeg = 12.f;
		spawnInterval = 0.005f;
		SetMaxParticles(5000);
		particleDuration = 3.f;
	}
};