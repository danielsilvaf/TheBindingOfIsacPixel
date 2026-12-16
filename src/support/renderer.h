#ifndef RENDERER_H
#define RENDERER_H

#include "raylib.h"
#include "sprites.h"
#include "support/render_types.h"
#include <stdbool.h>

#define RENDERER_MAX_LINES 8192
#define RENDERER_MAX_RECTS 1024
#define RENDERER_MAX_CIRCLES 256
#define RENDERER_MAX_TRIANGLES 256
#define RENDERER_MAX_TEXTS 512
#define RENDERER_MAX_SPRITES 512
#define RENDERER_TEXT_MAX_CHARS 128

typedef enum rLayer
{
    LAYER_BACKGROUND = 0, // Terrain, sky, static background images
    LAYER_TILES,          // Tilemap, ground details, decor baked into map
    LAYER_DECALS,         // Small environmental decorations (rocks, bushes)
    LAYER_OBJECTS,        // All game world objects (units, towers, enemies)
    LAYER_OBJECTS_TOP,    // Effects drawn above units (health bars, name tags)
    LAYER_PROJECTILES,    // Bullets, lasers, missiles
    LAYER_PARTICLES,      // Particle effects, explosions, fire, smoke
    LAYER_DEBUG,          // Debug overlays (grids, paths, collision boxes)
    LAYER_UI_BACKGROUND,  // UI background plates
    LAYER_UI,             // Buttons, panels, HUD
    LAYER_UI_TOP,         // Tooltips, menus, pop-up dialogs

    LAYER_COUNT // Keep this last for iteration
} rLayer;

typedef struct st_rTextOptions
{
    Font font;
    float spacing;
    Vector2 origin;
    float rotation;
    bool useFont;
    bool useTransform;
} st_rTextOptions;

typedef struct st_rShapeOptions
{
    Color color;
    bool filled;
} st_rShapeOptions;

typedef struct st_rSpriteOptions
{
    Color tint;
    float rotation;
    bool flipH;
    bool flipV;
} st_rSpriteOptions;

typedef struct st_rTextDrawOptions
{
    int textSize;
    Color color;
    st_rTextOptions text;
} st_rTextDrawOptions;

st_rShapeOptions rdShapeOptionsDefault(void);
st_rSpriteOptions rdSpriteOptionsDefault(void);
st_rTextOptions rdTextOptionsDefault(void);
st_rTextDrawOptions rdTextDrawOptionsDefault(void);

void rdAddText(
    rLayer layer, Vector2 position, const char *text,
    st_rTextDrawOptions options = rdTextDrawOptionsDefault());

void rdAddLine(
    rLayer layer, Vector2 start, Vector2 end, st_rShapeOptions options = rdShapeOptionsDefault());
void rdAddRect(rLayer layer, Rectangle rect, st_rShapeOptions options = rdShapeOptionsDefault());
void rdAddCircle(
    rLayer layer, Vector2 center, float radius, st_rShapeOptions options = rdShapeOptionsDefault());
void rdAddTriangle(
    rLayer layer, Vector2 v1, Vector2 v2, Vector2 v3,
    st_rShapeOptions options = rdShapeOptionsDefault());
void rdAddSprite(
    rLayer layer, int spriteId, Vector2 position,
    st_rSpriteOptions options = rdSpriteOptionsDefault());
bool rdDoButton(
    rLayer layer, Rectangle bounds, const char *text, st_rTextOptions textOptions, Color bgColor,
    Color hoverColor, Color activeColor);
bool rdDoButton(
    rLayer layer, Rectangle bounds, int sprinteIdBackground, int spriteIdHover, int spriteIdActive);

void rdBeginFrame(Color clearColor);
void rdRender();
void rdEndFrame(void);

bool rdLoadSpriteAtlas(const char *atlasPath);
bool rdHotReloadSpriteAtlas(const char *atlasPath);
void rdUnloadSpriteAtlas(void);
bool rdIsSpriteAtlasLoaded(void);
Rectangle rdGetSpriteCollisionRect(int spriteId, Vector2 position);

#endif
