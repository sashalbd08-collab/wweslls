#include <cmath>
#include <glut.h> 

int winWidth = 512;
int winHeight = 512;

float func(float x, float y)
{
    return std::sin(x) * std::cos(y);
}

void project(float x, float y, float z, float& sx, float& sy)
{
    float isoX = x - y;
    float isoY = (x + y) * 0.5f - z;

    float scale = 20.0f;                 
    sx = winWidth / 2.0f + isoX * scale;  
    sy = winHeight / 2.0f + isoY * scale;
}

void Display()
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glLoadIdentity();

    const int   NX = 30;   
    const int   NY = 30;     
    const float XMIN = -5.0f;
    const float XMAX = 5.0f;
    const float YMIN = -5.0f;
    const float YMAX = 5.0f;

    float dx = (XMAX - XMIN) / (NX - 1);
    float dy = (YMAX - YMIN) / (NY - 1);

    float sx, sy;

   
    glColor3f(0.0f, 0.0f, 1.0f); 
    for (int i = 0; i < NX; ++i)
    {
        float x = XMIN + i * dx;

        glBegin(GL_LINE_STRIP);
        for (int j = 0; j < NY; ++j)
        {
            float y = YMIN + j * dy;
            float z = func(x, y);
            project(x, y, z, sx, sy);
            glVertex2f(sx, sy);
        }
        glEnd();
    }

   
    glColor3f(1.0f, 0.0f, 0.0f); 
    for (int j = 0; j < NY; ++j)
    {
        float y = YMIN + j * dy;

        glBegin(GL_LINE_STRIP);
        for (int i = 0; i < NX; ++i)
        {
            float x = XMIN + i * dx;
            float z = func(x, y);
            project(x, y, z, sx, sy);
            glVertex2f(sx, sy);
        }
        glEnd();
    }

    glutSwapBuffers();
}

void Reshape(int width, int height)
{
    if (height == 0) height = 1;

    winWidth = width;
    winHeight = height;

    glViewport(0, 0, width, height);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(0, width, 0, height, -1.0, 1.0);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}

void Keyboard(unsigned char key, int, int)
{
    if (key == 27)
        exit(0);
}

int main(int argc, char** argv)
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(winWidth, winHeight);
    glutCreateWindow("Surface z = sin(x)*cos(y)");

    glClearColor(1.0f, 1.0f, 1.0f, 1.0f);  
    glEnable(GL_DEPTH_TEST);

    glutDisplayFunc(Display);
    glutReshapeFunc(Reshape);
    glutKeyboardFunc(Keyboard);

    glutMainLoop();
    return 0;
}
