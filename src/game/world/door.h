#pragma once

bbRef<Door> CreateDoor(int lvl, float x, float y, float z, float angle, bbRef<Room> room, int dopen = 0, int big = 0, int keycard = 0, std::string code = "", int useCollisionMesh = 0);
eng::Entity CreateButton(float x, float y, float z, float pitch, float yaw, float roll = 0.0f);
void UpdateDoors();
void UseDoor(bbRef<Door> d, int showmsg = 1, int playsfx = 1);
void RemoveDoor(bbRef<Door> d);
