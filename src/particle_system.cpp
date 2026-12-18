#include "particle_system.h"

float ParticleSystem::GetRandomFloat(float min, float max) {
	return min + (static_cast<float>(GetRandomValue(0, 10000)) / 10000.f) * (max - min);
}

Vector3 SafeNormalize(Vector3 v) {
	return (Vector3LengthSqr(v) < 1e-6f) ? Vector3{ 0.f, 1.f, 0.f } : Vector3Normalize(v);
}

void ParticleSystem::Update(float deltaTime) {
	if (particleCount < maxParticles) {
		spawnAccumulator += deltaTime;
		while (spawnAccumulator >= spawnInterval && particleCount < maxParticles) {
			spawnAccumulator -= spawnInterval;
			EmitParticle();
		}
	}

	UpdateParticles(particlePos, particleVel, particleDur, deltaTime, particleCount);

	for (size_t i = 0; i < particleCount; ) {
		particleDur[i] += deltaTime;
		if (particleDur[i] >= particleDuration) {
			DeleteParticle(i);
		}
		else {
			i++;
		}
	}
}

void ParticleSystem::Draw() const {
	DrawParticles(particlePos, particleVel, particleDur, particleCount);
}

ParticleSystem::ParticleSystem(size_t maxParticles, float spawnInterval, float particleDuration, Emiter emiter)
	: maxParticles(maxParticles), spawnInterval(spawnInterval), particleDuration(particleDuration), emiter(emiter) {
	SetMaxParticles(maxParticles);
}

void ParticleSystem::SetMaxParticles(size_t maxParticles) {
	this->maxParticles = maxParticles;
	particlePos.resize(maxParticles);
	particleVel.resize(maxParticles);
	particleDur.resize(maxParticles);
}

void ParticleSystem::EmitParticle() {
	if (particleCount < maxParticles) {
		particlePos[particleCount] = emiter.GetSpawnPos() + position;
		particleVel[particleCount] = emiter.GetVelocity();
		particleDur[particleCount] = 0.f;
		particleCount++;
	}
}

void ParticleSystem::DeleteParticle(size_t index) {
	if (particleCount > 0) {
		particleCount--;
		particlePos[index] = particlePos[particleCount];
		particleVel[index] = particleVel[particleCount];
		particleDur[index] = particleDur[particleCount];
	}
}

Vector3 Emiter::GetSpawnPos() const {
	if (emiterRadius <= 0.f) {
		return { 0.f, 0.f, 0.f };
	}

	Vector3 axis = SafeNormalize(dir);
	Vector3 radialDir = Vector3Normalize(Vector3Perpendicular(axis));

	float spinAngle = ParticleSystem::GetRandomFloat(0.f, 2.f * PI);
	radialDir = Vector3RotateByAxisAngle(radialDir, axis, spinAngle);

	float radius = ParticleSystem::GetRandomFloat(0.f, emiterRadius);
	return Vector3Scale(radialDir, radius);
}

Vector3 Emiter::GetVelocity() const {
	Vector3 axis = SafeNormalize(dir);
	Vector3 tiltAxis = Vector3Normalize(Vector3Perpendicular(axis));

	float tiltAngle = ParticleSystem::GetRandomFloat(0.f, coneAngleDeg * DEG2RAD);
	Vector3 coneDir = Vector3RotateByAxisAngle(axis, tiltAxis, tiltAngle);

	float spinAngle = ParticleSystem::GetRandomFloat(0.f, 2.f * PI);
	coneDir = Vector3RotateByAxisAngle(coneDir, axis, spinAngle);
	
	float speed = ParticleSystem::GetRandomFloat(minVel, maxVel);
	return Vector3Scale(coneDir, speed);
}

DefaultParticle::DefaultParticle(Vector3 position, const char* textureFile, float particleScale) : ParticleSystem() {
	texture = LoadTexture(textureFile);
	this->position = position;
	this->particleScale = particleScale;
}

DefaultParticle::~DefaultParticle() {
	UnloadTexture(texture);
}

Vector3 DefaultParticle::ComputeAcceleration(Vector3 velocity) const {
	return Vector3{ 0.f, -9.8f, 0.f } - velocity * 0.05f;
}

void DefaultParticle::UpdateParticles(std::vector<Vector3>& particlePos, std::vector<Vector3>& particleVel, 
	std::vector<float>& particleDur, float deltaTime, size_t particleCount) {
	for (int i = 0; i < particleCount; i++) {
		Vector3 v1 = particleVel[i];
		Vector3 a1 = ComputeAcceleration(v1);

		Vector3 v2 = particleVel[i] + (0.5f * deltaTime * a1);
		Vector3 a2 = ComputeAcceleration(v2);

		Vector3 v3 = particleVel[i] + (0.5f * deltaTime * a2);
		Vector3 a3 = ComputeAcceleration(v3);

		Vector3 v4 = particleVel[i] + (0.5f * deltaTime * a3);
		Vector3 a4 = ComputeAcceleration(v4);

		Vector3 dr = (v1 + (v2 * 2.f) + (v3 * 2.f) + v4) * deltaTime / 6.f;

		Vector3 dv = (a1 + (a2 * 2.f) + (a3 * 2.f) + a4) * deltaTime / 6.f;

		particlePos[i] = particlePos[i] + dr;
		particleVel[i] = particleVel[i] + dv;
	}
}

void DefaultParticle::DrawParticles(std::vector<Vector3> const& particlePos, std::vector<Vector3> const& particleVel, 
	std::vector<float> const& particleDur, size_t particleCount) const {
	Camera3D camera = PlayerCamera::GetCamera().GetCameraData();
	for (size_t i = 0; i < particleCount; i++) {
		float scale = (1.f - Clamp((particleDur[i] / particleDuration - 0.5f) * 2.f, 0.f, 1.f)) * particleScale;
		DrawBillboard(camera, texture, particlePos[i], scale, WHITE);
	}
}

DefaultParticle::DefaultParticle(DefaultParticle&& other) noexcept
	: ParticleSystem(std::move(other)), texture(other.texture), particleScale(other.particleScale) {
}

DefaultParticle& DefaultParticle::operator=(DefaultParticle&& other) noexcept {
	if (this != &other) {
		texture = other.texture;
		particleScale = other.particleScale;
		other.texture = Texture2D{};
	}
	return *this;
}

BoundingBox DefaultParticle::GetBounds() const {
	return { { position.x - 0.5f, position.y - 0.5f, position.z - 0.5f },
			{ position.x + 0.5f, position.y + 0.5f, position.z + 0.5f } };
}
