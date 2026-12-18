#pragma once
#include "particle_system.h"

class Sparks : public DefaultParticle {
public:
	Sparks(Vector3 position) : DefaultParticle(position, "resources/spark.png", 0.4f) {
		emiter.minVel = 4.f;
		emiter.maxVel = 8.f;
		emiter.dir = Vector3Normalize({ 
			ParticleSystem::GetRandomFloat(-1.f, 1.f), 
			ParticleSystem::GetRandomFloat(0.f, 1.f),
			ParticleSystem::GetRandomFloat(-1.f, 1.f)
			});
		emiter.coneAngleDeg = 20.f;
		emiter.emiterRadius = 0.10f;
		spawnInterval = 0.000001f;
		SetMaxParticles(40);
		particleDuration = 1.0f;
	}
};