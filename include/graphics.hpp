#pragma once
#include <SDL3\SDL.h>
#include <cpp_libs.hpp>

#include <imgui.h>
#include <imgui_impl_sdl3.h>
#include <imgui_impl_sdlrenderer3.h>
#include <imgui_stdlib.h>

#define SPACE_AXIS_MIN_SPACE 60.0f
#define SPACE_AXIS_MAX_SPACE 120.0f
const float SPACE_AXIS_MEDIA_SPACE = (SPACE_AXIS_MIN_SPACE + SPACE_AXIS_MAX_SPACE) / 2.0f;

#define LINE_SIZE 16.0f
#define LINE_GROSOR 3

namespace rnd {
    // --- Enums define ---
    // Signo del eje 
    enum AxisSigne {
        neg = -1,       // Renderiza en la parte negativa del eje.
        pos = 1         // Renderiza en la parte positiva del eje.
    };

    // Tipo de coordendas en el plano/espacio.
    enum CoordType {
        X,
        Y
    };

    // Tipo de sistema de coordenadas.
    enum CoordSystem {
        cartesian,
        polar
    };

    // --- Typedef Structure ---

    // Coordenadas cartesianas dentro de un sistema de coordenadas cartesianas.
    typedef struct FloatCartesian2 {
        float x;
        float y;
    } FloatCartesian2;

    // Coordenadas polares dentro de un sistema de coordenadas polares.
    typedef struct FloatPolar2 {
        float r;
        float a;
    } FloatPolar2;

    // Objeto que guarda lo necesario para poder renderizar en el ejecutable.
    class Graph_Window {
    private:
        int iWidth;                                                     // Guarda el ancho de la ventana llamando `getWindowSize()`. 
        int iHeight;                                                    // Guarda el alto de la ventana llamando `getWindowSize()`.
 
    public:
        SDL_Window *window;                                             // Puntero de memoría que apunta hacia el `SDL_Window` asignado.
        SDL_Renderer *renderer;                                         // Puntero de memoría que apunta hacia el `SDL_Renderer` asignado. 
        float width;                                                    // Ancho de la ventana en pixeles. Se actualiza llamando `getWindowSize()`
        float height;                                                   // Alto de la ventana en pixeles.  Se actualiza llamando `getWindowSize()`

        /**
         *  Actualiza el ancho y alto de la ventana actual llamando la función. 
         * 
         *  \returns Un `FloatCartesian2` con el ancho actual en `x` y el alto en `y` de la ventana actual. 
         */
        FloatCartesian2 getWindowSize(void);                            

        Graph_Window& operator=(Graph_Window &Graph_Window);
        Graph_Window& operator=(long long _null);

        Graph_Window(void);
        Graph_Window(Graph_Window &GW_Window);
        Graph_Window(SDL_Window *window, SDL_Renderer *renderer);
    }; /* Graph_Window */

    /**
     *  Permite saber si un objeto determinado esta dentro de la ventana de renderizado.
     * 
     *  \param p Puntero donde se tienen las coordenadas del objeto dentro de la ventana.
     *  \param GW_Window De donde se obtendra el ancho y alto de la ventana.
     *  \param limits Limites adicionales en el orden: 
     *      l[0] <= p.x <= window_w + l[1]
     *      l[2] <= p.y <= window_h + l[3]
     * 
     *  \returns Si el objeto esta dentro: True. Si no, False. 
     */
    bool inScreen(float *p, Graph_Window GW_Window, float limits[4]);
    

    /**
     *  Permite saber si un objeto determinado esta dentro de la ventana de renderizado. Es un overload de inScreen(), pero con 
     *  limits = {0.0f, 0.0f, 0.0f, 0.0f}.
     * 
     *  \param p Puntero donde se tienen las coordenadas del objeto dentro de la ventana.
     *  \param GW_Window De donde se obtendra el ancho y alto de la ventana.
     * 
     *  \returns Si el objeto esta dentro: True. Si no, False. 
     */
    bool inScreen(float p[2], Graph_Window GW_Window);


    /**
     *  Devuelve la distancia en pixeles de un punto a otro.
     * 
     *  \param p1 Punto 1.
     *  \param p2 Punto 2.
     * 
     *  \returns Distancia en pixeles.
     */
    const float PixelDistance(SDL_FPoint p1, SDL_FPoint p2);

    /**
     *  Convierte un struct `SDL_FColor` en uno `SDL_Color`.
     * 
     *  \param color Struct por ser convertido.
     *  
     *  \returns Los mismos valores RGBA en Uint8 `SDL_Color`.
     */
    const SDL_Color FColorToColor(SDL_FColor color);

    /**
     *  Convierte un struct `SDL_Color` en uno `SDL_FColor`.
     * 
     *  \param color Struct por ser convertido.
     *  
     *  \returns Los mismos valores RGBA en float `SDL_FColor`.
     */
    const SDL_FColor ColorToFColor(SDL_Color color);

    /**
     *  Convierte un struct `ImVec2` de Dear ImGui a `FloatCartesian2`. No cambia ningun valor del struct original.
     * 
     *  \param im_vec2 `ImVec2` a convertir.
     * 
     *  \returns `FloatCartesian2` equivalente.
     */
    const FloatCartesian2 ImVec2toFloatCartesian2(ImVec2 im_vec2);

    /**
     *  Convierte un strct `ImVec2` de Dear ImGui a `SDL_FPoint` de SDL3. No cambia ningun valor del struct original.
     * 
     *  \param im_vec2 `ImVec2` a convertir.
     * 
     *  \returns `SDL_FPoint` equivalente.
     */
    const SDL_FPoint ImVec2toSDL_FPoint(ImVec2 im_vec2);

    /**
     *  Dibuja un circulo relleno de un color especifico.
     *  
     *  \param renderer El puntero de renderizado donde será dibujado el circulo.
     *  \param c Punto de coordenadas del centro.
     *  \param r Radio del circulo.
     *  \param color Color del circulo.
     */
    void circle(SDL_Renderer *renderer, SDL_FPoint c, float r, SDL_Color color);

    /**
     *  Dibuja un circulo relleno de un color especifico.
     *  
     *  \param renderer El puntero de renderizado donde será dibujado el circulo.
     *  \param c Punto de coordenadas del centro.
     *  \param r Radio del circulo.
     *  \param color Color del circulo.
     */
    void circle(SDL_Renderer *renderer, SDL_FPoint c, float r, SDL_FColor color);

    /**
     *  Dibuja una circunferencia (perimetro de un circulo) de un color especifico.
     * 
     *  \param renderer El puntero de renderizado donde será dibujado el circulo.
     *  \param c Punto de coordenadas del centro.
     *  \param r Radio del circulo.
     *  \param g Grosor del perimetro de la circumferencia.
     *  \param color Color del circulo.
     */
    void circumference(SDL_Renderer *renderer, SDL_FPoint c, float r, float g, SDL_FColor color);

    /**
     *  Dibuja una circunferencia (perimetro de un circulo) de un color especifico.
     * 
     *  \param renderer El puntero de renderizado donde será dibujado el circulo.
     *  \param c Punto de coordenadas del centro.
     *  \param r Radio del circulo.
     *  \param g Grosor del perimetro de la circumferencia.
     *  \param color Color del circulo.
     */
    void circumference(SDL_Renderer *renderer, SDL_FPoint c, float r, float g, SDL_Color color);


    /**
     *  Dibuja un triangulo con base y altura dirijido desde un punto de origen, situado en el punto 
     *  medio de la base `b` y dirigido al angulo dado.
     * 
     *  \param renderer El puntero de renderizado donde será dibujado el triangulo.
     *  \param o Punto de origen donde se empieza a dibujar el triangulo.
     *  \param b Base del triangulo.
     *  \param h Altura del triangulo.
     *  \param angle Angulo de dibujado.
     */
    void triangleDirection(SDL_Renderer *renderer, SDL_FPoint o, float b, float h, float angle);

    /**
     *  Dibuja un triangulo con una base dada, dibujado de un un punto p1 a un punto p2.
     * 
     *  \param renderer El puntero de renderizado donde será dibujado el triangulo.
     *  \param p1 Punto de inicio.
     *  \param p2 Punto final.  
     *  \param b Base del triangulo.
     *  \param angle Angulo de dibujado.
     */
    void triangleDirection(SDL_Renderer *renderer, SDL_FPoint p1, SDL_FPoint p2, float b);

    /**
     *  Dibuja una linea con un grosor específico entre dos puntos dados
     * 
     *  \param renderer Renderizador donde será dibujada la linea.
     *  \param p1 Punto de inicio
     *  \param p2 Punto final
     *  \param grosor Grosor de la linea (preferentemente un número impar)
     */
    void thickLine(SDL_Renderer *renderer, SDL_FPoint p1, SDL_FPoint p2, float grosor);

    /**
     *  Dibuja un texto con un fondo de color definido usando las funciones `SDL_RenderDebugText()` y `SDL_RenderFillRect()`.
     * 
     *  \param renderer El puntero de renderizado donde será dibujado el texto.
     *  \param p Punto de coordenadas en sub-pixeles.
     *  \param bg_c Color del fondo de texto.
     *  \param fg_c Color del texto.
     */
    void debugBackgroundText(SDL_Renderer *renderer, SDL_FPoint p, std::string str, SDL_Color bg_c, SDL_Color fg_c);

}; /* namespace rnd */ 