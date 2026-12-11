#include "datatypes.h"
#include "roomDesign.h"

const st_MapGenTunning MAP_1_TUNNING = {.density = 35,
                                        .maxAttempts = 100,
                                        .minGeneratedRooms = 5,
                                        .maxGeneratedRooms = 20,
                                        .maxDistanceFromStart = 10,
                                        .specialDoubleRoomChance = 0.3f,
                                        .blacksmithRoomChance = 0.1f};

const st_MapGenTunning MAP_2_TUNNING = {.density = 35,
                                        .maxAttempts = 100,
                                        .minGeneratedRooms = 20,
                                        .maxGeneratedRooms = 30,
                                        .maxDistanceFromStart = 30,
                                        .specialDoubleRoomChance = 0.3f,
                                        .blacksmithRoomChance = 0.2f};

const st_MapGenTunning MAP_3_TUNNING = {.density = 50,
                                        .maxAttempts = 100,
                                        .minGeneratedRooms = 20,
                                        .maxGeneratedRooms = 40,
                                        .maxDistanceFromStart = 40,
                                        .specialDoubleRoomChance = 0.5f,
                                        .blacksmithRoomChance = 0.4f};

/*
static int dummyRoomMap[MAX_ROOMS] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
                                      0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
                                      0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
                                      0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
                                      0, 0, 0, 0, 0, 13, 0, 0, 0, 0,
                                      0, 9, 11, 11, 11, 1, 5, 0, 0, 0,
                                      0, 6, 0, 0, 0, 7, 4, 11, 10, 0,
                                      9, 8, 0, 0, 0, 0, 0, 0, 6, 0,
                                      12, 0, 0, 0, 0, 0, 0, 0, 12, 0,
                                      0, 0, 0, 0, 0, 0, 0, 0, 0, 0};

static Vector2 startRoom = {5, 5};
static Vector2 endRoom = {8, 8};
*/
