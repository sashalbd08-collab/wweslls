#include <cmath>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <glut.h>

using namespace std;

const int WIDTH = 800;
const int HEIGHT = 600;

// -------------------- СТРУКТУРЫ --------------------

struct Particle {
    float x, y;
    float vx, vy;
    float life;
};

struct Firework {
    float x, y;
    float radius;
    bool exploded;
    vector<Particle> particles;
};

// -------------------- ПЕРЕМЕННЫЕ --------------------

vector<Firework> fireworks;

// -------------------- ФУНКЦИИ --------------------

void drawCircle(float cx, float cy, float r) {
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(cx, cy);
    for (int i = 0; i <= 360; i++) {
        float angle = i * 3.14159f / 180.0f;
        glVertex2f(cx + cos(angle) * r, cy + sin(angle) * r);
    }
    glEnd();
}

// создание салюта
void createFirework() {
    Firework f;
    f.x = rand() % WIDTH;
    f.y = 0;
    f.radius = 5;
    f.exploded = false;
    fireworks.push_back(f);
}

// взрыв салюта
void explode(Firework& f) {
    f.exploded = true;

    for (int i = 0; i < 80; i++) { // больше частиц
        Particle p;
        float angle = (rand() % 360) * 3.14159f / 180.0f;
        float speed = (rand() % 50) / 8.0f;

        p.x = f.x;
        p.y = f.y;
        p.vx = cos(angle) * speed;
        p.vy = sin(angle) * speed;
        p.life = 1.0f;

        f.particles.push_back(p);
    }
}

// обновление сцены
void update(int) {
    for (auto& f : fireworks) {
        if (!f.exploded) {
            f.y += 3.5f;
            f.radius += 0.15f;

            if (f.radius > 18)
                explode(f);
        }
        else {
            for (auto& p : f.particles) {
                if (p.life > 0) {
                    p.x += p.vx;
                    p.y += p.vy;
                    p.vy -= 0.1f;   // гравитация
                    p.life -= 0.02f;
                }
            }
        }
    }

    // удаление потухших салютов
    for (int i = 0; i < fireworks.size();) {
        if (fireworks[i].exploded) {
            bool alive = false;
            for (auto& p : fireworks[i].particles) {
                if (p.life > 0) {
                    alive = true;
                    break;
                }
            }
            if (!alive) {
                fireworks.erase(fireworks.begin() + i);
                continue;
            }
        }
        i++;
    }

    glutPostRedisplay();
    glutTimerFunc(16, update, 0); // ~60 FPS
}

// отрисовка
void display() {
    glClear(GL_COLOR_BUFFER_BIT);

    for (auto& f : fireworks) {
        if (!f.exploded) {
            glColor3f(1.0f, 0.6f, 0.0f);
            drawCircle(f.x, f.y, f.radius);
        }
        else {
            for (auto& p : f.particles) {
                if (p.life > 0) {
                    glColor3f(1.0f, p.life, 0.2f);
                    drawCircle(p.x, p.y, 2.0f);
                }
            }
        }
    }

    glutSwapBuffers();
}

// инициализация
void init() {
    glClearColor(0, 0, 0, 1);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0, WIDTH, 0, HEIGHT);
    srand(time(0));
}

// таймер создания салютов
void timer(int) {
    for (int i = 0; i < 3; i++) { // сразу несколько салютов
        createFirework();
    }
    glutTimerFunc(400, timer, 0); // чаще
}

// -------------------- MAIN --------------------

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(WIDTH, HEIGHT);
    glutCreateWindow("Салют");

    init();

    glutDisplayFunc(display);
    glutTimerFunc(0, update, 0);
    glutTimerFunc(0, timer, 0);

    glutMainLoop();
    return 0;
}
