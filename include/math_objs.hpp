#pragma once
#include <cpp_libs.hpp>
#include <graphics.hpp>

#ifndef MATH_OBJS
#define MATH_OBJS
using namespace rnd;

// mobj => Math Obj donde Math se abrevia como "m"
namespace mobj {    
    enum ID_Error {
        No_Error = 0,
        ID_Exist,
        No_ID_Exist,
        obj_nullptr
    };

    typedef struct ID_Status {
        const size_t ID;
        const ID_Error error;
    } ID_Status;    
    
    enum class Obj_Type {
        Math_Obj = 0,
        Axis_Coord_System,
        Cartesian_Point,
        Euclidian_Segment,
        Vector
    };

    std::string getStrObjType(Obj_Type t);

    class Math_Obj {
    private:
        size_t obj_id;
        Obj_Type obj_type = Obj_Type::Math_Obj;
    public:
        Math_Obj(void);
        virtual void update() = 0;
    
        /**
         *  Devuelve el ID del objeto si es que lo tiene asignado.
         * 
         *  \returns ID del obj en caso de tener. En caso contrarío, 
         */
        ID_Status getID(void);

        /**
         *  Metodo modificable en herencia. Devuelve el tipo de objeto en forma de Obj_Type enum.
         *  Es obligatorio implementarlo en todas sus herencias (por eso = 0).
         *  
         *  \returns Sea el caso, el tipo de obj (Axis_Coord_System, Cartesian_Point...). De lo contrarío
         *  devuelve "Obj_Type::OT_Math_Obj" como default.
         */
        Obj_Type getObjType(void);
    };

    // El objeto raíz de todos los demás objetos creados. Guarda la lista de id's principalmente
    class Root_Obj {
    private:
        size_t last_id = 0;
        std::map<size_t, Math_Obj*> map_obj = {{0, nullptr}};
        std::unordered_map<Math_Obj*, size_t> unmap_obj = {{nullptr, 0}};

    public:
        void setRootObj(Math_Obj &obj);
        ID_Status newID(Math_Obj &obj);
        ID_Status getID(Math_Obj *obj);
        Math_Obj* getOBJ(size_t id);
        void delID(size_t id);
    };


    // Variables generales de un eje determinado. Pueden crearse varios ejes en sí con esta misma estructura.
    typedef struct cartesian_axis_info {
        //          ---- Variables del eje principal ----
        bool        axis_render = true;                             // true: Renderiza el eje, false: No lo renderiza (bruhh) 
        SDL_Color   axis_color = {0, 0, 0, SDL_ALPHA_OPAQUE};       // Color del eje
        
        //          ---- Variables de los numeros ----
        bool        nums_render = true;                             // true: Renderiza los números del eje, false: No las renderiza.
        float       nums_initial = 1.0f;                            // Número en el que inicia el renderizado de los números del eje.
        float       nums_first_render;                              // Primer número en ser renderizado en el eje.
        float       nums_last_render;                               // Ultimo número en ser renderizado en el eje.
        SDL_Color   nums_color = {0, 0, 0, SDL_ALPHA_OPAQUE};       // Color de los números del eje.
        std::size_t nums_division = 0;                              // ??????
        float       nums_power = 0.0f;                              // ??????

        //          ---- Variables de la flecha renderizada ----
        bool        arrow_render = true;                            // true: Renderiza la flecha del eje, false: No las renderiza.
        float       arrow_width = 30.0f;                            // Base de la flecha del eje.
        float       arrow_height = 15.0f;                           // Alto de la flecha del eje.

        //          ---- Variables de la linea divisoras ----
        bool        line_render = true;                             // true: Renderiza las líneas divisoras del eje, false: No la renderiza.
        float       line_grosor = LINE_GROSOR;                      // Grosor de las líneas de renderizado
        float       line_size = LINE_SIZE;                          // Tamaño en altura de las líneas del eje.
        float       line_space = SPACE_AXIS_MEDIA_SPACE;            // Espacio entre cada línea renderizada.
    } cartesian_axis_info;  

    // Sistema de coordenadas como objeto base de todo el programa. Permite escalar en sí mismo.
    class Axis_Coord_System : public Math_Obj {
    private:
        Obj_Type obj_type = Obj_Type::Axis_Coord_System;

        /**
         *  Renderiza los números del eje de las X's.
         *  \param signe Signo de renderizado. 
         *  signe = AxisSigne::pos => La parte positiva del eje, a la derecha del origen; 
         *  signe = AxisSigne::neg => La parte negativa del eje, a la izquierda del origen. 
         *  
         *  \returns 0 si no hubo errores, -1 si hubo un error con `signe`, o el renderizado estuvo fuera de rango.
         */
        int renderNumAxisX(AxisSigne signe);
        
        /**
         *  Renderiza los números del eje de las Y's.
         *  \param signe Signo de renderizado. 
         *  signe = AxisSigne::pos => La parte positiva del eje, sobre del origen; 
         *  signe = AxisSigne::neg => La parte negativa del eje, abajo del origen. 
         *  
         *  \returns 0 si no hubo errores, -1 si hubo un error con `signe`, o el renderizado estuvo fuera de rango.
         */
        int renderNumAxisY(AxisSigne signe);

        /**
         *  Renderiza la línea del eje de las X's, en conjunto de los números y la flecha.
         */
        void renderAxisX(void);

        /**
         *  Renderiza la línea del eje de las Y's, en conjunto de los números y la flecha.
         */
        int renderAxisY(void);

        /**
         *  Escala el eje dado con un cierto escalar.
         *  
         *  \param axis Eje que se va a escalar.
         *  \param scaler Escalar por el cual se va a multiplicar. 
         */
        void scaleAxis(CoordType axis, const float scaler);
        
        /**
         *  Grafíca una función de código.
         * 
         *  \param signe Parte positiva/negativa donde se va a renderizar del plano cartesiano.
         *  \param f Función de código que se va a renderizar.
         *  \param grosor Grosor de la línea del renderizado.
         * 
         *  \returns El número de calculos necesitados para renderizar toda la función dentro de la ventana.
         */
        int graphingSigne(AxisSigne signe, const float (* f)(float), float grosor);

    public:
        SDL_FPoint origin;                      // Origen del plano cartesiano en coordendas de la ventana de renderizado en pixeles. 
        Graph_Window GW_Window;                 // Objeto necesario para el renderizado del plano cartesiano.
        float rotation = 0.0f;                  // Rotación general de ambos ejes X y Y.
        bool render_axis = true;                // Variable que indica si se renderizan los ejes.
        bool modified_axies = true;             // Mover / Modificar las coordenadas.
        cartesian_axis_info axis_x_info;        // Información general del eje X.
        cartesian_axis_info axis_y_info;        // Información general del eje Y.


        /* ----     Math_Obj herency    ---- */
        void update(void) override;

        /* ----     Constructors    ---- */
        Axis_Coord_System(void);
        Axis_Coord_System(SDL_FPoint origin, Graph_Window GW_Window);
        Axis_Coord_System(SDL_FPoint origin, Graph_Window GW_Window, float rotation);
    
        /**
         *  Establece el `Graph_Window` que se va a utilizar para renderizar el plano cartiano
         */
        void setGraph_Window(Graph_Window GW_Window);
        
        /**
         *  Establece el punto de origen en píxeles de la ventana como punto de referencia del renderiza. 
         */
        void setOrigin(SDL_FPoint origin);
        


        /* ----     Getters()       ---- */
        /**
         *  Obtiene el escalar del eje dado. Permite escalar otros renderizados que no son parte del objeto.
         * 
         *  \param axis Eje del cual se obtiene el escalar.
         * 
         *  \returns El escalar del eje dado.
         */
        const float getAxisScaler(CoordType axis);



        /* ----     Methods()   ----*/
        /**
         *  Convierte las coordenadas respecto a los ejes dibujados a coordenadas de ventana a nivel subpixel.
         * 
         *  \param x Coordenada X respecto al eje coordenado de `axis_info`.
         *  \param y Coordenada Y respecto al eje coordenado de `axis_info`.
         * 
         *  \returns Punto con las coordenadas a nivel sub-pixel.
         */
        const SDL_FPoint cartesianToSubPixel(float x, float y); 

        /**
         *  Convierte las coordenadas respecto a los ejes dibujados a coordenadas de ventana a nivel subpixel.
         *  
         *  \param p Punto cartesiano del eje coordenado.
         * 
         *  \returns Punto con las coordenadas a nivel sub-pixel.
         */
        const SDL_FPoint cartesianToSubPixel(FloatCartesian2 p);

        /**
         *  Convierte las coordenadas respecto a la ventana a nivel sub-pixel, a coordenadas respecto al eje coordenado.
         * 
         *  \param x Coordenada X a nivel subpixel de la ventana.
         *  \param y Coordenada Y a nivel subpixel de la ventana.
         * 
         *  \returns Punto con las coordenadas respecto a `axis_info`.
         */
        const FloatCartesian2 subPixeToCartesian(float x, float y);

        /**
         *  Convierte las coordenadas respecto a la ventana a nivel sub-pixel, a coordenadas respecto al eje coordenado.
         * 
         *  \param x Coordenada X a nivel subpixel de la ventana.
         *  \param y Coordenada Y a nivel subpixel de la ventana.
         * 
         *  \returns Punto con las coordenadas respecto a `axis_info`.
         */
        const FloatCartesian2 subPixeToCartesian(SDL_FPoint p);

        /**
         *  Muestra las coordenadas del mouse sobre el plano cartesiano. Dependiendo como se le indique, puede mostrar 
         *  las coordendas cartesinas, las coordenadas en pixeles, o ambas al mismo tiempo.
         * 
         *  \param on Muestra las coordenadas cartesianas del mouse.
         *  \param pixel_coords Muestra las coordenadas en pixeles de la ventana.
         */
        void showCoords(bool on = true, bool pixel_coords = false);

        /**
         *  Dibuja ambos ejes de coordenadas X y Y. Dependiendo las variables de cada eje, se renderizarán con
         *  sus propias propiedades.
         */
        void render(void);

        /** 
         *  Modifica los ejes por medio de los `ImGuiIO` de Dear ImGui. Mueve el punto de origen, permite
         *  hacer zoom de ambos ejes. Proximamente también por separado cada eje. 
         * 
         *  \returns 
         *  Si el movimiento relativo del mouse, esta dentro del rango de las dimensiones de la ventana en
         *  tiempo real, entonces retornará 1, de lo contrario, retornará -1.
         * 
         *  Esto evita posibles errores del movimiento de los ejes.  
         */
        int axisModified();

        /**
         *  Grafica una función f(x) específicada.
         *  
         *  \param f La función f(x) que dibujará. Debe de ser una función que retorne un valor `const float`
         *           con un párametro del mismo tipo.
         */
        void graphFunction(const float (* f)(float), float grosor);

        /**
         *  Por medio de la librería Dear ImGui, da toda la información del plano cartesiano. ES IMPORTANTE 
         *  primero llamar `ImGui::Begin()` antes de esta función, y después `ImGui::End()` de esta misma.  
         */
        void debug(bool on);
    }; /* Axis_Coord_System */



    class Cartesian_Point {
    private:
        bool is_selected = false;    // El punto es seleccionado ó no. 

    public:
        float radius;               // Radio en pixeles del punto.
        SDL_Color color;            // Color de renderizado del punto.
        FloatCartesian2 coords;     // Coordenadas del plano cartesiano del punto.

        /**
         *  Establece las coordenadas del punto en coordenadas del plano cartesiano.
         * 
         *  \param coords Coordenadas del plano cartesiano usando FloatCartesian2.
         */
        void setCoords(FloatCartesian2 coords);

        /**
         *  Establece las coordenadas del punto en coordenadas de pixeles.
         * 
         *  \param coord_system Sistema de coordenadas cartesianas.
         *  \param sdl_coords Coordendas en pixeles.
         */
        void setCoords(Axis_Coord_System coord_system, SDL_FPoint sdl_coords);

        /**
         *  Establece el color de punto en RGB.
         * 
         *  \param color Color a dar SDL_Color.
         *  
         *  \returns 0 sin problemas. -1 algún valor de `color` fuera de rango.
         */
        int setColor(SDL_Color color);
        
        /**
         *  Establece el color de punto en float RGB.
         * 
         *  \param color Color a dar en SDL_FColor.
         *  
         *  \returns 0 sin problemas. -1 algún valor de `color` fuera de rango.
         */
        int setColor(SDL_FColor color);

        /**
         *  Establece el radio de renderizado en pixeles del punto.
         */
        void setRadius(const float pixel_radius);

        /**
         *  Devuelve si esta seleccionado el punto cartesiano.
         */
        bool IsSelected(void);

        /**
         *  Obtiene las coordenadas en pixeles del punto.
         * 
         *  \param coord_system Sistema de coordenadas del punto.
         *  
         *  \return Punto de coordenadas en pixeles.
         */
        const SDL_FPoint getCoordsFPoint(Axis_Coord_System coord_system);

        /**
         *  Renderiza el punto en un sistema de coordenadas.
         * 
         *  \param coord_system Sistema de coordenadas donde va a ser renderizado.
         * 
         *  \returns 0 sin problemas. -1 fuera de rango del renderizado. 
         */
        int render(Axis_Coord_System coord_system);

        /**
         *  Arrastra con el click-izquierdo el punto dentro del sistema de coordenadas.
         * 
         *  \param coord_system Sistema de coordenadas donde va a ser renderizado.
         *  
         *  \returns
         *  0 sin problemas. 
         *  1 si el punto no esta seleccionado. 
         *  2 si esta presionada la tecla Alt (no ancla con la cuadricula).
         *  -1 fuera del rango del renderizado.
         */
        int drag(Axis_Coord_System& coord_system);

        /**
         *  Muestra las coordenadas cartesianas del punto sobre el sistema de coordenadas.
         * 
         *  \param coord_system Sistema de coordenadas del punto cartesiano.
         *  \param on Encendido o apagado.
         *  \param pixel_coords Mostrar en coordenadas de pixel si es true.
         */
        void showCoords(Axis_Coord_System coord_system, bool on, bool pixel_coords);

        Cartesian_Point(void);
        Cartesian_Point(float r, FloatCartesian2 coords, SDL_Color color = {0, 0, 0, SDL_ALPHA_OPAQUE});
        Cartesian_Point(float r, float coords[2], float color[4]);
    }; /* Cartesian_Point */



    class Euclidean_Segment2 {
    private:
        const float extra_range = 3.0f;
        bool is_selected = false;                          
        SDL_FColor color;

    public:
        float grosor;
        FloatCartesian2 p1;
        FloatCartesian2 p2;

        /* ----     Constructors    ---- */
        Euclidean_Segment2(void);
        Euclidean_Segment2(FloatCartesian2 p1, FloatCartesian2 p2);
        Euclidean_Segment2(FloatCartesian2 p1, FloatCartesian2 p2, SDL_FColor color);
        Euclidean_Segment2(FloatCartesian2 p1, FloatCartesian2 p2, SDL_FColor color, float grosor);        



        /* ----     Setters()   ---- */
        /**
         *  Establece el color del segmento en float RGB.
         * 
         *  \param color Color a dar en `SDL_FColor`.
         */
        void setFColor(SDL_FColor color);

        /**
         *  Establece el color del segmento en int RGB.
         * 
         *  \param color Color a dar en `SDL_Color`.
         */
        void setFColor(SDL_Color color);

        /**
         *  Establece las coordenadas p1 y p2 en FloatCartesian2.
         * 
         *  \param p1 Punto 1.
         *  \param p2 Punto 2.
         */
        void setCoords(FloatCartesian2 p1, FloatCartesian2 p2);

        /**
         *  Establece las coordenadas usando dos Cartesian_Points.
         *
         *  \param p1 CartesianPoint 1.
         *  \param p2 CartesianPoint 2.
         */
        void setCoords(Cartesian_Point &p1, Cartesian_Point &p2);


        /* ----     getters()   ---- */
        /**
         *  Devuelve si esta seleccionado el segmento.
         */
        bool getIsSelected(void);



        /* ----     Methods()   ---- */
        /**
         *  Renderiza el segmento en un sistema de coordenadas.
         * 
         *  \param coord_system Sistema de coordenadas donde va a ser renderizado.
         * 
         *  \returns 
         *  0 sin problemas. 
         *  1 si no esta seleccionado.
         *  -1 fuera de rango del renderizado. 
         */
        int render(Axis_Coord_System coord_system);

        /**
         *  Selecciona el segmento, deseleccionando todos los demás.
         * 
         *  \param coord_system Sistema de coordenadas donde va a ser renderizado.
         * 
         *  \returns
         *  0 sin problemas. 
         *  1 si el segmento no esta seleccionado. 
         *  -1 fuera del rango del renderizado.
         */
        int select(Axis_Coord_System &coord_system);
    }; /* Euclidean_Segment2 */
};

#endif /* MATH_OBJS */