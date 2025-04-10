#include "widgets/shape.h" // Adjust path as needed

Shape shape_create(float x, float y, float w, float h, SDL_Color color) {
    Shape shape;
    shape.rect.x = x;
    shape.rect.y = y;
    shape.rect.w = w;
    shape.rect.h = h;
    shape.color = color;
    return shape;
}
void shape_render(Shape* shape, SDL_Renderer* renderer) {
    if (!shape || !renderer ) return;
    SDL_SetRenderDrawColor(renderer, shape->color.r, shape->color.g, shape->color.b, shape->color.a);
    SDL_RenderFillRect(renderer, &shape->rect);
}
void shape_move(Shape* shape, float dx, float dy) {
    if (!shape) return;
    shape->rect.x += dx;
    shape->rect.y += dy;
}
