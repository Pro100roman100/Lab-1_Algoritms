#pragma once
#include "particle_system.h"

class WaterFountain : public DefaultParticle {
public:
	WaterFountain(Vector3 position) : DefaultParticle(position, "resources/water_splash.png", .15f) {
		emiter.minVel = 9.f;
		emiter.maxVel = 20.f;
		emiter.coneAngleDeg = 9.f;
		emiter.emiterRadius = 0.25f;
		spawnInterval = 0.002f;
		SetMaxParticles(2000);
		particleDuration = 4.f;
	}
};