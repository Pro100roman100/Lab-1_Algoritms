#include "map_save.h"
#include "dynamic_sphere.h"
#include "skittle.h"
#include "bowling_target.h"
#include "robot.h"
#include "water_fountain.h"
#include "sparks.h"

#include <sstream>
#include <vector>

bool MapSave::LoadFromFile(std::string filename) {
	std::ifstream mapFile(filename + ".map");
	if (!mapFile.is_open()) {
		LOG("Failed to open map file " + filename + ".map when loading");
		return false;
	}

	struct MapObject {
		Objects type;
		Vector3 position;
	};

	std::vector<MapObject> objects;
	std::string line;
	while (std::getline(mapFile, line)) {
		if (line.empty()) {
			continue;
		}

		std::istringstream record(line);
		int type;
		Vector3 position;
		std::string extra;
		if (!(record >> type >> position.x >> position.y >> position.z) ||
			record >> extra ||
			type < Objects::Cube1x1Pos || type > Objects::SparkPos) {
			LOG("Invalid record in map file " + filename + ".map");
			return false;
		}

		objects.push_back({ static_cast<Objects>(type), position });
	}

	GameWorld& world = GameWorld::GetInstance();
	world.ClearWorld();
	bool targetLoaded = false;
	bool cameraLoaded = false;
	std::vector<GameObject*> parcedObjects;
	for (const MapObject& object : objects) {
		switch (object.type) {
		case Objects::Cube1x1Pos:
			parcedObjects.push_back(new StaticCube(object.position, { 1.0f, 1.0f, 1.0f }));
			break;
		case Objects::Cube10x10Pos:
			parcedObjects.push_back(new StaticCube(object.position, { 10.0f, 1.0f, 10.0f }));
			break;
		case Objects::TargetPos:
			if (!targetLoaded) {
				parcedObjects.push_back(new Target(object.position));
				targetLoaded = true;
			}
			break;
		case Objects::BowlingTargetPos:
			if (!targetLoaded) {
				parcedObjects.push_back(new BowlingTarget(object.position));
				targetLoaded = true;
			}
			break;
		case Objects::BowlingTargetBigPos:
			if (!targetLoaded) {
				parcedObjects.push_back(new BowlingTarget(object.position, 3.f));
				targetLoaded = true;
			}
			break;
		case Objects::DynamicSpherePos:
			parcedObjects.push_back(new DynamicSphere(object.position));
			break;
		case Objects::SkittlePos:
			parcedObjects.push_back(new Skittle(object.position));
			break;
		case Objects::CameraPos:
			if (!cameraLoaded) {
				parcedObjects.push_back(new CameraMarker(object.position));
				PlayerCamera::GetCamera().SetPosition(object.position);
				cameraLoaded = true;
			}
			break;
		case Objects::RobotPos:
			parcedObjects.push_back(new Robot(object.position));
			break;
		case Objects::WaterFountainPos:
			parcedObjects.push_back(new WaterFountain(object.position));
			break;
		case Objects::SparkPos:
			parcedObjects.push_back(new Sparks(object.position));
			break;
		}
	}
	world.AddSceneObjects(parcedObjects);
	GameWorld::GetInstance().PhysicsUpdate();
	MapSave::SaveToFile("temp");

	LOG("Map loaded from " + filename + ".map");
	return true;
}

bool MapSave::SaveToFile(std::string filename) {
	std::ofstream mapFile(filename + ".map");
	if (!mapFile.is_open()) {
		LOG("Failed to open map file " + filename + ".map when saving");
		return false;
	}

	bool targetSaved = false;
	bool cameraSaved = false;
	for (GameObject* object : GameWorld::GetInstance().GetObjects()) {
		if (auto skittle = dynamic_cast<Skittle*>(object)) {
			mapFile << Objects::SkittlePos << " " << skittle->position.x << " " << skittle->position.y << " " << skittle->position.z << std::endl;
		}
		else if (auto cube = dynamic_cast<StaticCube*>(object)) {
			if(abs(cube->size.x - 10.0f) < 0.001f)
				mapFile << Objects::Cube10x10Pos << " " << cube->position.x << " " << cube->position.y << " " << cube->position.z << std::endl;
			else
				mapFile << Objects::Cube1x1Pos << " " << cube->position.x << " " << cube->position.y << " " << cube->position.z << std::endl;
		}
		else if (auto target = dynamic_cast<BowlingTarget*>(object)) {
			if (targetSaved) {
				LOG("Duplicate targets, only one is saved");
				continue;
			}
			if (abs(target->size - 1.0f) < 0.001f)
				mapFile << Objects::BowlingTargetPos << " " << target->position.x << " " << target->position.y << " " << target->position.z << std::endl;
			else
				mapFile << Objects::BowlingTargetBigPos << " " << target->position.x << " " << target->position.y << " " << target->position.z << std::endl;
			targetSaved = true;
		}
		else if (auto target = dynamic_cast<Target*>(object)) {
			if (targetSaved) {
				LOG("Duplicate targets, only one is saved");
				continue;
			}
			mapFile << Objects::TargetPos << " " << target->position.x << " " << target->position.y << " " << target->position.z<< std::endl;
			targetSaved = true;
		}
		else if (auto camera = dynamic_cast<CameraMarker*>(object)) {
			if (cameraSaved) {
				LOG("Duplicate cameras, only one is saved");
				continue;
			}
			mapFile << Objects::CameraPos << " " << camera->position.x << " " << camera->position.y << " " << camera->position.z << std::endl;
			cameraSaved = true;
		}
		else if (auto sphere = dynamic_cast<DynamicSphere*>(object)) {
			mapFile << Objects::DynamicSpherePos << " " << sphere->position.x << " " << sphere->position.y << " " << sphere->position.z << std::endl;
		}
		else if (auto robot = dynamic_cast<Robot*>(object)) {
			mapFile << Objects::RobotPos << " " << robot->position.x << " " << robot->position.y << " " << robot->position.z << std::endl;
		}
		else if (auto fountain = dynamic_cast<WaterFountain*>(object)) {
			mapFile << Objects::WaterFountainPos << " " << fountain->position.x << " " << fountain->position.y << " " << fountain->position.z << std::endl;
		}
		else if (auto sparks = dynamic_cast<Sparks*>(object)) {
			mapFile << Objects::SparkPos << " " << sparks->position.x << " " << sparks->position.y << " " << sparks->position.z << std::endl;
		}
	}

	LOG("Map saved to " + filename + ".map");
	return true;
}