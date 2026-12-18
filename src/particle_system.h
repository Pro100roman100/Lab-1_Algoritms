#pragma once

#include "game_object.h"
#include "player_camera.h"
#include <vector>
#include <functional>

struct Emiter {
	Vector3 dir = { 0.f, 1.f, 0.f };
	float minVel = 50.f;
	float maxVel = 100.f;
	float emiterRadius = 1.f;
	float coneAngleDeg = 25.f;

	Vector3 GetSpawnPos() const;
	Vector3 GetVelocity() const;
};

class ParticleSystem : public UpdatableObject, public DrawableObject {
public:

	void Update(float deltaTime) override;
	void Draw() const override;

	static float GetRandomFloat(float min, float max);

protected:
	ParticleSystem(size_t maxParticles = 500, float spawnInterval = .1f, float particleDuration = 2.f, Emiter emiter = {});
	virtual ~ParticleSystem() = default;

	virtual void UpdateParticles(std::vector<Vector3>& particlePos, std::vector<Vector3>& particleVel,
		std::vector<float>& particleDur, float deltaTime, size_t particleCount) = 0;
	virtual void DrawParticles(std::vector<Vector3> const& particlePos, std::vector<Vector3> const& particleVel,
		std::vector<float> const& particleDur, size_t particleCount) const = 0;

	void SetMaxParticles(size_t maxParticles);

	float particleDuration = 2.f;
	float spawnInterval = .1f;
	Emiter emiter;
private:
	void EmitParticle();
	void DeleteParticle(size_t index);

	size_t maxParticles = 500;
	std::vector<Vector3> particlePos;
	std::vector<Vector3> particleVel;
	std::vector<float> particleDur;
	size_t particleCount = 0;

	float spawnAccumulator = 0.f;
};

class DefaultParticle : public ParticleSystem {
public:
	DefaultParticle(Vector3 position, const char* textureFile, float particleScale);
	~DefaultParticle();
	DefaultParticle(const DefaultParticle&) = delete;
	DefaultParticle& operator=(const DefaultParticle&) = delete;
	DefaultParticle(DefaultParticle&& other) noexcept;
	DefaultParticle& operator=(DefaultParticle&& other) noexcept;

	virtual BoundingBox GetBounds() const override;

protected:
	void UpdateParticles(std::vector<Vector3>& particlePos, std::vector<Vector3>& particleVel, std::vector<float>& particleDur, float deltaTime, size_t particleCount) override;
	void DrawParticles(std::vector<Vector3> const& particlePos, std::vector<Vector3> const& particleVel, std::vector<float> const& particleDur, size_t particleCount) const override;

private:
	inline Vector3 ComputeAcceleration(Vector3 velocity) const;
	Texture2D texture;
	float particleScale;
};