#include "roomDesign.h"
#include <algorithm>
#include <cstddef>
#include <iterator>
#include <random>

template <std::size_t N>
static void selectRoomDesign(
    e_RoomType type, std::vector<st_Objects> &objects,
    const st_Objects (&designs)[N][MAX_OBJECTS_PER_ROOM])
{
    int selected = 0;

    // if (type == ROOM_NORMAL)
    {
        selected = GetRandomValue(0, static_cast<int>(N) - 1);
    }

    const auto &design = designs[selected];
    objects.reserve(
        std::count_if(
            std::begin(design),
            std::end(design),
            [](const st_Objects &object) { return object.type != OBJECT_NONE; }));
    for (const st_Objects &object : design)
    {
        if (object.type != OBJECT_NONE)
        {
            objects.push_back(object);
        }
    }
}

static void roomDesignNSEW(e_RoomType type, std::vector<st_Objects> &objects);
static void roomDesignNSE(e_RoomType type, std::vector<st_Objects> &objects);
static void roomDesignNSW(e_RoomType type, std::vector<st_Objects> &objects);
static void roomDesignNEW(e_RoomType type, std::vector<st_Objects> &objects);
static void roomDesignSEW(e_RoomType type, std::vector<st_Objects> &objects);
static void roomDesignNS(e_RoomType type, std::vector<st_Objects> &objects);
static void roomDesignNE(e_RoomType type, std::vector<st_Objects> &objects);
static void roomDesignNW(e_RoomType type, std::vector<st_Objects> &objects);
static void roomDesignSE(e_RoomType type, std::vector<st_Objects> &objects);
static void roomDesignSW(e_RoomType type, std::vector<st_Objects> &objects);
static void roomDesignEW(e_RoomType type, std::vector<st_Objects> &objects);
static void roomDesignN(e_RoomType type, std::vector<st_Objects> &objects);
static void roomDesignS(e_RoomType type, std::vector<st_Objects> &objects);
static void roomDesignE(e_RoomType type, std::vector<st_Objects> &objects);
static void roomDesignW(e_RoomType type, std::vector<st_Objects> &objects);

std::vector<st_Objects> GetRoomDesign(e_RoomLayout layout, e_RoomType type)
{
    std::vector<st_Objects> objects;
    switch (layout)
    {
    case ROOM_LAYOUT_NSEW:
        roomDesignNSEW(type, objects);
        break;
    case ROOM_LAYOUT_NSE:
        roomDesignNSE(type, objects);
        break;
    case ROOM_LAYOUT_NSW:
        roomDesignNSW(type, objects);
        break;
    case ROOM_LAYOUT_NEW:
        roomDesignNEW(type, objects);
        break;
    case ROOM_LAYOUT_SEW:
        roomDesignSEW(type, objects);
        break;
    case ROOM_LAYOUT_NS:
        roomDesignNS(type, objects);
        break;
    case ROOM_LAYOUT_NE:
        roomDesignNE(type, objects);
        break;
    case ROOM_LAYOUT_NW:
        roomDesignNW(type, objects);
        break;
    case ROOM_LAYOUT_SE:
        roomDesignSE(type, objects);
        break;
    case ROOM_LAYOUT_SW:
        roomDesignSW(type, objects);
        break;
    case ROOM_LAYOUT_EW:
        roomDesignEW(type, objects);
        break;
    case ROOM_LAYOUT_N:
        roomDesignN(type, objects);
        break;
    case ROOM_LAYOUT_S:
        roomDesignS(type, objects);
        break;
    case ROOM_LAYOUT_E:
        roomDesignE(type, objects);
        break;
    case ROOM_LAYOUT_W:
        roomDesignW(type, objects);
        break;
    }
    return objects;
}

static void roomDesignNSEW(e_RoomType type, std::vector<st_Objects> &objects)
{
    static const st_Objects designs[][MAX_OBJECTS_PER_ROOM] = {
        {// Option 0: empty interior
         {{0, 0, 8, 0}, OBJECT_WALL},
         {{10, 0, 18, 0}, OBJECT_WALL},
         {{0, 0, 0, 6}, OBJECT_WALL},
         {{0, 8, 0, 14}, OBJECT_WALL},
         {{0, 14, 8, 14}, OBJECT_WALL},
         {{10, 14, 18, 14}, OBJECT_WALL},
         {{18, 0, 18, 6}, OBJECT_WALL},
         {{18, 8, 18, 14}, OBJECT_WALL}},
        {// Option 1: same doors, with a internal walls
         {{0, 0, 8, 0}, OBJECT_WALL},
         {{10, 0, 18, 0}, OBJECT_WALL},
         {{0, 0, 0, 6}, OBJECT_WALL},
         {{0, 8, 0, 14}, OBJECT_WALL},
         {{0, 14, 8, 14}, OBJECT_WALL},
         {{10, 14, 18, 14}, OBJECT_WALL},
         {{18, 0, 18, 6}, OBJECT_WALL},
         {{18, 8, 18, 14}, OBJECT_WALL},
         {{3, 4, 7, 4}, OBJECT_WALL},
         {{7, 3, 7, 4}, OBJECT_WALL},
         {{4, 3, 4, 5}, OBJECT_WALL},
         {{6, 5, 6, 5}, OBJECT_WALL},
         {{13, 10, 13, 10}, OBJECT_WALL}},
        {// Option 2: same doors, with a internal rocks
         {{0, 0, 8, 0}, OBJECT_WALL},
         {{10, 0, 18, 0}, OBJECT_WALL},
         {{0, 0, 0, 6}, OBJECT_WALL},
         {{0, 8, 0, 14}, OBJECT_WALL},
         {{0, 14, 8, 14}, OBJECT_WALL},
         {{10, 14, 18, 14}, OBJECT_WALL},
         {{18, 0, 18, 6}, OBJECT_WALL},
         {{18, 8, 18, 14}, OBJECT_WALL},
         {{4, 4, 4, 4}, OBJECT_ROCK},
         {{13, 8, 13, 8}, OBJECT_ROCK}},
        {// Option 3: same doors, with water
         {{0, 0, 8, 0}, OBJECT_WALL},
         {{10, 0, 18, 0}, OBJECT_WALL},
         {{0, 0, 0, 6}, OBJECT_WALL},
         {{0, 8, 0, 14}, OBJECT_WALL},
         {{0, 14, 8, 14}, OBJECT_WALL},
         {{10, 14, 18, 14}, OBJECT_WALL},
         {{18, 0, 18, 6}, OBJECT_WALL},
         {{18, 8, 18, 14}, OBJECT_WALL},
         {{10, 1, 17, 6}, OBJECT_WATER}}};

    selectRoomDesign(type, objects, designs);
}

static void roomDesignNSE(e_RoomType type, std::vector<st_Objects> &objects)
{
    static const st_Objects designs[][MAX_OBJECTS_PER_ROOM] = {{
        {{0, 0, 8, 0}, OBJECT_WALL},
        {{10, 0, 18, 0}, OBJECT_WALL},
        {{0, 0, 0, 14}, OBJECT_WALL},
        {{0, 14, 8, 14}, OBJECT_WALL},
        {{10, 14, 18, 14}, OBJECT_WALL},
        {{18, 0, 18, 6}, OBJECT_WALL},
        {{18, 8, 18, 14}, OBJECT_WALL},
    }};

    selectRoomDesign(type, objects, designs);
}

static void roomDesignNSW(e_RoomType type, std::vector<st_Objects> &objects)
{
    static const st_Objects designs[][MAX_OBJECTS_PER_ROOM] = {{
        {{0, 0, 8, 0}, OBJECT_WALL},
        {{10, 0, 18, 0}, OBJECT_WALL},
        {{0, 0, 0, 6}, OBJECT_WALL},
        {{0, 8, 0, 14}, OBJECT_WALL},
        {{0, 14, 8, 14}, OBJECT_WALL},
        {{10, 14, 18, 14}, OBJECT_WALL},
        {{18, 0, 18, 14}, OBJECT_WALL},
    }};

    selectRoomDesign(type, objects, designs);
}

static void roomDesignNEW(e_RoomType type, std::vector<st_Objects> &objects)
{
    static const st_Objects designs[][MAX_OBJECTS_PER_ROOM] = {{
        {{0, 0, 8, 0}, OBJECT_WALL},
        {{10, 0, 18, 0}, OBJECT_WALL},
        {{0, 0, 0, 6}, OBJECT_WALL},
        {{0, 8, 0, 14}, OBJECT_WALL},
        {{0, 14, 18, 14}, OBJECT_WALL},
        {{18, 0, 18, 6}, OBJECT_WALL},
        {{18, 8, 18, 14}, OBJECT_WALL},
    }};

    selectRoomDesign(type, objects, designs);
}

static void roomDesignSEW(e_RoomType type, std::vector<st_Objects> &objects)
{
    static const st_Objects designs[][MAX_OBJECTS_PER_ROOM] = {{
        {{0, 0, 18, 0}, OBJECT_WALL},
        {{0, 0, 0, 6}, OBJECT_WALL},
        {{0, 8, 0, 14}, OBJECT_WALL},
        {{0, 14, 8, 14}, OBJECT_WALL},
        {{10, 14, 18, 14}, OBJECT_WALL},
        {{18, 0, 18, 6}, OBJECT_WALL},
        {{18, 8, 18, 14}, OBJECT_WALL},
    }};

    selectRoomDesign(type, objects, designs);
}

static void roomDesignNS(e_RoomType type, std::vector<st_Objects> &objects)
{
    static const st_Objects designs[][MAX_OBJECTS_PER_ROOM] = {{
        {{0, 0, 8, 0}, OBJECT_WALL},
        {{10, 0, 18, 0}, OBJECT_WALL},
        {{0, 0, 0, 14}, OBJECT_WALL},
        {{0, 14, 8, 14}, OBJECT_WALL},
        {{10, 14, 18, 14}, OBJECT_WALL},
        {{18, 0, 18, 14}, OBJECT_WALL},
    }};

    selectRoomDesign(type, objects, designs);
}

static void roomDesignNE(e_RoomType type, std::vector<st_Objects> &objects)
{
    static const st_Objects designs[][MAX_OBJECTS_PER_ROOM] = {{
        {{0, 0, 8, 0}, OBJECT_WALL},
        {{10, 0, 18, 0}, OBJECT_WALL},
        {{0, 0, 0, 14}, OBJECT_WALL},
        {{0, 14, 18, 14}, OBJECT_WALL},
        {{18, 0, 18, 6}, OBJECT_WALL},
        {{18, 8, 18, 14}, OBJECT_WALL},
    }};

    selectRoomDesign(type, objects, designs);
}

static void roomDesignNW(e_RoomType type, std::vector<st_Objects> &objects)
{
    static const st_Objects designs[][MAX_OBJECTS_PER_ROOM] = {{
        {{0, 0, 8, 0}, OBJECT_WALL},
        {{10, 0, 18, 0}, OBJECT_WALL},
        {{0, 0, 0, 6}, OBJECT_WALL},
        {{0, 8, 0, 14}, OBJECT_WALL},
        {{0, 14, 18, 14}, OBJECT_WALL},
        {{18, 0, 18, 14}, OBJECT_WALL},
    }};

    selectRoomDesign(type, objects, designs);
}

static void roomDesignSE(e_RoomType type, std::vector<st_Objects> &objects)
{
    static const st_Objects designs[][MAX_OBJECTS_PER_ROOM] = {{
        {{0, 0, 18, 0}, OBJECT_WALL},
        {{0, 0, 0, 14}, OBJECT_WALL},
        {{0, 14, 8, 14}, OBJECT_WALL},
        {{10, 14, 18, 14}, OBJECT_WALL},
        {{18, 0, 18, 6}, OBJECT_WALL},
        {{18, 8, 18, 14}, OBJECT_WALL},
    }};

    selectRoomDesign(type, objects, designs);
}

static void roomDesignSW(e_RoomType type, std::vector<st_Objects> &objects)
{
    static const st_Objects designs[][MAX_OBJECTS_PER_ROOM] = {{
        {{0, 0, 18, 0}, OBJECT_WALL},
        {{0, 0, 0, 6}, OBJECT_WALL},
        {{0, 8, 0, 14}, OBJECT_WALL},
        {{0, 14, 8, 14}, OBJECT_WALL},
        {{10, 14, 18, 14}, OBJECT_WALL},
        {{18, 0, 18, 14}, OBJECT_WALL},
    }};

    selectRoomDesign(type, objects, designs);
}

static void roomDesignEW(e_RoomType type, std::vector<st_Objects> &objects)
{
    static const st_Objects designs[][MAX_OBJECTS_PER_ROOM] = {{
        {{0, 0, 18, 0}, OBJECT_WALL},
        {{0, 0, 0, 6}, OBJECT_WALL},
        {{0, 8, 0, 14}, OBJECT_WALL},
        {{0, 14, 18, 14}, OBJECT_WALL},
        {{18, 0, 18, 6}, OBJECT_WALL},
        {{18, 8, 18, 14}, OBJECT_WALL},
    }};

    selectRoomDesign(type, objects, designs);
}

static void roomDesignN(e_RoomType type, std::vector<st_Objects> &objects)
{
    static const st_Objects designs[][MAX_OBJECTS_PER_ROOM] = {{
        {{0, 0, 8, 0}, OBJECT_WALL},
        {{10, 0, 18, 0}, OBJECT_WALL},
        {{0, 0, 0, 14}, OBJECT_WALL},
        {{0, 14, 18, 14}, OBJECT_WALL},
        {{18, 0, 18, 14}, OBJECT_WALL},
    }};

    selectRoomDesign(type, objects, designs);
}

static void roomDesignS(e_RoomType type, std::vector<st_Objects> &objects)
{
    static const st_Objects designs[][MAX_OBJECTS_PER_ROOM] = {{
        {{0, 0, 18, 0}, OBJECT_WALL},
        {{0, 0, 0, 14}, OBJECT_WALL},
        {{0, 14, 8, 14}, OBJECT_WALL},
        {{10, 14, 18, 14}, OBJECT_WALL},
        {{18, 0, 18, 14}, OBJECT_WALL},
    }};

    selectRoomDesign(type, objects, designs);
}

static void roomDesignE(e_RoomType type, std::vector<st_Objects> &objects)
{
    static const st_Objects designs[][MAX_OBJECTS_PER_ROOM] = {{
        {{0, 0, 18, 0}, OBJECT_WALL},
        {{0, 0, 0, 14}, OBJECT_WALL},
        {{0, 14, 18, 14}, OBJECT_WALL},
        {{18, 0, 18, 6}, OBJECT_WALL},
        {{18, 8, 18, 14}, OBJECT_WALL},
    }};

    selectRoomDesign(type, objects, designs);
}

static void roomDesignW(e_RoomType type, std::vector<st_Objects> &objects)
{
    static const st_Objects designs[][MAX_OBJECTS_PER_ROOM] = {{
        {{0, 0, 18, 0}, OBJECT_WALL},
        {{0, 0, 0, 6}, OBJECT_WALL},
        {{0, 8, 0, 14}, OBJECT_WALL},
        {{0, 14, 18, 14}, OBJECT_WALL},
        {{18, 0, 18, 14}, OBJECT_WALL},
    }};

    selectRoomDesign(type, objects, designs);
}
