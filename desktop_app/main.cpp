#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <iostream>
#include <vector>

#include "fakir/mandelflight/flight_engine.hpp"
#include "fakir/mandelflight/flight_math.hpp"
#include "fakir/mandelflight/flight_renderer.hpp"

using namespace fakir::mandelflight;
using namespace std;

double g_scroll = 0.0;
void scrollCallback(GLFWwindow *, double, double yoff)
{
    g_scroll = yoff;
}

static const char *vsSrc = R"(
#version 330 core

layout(location = 0) in vec2 pos;
out vec2 uv;

void main()
{
    uv = (pos + 1.0) * 0.5;
    gl_Position = vec4(pos, 0.0, 1.0);
}
)";

static const char *fsSrc = R"(
#version 330 core
in vec2 uv;
out vec4 fragColor;
uniform sampler2D tex;

void main() {
    fragColor = texture(tex, uv);
}
)";

GLuint makeShader(GLenum type, const char *src)
{
    GLuint s = glCreateShader(type);
    glShaderSource(s, 1, &src, nullptr);
    glCompileShader(s);

    GLint ok;
    glGetShaderiv(s, GL_COMPILE_STATUS, &ok);
    if (!ok)
    {
        char log[1024];
        glGetShaderInfoLog(s, 1024, nullptr, log);
        std::cerr << "Shader error: " << log << std::endl;
    }
    return s;
}

GLuint makeProgram(const char *vs, const char *fs)
{
    GLuint v = makeShader(GL_VERTEX_SHADER, vs);
    GLuint f = makeShader(GL_FRAGMENT_SHADER, fs);

    GLuint p = glCreateProgram();
    glAttachShader(p, v);
    glAttachShader(p, f);
    glLinkProgram(p);

    GLint ok;
    glGetProgramiv(p, GL_LINK_STATUS, &ok);
    if (!ok)
    {
        char log[1024];
        glGetProgramInfoLog(p, 1024, nullptr, log);
        std::cerr << "Link error: " << log << std::endl;
    }

    glDeleteShader(v);
    glDeleteShader(f);
    return p;
}

int main()
{
    // ------------------------------------------------------------
    // GLFW Init
    // ------------------------------------------------------------
    if (!glfwInit())
    {
        std::cerr << "GLFW init failed\n";
        return -1;
    }

    GLFWwindow *win = glfwCreateWindow(800, 600, "MandelFlight", nullptr, nullptr);
    glfwMakeContextCurrent(win);
    glfwSetScrollCallback(win, scrollCallback);

    glewInit();

    // ------------------------------------------------------------
    // Shader + Quad
    // ------------------------------------------------------------
    GLuint prog = makeProgram(vsSrc, fsSrc);
    glUseProgram(prog);

    float quad[] = {
        -1, -1,
         1, -1,
        -1,  1,
         1,  1
    };

    GLuint vao, vbo;
    glGenVertexArrays(1, &vao);
    glGenBuffers(1, &vbo);

    glBindVertexArray(vao);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferData(GL_ARRAY_BUFFER, sizeof(quad), quad, GL_STATIC_DRAW);

    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 0, 0);
    glEnableVertexAttribArray(0);

    // ------------------------------------------------------------
    // FlightEngine Setup
    // ------------------------------------------------------------
    FlightConfig cfg;
    cfg.baseIter  = 200;
    cfg.slopeIter = 50;
    cfg.refScale  = 3.5;
    cfg.k         = 2.0;
    cfg.overscan  = 2;

    FlightCamera cam;
    cam.centerX    = -.726903;
    cam.centerY    =  0.1881;
    cam.scale      =  3.5;
    cam.pixelWidth  = 800;
    cam.pixelHeight = 600;

    FlightEngine   engine;
    FlightRenderer renderer;

    engine.init(cfg, cam);

    // ------------------------------------------------------------
    // Texture (RGB)
    // ------------------------------------------------------------
    GLuint tex;
    glGenTextures(1, &tex);
    glBindTexture(GL_TEXTURE_2D, tex);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    // ------------------------------------------------------------
    // Main Loop
    // ------------------------------------------------------------
    
    bool cameraUpdated = true;
    int old_winW = cam.pixelWidth;
    int old_winH = cam.pixelHeight;

    while (!glfwWindowShouldClose(win))
    {
        // Fenstergröße aktualisieren
        int winW, winH;
        glfwGetFramebufferSize(win, &winW, &winH);
        if (winW > 0 && winH > 0 && (winW != old_winW || winH != old_winH))
        {
            glViewport(0, 0, winW, winH);
            cam.pixelWidth  = winW;
            cam.pixelHeight = winH;
            cameraUpdated |= true;
            old_winW = winW;
            old_winH = winH;
        }

        cameraUpdated |= cam.handleInput(win, 0.016);

        if (cameraUpdated)
        {
            engine.update(cam);

            const FlightLayer &L = engine.state().current;
            std::cout << "Layer: w=" << L.pixelWidth
                      << ", h="      << L.pixelHeight
                      << ", cx="     << cam.centerX
                      << ", cy="     << cam.centerY
                      << ", scale="  << cam.scale
                      << std::endl;

            // Renderer liefert RGB-Buffer
            auto rgb = renderer.render(engine.state(), cam, winW, winH);

            glBindTexture(GL_TEXTURE_2D, tex);
            glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB,
                         winW, winH,
                         0, GL_RGB, GL_UNSIGNED_BYTE, rgb.data());
            cameraUpdated = false;
        }

        // Render
        glClear(GL_COLOR_BUFFER_BIT);
        glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);

        glfwSwapBuffers(win);
        glfwPollEvents();
    }

    glfwTerminate();
    return 0;
}
/*









#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <iostream>
#include <vector>

#include "fakir/mandelflight/flight_engine.hpp"
#include "fakir/mandelflight/flight_math.hpp"
#include "fakir/mandelflight/flight_renderer.hpp"
#include "fakir/mandelflight/flight_camera.hpp"

using namespace fakir::mandelflight;
using namespace std;

double g_scroll = 0.0;
void scrollCallback(GLFWwindow *, double, double yoff)
{
    g_scroll = yoff;
}

static const char *vsSrc = R"(
#version 330 core

layout(location = 0) in vec2 pos;
out vec2 uv;

void main()
{
    uv = (pos + 1.0) * 0.5;
    gl_Position = vec4(pos, 0.0, 1.0);
}
)";

static const char *fsSrc = R"(
#version 330 core
in vec2 uv;
out vec4 fragColor;
uniform sampler2D tex;

void main() {
    float v = texture(tex, uv).r;
    fragColor = vec4(vec3(v), 1.0);
}
)";

GLuint makeShader(GLenum type, const char *src)
{
    GLuint s = glCreateShader(type);
    glShaderSource(s, 1, &src, nullptr);
    glCompileShader(s);

    GLint ok;
    glGetShaderiv(s, GL_COMPILE_STATUS, &ok);
    if (!ok)
    {
        char log[1024];
        glGetShaderInfoLog(s, 1024, nullptr, log);
        std::cerr << "Shader error: " << log << std::endl;
    }
    return s;
}

GLuint makeProgram(const char *vs, const char *fs)
{
    GLuint v = makeShader(GL_VERTEX_SHADER, vs);
    GLuint f = makeShader(GL_FRAGMENT_SHADER, fs);

    GLuint p = glCreateProgram();
    glAttachShader(p, v);
    glAttachShader(p, f);
    glLinkProgram(p);

    GLint ok;
    glGetProgramiv(p, GL_LINK_STATUS, &ok);
    if (!ok)
    {
        char log[1024];
        glGetProgramInfoLog(p, 1024, nullptr, log);
        std::cerr << "Link error: " << log << std::endl;
    }

    glDeleteShader(v);
    glDeleteShader(f);
    return p;
}

int main()
{
    // ------------------------------------------------------------
    // GLFW Init
    // ------------------------------------------------------------
    if (!glfwInit())
    {
        std::cerr << "GLFW init failed\n";
        return -1;
    }

    GLFWwindow *win = glfwCreateWindow(800, 600, "MandelFlight", nullptr, nullptr);
    glfwMakeContextCurrent(win);

    glfwSetScrollCallback(win, scrollCallback);

    glewInit();

    // ------------------------------------------------------------
    // Shader + Quad
    // ------------------------------------------------------------
    GLuint prog = makeProgram(vsSrc, fsSrc);
    glUseProgram(prog);

    float quad[] = {
        -1, -1,
        1, -1,
        -1, 1,
        1, 1};

    GLuint vao, vbo;
    glGenVertexArrays(1, &vao);
    glGenBuffers(1, &vbo);

    glBindVertexArray(vao);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferData(GL_ARRAY_BUFFER, sizeof(quad), quad, GL_STATIC_DRAW);

    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 0, 0);
    glEnableVertexAttribArray(0);

    // ASCII-Art Debug-Ausgabe (nach engine.update)
auto printASCII = [&](const FlightLayer& L, int cols = 80, int rows = 30) {
    std::cout << "\033[2J\033[H"; // Terminal leeren
    for (int py = 0; py < rows; py++) {
        for (int px = 0; px < cols; px++) {
            // Auf Buffer-Größe skalieren
            int bx = px * L.pixelWidth  / cols;
            int by = py * L.pixelHeight / rows;
            int it = L.iterBuffer[by * L.pixelWidth + bx];
            double t = double(it) / L.maxIter;

            // ASCII-Palette: dunkel → hell
            const char* palette = " .:-=+*#%@";
            int idx = int(t * 9.99);
            std::cout << palette[idx];
        }
        std::cout << '\n';
    }
    std::cout << std::flush;
};

    // ------------------------------------------------------------
    // FlightEngine Setup
    // ------------------------------------------------------------
    FlightConfig cfg;
    cfg.baseIter = 200;
    cfg.slopeIter = 100;
    cfg.refScale = 3.5;
    cfg.k = 2.0;
    cfg.overscan = 0.0;

    FlightCamera cam;
    cam.centerX = -0.726903;
    cam.centerY = 0.1889;;
    cam.scale = 3.5; // initial zoom
    cam.pixelWidth = 800;
    cam.pixelHeight = 600;

    FlightEngine engine;
    engine.init(cfg, cam);

    // ------------------------------------------------------------
    // Texture
    // ------------------------------------------------------------
    GLuint tex;
    glGenTextures(1, &tex);

    while (!glfwWindowShouldClose(win))
    {
        static bool start = true;
        bool cameraUpdated = cam.handleInput(win, 0.016); // ~60 FPS

        FlightRenderer renderer;

// im Loop:

        // Viewport
        int winW, winH;
        glfwGetFramebufferSize(win, &winW, &winH);
        if (!winW <= 0 && !winH <= 0)
        {
            glViewport(0, 0, winW, winH);
            cam.pixelWidth = winW;
            cam.pixelHeight = winH;
        }

        if (cameraUpdated || start)
        {
            start = false;
            engine.update(cam);

            const FlightLayer &L = engine.state().current;

            // Aufruf nach engine.update(cam):
        
        if (false) {
            engine.update(cam);
            const FlightLayer& L = engine.state().current;
            printASCII(L);
        }
            

            cout << "Current Layer: w=" << L.pixelWidth
                 << ", h=" << L.pixelHeight
                 << ", cx=" << cam.centerX
                 << ", cy=" << cam.centerY
                 //<< ", scale=" << L.scale
                 //<< ", maxIter=" << L.maxIter
                 << endl;
            // Build grayscale texture from iterBuffer

            //std::vector<unsigned char> gray(L.pixelWidth * L.pixelHeight);

            auto gray = renderer.render(engine.state(), cam, winW, winH);
            glBindTexture(GL_TEXTURE_2D, tex);
            glTexImage2D(GL_TEXTURE_2D, 0, GL_RED,
                         L.pixelWidth, L.pixelHeight,
                         0, GL_RED, GL_UNSIGNED_BYTE, gray.data());

            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        }

        // Render
        glClear(GL_COLOR_BUFFER_BIT);
        glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);

        glfwSwapBuffers(win);
        glfwPollEvents();
    }

    glfwTerminate();
    return 0;
}
*/