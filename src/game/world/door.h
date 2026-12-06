#pragma once

bbRef<Doors> CreateDoor(int lvl, float x, float y, float z, float angle, bbRef<Rooms> room, int dopen = 0, int big = 0, int keycard = 0, std::string code = "", int useCollisionMesh = 0);
int CreateButton(float x, float y, float z, float pitch, float yaw, float roll = 0.0f);
void UpdateDoors();
void UseDoor(bbRef<Doors> d, int showmsg = 1, int playsfx = 1);
void RemoveDoor(bbRef<Doors> d);
