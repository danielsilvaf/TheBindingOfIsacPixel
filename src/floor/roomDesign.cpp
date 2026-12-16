#include "roomDesign.h"
#include <algorithm>
#include <cstddef>
#include <iterator>
#include <random>
#include "support/random.h"

template <std::size_t N>
static void selectRoomDesign(
    e_RoomType type, std::vector<st_Objects> &objects,
    const st_Objects (&designs)[N][MAX_OBJECTS_PER_ROOM], std::mt19937 &random)
{
    int selected = 0;

    // if (type == ROOM_NORMAL)
    {
        selected = RandomIntInclusive(random, 0, static_cast<int>(N) - 1);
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

static void roomDesignNSEW(e_RoomType type, std::vector<st_Objects> &objects, std::mt19937 &random);
static void roomDesignNSE(e_RoomType type, std::vector<st_Objects> &objects, std::mt19937 &random);
static void roomDesignNSW(e_RoomType type, std::vector<st_Objects> &objects, std::mt19937 &random);
static void roomDesignNEW(e_RoomType type, std::vector<st_Objects> &objects, std::mt19937 &random);
static void roomDesignSEW(e_RoomType type, std::vector<st_Objects> &objects, std::mt19937 &random);
static void roomDesignNS(e_RoomType type, std::vector<st_Objects> &objects, std::mt19937 &random);
static void roomDesignNE(e_RoomType type, std::vector<st_Objects> &objects, std::mt19937 &random);
static void roomDesignNW(e_RoomType type, std::vector<st_Objects> &objects, std::mt19937 &random);
static void roomDesignSE(e_RoomType type, std::vector<st_Objects> &objects, std::mt19937 &random);
static void roomDesignSW(e_RoomType type, std::vector<st_Objects> &objects, std::mt19937 &random);
static void roomDesignEW(e_RoomType type, std::vector<st_Objects> &objects, std::mt19937 &random);
static void roomDesignN(e_RoomType type, std::vector<st_Objects> &objects, std::mt19937 &random);
static void roomDesignS(e_RoomType type, std::vector<st_Objects> &objects, std::mt19937 &random);
static void roomDesignE(e_RoomType type, std::vector<st_Objects> &objects, std::mt19937 &random);
static void roomDesignW(e_RoomType type, std::vector<st_Objects> &objects, std::mt19937 &random);

std::vector<st_Objects> GetRoomDesign(
    e_RoomLayout layout, e_RoomType type, std::mt19937 &random)
{
    std::vector<st_Objects> objects;
    switch (layout)
    {
    case ROOM_LAYOUT_NSEW:
        roomDesignNSEW(type, objects, random);
        break;
    case ROOM_LAYOUT_NSE:
        roomDesignNSE(type, objects, random);
        break;
    case ROOM_LAYOUT_NSW:
        roomDesignNSW(type, objects, random);
        break;
    case ROOM_LAYOUT_NEW:
        roomDesignNEW(type, objects, random);
        break;
    case ROOM_LAYOUT_SEW:
        roomDesignSEW(type, objects, random);
        break;
    case ROOM_LAYOUT_NS:
        roomDesignNS(type, objects, random);
        break;
    case ROOM_LAYOUT_NE:
        roomDesignNE(type, objects, random);
        break;
    case ROOM_LAYOUT_NW:
        roomDesignNW(type, objects, random);
        break;
    case ROOM_LAYOUT_SE:
        roomDesignSE(type, objects, random);
        break;
    case ROOM_LAYOUT_SW:
        roomDesignSW(type, objects, random);
        break;
    case ROOM_LAYOUT_EW:
        roomDesignEW(type, objects, random);
        break;
    case ROOM_LAYOUT_N:
        roomDesignN(type, objects, random);
        break;
    case ROOM_LAYOUT_S:
        roomDesignS(type, objects, random);
        break;
    case ROOM_LAYOUT_E:
        roomDesignE(type, objects, random);
        break;
    case ROOM_LAYOUT_W:
        roomDesignW(type, objects, random);
        break;
    }
    return objects;
}

static void roomDesignNSEW(e_RoomType type, std::vector<st_Objects> &objects, std::mt19937 &random)
{
    static const st_Objects designs[][MAX_OBJECTS_PER_ROOM] = {
        {// Option 0: empty interior
         {{0, 0, 9, 1}, OBJECT_WALL},
         {{10, 0, 9, 1}, OBJECT_WALL},
         {{0, 0, 1, 7}, OBJECT_WALL},
         {{0, 8, 1, 7}, OBJECT_WALL},
         {{0, 14, 9, 1}, OBJECT_WALL},
         {{10, 14, 9, 1}, OBJECT_WALL},
         {{18, 0, 1, 7}, OBJECT_WALL},
         {{18, 8, 1, 7}, OBJECT_WALL}},
        {// Option 1: same doors, with a internal walls
         {{0, 0, 9, 1}, OBJECT_WALL},
         {{10, 0, 9, 1}, OBJECT_WALL},
         {{0, 0, 1, 7}, OBJECT_WALL},
         {{0, 8, 1, 7}, OBJECT_WALL},
         {{0, 14, 9, 1}, OBJECT_WALL},
         {{10, 14, 9, 1}, OBJECT_WALL},
         {{18, 0, 1, 7}, OBJECT_WALL},
         {{18, 8, 1, 7}, OBJECT_WALL},
         {{3, 4, 5, 1}, OBJECT_WALL},
         {{7, 3, 1, 2}, OBJECT_WALL},
         {{4, 3, 1, 3}, OBJECT_WALL},
         {{6, 5, 1, 1}, OBJECT_WALL},
         {{13, 10, 1, 1}, OBJECT_WALL}},
        {// Option 2: same doors, with a internal rocks
         {{0, 0, 9, 1}, OBJECT_WALL},
         {{10, 0, 9, 1}, OBJECT_WALL},
         {{0, 0, 1, 7}, OBJECT_WALL},
         {{0, 8, 1, 7}, OBJECT_WALL},
         {{0, 14, 9, 1}, OBJECT_WALL},
         {{10, 14, 9, 1}, OBJECT_WALL},
         {{18, 0, 1, 7}, OBJECT_WALL},
         {{18, 8, 1, 7}, OBJECT_WALL},
         {{4, 4, 1, 1}, OBJECT_ROCK},
         {{13, 8, 1, 1}, OBJECT_ROCK}},
        {// Option 3: same doors, with water
         {{0, 0, 9, 1}, OBJECT_WALL},
         {{10, 0, 9, 1}, OBJECT_WALL},
         {{0, 0, 1, 7}, OBJECT_WALL},
         {{0, 8, 1, 7}, OBJECT_WALL},
         {{0, 14, 9, 1}, OBJECT_WALL},
         {{10, 14, 9, 1}, OBJECT_WALL},
         {{18, 0, 1, 7}, OBJECT_WALL},
         {{18, 8, 1, 7}, OBJECT_WALL},
         {{10, 1, 8, 6}, OBJECT_WATER}}};

    selectRoomDesign(type, objects, designs, random);
}

static void roomDesignNSE(e_RoomType type, std::vector<st_Objects> &objects, std::mt19937 &random)
{
    static const st_Objects designs[][MAX_OBJECTS_PER_ROOM] = {{
        {{0, 0, 9, 1}, OBJECT_WALL},
        {{10, 0, 9, 1}, OBJECT_WALL},
        {{0, 0, 1, 15}, OBJECT_WALL},
        {{0, 14, 9, 1}, OBJECT_WALL},
        {{10, 14, 9, 1}, OBJECT_WALL},
        {{18, 0, 1, 7}, OBJECT_WALL},
        {{18, 8, 1, 7}, OBJECT_WALL},
    }};

    selectRoomDesign(type, objects, designs, random);
}

static void roomDesignNSW(e_RoomType type, std::vector<st_Objects> &objects, std::mt19937 &random)
{
    static const st_Objects designs[][MAX_OBJECTS_PER_ROOM] = {{
        {{0, 0, 9, 1}, OBJECT_WALL},
        {{10, 0, 9, 1}, OBJECT_WALL},
        {{0, 0, 1, 7}, OBJECT_WALL},
        {{0, 8, 1, 7}, OBJECT_WALL},
        {{0, 14, 9, 1}, OBJECT_WALL},
        {{10, 14, 9, 1}, OBJECT_WALL},
        {{18, 0, 1, 15}, OBJECT_WALL},
    }};

    selectRoomDesign(type, objects, designs, random);
}

static void roomDesignNEW(e_RoomType type, std::vector<st_Objects> &objects, std::mt19937 &random)
{
    static const st_Objects designs[][MAX_OBJECTS_PER_ROOM] = {{
        {{0, 0, 9, 1}, OBJECT_WALL},
        {{10, 0, 9, 1}, OBJECT_WALL},
        {{0, 0, 1, 7}, OBJECT_WALL},
        {{0, 8, 1, 7}, OBJECT_WALL},
        {{0, 14, 19, 1}, OBJECT_WALL},
        {{18, 0, 1, 7}, OBJECT_WALL},
        {{18, 8, 1, 7}, OBJECT_WALL},
    }};

    selectRoomDesign(type, objects, designs, random);
}

static void roomDesignSEW(e_RoomType type, std::vector<st_Objects> &objects, std::mt19937 &random)
{
    static const st_Objects designs[][MAX_OBJECTS_PER_ROOM] = {{
        {{0, 0, 19, 1}, OBJECT_WALL},
        {{0, 0, 1, 7}, OBJECT_WALL},
        {{0, 8, 1, 7}, OBJECT_WALL},
        {{0, 14, 9, 1}, OBJECT_WALL},
        {{10, 14, 9, 1}, OBJECT_WALL},
        {{18, 0, 1, 7}, OBJECT_WALL},
        {{18, 8, 1, 7}, OBJECT_WALL},
    }};

    selectRoomDesign(type, objects, designs, random);
}

static void roomDesignNS(e_RoomType type, std::vector<st_Objects> &objects, std::mt19937 &random)
{
    static const st_Objects designs[][MAX_OBJECTS_PER_ROOM] = {{
        {{0, 0, 9, 1}, OBJECT_WALL},
        {{10, 0, 9, 1}, OBJECT_WALL},
        {{0, 0, 1, 15}, OBJECT_WALL},
        {{0, 14, 9, 1}, OBJECT_WALL},
        {{10, 14, 9, 1}, OBJECT_WALL},
        {{18, 0, 1, 15}, OBJECT_WALL},
    }};

    selectRoomDesign(type, objects, designs, random);
}

static void roomDesignNE(e_RoomType type, std::vector<st_Objects> &objects, std::mt19937 &random)
{
    static const st_Objects designs[][MAX_OBJECTS_PER_ROOM] = {{
        {{0, 0, 9, 1}, OBJECT_WALL},
        {{10, 0, 9, 1}, OBJECT_WALL},
        {{0, 0, 1, 15}, OBJECT_WALL},
        {{0, 14, 19, 1}, OBJECT_WALL},
        {{18, 0, 1, 7}, OBJECT_WALL},
        {{18, 8, 1, 7}, OBJECT_WALL},
    }};

    selectRoomDesign(type, objects, designs, random);
}

static void roomDesignNW(e_RoomType type, std::vector<st_Objects> &objects, std::mt19937 &random)
{
    static const st_Objects designs[][MAX_OBJECTS_PER_ROOM] = {{
        {{0, 0, 9, 1}, OBJECT_WALL},
        {{10, 0, 9, 1}, OBJECT_WALL},
        {{0, 0, 1, 7}, OBJECT_WALL},
        {{0, 8, 1, 7}, OBJECT_WALL},
        {{0, 14, 19, 1}, OBJECT_WALL},
        {{18, 0, 1, 15}, OBJECT_WALL},
    }};

    selectRoomDesign(type, objects, designs, random);
}

static void roomDesignSE(e_RoomType type, std::vector<st_Objects> &objects, std::mt19937 &random)
{
    static const st_Objects designs[][MAX_OBJECTS_PER_ROOM] = {{
        {{0, 0, 19, 1}, OBJECT_WALL},
        {{0, 0, 1, 15}, OBJECT_WALL},
        {{0, 14, 9, 1}, OBJECT_WALL},
        {{10, 14, 9, 1}, OBJECT_WALL},
        {{18, 0, 1, 7}, OBJECT_WALL},
        {{18, 8, 1, 7}, OBJECT_WALL},
    }};

    selectRoomDesign(type, objects, designs, random);
}

static void roomDesignSW(e_RoomType type, std::vector<st_Objects> &objects, std::mt19937 &random)
{
    static const st_Objects designs[][MAX_OBJECTS_PER_ROOM] = {{
        {{0, 0, 19, 1}, OBJECT_WALL},
        {{0, 0, 1, 7}, OBJECT_WALL},
        {{0, 8, 1, 7}, OBJECT_WALL},
        {{0, 14, 9, 1}, OBJECT_WALL},
        {{10, 14, 9, 1}, OBJECT_WALL},
        {{18, 0, 1, 15}, OBJECT_WALL},
    }};

    selectRoomDesign(type, objects, designs, random);
}

static void roomDesignEW(e_RoomType type, std::vector<st_Objects> &objects, std::mt19937 &random)
{
    static const st_Objects designs[][MAX_OBJECTS_PER_ROOM] = {{
        {{0, 0, 19, 1}, OBJECT_WALL},
        {{0, 0, 1, 7}, OBJECT_WALL},
        {{0, 8, 1, 7}, OBJECT_WALL},
        {{0, 14, 19, 1}, OBJECT_WALL},
        {{18, 0, 1, 7}, OBJECT_WALL},
        {{18, 8, 1, 7}, OBJECT_WALL},
    }};

    selectRoomDesign(type, objects, designs, random);
}

static void roomDesignN(e_RoomType type, std::vector<st_Objects> &objects, std::mt19937 &random)
{
    static const st_Objects designs[][MAX_OBJECTS_PER_ROOM] = {{
        {{0, 0, 9, 1}, OBJECT_WALL},
        {{10, 0, 9, 1}, OBJECT_WALL},
        {{0, 0, 1, 15}, OBJECT_WALL},
        {{0, 14, 19, 1}, OBJECT_WALL},
        {{18, 0, 1, 15}, OBJECT_WALL},
    }};

    selectRoomDesign(type, objects, designs, random);
}

static void roomDesignS(e_RoomType type, std::vector<st_Objects> &objects, std::mt19937 &random)
{
    static const st_Objects designs[][MAX_OBJECTS_PER_ROOM] = {{
        {{0, 0, 19, 1}, OBJECT_WALL},
        {{0, 0, 1, 15}, OBJECT_WALL},
        {{0, 14, 9, 1}, OBJECT_WALL},
        {{10, 14, 9, 1}, OBJECT_WALL},
        {{18, 0, 1, 15}, OBJECT_WALL},
    }};

    selectRoomDesign(type, objects, designs, random);
}

static void roomDesignE(e_RoomType type, std::vector<st_Objects> &objects, std::mt19937 &random)
{
    static const st_Objects designs[][MAX_OBJECTS_PER_ROOM] = {{
        {{0, 0, 19, 1}, OBJECT_WALL},
        {{0, 0, 1, 15}, OBJECT_WALL},
        {{0, 14, 19, 1}, OBJECT_WALL},
        {{18, 0, 1, 7}, OBJECT_WALL},
        {{18, 8, 1, 7}, OBJECT_WALL},
    }};

    selectRoomDesign(type, objects, designs, random);
}

static void roomDesignW(e_RoomType type, std::vector<st_Objects> &objects, std::mt19937 &random)
{
    static const st_Objects designs[][MAX_OBJECTS_PER_ROOM] = {{
        {{0, 0, 19, 1}, OBJECT_WALL},
        {{0, 0, 1, 7}, OBJECT_WALL},
        {{0, 8, 1, 7}, OBJECT_WALL},
        {{0, 14, 19, 1}, OBJECT_WALL},
        {{18, 0, 1, 15}, OBJECT_WALL},
    }};

    selectRoomDesign(type, objects, designs, random);
}
