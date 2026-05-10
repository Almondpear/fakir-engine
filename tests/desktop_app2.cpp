#include <iostream>

#include <GL/glew.h>
#include <GLFW/glfw3.h>

bool dragging = false;
double lastX, lastY;

double gScrollY = 0.0;

void mouse_button_callback(GLFWwindow *window, int button, int action, int mods)
{
    if (button == GLFW_MOUSE_BUTTON_RIGHT)
    {
        if (action == GLFW_PRESS)
        {
            dragging = true;
            glfwGetCursorPos(window, &lastX, &lastY);
        }
        else if (action == GLFW_RELEASE)
        {
            dragging = false;
        }
    }
}

void scroll_callback(GLFWwindow *window, double xoffset, double yoffset)
{
    gScrollY = yoffset;
}

static const char *vertexShaderSrc = R"(
#version 330 core
layout(location = 0) in vec2 aPos;
layout(location = 1) in vec2 aUV;
out vec2 vUV;
void main() {
    vUV = aUV;
    gl_Position = vec4(aPos, 0.0, 1.0);
}
)";

static const char *fragmentShaderSrc = R"(
#version 330 core
in vec2 vUV;
out vec4 FragColor;

uniform vec2 uResolution;
uniform vec2 uCenter;
uniform float uScale;
uniform int uMaxIter;

// schöne Farbpalette (IQ-Style)
vec3 palette(float t) {
    vec3 a = vec3(0.5, 0.5, 0.5);
    vec3 b = vec3(0.5, 0.5, 0.5);
    vec3 c = vec3(1.0, 1.0, 1.0);
    vec3 d = vec3(0.263, 0.416, 0.557); // leicht bläulich, sehr smooth

    return a + b * cos(6.28318 * (c * t + d));
}

void main() {
    // Pixel -> UV
    vec2 uv = gl_FragCoord.xy / uResolution;

    // Seitenverhältnis
    float aspect = uResolution.x / uResolution.y;

    // komplexe Ebene
    float x0 = ((uv.x - 0.5) * aspect) * uScale + uCenter.x;
    float y0 = (uv.y - 0.5) * uScale + uCenter.y;

    float x = 0.0;
    float y = 0.0;

    int iter = 0;

    // Iteration
    while (x*x + y*y <= 4.0 && iter < uMaxIter) {
        float xt = x*x - y*y + x0;
        y = 2.0 * x * y + y0;
        x = xt;
        iter++;
    }

    // Smooth coloring
    float t = float(iter);

    if (iter < uMaxIter) {
        float log_zn = log(x*x + y*y) / 2.0;
        float nu = log(log_zn / log(2.0)) / log(2.0);
        t = t + 1.0 - nu;
    }

    t = t / float(uMaxIter);

    vec3 col = palette(t);

    // Inneres schwarz
    if (iter == uMaxIter) col = vec3(0.0);

    FragColor = vec4(col, 1.0);
}
)";

GLuint compileShader(GLenum type, const char *src)
{
    GLuint s = glCreateShader(type);
    glShaderSource(s, 1, &src, nullptr);
    glCompileShader(s);
    return s;
}

GLuint createProgram()
{
    GLuint vs = compileShader(GL_VERTEX_SHADER, vertexShaderSrc);
    GLuint fs = compileShader(GL_FRAGMENT_SHADER, fragmentShaderSrc);
    GLuint prog = glCreateProgram();
    glAttachShader(prog, vs);
    glAttachShader(prog, fs);
    glLinkProgram(prog);
    glDeleteShader(vs);
    glDeleteShader(fs);
    return prog;
}

int main()
{
    if (!glfwInit())
        return -1;

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow *window = glfwCreateWindow(800, 600, "Fakir Mandelbrot", nullptr, nullptr);
    if (!window)
    {
        glfwTerminate();
        return -1;
    }

    glfwSetMouseButtonCallback(window, mouse_button_callback);

    glfwSetScrollCallback(window, scroll_callback);

    glfwMakeContextCurrent(window);

    if (glewInit() != GLEW_OK)
        return -1;

    float quad[] = {
        // pos      // uv
        -1, -1, 0, 0,
        1, -1, 1, 0,
        1, 1, 1, 1,
        -1, 1, 0, 1};
    unsigned int idx[] = {0, 1, 2, 2, 3, 0};

    GLuint vao, vbo, ebo;
    glGenVertexArrays(1, &vao);
    glGenBuffers(1, &vbo);
    glGenBuffers(1, &ebo);

    glBindVertexArray(vao);

    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferData(GL_ARRAY_BUFFER, sizeof(quad), quad, GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ebo);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(idx), idx, GL_STATIC_DRAW);

    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void *)0);
    glEnableVertexAttribArray(0);

    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void *)(2 * sizeof(float)));
    glEnableVertexAttribArray(1);

    GLuint program = createProgram();
    glUseProgram(program);

    GLint locCenter = glGetUniformLocation(program, "uCenter");
    GLint locScale = glGetUniformLocation(program, "uScale");
    GLint locMaxIter = glGetUniformLocation(program, "uMaxIter");
    GLint locRes = glGetUniformLocation(program, "uResolution");

    // Startwerte
    float centerX = -0.5f;
    float centerY = 0.0f;
    float scale = 3.0f;
    int maxIter = 5000;

    while (!glfwWindowShouldClose(window))
    {
        int winW, winH;
        glfwGetFramebufferSize(window, &winW, &winH);

        // pan
        if (dragging)
        {
            double x, y;
            glfwGetCursorPos(window, &x, &y);

            double dx = x - lastX;
            double dy = y - lastY;

            lastX = x;
            lastY = y;

            // Pan in komplexer Ebene
            float aspect = (float)winW / (float)winH;

            centerX -= dx / winW * scale * aspect;
            centerY += dy / winH * scale;
        }

        // Zoom
if (gScrollY != 0.0) {
    double mx, my;
    glfwGetCursorPos(window, &mx, &my);

    float aspect = (float)winW / (float)winH;

    // Maus → UV
    float uvx = mx / winW;
    float uvy = 1.0f - (my / winH);

    // UV → komplexe Ebene
    float xBefore = ((uvx - 0.5f) * aspect) * scale + centerX;
    float yBefore = ((uvy - 0.5f) * scale) + centerY;

    float zoomFactor = (gScrollY > 0) ? 0.9f : 1.1f;
    scale *= zoomFactor;

    // Nach dem Zoom: Mauspunkt soll gleich bleiben
    float xAfter = ((uvx - 0.5f) * aspect) * scale + centerX;
    float yAfter = ((uvy - 0.5f) * scale) + centerY;

    centerX += (xBefore - xAfter);
    centerY += (yBefore - yAfter);

    gScrollY = 0.0;
}

        
        

        glfwPollEvents();

        glClear(GL_COLOR_BUFFER_BIT);

        glUseProgram(program);
      glViewport(0, 0, winW, winH);  glUniform2f(locCenter, centerX, centerY);
        glUniform1f(locScale, scale);
        glUniform1i(locMaxIter, maxIter);
        glUniform2f(locRes, float(winW), float(winH));

        glBindVertexArray(vao);
        glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);

        glfwSwapBuffers(window);
    }

    glfwTerminate();
    return 0;
}
