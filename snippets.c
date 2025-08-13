/*
 * Example of using macros for optional/default/named function parameters
 */

typedef struct Vec2 
{
    float x;
    float y;
} Vec2;
typedef struct Rect 
{
    float x, y;
    float length,width;
} Rect;

typedef struct TransformArgs
{
    Vec2 pivot;
    float angle; 
} TransformArgs;

void _PushTransform(Rect rect, TransformArgs args)
{
    // Do stuff
}
#define PushTransform(rect, ...) \ 
    _PushTransform((rect), (TransformArgs){ .scale = Vec2{0,0}, __VA_ARGS__})

/* Usage:
 * PushTransform(rect); // All defaults
 * PushTransform(rect, .scale={.5,.5}); // Overides default scale argument
 * PushTransform(rect, .angle = 90.0); // Any order passing
 */

