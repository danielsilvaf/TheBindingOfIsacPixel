#include "renderer.h"

#include <array>
#include <stdio.h>

#include "logger.h"

typedef struct rdLineCmd
{
    Vector2 start;
    Vector2 end;
    Color color;
} rdLineCmd;

typedef struct rdRectCmd
{
    Rectangle rect;
    Color color;
    bool filled;
} rdRectCmd;

typedef struct rdCircleCmd
{
    Vector2 center;
    float radius;
    Color color;
    bool filled;
} rdCircleCmd;

typedef struct rdTriangleCmd
{
    Vector2 v1;
    Vector2 v2;
    Vector2 v3;
    Color color;
} rdTriangleCmd;

typedef struct rdTextCmd
{
    Vector2 position;
    char text[RENDERER_TEXT_MAX_CHARS];
    int textSize;
    Color color;
    st_rTextOptions options;
} rdTextCmd;

typedef struct rdSpriteCmd
{
    int spriteId;
    Vector2 position;
    Color tint;
    float rotation;
    bool flipH;
    bool flipV;
} rdSpriteCmd;

static std::array<std::array<rdLineCmd, RENDERER_MAX_LINES>, LAYER_COUNT> g_lines;
static std::array<int, LAYER_COUNT> g_lineCounts;

static std::array<std::array<rdRectCmd, RENDERER_MAX_RECTS>, LAYER_COUNT> g_rects;
static std::array<int, LAYER_COUNT> g_rectCounts;

static std::array<std::array<rdCircleCmd, RENDERER_MAX_CIRCLES>, LAYER_COUNT> g_circles;
static std::array<int, LAYER_COUNT> g_circleCounts;

static std::array<std::array<rdTriangleCmd, RENDERER_MAX_TRIANGLES>, LAYER_COUNT> g_triangles;
static std::array<int, LAYER_COUNT> g_triangleCounts;

static std::array<std::array<rdTextCmd, RENDERER_MAX_TEXTS>, LAYER_COUNT> g_texts;
static std::array<int, LAYER_COUNT> g_textCounts;

static std::array<std::array<rdSpriteCmd, RENDERER_MAX_SPRITES>, LAYER_COUNT> g_sprites;
static std::array<int, LAYER_COUNT> g_spriteCounts;

static Texture2D g_spriteAtlas = {0};
static long g_spriteAtlasModTime = 0;
static bool g_spriteAtlasLoaded = false;

/**
 * @brief Validates whether a render layer enum is within supported range.
 * @param layer Render layer id.
 * @return true when layer is a valid queue/render layer.
 */
static bool Renderer_IsLayerValid(rLayer layer)
{
    return layer >= LAYER_BACKGROUND && layer < LAYER_COUNT;
}

/**
 * @brief Clears all per-layer render command counters.
 * @return Nothing.
 */
static void Renderer_ClearQueues(void)
{
    for (int i = 0; i < LAYER_COUNT; i++)
    {
        g_lineCounts[i] = 0;
        g_rectCounts[i] = 0;
        g_circleCounts[i] = 0;
        g_triangleCounts[i] = 0;
        g_textCounts[i] = 0;
        g_spriteCounts[i] = 0;
    }
}

/**
 * @brief Queues a line draw command for a render layer.
 * @param layer Render layer id.
 * @param start Start position.
 * @param end End position.
 * @param options Rendering options for the command.
 * @return Nothing.
 */
void rdAddLine(rLayer layer, Vector2 start, Vector2 end, st_rShapeOptions options)
{
    int index;

    if (!Renderer_IsLayerValid(layer))
    {
        SM_WARNING("Renderer Add Line called with invalid layer: %d", (int)layer);
        return;
    }

    index = g_lineCounts[layer];
    if (index >= RENDERER_MAX_LINES)
    {
        SM_ASSERT(
            false,
            "Renderer line queue full for layer %d (max=%d)",
            (int)layer,
            RENDERER_MAX_LINES);
        return;
    }

    g_lines[layer][index].start = start;
    g_lines[layer][index].end = end;
    g_lines[layer][index].color = options.color;
    g_lineCounts[layer] = index + 1;
}

/**
 * @brief Queues a rectangle draw command for a render layer.
 * @param layer Render layer id.
 * @param rect Rectangle bounds.
 * @param options Rendering options for the command.
 * @return Nothing.
 */
void rdAddRect(rLayer layer, Rectangle rect, st_rShapeOptions options)
{
    int index;

    if (!Renderer_IsLayerValid(layer))
    {
        SM_WARNING("Renderer Add Rect called with invalid layer: %d", (int)layer);
        return;
    }

    index = g_rectCounts[layer];
    if (index >= RENDERER_MAX_RECTS)
    {
        SM_ASSERT(
            false,
            "Renderer rect queue full for layer %d (max=%d)",
            (int)layer,
            RENDERER_MAX_RECTS);
        return;
    }

    g_rects[layer][index].rect = rect;
    g_rects[layer][index].color = options.color;
    g_rects[layer][index].filled = options.filled;
    g_rectCounts[layer] = index + 1;
}

/**
 * @brief Queues a circle draw command for a render layer.
 * @param layer Render layer id.
 * @param center Circle center in world coordinates.
 * @param radius Circle radius.
 * @param options Rendering options for the command.
 * @return Nothing.
 */
void rdAddCircle(rLayer layer, Vector2 center, float radius, st_rShapeOptions options)
{
    int index;

    if (!Renderer_IsLayerValid(layer))
    {
        SM_WARNING("Renderer Add Circle called with invalid layer: %d", (int)layer);
        return;
    }

    index = g_circleCounts[layer];
    if (index >= RENDERER_MAX_CIRCLES)
    {
        SM_ASSERT(
            false,
            "Renderer circle queue full for layer %d (max=%d)",
            (int)layer,
            RENDERER_MAX_CIRCLES);
        return;
    }

    g_circles[layer][index].center = center;
    g_circles[layer][index].radius = radius;
    g_circles[layer][index].color = options.color;
    g_circles[layer][index].filled = options.filled;
    g_circleCounts[layer] = index + 1;
}

/**
 * @brief Queues a triangle draw command for a render layer.
 * @param layer Render layer id.
 * @param v1 First vertex.
 * @param v2 Second vertex.
 * @param v3 Third vertex.
 * @param options Rendering options for the command.
 * @return Nothing.
 */
void rdAddTriangle(rLayer layer, Vector2 v1, Vector2 v2, Vector2 v3, st_rShapeOptions options)
{
    int index;

    if (!Renderer_IsLayerValid(layer))
    {
        SM_WARNING("Renderer Add Triangle called with invalid layer: %d", (int)layer);
        return;
    }

    index = g_triangleCounts[layer];
    if (index >= RENDERER_MAX_TRIANGLES)
    {
        SM_ASSERT(
            false,
            "Renderer triangle queue full for layer %d (max=%d)",
            (int)layer,
            RENDERER_MAX_TRIANGLES);
        return;
    }

    g_triangles[layer][index].v1 = v1;
    g_triangles[layer][index].v2 = v2;
    g_triangles[layer][index].v3 = v3;
    g_triangles[layer][index].color = options.color;
    g_triangleCounts[layer] = index + 1;
}

/**
 * @brief Queues a text draw command for a render layer.
 * @param layer Render layer id.
 * @param position Position in world coordinates.
 * @param text Text content.
 * @param options Rendering options for the command.
 * @return Nothing.
 */
void rdAddText(rLayer layer, Vector2 position, const char *text, st_rTextDrawOptions options)
{
    int index;

    if (!Renderer_IsLayerValid(layer))
    {
        SM_WARNING("Renderer Add Text called with invalid layer: %d", (int)layer);
        return;
    }

    index = g_textCounts[layer];
    if (index >= RENDERER_MAX_TEXTS)
    {
        SM_ASSERT(
            false,
            "Renderer text queue full for layer %d (max=%d)",
            (int)layer,
            RENDERER_MAX_TEXTS);
        return;
    }

    g_texts[layer][index].position = position;
    g_texts[layer][index].textSize = options.textSize;
    g_texts[layer][index].color = options.color;
    g_texts[layer][index].options = options.text;

    if (text != NULL)
    {
        snprintf(g_texts[layer][index].text, sizeof(g_texts[layer][index].text), "%s", text);
    }
    else
    {
        g_texts[layer][index].text[0] = '\0';
    }

    g_texts[layer][index].text[RENDERER_TEXT_MAX_CHARS - 1] = '\0';
    g_textCounts[layer] = index + 1;
}

/**
 * @brief Queues a sprite draw command for a render layer.
 * @param layer Render layer id.
 * @param spriteId Sprite identifier.
 * @param position Position in world coordinates.
 * @param options Rendering options for the command.
 * @return Nothing.
 */
void rdAddSprite(rLayer layer, int spriteId, Vector2 position, st_rSpriteOptions options)
{
    int index;

    if (!Renderer_IsLayerValid(layer))
    {
        SM_WARNING("Renderer Add Sprite called with invalid layer: %d", (int)layer);
        return;
    }

    if (spriteId < 0 || spriteId >= SPRITE_COUNT)
    {
        SM_WARNING("Renderer Add Sprite called with invalid sprite id: %d", spriteId);
        return;
    }

    index = g_spriteCounts[layer];
    if (index >= RENDERER_MAX_SPRITES)
    {
        SM_ASSERT(
            false,
            "Renderer sprite queue full for layer %d (max=%d)",
            (int)layer,
            RENDERER_MAX_SPRITES);
        return;
    }

    g_sprites[layer][index].spriteId = spriteId;
    g_sprites[layer][index].position = position;
    g_sprites[layer][index].tint = options.tint;
    g_sprites[layer][index].rotation = options.rotation;
    g_sprites[layer][index].flipH = options.flipH;
    g_sprites[layer][index].flipV = options.flipV;
    g_spriteCounts[layer] = index + 1;
}

/**
 * @brief Returns default shape rendering options.
 * @return Default shape options.
 */
st_rShapeOptions rdShapeOptionsDefault(void)
{
    st_rShapeOptions options = {0};
    options.color = WHITE;
    return options;
}

/**
 * @brief Returns default sprite rendering options.
 * @return Default sprite options.
 */
st_rSpriteOptions rdSpriteOptionsDefault(void)
{
    st_rSpriteOptions options = {0};
    options.tint = WHITE;
    return options;
}

/**
 * @brief Returns default text transform options.
 * @return Default text options.
 */
st_rTextOptions rdTextOptionsDefault(void)
{
    st_rTextOptions options = {0};
    options.spacing = 1.0f;
    options.origin = (Vector2){0.0f, 0.0f};
    options.rotation = 0.0f;
    options.useFont = false;
    options.useTransform = false;
    return options;
}

/**
 * @brief Returns default text draw options.
 * @return Default text draw options.
 */
st_rTextDrawOptions rdTextDrawOptionsDefault(void)
{
    st_rTextDrawOptions options = {0};
    options.textSize = 16;
    options.color = WHITE;
    options.text = rdTextOptionsDefault();
    return options;
}

/**
 * @brief Begins a frame and clears the background.
 * @param clearColor Frame clear color.
 * @return Nothing.
 */
void rdBeginFrame(Color clearColor)
{
    BeginDrawing();
    ClearBackground(clearColor);
}

/**
 * @brief Flushes all queued draw commands in layer order.
 * @return Nothing.
 */
void rdRender()
{
    for (int layer = 0; layer < LAYER_COUNT; layer++)
    {
        for (int i = 0; i < g_lineCounts[layer]; i++)
        {
            const rdLineCmd *line = &g_lines[layer][i];
            DrawLineV(line->start, line->end, line->color);
        }

        for (int i = 0; i < g_rectCounts[layer]; i++)
        {
            const rdRectCmd *rect = &g_rects[layer][i];
            if (rect->filled)
            {
                DrawRectangleRec(rect->rect, rect->color);
            }
            else
            {
                DrawRectangleLinesEx(rect->rect, 1, rect->color);
            }
        }

        for (int i = 0; i < g_circleCounts[layer]; i++)
        {
            const rdCircleCmd *circle = &g_circles[layer][i];
            if (circle->filled)
            {
                DrawCircleV(circle->center, circle->radius, circle->color);
            }
            else
            {
                DrawCircleLinesV(circle->center, circle->radius, circle->color);
            }
        }

        for (int i = 0; i < g_triangleCounts[layer]; i++)
        {
            const rdTriangleCmd *triangle = &g_triangles[layer][i];
            DrawTriangle(triangle->v1, triangle->v2, triangle->v3, triangle->color);
        }

        for (int i = 0; i < g_textCounts[layer]; i++)
        {
            const rdTextCmd *text = &g_texts[layer][i];
            const st_rTextOptions *options = &text->options;
            Font font = GetFontDefault();
            bool useEx = options->useFont || options->useTransform || (options->spacing != 1.0f);
            Vector2 drawPos = text->position;

            if (options->useFont && options->font.texture.id != 0)
            {
                font = options->font;
            }

            if (options->useTransform)
            {
                DrawTextPro(
                    font,
                    text->text,
                    text->position,
                    options->origin,
                    options->rotation,
                    (float)text->textSize,
                    options->spacing,
                    text->color);
            }
            else if (useEx)
            {
                drawPos.x += options->origin.x;
                drawPos.y += options->origin.y;
                DrawTextEx(
                    font,
                    text->text,
                    drawPos,
                    (float)text->textSize,
                    options->spacing,
                    text->color);
            }
            else
            {
                drawPos.x += options->origin.x;
                drawPos.y += options->origin.y;
                DrawText(text->text, (int)drawPos.x, (int)drawPos.y, text->textSize, text->color);
            }
        }

        if (g_spriteAtlasLoaded)
        {
            for (int i = 0; i < g_spriteCounts[layer]; i++)
            {
                const rdSpriteCmd *sprite = &g_sprites[layer][i];
                const rdSpriteDef *def = &SPRITE_LIST[sprite->spriteId];
                const Vector2 offset = def->offset;
                Rectangle source = def->rect;
                if (def->baseSprite != 0)
                {
                    const rdSpriteDef *baseDef = &SPRITE_LIST[def->baseSprite];
                    source = baseDef->rect;
                }

                float rotation = def->rotation + sprite->rotation;
                if (def->frameCount > 1)
                {
                    float duration = def->animationDuration;

                    if (duration <= 0.0f)
                    {
                        duration = 1.0f;
                    }

                    int frame =
                        (int)((GetTime() / duration) * (float)def->frameCount) % def->frameCount;

                    source.x += source.width * (float)frame;
                }

                const Vector2 origin = {source.width / 2.0f, source.height / 2.0f};

                const Rectangle destination = {
                    sprite->position.x + offset.x + origin.x,
                    sprite->position.y + offset.y + origin.y,
                    source.width,
                    source.height};

                if (sprite->flipH)
                    source.width = -source.width;
                if (sprite->flipV)
                    source.height = -source.height;

                DrawTexturePro(g_spriteAtlas, source, destination, origin, rotation, sprite->tint);
            }
        }
    }

    Renderer_ClearQueues();
}

/**
 * @brief Completes rendering for the current frame.
 * @return Nothing.
 */
void rdEndFrame(void)
{
    rdRender();
    EndDrawing();
}

/**
 * @brief Loads or reloads the sprite atlas texture from disk.
 * @param atlasPath Sprite atlas image path.
 * @return true when atlas texture is loaded.
 */
bool rdLoadSpriteAtlas(const char *atlasPath)
{
    long modTime;

    if (atlasPath == NULL || !FileExists(atlasPath))
    {
        SM_WARNING("Sprite atlas was not found: %s", atlasPath != NULL ? atlasPath : "<null>");
        return false;
    }

    if (g_spriteAtlasLoaded)
    {
        UnloadTexture(g_spriteAtlas);
        g_spriteAtlas = (Texture2D){0};
        g_spriteAtlasLoaded = false;
    }

    g_spriteAtlas = LoadTexture(atlasPath);
    if (g_spriteAtlas.id == 0)
    {
        SM_WARNING("Failed to load sprite atlas: %s", atlasPath);
        return false;
    }

    modTime = GetFileModTime(atlasPath);
    g_spriteAtlasModTime = modTime;
    g_spriteAtlasLoaded = true;
    SM_DEBUG("Loaded sprite atlas: %s", atlasPath);
    return true;
}

/**
 * @brief Hot-reloads the sprite atlas when file timestamp changes.
 * @param atlasPath Sprite atlas image path.
 * @return true when atlas is valid and ready for rendering.
 */
bool rdHotReloadSpriteAtlas(const char *atlasPath)
{
    long latestModTime;

    if (atlasPath == NULL || !FileExists(atlasPath))
    {
        return false;
    }

    if (!g_spriteAtlasLoaded)
    {
        return rdLoadSpriteAtlas(atlasPath);
    }

    latestModTime = GetFileModTime(atlasPath);
    if (latestModTime == g_spriteAtlasModTime)
    {
        return true;
    }

    return rdLoadSpriteAtlas(atlasPath);
}

/**
 * @brief Unloads the current sprite atlas texture.
 * @return Nothing.
 */
void rdUnloadSpriteAtlas(void)
{
    if (!g_spriteAtlasLoaded)
    {
        return;
    }

    UnloadTexture(g_spriteAtlas);
    g_spriteAtlas = (Texture2D){0};
    g_spriteAtlasModTime = 0;
    g_spriteAtlasLoaded = false;
}

/**
 * @brief Checks whether a sprite atlas texture is currently loaded.
 * @return true when sprite atlas is loaded.
 */
bool rdIsSpriteAtlasLoaded(void) { return g_spriteAtlasLoaded; }

/**
 * @brief Builds sprite collision rectangle from sprite definition and position.
 * @param spriteId Sprite identifier.
 * @param position Position in world coordinates.
 * @return Resulting rectangle.
 */
Rectangle rdGetSpriteCollisionRect(int spriteId, Vector2 position)
{
    Rectangle rect = {0};

    if (spriteId < 0 || spriteId >= SPRITE_COUNT)
    {
        SM_WARNING("rdGetSpriteCollisionRect called with invalid sprite id: %d", spriteId);
        return rect;
    }

    rect.x = position.x + SPRITE_LIST[spriteId].offset.x;
    rect.y = position.y + SPRITE_LIST[spriteId].offset.y;
    rect.width = SPRITE_LIST[spriteId].rect.width;
    rect.height = SPRITE_LIST[spriteId].rect.height;
    return rect;
}
/**
 * @brief Renders a sprite-based button and reports click state.
 * @param layer Render layer id.
 * @param bounds Button bounds.
 * @param sprinteIdBackground Sprite id for normal button state.
 * @param spriteIdHover Sprite id for hover state.
 * @param spriteIdActive Sprite id for pressed state.
 * @return true when button is hovered and clicked this frame.
 */
bool rdDoButton(
    rLayer layer, Rectangle bounds, int sprinteIdBackground, int spriteIdHover, int spriteIdActive)
{
    Vector2 mousePos = GetMousePosition();
    Rectangle rect = bounds;
    int spriteId = sprinteIdBackground;
    bool mouseOver = CheckCollisionPointRec(mousePos, rect);
    bool mouseClicked = IsMouseButtonPressed(MOUSE_LEFT_BUTTON);

    if (mouseOver)
    {
        if (spriteIdHover != SPRITE_NONE)
        {
            spriteId = spriteIdHover;
        }
        if (mouseClicked)
        {
            if (spriteIdActive != SPRITE_NONE)
            {
                spriteId = spriteIdActive;
            }
        }
    }

    rdAddSprite(layer, spriteId, (Vector2){rect.x, rect.y}, rdSpriteOptionsDefault());

    return mouseOver && mouseClicked;
}

/**
 * @brief Renders a text-based button and reports click state.
 * @param layer Render layer id.
 * @param bounds Button bounds.
 * @param text Button label text.
 * @param textOptions Text layout options.
 * @param bgColor Normal state background color.
 * @param hoverColor Hover state background color.
 * @param activeColor Pressed state background color.
 * @return true when button is hovered and clicked this frame.
 */
bool rdDoButton(
    rLayer layer, Rectangle bounds, const char *text, st_rTextOptions textOptions, Color bgColor,
    Color hoverColor, Color activeColor)
{
    // TODO: later can use sprites for different button states and add support for
    // disabled state
    Vector2 mousePos = GetMousePosition();
    Rectangle rect = bounds;
    Color rectColor = bgColor;
    bool mouseOver = CheckCollisionPointRec(mousePos, rect);
    bool mouseClicked = IsMouseButtonPressed(MOUSE_LEFT_BUTTON);

    if (mouseOver)
    {
        rectColor = hoverColor;
        if (mouseClicked)
        {
            rectColor = activeColor;
        }
    }

    rdAddRect(layer, rect, (st_rShapeOptions){.color = rectColor});
    rdAddText(
        layer,
        (Vector2){rect.x, rect.y},
        text,
        (st_rTextDrawOptions){
            .textSize = 20,
            .color = WHITE,
            .text = textOptions,
        });

    return mouseOver && mouseClicked;
}
