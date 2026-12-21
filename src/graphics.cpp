#include <graphics.hpp>
#define NaN 0.0f / 0.0f

bool rnd::inScreen(float *p, Graph_Window GW_Window, float limits[4]) {
    bool in_width_window  = limits[0] <= p[0] <= GW_Window.width  + limits[1];
    bool in_height_window = limits[2] <= p[1] <= GW_Window.height + limits[3];
    
    return in_width_window && in_height_window;
}

bool rnd::inScreen(float p[2], Graph_Window GW_Window) {
    float limits[4] = {0.0f, 0.0f, 0.0f, 0.0f};
    return inScreen(p, GW_Window, limits);
}

const float rnd::PixelDistance(SDL_FPoint p1, SDL_FPoint p2) {
    float delta_x = p2.x - p1.x;
    float delta_y = p2.y - p1.y; 
    
    return std::sqrtf(delta_x * delta_x + delta_y * delta_y);
}

const rnd::FloatCartesian2 rnd::ImVec2toFloatCartesian2(ImVec2 im_vec2) {
    return {im_vec2.x, im_vec2.y};
}

const SDL_FPoint rnd::ImVec2toSDL_FPoint(ImVec2 im_vec2) {
    return {im_vec2.x, im_vec2.y};
}

const SDL_Color rnd::FColorToColor(SDL_FColor color) {
    return {
        (Uint8)(color.r * 255), 
        (Uint8)(color.g * 255), 
        (Uint8)(color.b * 255),
        (Uint8)(color.a * 255)
    };
}

const SDL_FColor rnd::ColorToFColor(SDL_Color color) {
    return {
        (float)(color.r / 255.0f), 
        (float)(color.g / 255.0f), 
        (float)(color.b / 255.0f), 
        (float)(color.a / 255.0f)
    };
}

#define RAD 2.0f * 3.14159f
void rnd::circle(SDL_Renderer *renderer, SDL_FPoint c, float r, SDL_FColor color) {
    const size_t num_triangles = 64;
    const float fnum_triangles = (float)num_triangles;
    SDL_Vertex circle_triangles[num_triangles][3];

    for(int i = 0; i < num_triangles; i++) {
        float angle = RAD * (i / fnum_triangles);

        circle_triangles[i][0].position = {c.x, c.y};
        circle_triangles[i][1].position = {c.x + r * std::cosf(angle), c.y - r * std::sinf(angle)};
        circle_triangles[i][2].position = {c.x + r * std::cosf(angle + RAD / fnum_triangles), c.y - r * std::sinf(angle + RAD / fnum_triangles)};        

        for(int j = 0; j < 3; j++) {
            circle_triangles[i][j].color = {color.r, color.g, color.b, SDL_ALPHA_OPAQUE_FLOAT};
            circle_triangles[i][j].tex_coord = {0.0f, 0.0f};
        }

        SDL_RenderGeometry(renderer, NULL, circle_triangles[i], 3, NULL, 0);
    }
}

void rnd::circle(SDL_Renderer *renderer, SDL_FPoint c, float r, SDL_Color color) {
    circle(renderer, c, r, ColorToFColor(color));
}

void rnd::circumference(SDL_Renderer *renderer, SDL_FPoint c, float r, float g, SDL_FColor color) {
    const size_t num_triangles = 32;
    const float fnum_triangles = (float)num_triangles;
    SDL_FPoint circumference_point[2];

    // Obtiene el color actual del renderer
    SDL_FColor last_color;
    SDL_GetRenderDrawColorFloat(renderer, &last_color.r, &last_color.g, &last_color.b, &last_color.a);

    // Establece el color de la circumferencia antes del bucle
    SDL_SetRenderDrawColorFloat(renderer, color.r, color.g, color.b, color.a);
    for(int i = 0; i < num_triangles; i++) {
        float angle = RAD * (i / fnum_triangles);

        circumference_point[0] = {
            c.x + r * std::cosf(angle), 
            c.y - r * std::sinf(angle)
        };
        circumference_point[1] = {
            c.x + r * std::cosf(angle + RAD / fnum_triangles),
            c.y - r * std::sinf(angle + RAD / fnum_triangles)
        };

        // Dibuja con cierto grosor las lineas gruesas de la circunferencia
        thickLine(renderer, circumference_point[0], circumference_point[1], g);
    }

    // Vuelve a establecer el color original del renderer
    SDL_SetRenderDrawColorFloat(renderer, last_color.r, last_color.g, last_color.b, last_color.a);
}

void rnd::circumference(SDL_Renderer *renderer, SDL_FPoint c, float r, float g, SDL_Color color) {
    circumference(renderer, c, r, g, ColorToFColor(color));
}

void rnd::debugBackgroundText(SDL_Renderer *renderer, SDL_FPoint p, std::string str, SDL_Color bg_c, SDL_Color fg_c) {
    SDL_Color pre_color; SDL_GetRenderDrawColor(renderer, &pre_color.r, &pre_color.g, &pre_color.b, &pre_color.a);
    SDL_FRect bg_rect = {
        p.x - 1.0f, p.y - 1.0f,
        (float)(SDL_DEBUG_TEXT_FONT_CHARACTER_SIZE * str.length()) + 1.0f, (float)SDL_DEBUG_TEXT_FONT_CHARACTER_SIZE + 1.0f
    };

    // Establece el color de fondo del texto
    SDL_SetRenderDrawColor(renderer, bg_c.r, bg_c.g, bg_c.b, bg_c.a);
    SDL_RenderFillRect(renderer, &bg_rect);

    // Establece el color del propio texto
    SDL_SetRenderDrawColor(renderer, fg_c.r, fg_c.g, fg_c.b, fg_c.a);
    SDL_RenderDebugText(renderer, p.x, p.y, str.c_str());
    
    // Restablece el color anterior
    SDL_SetRenderDrawColor(renderer, pre_color.r, pre_color.g, pre_color.b, pre_color.a);    
}

void rnd::triangleDirection(SDL_Renderer *renderer, SDL_FPoint p1, SDL_FPoint p2, float b) {
    const float a = std::atan2f(p2.y - p1.y, p2.x - p1.x);
    const float d = std::sqrtf((p2.x - p1.x) * (p2.x - p1.x) + (p2.y - p1.y) * (p2.y - p1.y));
    SDL_FColor c;
    SDL_FPoint points[3] = {
        {
            p1.x + b * std::cosf(a + M_PI_2) / 2.0f,
            p1.y + b * std::sinf(a + M_PI_2) / 2.0f
        }, {
            p1.x + b * std::cosf(a - M_PI_2) / 2.0f,
            p1.y + b * std::sinf(a - M_PI_2) / 2.0f
        }, {
            p1.x + d * std::cosf(a),
            p1.y + d * std::sinf(a)
        }
    };

    #ifndef DEBUG
    SDL_GetRenderDrawColorFloat(renderer, &c.r, &c.g, &c.b, &c.a);
    SDL_Vertex vertex[3] = {
        {points[0], c, {0.0f, 0.0f}},
        {points[1], c, {0.0f, 0.0f}},
        {points[2], c, {0.0f, 0.0f}}
    };

    SDL_RenderGeometry(renderer, NULL, vertex, 3, NULL, 0);
    #else   //  ----    DEBUG   ----
    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
    SDL_RenderLine(renderer, p1.x, p1.y, p2.x, p2.y);

    SDL_FColor c_red = {1.0f, 0.0f, 0.0f, 1.0f}, c_blue = {0.0f, 1.0f, 0.0f, 1.0f}; 
    circle(renderer, p1, 3, c_red);
    circle(renderer, p2, 3, c_blue);

    SDL_RenderLine(renderer, points[0].x, points[0].y, points[1].x, points[1].y);
    SDL_RenderLine(renderer, points[1].x, points[1].y, points[2].x, points[2].y);
    SDL_RenderLine(renderer, points[2].x, points[2].y, points[0].x, points[0].y);
    SDL_SetRenderDrawColorFloat(renderer, c.r, c.g, c.b, c.a);
    #endif
}


void rnd::triangleDirection(SDL_Renderer *renderer, SDL_FPoint o, float b, float h, float angle) {
    SDL_FColor c;
    SDL_FPoint points[3] = {
        {
            o.x + b * std::cosf(angle + M_PI_2) / 2.0f,
            o.y + b * std::sinf(angle + M_PI_2) / 2.0f
        }, {
            o.x + b * std::cosf(angle - M_PI_2) / 2.0f,
            o.y + b * std::sinf(angle - M_PI_2) / 2.0f
        }, {
            o.x + h * std::cosf(angle),
            o.y + h * std::sinf(angle)
        }
    };

    SDL_GetRenderDrawColorFloat(renderer, &c.r, &c.g, &c.b, &c.a);

    #ifndef DEBUG
    SDL_Vertex vertex[3] = {
        {points[0], c, {0.0f, 0.0f}},
        {points[1], c, {0.0f, 0.0f}},
        {points[2], c, {0.0f, 0.0f}}
    };

    SDL_RenderGeometry(renderer, NULL, vertex, 3, NULL, 0);
    #else       //  ----    DEBUG   ----
    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
    SDL_RenderLine(renderer, points[0].x, points[0].y, points[1].x, points[1].y);
    SDL_RenderLine(renderer, points[1].x, points[1].y, points[2].x, points[2].y);
    SDL_RenderLine(renderer, points[2].x, points[2].y, points[0].x, points[0].y);
    SDL_SetRenderDrawColorFloat(renderer, c.r, c.g, c.b, c.a);
    #endif

}


void rnd::thickLine(SDL_Renderer *renderer, SDL_FPoint p1, SDL_FPoint p2, float grosor) {
    const float angle = std::atan2f(p2.y - p1.y, p2.x - p1.x);
    SDL_FColor c;
    SDL_FPoint points[4] = {
        {
            p1.x + grosor * std::cosf(angle + M_PI_2) / 2.0f,
            p1.y + grosor * std::sinf(angle + M_PI_2) / 2.0f
        }, {
            p1.x + grosor * std::cosf(angle - M_PI_2) / 2.0f,
            p1.y + grosor * std::sinf(angle - M_PI_2) / 2.0f
        }, {
            p2.x + grosor * std::cosf(angle - M_PI_2) / 2.0f,
            p2.y + grosor * std::sinf(angle - M_PI_2) / 2.0f
        }, {
            p2.x + grosor * std::cosf(angle + M_PI_2) / 2.0f,
            p2.y + grosor * std::sinf(angle + M_PI_2) / 2.0f
        }
    };


    SDL_GetRenderDrawColorFloat(renderer, &c.r, &c.g, &c.b, &c.a);

    SDL_Vertex vertex[6] = {
        {points[0], c, {0.0f, 0.0f}},
        {points[1], c, {0.0f, 0.0f}},
        {points[2], c, {0.0f, 0.0f}},
        {points[0], c, {0.0f, 0.0f}},
        {points[3], c, {0.0f, 0.0f}},
        {points[2], c, {0.0f, 0.0f}}
    };

    SDL_RenderGeometry(renderer, NULL, vertex, 6, NULL, 0);
    #ifdef DEBUG   //----     DEBUG       ----
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, SDL_ALPHA_OPAQUE);
    SDL_RenderLine(
        renderer, 
        points[0].x, points[0].y,
        points[2].x, points[2].y
    );

    for(int i = 0; i < 4; i++) {
        if(i == 3) {
            SDL_RenderLine(
                renderer,
                points[i].x, points[i].y,
                points[0].x, points[0].y
            ); break;
        }

        SDL_RenderLine(
            renderer, 
            points[i].x, points[i].y, 
            points[i + 1].x, points[i + 1].y
        );
    }

    SDL_SetRenderDrawColorFloat(renderer, c.r, c.g, c.b, c.a);
    #endif
}

#pragma region Graph_Window
rnd::Graph_Window::Graph_Window(void) {
    this->window = NULL;
    this->renderer = NULL;

    this->width = 0.0f;
    this->height = 0.0f;
}

rnd::Graph_Window::Graph_Window(rnd::Graph_Window &GW_Window) {
    this->window = GW_Window.window;
    this->renderer = GW_Window.renderer;

    this->width = GW_Window.height;
    this->height = GW_Window.width;
}

rnd::Graph_Window& rnd::Graph_Window::operator=(rnd::Graph_Window &GW_Window) {
    this->window = GW_Window.window;
    this->renderer = GW_Window.renderer;

    this->width = GW_Window.height;
    this->height = GW_Window.width;

    return *this;
}

rnd::FloatCartesian2 rnd::Graph_Window::getWindowSize(void) {
    SDL_GetWindowSizeInPixels(this->window, &iWidth, &iHeight);
    this->width = (float)iWidth;
    this->height = (float)iHeight;

    return {this->width, this->height};
}

rnd::Graph_Window& rnd::Graph_Window::operator=(long long _null) {
    if(_null == NULL)
        Graph_Window();
    
    return *this;
}

rnd::Graph_Window::Graph_Window(SDL_Window *window, SDL_Renderer *renderer) {
    this->window = window;
    this->renderer = renderer;

    this->getWindowSize();
}
#pragma endregion /* Graph_Window */

// ;['ØÖ°¨Ç]