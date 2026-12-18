
#include <vector>
#include <queue>
#include <algorithm>
#include <cmath>
#include <limits>
#include <cstdint>
#include <cstddef>

//---------------DEFINITIONS---------------//

typedef struct st_V2
{
    int x;
    int y;
} st_V2;

typedef struct st_node
{
    st_V2 parent = {-1, -1};
    float g = std::numeric_limits<float>::infinity();
} st_node;

typedef struct st_open
{
    st_V2 position;
    float cost;

    bool operator<(const st_open& other) const
    {
        return cost > other.cost;
    }
} st_open;

typedef struct st_astar
{
    const bool* grid;
    st_V2 gridSize;
    st_V2 src;
    st_V2 dst;
} st_astar;

//---------------CONSTANTS---------------//

static constexpr float ORTHOGONAL_COST = 1.0f;
static constexpr float DIAGONAL_COST = 1.41421356f;

static constexpr st_V2 aStarDirections[] =
{
    { 0,  1},
    { 0, -1},
    { 1,  0},
    {-1,  0},
    { 1,  1},
    { 1, -1},
    {-1,  1},
    {-1, -1}
};

//---------------SUPPORT FUNCTIONS---------------//

static std::size_t get_index(
    const st_astar& star,
    const st_V2& position)
{
    return static_cast<std::size_t>(position.y) *
           star.gridSize.x + position.x;
}

static bool is_valid_position(
    const st_astar& star,
    const st_V2& check)
{
    return check.x >= 0 &&
           check.y >= 0 &&
           check.x < star.gridSize.x &&
           check.y < star.gridSize.y;
}

static bool is_blocked(
    const st_astar& star,
    const st_V2& check)
{
    return star.grid[get_index(star, check)];
}

static bool is_destination(
    const st_astar& star,
    const st_V2& check)
{
    return star.dst.x == check.x &&
           star.dst.y == check.y;
}

static bool is_source(
    const st_astar& star,
    const st_V2& check)
{
    return star.src.x == check.x &&
           star.src.y == check.y;
}

static bool is_diagonal(const st_V2& direction)
{
    return direction.x != 0 &&
           direction.y != 0;
}

static bool is_valid_diagonal(
    const st_astar& star,
    const st_V2& current,
    const st_V2& direction)
{
    if (!is_diagonal(direction))
    {
        return true;
    }

    const st_V2 horizontal =
    {
        current.x + direction.x,
        current.y
    };

    const st_V2 vertical =
    {
        current.x,
        current.y + direction.y
    };

    return !is_blocked(star, horizontal) &&
           !is_blocked(star, vertical);
}

static float calculate_h_value(
    const st_astar& star,
    const st_V2& check)
{
    const int dx = std::abs(check.x - star.dst.x);
    const int dy = std::abs(check.y - star.dst.y);

    // Octile distance heuristic
    return ORTHOGONAL_COST * std::max(dx, dy) +
           (DIAGONAL_COST - ORTHOGONAL_COST) *
           std::min(dx, dy);
}

//---------------PATH RECONSTRUCTION---------------//

static std::vector<st_V2> trackback_path(
    const st_astar& star,
    const std::vector<st_node>& nodeDetails)
{
    std::vector<st_V2> path;

    st_V2 current = star.dst;

    // Follow parents from destination to source.
    // The source itself is not included.
    while (!is_source(star, current))
    {
        path.push_back(current);

        current = nodeDetails[get_index(star, current)].parent;
    }

    // Intentionally keep the path in reverse order.
    // The next waypoint is always path.back().
    return path;
}

//---------------A* ALGORITHM---------------//

std::vector<st_V2> ComputeAStar(
    const bool* grid,
    st_V2 gridSize,
    st_V2 src,
    st_V2 dst)
{
    const st_astar star =
    {
        grid,
        gridSize,
        src,
        dst
    };

    // Validate grid
    if (grid == nullptr ||
        gridSize.x <= 0 ||
        gridSize.y <= 0)
    {
        return {};
    }

    // Validate source and destination positions
    if (!is_valid_position(star, src) ||
        !is_valid_position(star, dst))
    {
        return {};
    }

    // Check whether source or destination is blocked
    if (is_blocked(star, src) ||
        is_blocked(star, dst))
    {
        return {};
    }

    // Already at destination
    if (is_destination(star, src))
    {
        return {};
    }

    // Initialise working data
    const std::size_t gridCount =
        static_cast<std::size_t>(gridSize.x) *
        gridSize.y;

    std::vector<std::uint8_t> closedList(gridCount, 0);
    std::vector<st_node> nodeDetails(gridCount);
    std::priority_queue<st_open> openList;

    // Initialise source node
    const std::size_t srcIndex = get_index(star, src);

    nodeDetails[srcIndex].g = 0.0f;
    nodeDetails[srcIndex].parent = src;

    openList.push({src, calculate_h_value(star, src)});

    // Process open list
    while (!openList.empty())
    {
        // Retrieve node with lowest f cost
        const st_open element = openList.top();
        openList.pop();

        const st_V2 current = element.position;

        const std::size_t currentIndex =
            get_index(star, current);

        // Skip nodes that were already processed
        if (closedList[currentIndex])
        {
            continue;
        }

        // Destination reached
        if (is_destination(star, current))
        {
            return trackback_path(star, nodeDetails);
        }

        // Mark current node as processed
        closedList[currentIndex] = true;

        // Process all neighbouring cells
        for (const st_V2& dir : aStarDirections)
        {
            const st_V2 neighbour =
            {
                current.x + dir.x,
                current.y + dir.y
            };

            // Check grid boundaries
            if (!is_valid_position(star, neighbour))
            {
                continue;
            }

            const std::size_t neighbourIndex =
                get_index(star, neighbour);

            // Ignore blocked or already processed nodes
            if (is_blocked(star, neighbour) ||
                closedList[neighbourIndex])
            {
                continue;
            }

            // Prevent diagonal corner cutting
            if (!is_valid_diagonal(star, current, dir))
            {
                continue;
            }

            // Calculate movement cost
            const float movementCost =
                is_diagonal(dir) ?
                DIAGONAL_COST : ORTHOGONAL_COST;

            // Calculate accumulated path cost
            const float newG =
                nodeDetails[currentIndex].g + movementCost;

            // Ignore paths that are not better
            if (newG >= nodeDetails[neighbourIndex].g)
            {
                continue;
            }

            // Update neighbour information
            st_node& node = nodeDetails[neighbourIndex];

            node.parent = current;
            node.g = newG;

            // Calculate heuristic and total cost
            const float newH =
                calculate_h_value(star, neighbour);

            const float newF = newG + newH;

            // Add neighbour to priority queue
            openList.push({neighbour, newF});
        }
    }
const auto exploredNodes = std::count(
    closedList.begin(), closedList.end(), 1);

const auto blockedNodes = std::count(
    grid, grid + gridCount, true);

const auto freeNodes = gridCount - blockedNodes;

const auto unreachableNodes = freeNodes - exploredNodes;
    // No valid path found
    return {};
}
