#include <GL/glut.h>
#include <cmath>
#include <cstdlib>
#include <cstring>

// ============================================================
// VARIABLES GLOBALES DE CAMARA
// ============================================================
float anguloX = 25.0f;
float anguloY = -35.0f;
float zoom    = -120.0f;
int mouseX, mouseY;
bool arrastrando = false;

// ============================================================
// VARIABLES DE ANIMACION
// ============================================================
float tiempoGlobal     = 0.0f;
float movimientoAgua   = 0.0f;
float movimientoPersona = 0.0f;
bool  personaBajando   = false;

bool  carrosMoviendose = false;
float desplaceCarros   = 0.0f;
bool  direccionAvanzar = true;

float anguloSubibaja    = 0.0f;
float oscilacionColumpio = 0.0f;
bool  subiendoSubibaja  = true;
bool  oscilandoDerecha  = true;

float anguloFuente = 0.0f;
bool  modoNoche = false;

// ============================================================
// PRIMITIVAS BASE
// ============================================================
void cubo(float x, float y, float z, float sx, float sy, float sz) {
    glPushMatrix();
    glTranslatef(x, y, z);
    glScalef(sx, sy, sz);
    glutSolidCube(1);
    glPopMatrix();
}

void cilindro(float x, float y, float z, float radio, float altura,
              float r, float g, float b) {
    glColor3f(r, g, b);
    glPushMatrix();
    glTranslatef(x, y, z);
    glRotatef(-90, 1, 0, 0);
    GLUquadric* q = gluNewQuadric();
    gluCylinder(q, radio, radio, altura, 20, 5);
    gluDeleteQuadric(q);
    glPopMatrix();
}

void esfera(float x, float y, float z, float radio, float r, float g, float b) {
    glColor3f(r, g, b);
    glPushMatrix();
    glTranslatef(x, y, z);
    glutSolidSphere(radio, 24, 24);
    glPopMatrix();
}

// ============================================================
// TEXTO HUD
// ============================================================
void drawHUD() {
    int w = glutGet(GLUT_WINDOW_WIDTH);
    int h = glutGet(GLUT_WINDOW_HEIGHT);
    glMatrixMode(GL_PROJECTION);
    glPushMatrix();
    glLoadIdentity();
    gluOrtho2D(0, w, 0, h);
    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glLoadIdentity();
    glDisable(GL_LIGHTING);
    glDisable(GL_DEPTH_TEST);

    glColor4f(0.0f, 0.0f, 0.0f, 0.60f);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glBegin(GL_QUADS);
    glVertex2i(10, h - 10);
    glVertex2i(300, h - 10);
    glVertex2i(300, h - 150);
    glVertex2i(10, h - 150);
    glEnd();
    glDisable(GL_BLEND);

    glColor3f(1.0f, 0.9f, 0.2f);
    glRasterPos2i(20, h - 30);
    const char* titulo = "=== PARQUE ACUATICON 3D ===";
    for (int i = 0; titulo[i]; i++) glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, titulo[i]);

    glColor3f(0.9f, 0.9f, 0.9f);
    const char* controles[] = {
        "[M] Mover carros     [N] Modo noche",
        "[T] Lanzar tobogan   [+/-] Zoom",
        "[Arrastrar] Rotar camara",
        "[ESC] Salir"
    };
    for (int i = 0; i < 4; i++) {
        glRasterPos2i(20, h - 60 - i * 22);
        for (int j = 0; controles[i][j]; j++)
            glutBitmapCharacter(GLUT_BITMAP_HELVETICA_12, controles[i][j]);
    }
    if (modoNoche) {
        glColor3f(0.6f, 0.8f, 1.0f);
        glRasterPos2i(20, h - 135);
        const char* s = "* MODO NOCHE ACTIVO *";
        for (int i = 0; s[i]; i++) glutBitmapCharacter(GLUT_BITMAP_HELVETICA_12, s[i]);
    }

    glEnable(GL_DEPTH_TEST);
    glEnable(GL_LIGHTING);
    glMatrixMode(GL_PROJECTION);
    glPopMatrix();
    glMatrixMode(GL_MODELVIEW);
    glPopMatrix();
}

// ============================================================
// SUELO AMPLIADO
// ============================================================
void suelo() {
    glBegin(GL_QUADS);
    for (float x = -100; x < 100; x += 1) {
        for (float z = -90; z < 90; z += 1) {
            float d = sinf(x * 0.8f) * 0.02f + cosf(z * 0.7f) * 0.02f;
            glColor3f(0.13f + d, 0.40f + d, 0.07f);
            glVertex3f(x,     -1, z);
            glVertex3f(x + 1, -1, z);
            glVertex3f(x + 1, -1, z + 1);
            glVertex3f(x,     -1, z + 1);
        }
    }
    glEnd();
}

// ============================================================
// PALMERA
// ============================================================
void palmera(float x, float z) {
    glColor3f(0.55f, 0.35f, 0.10f);
    float h = 7.0f;
    for (int s = 0; s < 7; s++) {
        float yb = -1.0f + s * (h / 7.0f);
        float lean = s * 0.09f;
        cilindro(x + lean * 0.3f, yb, z, 0.22f - s * 0.015f, (h / 7.0f) + 0.05f,
                 0.55f, 0.35f, 0.10f);
    }
    float topX = x + 0.30f;
    float topY = h - 0.5f;
    for (int i = 0; i < 9; i++) {
        float ang = i * 40.0f * 3.14159f / 180.0f;
        float lx  = topX + cosf(ang) * 3.0f;
        float lz  = z    + sinf(ang) * 3.0f;
        float ly  = topY + sinf(tiempoGlobal * 0.02f + i) * 0.15f;
        glColor3f(0.05f, 0.55f, 0.10f);
        glPushMatrix();
        glTranslatef((topX + lx) * 0.5f, (topY + ly) * 0.5f, (z + lz) * 0.5f);
        glRotatef(i * 40.0f, 0, 1, 0);
        glRotatef(-25, 0, 0, 1);
        glScalef(2.8f, 0.10f, 0.4f);
        glutSolidCube(1);
        glPopMatrix();
    }
    for (int i = 0; i < 3; i++) {
        float ang = i * 120.0f * 3.14159f / 180.0f;
        esfera(topX + cosf(ang) * 0.45f, topY - 0.3f, z + sinf(ang) * 0.45f,
               0.28f, 0.25f, 0.18f, 0.05f);
    }
}

// ============================================================
// ARBOL
// ============================================================
void arbol(float x, float z) {
    glPushMatrix();
    glTranslatef(x, -1, z);
    glRotatef(-90, 1, 0, 0);
    glColor3f(0.40f, 0.22f, 0.06f);
    GLUquadric* t = gluNewQuadric();
    gluCylinder(t, 0.28f, 0.20f, 4.0f, 14, 5);
    gluDeleteQuadric(t);
    glPopMatrix();
    for (int i = 0; i < 20; i++) {
        float ang = i * 18.0f * 3.14159f / 180.0f;
        float ox = cosf(ang) * 0.8f, oz = sinf(ang) * 0.8f;
        glColor3f(0.05f, 0.42f, 0.05f);
        esfera(x + ox, 2.8f, z + oz, 0.70f, 0.05f, 0.42f, 0.05f);
    }
    for (int i = 0; i < 14; i++) {
        float ang = i * 25.7f * 3.14159f / 180.0f;
        float ox = cosf(ang) * 0.45f, oz = sinf(ang) * 0.45f;
        glColor3f(0.04f, 0.52f, 0.06f);
        esfera(x + ox, 4.0f, z + oz, 0.60f, 0.04f, 0.52f, 0.06f);
    }
    esfera(x, 4.8f, z, 0.70f, 0.04f, 0.58f, 0.06f);
}

// ============================================================
// CAMINOS
// ============================================================
void caminos() {
    glColor3f(0.72f, 0.68f, 0.62f);
    // eje principal N-S
    cubo(0,   -0.85f,  0,   7,  0.1f, 180);
    // eje principal E-O
    cubo(0,   -0.84f,  0, 200,  0.1f,   5);
    // ramales
    cubo(-60, -0.84f,  15,  80, 0.1f,   4);  // zona infantil / granja
    cubo(-60, -0.84f, -20,  80, 0.1f,   4);  // escenario
    cubo( 60, -0.84f,  15,  80, 0.1f,   4);  // canchas
    cubo( 60, -0.84f, -20,  80, 0.1f,   4);  // restaurante / estacionamiento
    cubo(  0, -0.84f, 55,   7, 0.1f,  70);   // camino fondo
    cubo(  0, -0.84f, -55,  7, 0.1f,  70);   // camino entrada
}

// ============================================================
// CERCA
// ============================================================
void cerca() {
    glColor3f(0.82f, 0.62f, 0.0f);
    for (float x = -95; x <= 95; x += 5) {
        if (x > -9 && x < 9) continue;
        cubo(x, 0, -88, 0.2f, 2.8f, 0.2f);
        cubo(x, 0,  88, 0.2f, 2.8f, 0.2f);
    }
    for (float z = -88; z <= 88; z += 5) {
        cubo(-95, 0, z, 0.2f, 2.8f, 0.2f);
        cubo( 95, 0, z, 0.2f, 2.8f, 0.2f);
    }
    glColor3f(0.85f, 0.65f, 0.0f);
    cubo(  0, 1.1f, -88, 190, 0.15f, 0.15f);
    cubo(  0, 1.1f,  88, 190, 0.15f, 0.15f);
    cubo(-95, 1.1f,   0, 0.15f, 0.15f, 176);
    cubo( 95, 1.1f,   0, 0.15f, 0.15f, 176);
}

// ============================================================
// FAROLAS
// ============================================================
void farolas() {
    float poleX[] = {-30,-15, 0, 15, 30, -30,-15, 0, 15, 30,
                      -45,-45, 45, 45,  0,  0, 0, 0,
                      -60,-60, 60, 60};
    float poleZ[] = { -8, -8,-8, -8, -8,   8,  8, 8,  8,  8,
                       20,-20, 20,-20, 40,-40, 60,-60,
                        0, 30,  0, 30};
    int numFarolas = 22;

    for (int i = 0; i < numFarolas; i++) {
        glColor3f(0.55f, 0.55f, 0.58f);
        cilindro(poleX[i], -1.0f, poleZ[i], 0.18f, 8.0f, 0.55f, 0.55f, 0.58f);
        glColor3f(0.50f, 0.50f, 0.55f);
        cubo(poleX[i] + 0.5f, 7.2f, poleZ[i], 1.2f, 0.15f, 0.15f);

        if (modoNoche) {
            float flicker = 0.88f + 0.12f * sinf(tiempoGlobal * 0.25f + i * 0.7f);
            glColor3f(1.0f * flicker, 0.95f * flicker, 0.55f * flicker);
            esfera(poleX[i] + 0.85f, 7.4f, poleZ[i], 0.45f,
                   1.0f * flicker, 0.95f * flicker, 0.55f * flicker);
            glColor4f(1.0f, 0.95f, 0.5f, 0.10f * flicker);
            glEnable(GL_BLEND);
            glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
            glPushMatrix();
            glTranslatef(poleX[i] + 0.85f, 7.4f, poleZ[i]);
            GLUquadric* cone = gluNewQuadric();
            glRotatef(90, 1, 0, 0);
            gluCylinder(cone, 0.0f, 2.0f, 3.5f, 16, 4);
            gluDeleteQuadric(cone);
            glPopMatrix();
            glDisable(GL_BLEND);
        } else {
            glColor3f(0.70f, 0.70f, 0.65f);
            esfera(poleX[i] + 0.85f, 7.4f, poleZ[i], 0.40f, 0.70f, 0.70f, 0.65f);
        }
    }
}

// ============================================================
// ENTRADA PRINCIPAL CON TAQUILLA
// ============================================================
void entrada_principal() {
    glColor3f(0.62f, 0.60f, 0.55f);
    cubo(0, -0.88f, -78, 20, 0.08f, 12);

    glColor3f(0.9f, 0.9f, 0.9f);
    cubo(-7, 2.5f, -75, 1.0f, 7, 1.0f);
    cubo( 7, 2.5f, -75, 1.0f, 7, 1.0f);

    glColor3f(0.8f, 0.1f, 0.1f);
    cubo(0, 6.2f, -75, 16, 0.8f, 3.5f);

    glColor3f(0.9f, 0.9f, 0.9f);
    for (int i = 0; i <= 10; i++) {
        float a = i * 3.14159f / 10.0f;
        cubo(-7 + cosf(a) * 7.0f, 6.0f + sinf(a) * 1.8f, -75, 0.5f, 0.5f, 0.5f);
    }

    glColor3f(1, 0.9f, 0);
    glRasterPos3f(-6.0f, 6.25f, -73.4f);
    const char* texto = "PARQUE ACUATICON";
    for (int i = 0; texto[i]; i++)
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, texto[i]);

    // Taquilla izquierda
    glColor3f(0.90f, 0.82f, 0.65f);
    cubo(-15, 1.0f, -76, 7, 4.0f, 6);
    glColor3f(0.2f, 0.5f, 0.9f);
    cubo(-15, 3.2f, -76, 8.5f, 0.4f, 7.5f);
    glColor3f(0.5f, 0.8f, 1.0f);
    cubo(-15, 1.2f, -79.1f, 4, 1.5f, 0.15f);
    glColor3f(0.1f, 0.1f, 0.8f);
    cubo(-15, 3.6f, -79.2f, 7, 0.8f, 0.3f);
    glColor3f(1, 1, 1);
    glRasterPos3f(-17.5f, 3.5f, -79.0f);
    const char* lt = "TAQUILLA";
    for (int i = 0; lt[i]; i++) glutBitmapCharacter(GLUT_BITMAP_HELVETICA_12, lt[i]);
    glColor3f(1.0f, 0.78f, 0.57f);
    esfera(-15, 2.1f, -77, 0.25f, 1.0f, 0.78f, 0.57f);
    glColor3f(0.1f, 0.3f, 0.9f);
    cubo(-15, 1.4f, -77, 0.4f, 0.7f, 0.25f);

    // Taquilla derecha
    glColor3f(0.90f, 0.82f, 0.65f);
    cubo(15, 1.0f, -76, 7, 4.0f, 6);
    glColor3f(0.2f, 0.5f, 0.9f);
    cubo(15, 3.2f, -76, 8.5f, 0.4f, 7.5f);
    glColor3f(0.5f, 0.8f, 1.0f);
    cubo(15, 1.2f, -79.1f, 4, 1.5f, 0.15f);
    glColor3f(0.1f, 0.1f, 0.8f);
    cubo(15, 3.6f, -79.2f, 7, 0.8f, 0.3f);
    glColor3f(1, 1, 1);
    glRasterPos3f(12.5f, 3.5f, -79.0f);
    const char* lt2 = "TAQUILLA";
    for (int i = 0; lt2[i]; i++) glutBitmapCharacter(GLUT_BITMAP_HELVETICA_12, lt2[i]);
    glColor3f(1.0f, 0.78f, 0.57f);
    esfera(15, 2.1f, -77, 0.25f, 1.0f, 0.78f, 0.57f);
    glColor3f(0.9f, 0.2f, 0.1f);
    cubo(15, 1.4f, -77, 0.4f, 0.7f, 0.25f);

    glColor3f(0.1f, 0.7f, 0.1f);
    cubo(-3, 2.0f, -70, 0.15f, 4.5f, 0.15f);
    cubo( 3, 2.0f, -70, 0.15f, 4.5f, 0.15f);
    glColor3f(0.2f, 0.6f, 0.9f);
    cubo(-3, 4.8f, -70, 6, 0.6f, 0.5f);
    glColor3f(1, 1, 0.8f);
    glRasterPos3f(-5.5f, 4.65f, -69.7f);
    const char* dir = "BIENVENIDOS";
    for (int i = 0; dir[i]; i++) glutBitmapCharacter(GLUT_BITMAP_HELVETICA_12, dir[i]);
}

// ============================================================
// CARRO
// ============================================================
void carro(float x, float z, float r, float g, float b,
           float dx, float dz, float rotY) {
    glPushMatrix();
    glTranslatef(x + dx, 0, z + dz);
    glRotatef(rotY, 0, 1, 0);

    glColor3f(r, g, b);
    cubo(0, 0, 0, 3.5f, 0.8f, 1.8f);
    cubo(-0.2f, 0.8f, 0, 2.0f, 0.6f, 1.5f);
    glColor3f(0.5f, 0.8f, 1.0f);
    cubo(-0.2f, 0.85f, 0, 1.6f, 0.32f, 1.3f);
    glColor3f(1, 1, 0.7f);
    cubo( 1.65f, 0, -0.5f, 0.15f, 0.15f, 0.15f);
    cubo( 1.65f, 0,  0.5f, 0.15f, 0.15f, 0.15f);
    glColor3f(1, 0, 0);
    cubo(-1.65f, 0, -0.5f, 0.12f, 0.12f, 0.12f);
    cubo(-1.65f, 0,  0.5f, 0.12f, 0.12f, 0.12f);
    glColor3f(0.05f, 0.05f, 0.05f);
    float ll[4][2] = {{-1.1f,-0.9f},{1.1f,-0.9f},{-1.1f,0.9f},{1.1f,0.9f}};
    for (int i = 0; i < 4; i++) {
        glPushMatrix();
        glTranslatef(ll[i][0], -0.42f, ll[i][1]);
        if (carrosMoviendose) glRotatef(dx * 50.0f, 0, 0, 1);
        glutSolidTorus(0.09f, 0.27f, 16, 16);
        glPopMatrix();
    }
    glPopMatrix();
}

// ============================================================
// ESTACIONAMIENTO — zona DERECHA-INFERIOR (x=55..95, z=30..75)
// Movido para separarlo de cancha de futbol
// ============================================================
void estacionamiento() {
    float bx = 72.0f, bz = 55.0f;   // <-- antes bz=-55, ahora bz=+55 (esquina derecha-norte)
    glColor3f(0.13f, 0.13f, 0.14f);
    cubo(bx, -0.90f, bz, 42, 0.06f, 48);

    glColor3f(0.85f, 0.85f, 0.0f);
    for (float z = bz - 22; z <= bz + 24; z += 8) {
        cubo(bx, -0.82f, z, 40, 0.02f, 0.14f);
    }
    for (float x = bx - 20; x <= bx + 22; x += 7) {
        cubo(x, -0.82f, bz, 0.14f, 0.02f, 46);
    }

    glColor3f(0.1f, 0.2f, 0.8f);
    cubo(bx, 5.5f, bz - 25, 22, 1.4f, 0.5f);
    cubo(bx - 11, 3.5f, bz - 25, 0.35f, 7.0f, 0.35f);
    cubo(bx + 11, 3.5f, bz - 25, 0.35f, 7.0f, 0.35f);
    glColor3f(1, 1, 1);
    glRasterPos3f(bx - 8.5f, 5.35f, bz - 24.6f);
    const char* lbl = "ESTACIONAMIENTO";
    for (int i = 0; lbl[i]; i++) glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, lbl[i]);

    float colores[10][3] = {
        {0.9f,0.1f,0.1f},{0.1f,0.2f,0.9f},{0.1f,0.7f,0.2f},{0.9f,0.8f,0.0f},
        {0.9f,0.9f,0.9f},{0.5f,0.0f,0.5f},{1.0f,0.5f,0.0f},{0.1f,0.6f,0.8f},
        {0.6f,0.1f,0.4f},{0.2f,0.7f,0.7f}
    };
    float zCar[] = {bz-22, bz-14, bz-6, bz+2, bz+10, bz+18, bz-22, bz-14, bz-6, bz+2};
    float xCar[] = {bx-15, bx-15, bx-15, bx-15, bx-15, bx-15, bx+8, bx+8, bx+8, bx+8};
    for (int i = 0; i < 10; i++) {
        carro(xCar[i], zCar[i], colores[i][0], colores[i][1], colores[i][2], 0, 0, 90);
    }
    carro(bx - 1, bz - 22, 0.8f,0.0f,0.1f, desplaceCarros * 0.5f, 0, 90);
    carro(bx - 1, bz + 10, 0.2f,0.2f,0.8f, -desplaceCarros * 0.3f, 0, 90);
}

// ============================================================
// PISCINA INFANTIL — borde oeste, franja norte (junto a la cerca)
// ============================================================
void piscina_ninos() {
    float px = -78.0f, pz = -42.0f;
    glColor3f(0.95f, 0.85f, 0.75f);
    cubo(px, -0.7f, pz, 14, 0.3f, 11);

    glColor3f(0.3f, 0.75f, 1.0f);
    glBegin(GL_QUADS);
    glVertex3f(px-6, -0.40f, pz-4.5f);
    glVertex3f(px+6, -0.40f, pz-4.5f);
    glVertex3f(px+6, -0.40f, pz+4.5f);
    glVertex3f(px-6, -0.40f, pz+4.5f);
    glEnd();

    glColor3f(0.6f, 0.92f, 1.0f);
    glLineWidth(1.5f);
    for (int i = 0; i < 7; i++) {
        glBegin(GL_LINE_STRIP);
        for (float x = px - 6; x <= px + 6; x += 0.3f) {
            float y = -0.22f + sinf(x * 1.5f + movimientoAgua * 0.5f + i) * 0.04f;
            glVertex3f(x, y, pz - 4.0f + i * 1.2f);
        }
        glEnd();
    }

    glColor3f(1, 0.6f, 0.1f);
    glRasterPos3f(px - 6.0f, 0.6f, pz - 5.8f);
    const char* l = "PISCINA INFANTIL";
    for (int i = 0; l[i]; i++) glutBitmapCharacter(GLUT_BITMAP_HELVETICA_12, l[i]);

    glColor3f(1.0f, 0.6f, 0.0f);
    cubo(px + 6, 1.0f, pz, 0.4f, 3.5f, 0.4f);
    glColor3f(1.0f, 0.3f, 0.3f);
    glLineWidth(9);
    glBegin(GL_LINE_STRIP);
    for (float t = 0; t <= 4.0f; t += 0.2f)
        glVertex3f(px + 6.0f - t * 1.6f, 2.5f - t * 0.6f, pz);
    glEnd();
}

// ============================================================
// PISCINAS ADULTOS — reubicadas en el borde oeste (mas espacio),
// apiladas una al norte y otra al sur, cada una con su propio
// tobogan justo al lado (ver torre_tobogan / tobogan_adultos2)
// ============================================================
void piscinas_adultos() {
    // == PISCINA ADULTOS 1 — borde oeste, franja central ==
    float p1x = -78.0f, p1z = 0.0f;
    glColor3f(0.85f, 0.85f, 0.78f);
    cubo(p1x, -0.6f, p1z, 24, 0.4f, 18);

    glColor3f(0.0f, 0.42f, 0.9f);
    glBegin(GL_QUADS);
    glVertex3f(p1x-11, -0.35f, p1z-8);
    glVertex3f(p1x+11, -0.35f, p1z-8);
    glVertex3f(p1x+11, -0.35f, p1z+8);
    glVertex3f(p1x-11, -0.35f, p1z+8);
    glEnd();

    glColor3f(0.7f, 0.9f, 1.0f);
    glLineWidth(2.5f);
    for (int i = 0; i < 10; i++) {
        glBegin(GL_LINE_STRIP);
        for (float x = p1x-11; x <= p1x+11; x += 0.2f) {
            float y = -0.20f + sinf(x * 2 + movimientoAgua + i) * 0.05f;
            glVertex3f(x, y, p1z - 7.5f + i * 1.5f);
        }
        glEnd();
    }
    glColor3f(1, 1, 1);
    glRasterPos3f(p1x - 11.0f, 0.4f, p1z - 9.5f);
    const char* la = "PISCINA ADULTOS 1";
    for (int i = 0; la[i]; i++) glutBitmapCharacter(GLUT_BITMAP_HELVETICA_12, la[i]);

    // == PISCINA ADULTOS 2 — borde oeste, franja sur ==
    float p2x = -78.0f, p2z = 55.0f;
    glColor3f(0.85f, 0.85f, 0.78f);
    cubo(p2x, -0.6f, p2z, 24, 0.4f, 18);

    glColor3f(0.0f, 0.38f, 0.85f);
    glBegin(GL_QUADS);
    glVertex3f(p2x-11, -0.35f, p2z-8);
    glVertex3f(p2x+11, -0.35f, p2z-8);
    glVertex3f(p2x+11, -0.35f, p2z+8);
    glVertex3f(p2x-11, -0.35f, p2z+8);
    glEnd();

    glColor3f(0.7f, 0.9f, 1.0f);
    for (int i = 0; i < 10; i++) {
        glBegin(GL_LINE_STRIP);
        for (float x = p2x-11; x <= p2x+11; x += 0.2f) {
            float y = -0.20f + sinf(x * 1.8f + movimientoAgua + i * 1.2f) * 0.05f;
            glVertex3f(x, y, p2z - 7.5f + i * 1.5f);
        }
        glEnd();
    }
    glColor3f(1, 1, 1);
    glRasterPos3f(p2x - 11.0f, 0.4f, p2z - 9.5f);
    const char* lb = "PISCINA ADULTOS 2";
    for (int i = 0; lb[i]; i++) glutBitmapCharacter(GLUT_BITMAP_HELVETICA_12, lb[i]);
}

// ============================================================
// TORRE Y TOBOGAN — tobogan propio de PISCINA ADULTOS 1
// ============================================================
void torre_tobogan() {
    float tx = -62.0f, tz = 0.0f;   // justo al este de piscina adultos 1
    glColor3f(0.5f, 0.4f, 0.3f);
    cubo(tx-2, 3, tz-2, 0.6f, 9, 0.6f); cubo(tx+2, 3, tz-2, 0.6f, 9, 0.6f);
    cubo(tx-2, 3, tz+2, 0.6f, 9, 0.6f); cubo(tx+2, 3, tz+2, 0.6f, 9, 0.6f);
    glColor3f(0.7f, 0.7f, 0.7f);
    cubo(tx, 7.5f, tz, 5.5f, 0.4f, 5.5f);
    esfera(tx, 9.0f, tz, 0.30f, 1.0f, 0.8f, 0.6f);
    glColor3f(0.1f, 0.3f, 0.9f);
    cubo(tx, 8.2f, tz, 0.5f, 1.1f, 0.3f);
    glColor3f(0.4f, 0.4f, 0.4f);
    float vueltas = 4.5f, radioE = 2.8f, altFin = 7.5f;
    for (float t = 0; t <= vueltas * 6.28318f; t += 0.22f) {
        float ex = tx + cosf(t) * radioE;
        float ez = tz + sinf(t) * radioE;
        float ey = -0.8f + (t / (vueltas * 6.28318f)) * altFin;
        glPushMatrix();
        glTranslatef(ex, ey, ez);
        glRotatef(-(t * 57.2958f), 0, 1, 0);
        cubo(0, 0, 0, 1.6f, 0.2f, 0.8f);
        glPopMatrix();
    }
}

void tobogan_curvo() {
    float cx = -69.0f, cz = 0.0f, radio = 3.8f;   // se sumerge dentro de piscina adultos 1
    glColor3f(0.9f, 0.0f, 0.0f);
    glLineWidth(16);
    glBegin(GL_LINE_STRIP);
    for (float t = 0; t <= 12.0f; t += 0.2f) {
        glVertex3f(cx + cosf(t) * radio, 7.5f - t * 0.5f, cz + sinf(t) * radio);
    }
    glEnd();
    glColor3f(0.25f, 0.25f, 0.25f);
    for (float t = 0; t <= 12.0f; t += 2.0f) {
        float sx = cx + cosf(t) * radio, sz = cz + sinf(t) * radio, sy = 7.5f - t * 0.5f;
        cubo(sx, sy * 0.5f, sz, 0.3f, sy, 0.3f);
    }
}

// ============================================================
// TOBOGAN PROPIO DE PISCINA ADULTOS 2
// ============================================================
void tobogan_adultos2() {
    float tx = -62.0f, tz = 55.0f;   // justo al este de piscina adultos 2
    glColor3f(0.5f, 0.4f, 0.3f);
    cubo(tx, 4.0f, tz - 3, 0.5f, 9, 0.5f);
    cubo(tx, 4.0f, tz + 3, 0.5f, 9, 0.5f);
    cubo(tx, 7.5f, tz, 1.5f, 0.4f, 8);
    glColor3f(0.1f, 0.6f, 1.0f);
    glLineWidth(14);
    glBegin(GL_LINE_STRIP);
    for (float t = 0; t <= 1.0f; t += 0.05f) {
        glVertex3f(tx - t * 14.0f, 7.5f - t * 8.0f, tz - 3 + t * 5.0f);
    }
    glEnd();
}

void persona_tobogan() {
    float cx = -69.0f, cz = 0.0f, radio = 3.8f;   // sigue a tobogan_curvo
    float t  = movimientoPersona;
    float x  = cx + cosf(t) * radio;
    float z  = cz + sinf(t) * radio;
    float y  = 7.5f - t * 0.5f;
    if (y < -0.25f) y = -0.25f;
    glPushMatrix();
    glTranslatef(x, y + 0.3f, z);
    glRotatef(-t * 57.0f, 0, 1, 0);
    esfera(0, 0.5f, 0, 0.22f, 1.0f, 0.8f, 0.6f);
    glColor3f(0.0f, 0.2f, 1.0f);
    cubo(0, 0, 0, 0.4f, 0.7f, 0.25f);
    glColor3f(0.1f, 0.1f, 0.1f);
    cubo(-0.08f, -0.5f, 0, 0.1f, 0.4f, 0.1f);
    cubo( 0.08f, -0.5f, 0, 0.1f, 0.4f, 0.1f);
    glPopMatrix();
}

// ============================================================
// FUENTE CENTRAL
// ============================================================
void fuente_central() {
    glColor3f(0.75f, 0.75f, 0.7f);
    for (int i = 0; i < 36; i++) {
        float a1 = i * 3.14159f / 18.0f, a2 = (i+1) * 3.14159f / 18.0f;
        glBegin(GL_QUADS);
        glVertex3f(cosf(a1)*4.2f,-0.5f,sinf(a1)*4.2f);
        glVertex3f(cosf(a2)*4.2f,-0.5f,sinf(a2)*4.2f);
        glVertex3f(cosf(a2)*4.2f, 0.3f,sinf(a2)*4.2f);
        glVertex3f(cosf(a1)*4.2f, 0.3f,sinf(a1)*4.2f);
        glEnd();
    }
    glColor3f(0.2f, 0.6f, 1.0f);
    glBegin(GL_POLYGON);
    for (int i = 0; i < 36; i++) {
        float a = i * 3.14159f / 18.0f;
        glVertex3f(cosf(a)*4.0f, 0.32f, sinf(a)*4.0f);
    }
    glEnd();
    cilindro(0, -0.5f, 0, 0.30f, 4.0f, 0.6f, 0.6f, 0.55f);
    glColor3f(0.82f, 0.82f, 0.78f);
    for (int i = 0; i < 24; i++) {
        float a = i * 3.14159f / 12.0f;
        cubo(cosf(a)*0.65f, 3.2f, sinf(a)*0.65f, 0.16f, 0.16f, 0.16f);
    }
    glColor3f(0.5f, 0.85f, 1.0f);
    glLineWidth(3.0f);
    for (int j = 0; j < 10; j++) {
        float a = j * 3.14159f / 5.0f + anguloFuente * 3.14159f / 180.0f;
        glBegin(GL_LINE_STRIP);
        for (float t = 0; t <= 1.0f; t += 0.08f) {
            float fx = cosf(a) * t * 3.5f;
            float fz = sinf(a) * t * 3.5f;
            float fy = 3.5f + t * 1.8f - t * t * 4.0f;
            glVertex3f(fx, fy, fz);
        }
        glEnd();
    }
}

// ============================================================
// RESTAURANTE (zona derecha)
// ============================================================
void restaurante() {
    float rx = 65.0f, rz = 20.0f;
    glColor3f(0.92f, 0.85f, 0.70f);
    cubo(rx, 2.0f, rz, 22, 6, 16);
    glColor3f(0.7f, 0.2f, 0.1f);
    for (int i = 0; i < 8; i++) {
        float tx2 = rx - 11 + i * 2.75f;
        glPushMatrix();
        glTranslatef(tx2, 5.2f, rz);
        glBegin(GL_TRIANGLES);
        glVertex3f(-1.375f, 0,  8); glVertex3f(1.375f, 0,  8); glVertex3f(0, 1.8f, 0);
        glVertex3f(-1.375f, 0, -8); glVertex3f(1.375f, 0, -8); glVertex3f(0, 1.8f, 0);
        glEnd();
        glPopMatrix();
    }
    glColor3f(0.5f, 0.8f, 1.0f);
    for (int i = 0; i < 3; i++) {
        cubo(rx - 5 + i * 5.5f, 2.2f, rz - 8.1f, 2.5f, 1.8f, 0.12f);
        cubo(rx - 5 + i * 5.5f, 2.2f, rz + 8.1f, 2.5f, 1.8f, 0.12f);
    }
    glColor3f(0.5f, 0.3f, 0.1f);
    cubo(rx, 1.0f, rz - 8.2f, 2.2f, 3.0f, 0.15f);
    glColor3f(0.8f, 0.15f, 0.05f);
    cubo(rx, 5.8f, rz - 8.3f, 18, 1.4f, 0.5f);
    glColor3f(1, 1, 0.8f);
    glRasterPos3f(rx - 8.0f, 5.65f, rz - 8.0f);
    const char* sr = "RESTAURANTE EL FLAMINGO";
    for (int i = 0; sr[i]; i++) glutBitmapCharacter(GLUT_BITMAP_HELVETICA_12, sr[i]);

    glColor3f(0.95f, 0.88f, 0.72f);
    cubo(rx, -0.5f, rz + 26, 24, 0.08f, 20);
    float mesaX[] = {rx-9, rx-3, rx+3, rx+9};
    float mesaZ[] = {rz+20, rz+28, rz+36};
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 3; j++) {
            glColor3f(0.7f, 0.45f, 0.15f);
            cubo(mesaX[i], 0.5f, mesaZ[j], 2.8f, 0.15f, 2.8f);
            cilindro(mesaX[i], -0.9f, mesaZ[j], 0.12f, 1.4f, 0.55f, 0.35f, 0.12f);
            glColor3f(1.0f, 0.35f * (i%3+1), 0.1f);
            cubo(mesaX[i], 2.1f, mesaZ[j], 3.8f, 0.14f, 3.8f);
            cilindro(mesaX[i], 0.5f, mesaZ[j], 0.06f, 1.6f, 0.4f, 0.4f, 0.4f);
            float sa[4][2] = {{1.6f,0},{-1.6f,0},{0,1.6f},{0,-1.6f}};
            for (int k = 0; k < 4; k++) {
                glColor3f(0.8f, 0.5f, 0.2f);
                cubo(mesaX[i]+sa[k][0], 0.1f, mesaZ[j]+sa[k][1], 1.0f, 0.12f, 1.0f);
            }
        }
    }
}

// ============================================================
// CANCHA DE FUTBOL — reubicada al OTRO EXTREMO del mapa
// (esquina noreste, en espejo con el escenario que queda
// en la esquina noroeste, y lejos de las piscinas)
// ============================================================
void cancha_futbol() {
    float fx = 55.0f, fz = -65.0f;   // <-- nueva posicion: derecha-superior
    glColor3f(0.08f, 0.40f, 0.08f);
    cubo(fx, -0.93f, fz, 30, 0.04f, 18);
    for (int i = 0; i < 10; i++) {
        glColor3f((i%2==0) ? 0.10f : 0.06f, (i%2==0) ? 0.50f : 0.42f, (i%2==0) ? 0.10f : 0.06f);
        cubo(fx - 14 + i * 3, -0.91f, fz, 3, 0.02f, 18);
    }
    glColor3f(1, 1, 1);
    glLineWidth(3);
    glBegin(GL_LINE_LOOP);
    glVertex3f(fx-14,-0.84f,fz-8); glVertex3f(fx+14,-0.84f,fz-8);
    glVertex3f(fx+14,-0.84f,fz+8); glVertex3f(fx-14,-0.84f,fz+8);
    glEnd();
    glBegin(GL_LINES);
    glVertex3f(fx,-0.84f,fz-8); glVertex3f(fx,-0.84f,fz+8);
    glEnd();
    glPushMatrix();
    glTranslatef(fx,-0.84f,fz);
    glutWireTorus(0.03f, 2.0f, 20, 40);
    glPopMatrix();
    glBegin(GL_LINE_LOOP);
    glVertex3f(fx-14,-0.83f,fz-3.5f); glVertex3f(fx-9,-0.83f,fz-3.5f);
    glVertex3f(fx-9,-0.83f,fz+3.5f); glVertex3f(fx-14,-0.83f,fz+3.5f);
    glEnd();
    glBegin(GL_LINE_LOOP);
    glVertex3f(fx+14,-0.83f,fz-3.5f); glVertex3f(fx+9,-0.83f,fz-3.5f);
    glVertex3f(fx+9,-0.83f,fz+3.5f); glVertex3f(fx+14,-0.83f,fz+3.5f);
    glEnd();
    glColor3f(1, 1, 1);
    cubo(fx-14, 0.3f, fz, 0.18f, 2.5f, 5);
    cubo(fx+14, 0.3f, fz, 0.18f, 2.5f, 5);
    glColor3f(1, 1, 1);
    glPushMatrix();
    glTranslatef(fx, -0.5f, fz);
    glutSolidSphere(0.40f, 20, 20);
    glPopMatrix();
    glColor3f(1, 1, 1);
    glRasterPos3f(fx - 5.0f, 1.5f, fz - 9.5f);
    const char* lf = "CANCHA DE FUTBOL";
    for (int i = 0; lf[i]; i++) glutBitmapCharacter(GLUT_BITMAP_HELVETICA_12, lf[i]);
}

// ============================================================
// CANCHA DE BALONCESTO (zona derecha media)
// ============================================================
void cancha_baloncesto() {
    float bx = 65.0f, bz = -20.0f;
    glColor3f(0.75f, 0.38f, 0.08f);
    cubo(bx, -0.93f, bz, 22, 0.04f, 14);
    glColor3f(1, 1, 1);
    glLineWidth(2.5f);
    glBegin(GL_LINE_LOOP);
    glVertex3f(bx-10,-0.84f,bz-6); glVertex3f(bx+10,-0.84f,bz-6);
    glVertex3f(bx+10,-0.84f,bz+6); glVertex3f(bx-10,-0.84f,bz+6);
    glEnd();
    glBegin(GL_LINES);
    glVertex3f(bx,-0.84f,bz-6); glVertex3f(bx,-0.84f,bz+6);
    glEnd();
    glPushMatrix();
    glTranslatef(bx,-0.84f,bz);
    glutWireTorus(0.02f, 1.5f, 20, 30);
    glPopMatrix();
    glBegin(GL_LINE_STRIP);
    for (int i = 0; i <= 18; i++) {
        float a = -90.0f + i * 10.0f;
        float ar = a * 3.14159f / 180.0f;
        glVertex3f(bx - 10 + cosf(ar) * 3.5f, -0.83f, bz + sinf(ar) * 3.5f);
    }
    glEnd();
    glBegin(GL_LINE_STRIP);
    for (int i = 0; i <= 18; i++) {
        float a = 90.0f + i * 10.0f;
        float ar = a * 3.14159f / 180.0f;
        glVertex3f(bx + 10 + cosf(ar) * 3.5f, -0.83f, bz + sinf(ar) * 3.5f);
    }
    glEnd();
    glColor3f(0.6f, 0.6f, 0.6f);
    cubo(bx - 10, 3.0f, bz, 0.2f, 5.0f, 0.2f);
    glColor3f(1, 1, 1);
    cubo(bx - 9, 4.5f, bz, 1.2f, 1.8f, 0.15f);
    glColor3f(1, 0.4f, 0.0f);
    glPushMatrix();
    glTranslatef(bx - 8.1f, 3.8f, bz);
    glRotatef(90, 1, 0, 0);
    glutWireTorus(0.06f, 0.55f, 14, 24);
    glPopMatrix();
    glColor3f(0.9f, 0.9f, 0.9f);
    for (int i = 0; i < 8; i++) {
        float a = i * 45.0f * 3.14159f / 180.0f;
        glBegin(GL_LINES);
        glVertex3f(bx - 8.1f + cosf(a) * 0.55f, 3.75f, bz + sinf(a) * 0.55f);
        glVertex3f(bx - 8.1f + cosf(a) * 0.30f, 2.8f, bz + sinf(a) * 0.30f);
        glEnd();
    }
    glColor3f(0.6f, 0.6f, 0.6f);
    cubo(bx + 10, 3.0f, bz, 0.2f, 5.0f, 0.2f);
    glColor3f(1, 1, 1);
    cubo(bx + 9, 4.5f, bz, 1.2f, 1.8f, 0.15f);
    glColor3f(1, 0.4f, 0.0f);
    glPushMatrix();
    glTranslatef(bx + 8.1f, 3.8f, bz);
    glRotatef(90, 1, 0, 0);
    glutWireTorus(0.06f, 0.55f, 14, 24);
    glPopMatrix();
    for (int i = 0; i < 8; i++) {
        float a = i * 45.0f * 3.14159f / 180.0f;
        glBegin(GL_LINES);
        glVertex3f(bx + 8.1f + cosf(a) * 0.55f, 3.75f, bz + sinf(a) * 0.55f);
        glVertex3f(bx + 8.1f + cosf(a) * 0.30f, 2.8f, bz + sinf(a) * 0.30f);
        glEnd();
    }
    esfera(bx, -0.5f, bz, 0.38f, 0.9f, 0.4f, 0.0f);
    glColor3f(1, 0.6f, 0.0f);
    glRasterPos3f(bx - 5.5f, 1.5f, bz - 7.5f);
    const char* lb = "CANCHA BALONCESTO";
    for (int i = 0; lb[i]; i++) glutBitmapCharacter(GLUT_BITMAP_HELVETICA_12, lb[i]);
}

// ============================================================
// MINIGRANJA (zona izquierda media, reubicada para dejar el
// borde oeste libre para las piscinas)
// ============================================================
void minigranja() {
    float gx = -45.0f, gz = 35.0f;
    glColor3f(0.6f, 0.4f, 0.15f);
    for (float f = -10; f <= 10; f += 4) {
        cubo(gx + f, 0.5f, gz - 10, 0.25f, 1.8f, 0.25f);
        cubo(gx + f, 0.5f, gz + 10, 0.25f, 1.8f, 0.25f);
    }
    for (float f = -10; f <= 10; f += 4) {
        cubo(gx - 10, 0.5f, gz + f, 0.25f, 1.8f, 0.25f);
        cubo(gx + 10, 0.5f, gz + f, 0.25f, 1.8f, 0.25f);
    }
    glColor3f(0.65f, 0.42f, 0.10f);
    cubo(gx, 1.1f, gz - 10, 20, 0.18f, 0.18f);
    cubo(gx, 1.1f, gz + 10, 20, 0.18f, 0.18f);
    cubo(gx - 10, 1.1f, gz, 0.18f, 0.18f, 20);
    cubo(gx + 10, 1.1f, gz, 0.18f, 0.18f, 20);

    glColor3f(0.15f, 0.50f, 0.10f);
    cubo(gx, -0.92f, gz, 18, 0.02f, 18);

    glColor3f(0.65f, 0.35f, 0.10f);
    cubo(gx - 5, 1.5f, gz - 5, 8, 3.5f, 6);
    glColor3f(0.55f, 0.20f, 0.05f);
    glPushMatrix();
    glTranslatef(gx - 5, 3.4f, gz - 5);
    glBegin(GL_TRIANGLES);
    glVertex3f(-4,0,-3); glVertex3f(4,0,-3); glVertex3f(0,1.5f,0);
    glVertex3f(-4,0, 3); glVertex3f(4,0, 3); glVertex3f(0,1.5f,0);
    glEnd();
    glPopMatrix();

    glColor3f(0.4f, 0.7f, 0.1f);
    glRasterPos3f(gx - 7, 3.0f, gz - 11.5f);
    const char* lg = "MINI GRANJA";
    for (int i = 0; lg[i]; i++) glutBitmapCharacter(GLUT_BITMAP_HELVETICA_12, lg[i]);

    glColor3f(0.95f, 0.95f, 0.95f);
    cubo(gx + 4, -0.3f, gz - 2, 2.8f, 1.3f, 1.3f);
    esfera(gx + 5.8f, 0.5f, gz - 2, 0.55f, 0.95f, 0.95f, 0.95f);
    glColor3f(0.1f, 0.1f, 0.1f);
    cubo(gx + 3.2f, -0.3f, gz - 2.6f, 0.28f, 1.0f, 0.28f);
    cubo(gx + 4.4f, -0.3f, gz - 2.6f, 0.28f, 1.0f, 0.28f);
    cubo(gx + 3.2f, -0.3f, gz - 1.4f, 0.28f, 1.0f, 0.28f);
    cubo(gx + 4.4f, -0.3f, gz - 1.4f, 0.28f, 1.0f, 0.28f);
    glColor3f(0.1f, 0.1f, 0.1f);
    cubo(gx + 4, 0.5f, gz - 1.6f, 0.7f, 0.7f, 0.12f);

    glColor3f(1.0f, 0.65f, 0.65f);
    cubo(gx + 2, -0.4f, gz + 4, 2.0f, 1.1f, 1.1f);
    esfera(gx + 3.5f, 0.2f, gz + 4, 0.50f, 1.0f, 0.65f, 0.65f);
    esfera(gx + 3.9f, 0.22f, gz + 4, 0.22f, 1.0f, 0.70f, 0.70f);
    cubo(gx + 1.5f, -0.4f, gz + 4.5f, 0.25f, 0.75f, 0.25f);
    cubo(gx + 2.4f, -0.4f, gz + 4.5f, 0.25f, 0.75f, 0.25f);
    cubo(gx + 1.5f, -0.4f, gz + 3.5f, 0.25f, 0.75f, 0.25f);
    cubo(gx + 2.4f, -0.4f, gz + 3.5f, 0.25f, 0.75f, 0.25f);

    glColor3f(0.95f, 0.90f, 0.80f);
    esfera(gx - 2, -0.2f, gz + 5, 0.55f, 0.95f, 0.90f, 0.80f);
    esfera(gx - 1.6f, 0.30f, gz + 5, 0.35f, 0.95f, 0.90f, 0.80f);
    glColor3f(1, 0.3f, 0.1f);
    cubo(gx - 1.5f, 0.50f, gz + 5, 0.28f, 0.20f, 0.20f);
}

// ============================================================
// JUEGOS INFANTILES — zona izquierda-inferior
// ============================================================
void juegos_ninos() {
    float jx = -50.0f, jz = -10.0f;

    // Subibaja
    glPushMatrix();
    glTranslatef(jx, -0.6f, jz);
    glColor3f(0.7f, 0.3f, 0.1f);
    cubo(0, -0.2f, 0, 0.5f, 0.7f, 0.9f);
    glRotatef(anguloSubibaja, 0, 0, 1);
    glColor3f(0.85f, 0.85f, 0.1f);
    cubo(0, 0.1f, 0, 4.0f, 0.18f, 0.55f);
    glColor3f(0.8f, 0.1f, 0.1f);
    cubo(-1.8f, 0.3f, 0, 0.45f, 0.35f, 0.45f);
    cubo( 1.8f, 0.3f, 0, 0.45f, 0.35f, 0.45f);
    glPopMatrix();

    // Columpio
    glPushMatrix();
    glTranslatef(jx + 10, -0.8f, jz);
    glColor3f(0.1f, 0.5f, 0.8f);
    cubo(-2.0f, 2.5f, 0, 0.22f, 6.0f, 0.22f);
    cubo( 2.0f, 2.5f, 0, 0.22f, 6.0f, 0.22f);
    cubo(0, 5.5f, 0, 4.5f, 0.22f, 0.22f);
    glPushMatrix();
    glTranslatef(0, 5.3f, 0);
    glRotatef(oscilacionColumpio, 1, 0, 0);
    glColor3f(0.15f, 0.15f, 0.15f);
    cubo(-0.7f, -1.8f, 0, 0.06f, 3.5f, 0.06f);
    cubo( 0.7f, -1.8f, 0, 0.06f, 3.5f, 0.06f);
    glColor3f(0.85f, 0.15f, 0.15f);
    cubo(0, -3.5f, 0, 1.7f, 0.12f, 0.55f);
    glPopMatrix();
    glPopMatrix();

    // Rueda de la fortuna
    glPushMatrix();
    glTranslatef(jx + 20, 2.0f, jz - 5);
    glColor3f(0.3f, 0.3f, 0.3f);
    cubo(0, -2.2f, 0, 0.9f, 0.4f, 0.9f);
    cubo(-1.5f, -2.2f, 0, 0.35f, 5.0f, 0.35f);
    cubo( 1.5f, -2.2f, 0, 0.35f, 5.0f, 0.35f);
    cubo(0, 2.6f, 0, 3.8f, 0.28f, 0.35f);
    float timeR = tiempoGlobal * 0.05f;
    glPushMatrix();
    glRotatef(timeR * 57.3f, 0, 0, 1);
    glColor3f(0.8f, 0.2f, 0.7f);
    glutWireTorus(0.14f, 2.2f, 18, 40);
    float colC[6][3] = {{1,0.3f,0.3f},{0.3f,0.3f,1},{0.3f,1,0.3f},{1,1,0.3f},{1,0.3f,1},{0.3f,1,1}};
    for (int i = 0; i < 6; i++) {
        float ang = i * 60.0f * 3.14159f / 180.0f;
        glPushMatrix();
        glTranslatef(cosf(ang)*2.2f, sinf(ang)*2.2f, 0);
        glColor3f(colC[i][0], colC[i][1], colC[i][2]);
        cubo(0, 0, 0, 0.6f, 0.6f, 0.5f);
        glPopMatrix();
    }
    glPopMatrix();
    glPopMatrix();

    // Tobogán infantil
    glPushMatrix();
    glTranslatef(jx + 5, 0.0f, jz - 10);
    glColor3f(0.2f, 0.6f, 0.2f);
    cubo(0, 1.8f, 0, 0.45f, 4.5f, 0.45f);
    glColor3f(1.0f, 0.5f, 0.0f);
    glLineWidth(11);
    glBegin(GL_LINE_STRIP);
    for (float t = 0; t <= 4.5f; t += 0.2f)
        glVertex3f(-t * 1.1f, 3.5f - t * 0.78f, 0);
    glEnd();
    glPopMatrix();

    // Carrusel
    glPushMatrix();
    glTranslatef(jx - 5, 0.0f, jz - 10);
    glColor3f(0.3f, 0.3f, 0.3f);
    cilindro(0, -1.0f, 0, 0.25f, 2.0f, 0.4f, 0.4f, 0.4f);
    float timeC = tiempoGlobal * 0.04f;
    glPushMatrix();
    glRotatef(timeC * 57.3f, 0, 1, 0);
    glColor3f(0.9f, 0.3f, 0.3f);
    cubo(0, 1.0f, 0, 6.0f, 0.14f, 6.0f);
    float colCar[4][3] = {{1,0.3f,0.3f},{0.3f,0.3f,1},{0.3f,1,0.3f},{1,1,0.3f}};
    for (int i = 0; i < 4; i++) {
        float ca = i * 90.0f * 3.14159f / 180.0f;
        esfera(cosf(ca)*2.5f, 1.6f, sinf(ca)*2.5f, 0.32f, colCar[i][0], colCar[i][1], colCar[i][2]);
    }
    glPopMatrix();
    glPopMatrix();

    glColor3f(1.0f, 0.9f, 0.0f);
    glRasterPos3f(jx - 8.0f, 4.0f, jz - 14.0f);
    const char* tj = "ZONA INFANTIL";
    for (int i = 0; tj[i]; i++) glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, tj[i]);
}

// ============================================================
// ESCENARIO — esquina noroeste
// ============================================================
void escenario_concierto() {
    float ex = -65.0f, ez = -65.0f;
    glColor3f(0.35f, 0.30f, 0.28f);
    cubo(ex, 0.6f, ez, 26, 1.8f, 16);
    glColor3f(0.1f, 0.05f, 0.25f);
    cubo(ex, 5.0f, ez + 8, 26, 8, 0.5f);
    glColor3f(0.2f, 0.2f, 0.2f);
    cubo(ex - 12, 4.0f, ez + 8, 1.4f, 8, 1.4f);
    cubo(ex + 12, 4.0f, ez + 8, 1.4f, 8, 1.4f);
    glColor3f(0.15f, 0.15f, 0.15f);
    for (int i = 0; i < 3; i++) {
        cubo(ex - 12, 6.0f - i * 1.5f, ez + 7.2f, 1.2f, 1.2f, 0.5f);
        cubo(ex + 12, 6.0f - i * 1.5f, ez + 7.2f, 1.2f, 1.2f, 0.5f);
    }
    float brightness = 0.5f + 0.5f * sinf(tiempoGlobal * 0.12f);
    glColor3f(brightness, brightness * 0.5f, 0.0f);
    cubo(ex - 9, 8.5f, ez + 7.5f, 0.6f, 0.6f, 0.6f);
    cubo(ex - 3, 8.8f, ez + 7.5f, 0.6f, 0.6f, 0.6f);
    cubo(ex + 3, 8.8f, ez + 7.5f, 0.6f, 0.6f, 0.6f);
    cubo(ex + 9, 8.5f, ez + 7.5f, 0.6f, 0.6f, 0.6f);

    esfera(ex, 2.55f, ez - 2, 0.28f, 1.0f, 0.78f, 0.57f);
    glColor3f(0.1f, 0.1f, 0.1f);
    cubo(ex, 1.7f, ez - 2, 0.55f, 1.1f, 0.3f);
    glColor3f(0.4f, 0.4f, 0.4f);
    cilindro(ex, 1.5f, ez - 2.6f, 0.05f, 2.0f, 0.4f, 0.4f, 0.4f);
    esfera(ex, 3.5f, ez - 2.6f, 0.14f, 0.3f, 0.3f, 0.3f);

    glColor3f(0.9f, 0.7f, 0.0f);
    cubo(ex, 9.8f, ez + 8, 20, 1.4f, 0.5f);
    glColor3f(0.05f, 0.0f, 0.2f);
    glRasterPos3f(ex - 7.0f, 9.65f, ez + 8.4f);
    const char* lc = "ESCENARIO PRINCIPAL";
    for (int i = 0; lc[i]; i++) glutBitmapCharacter(GLUT_BITMAP_HELVETICA_12, lc[i]);

    // Publico
    float px[] = {ex-10,ex-7,ex-4,ex-1,ex+2,ex+5,ex+8, ex-8,ex-5,ex-2,ex+1,ex+4,ex+7};
    float pz[] = {ez-9,ez-9,ez-9,ez-9,ez-9,ez-9,ez-9, ez-14,ez-14,ez-14,ez-14,ez-14,ez-14};
    float pc[13][3] = {
        {1,0,0},{0,0,1},{0,1,0},{1,1,0},{1,0,1},{0,1,1},{1,0.5f,0},
        {0.5f,0,1},{0,0.5f,1},{1,0.3f,0.3f},{0.3f,1,0.3f},{0.3f,0.3f,1},{1,1,0.5f}
    };
    for (int i = 0; i < 13; i++) {
        esfera(px[i], 1.22f, pz[i], 0.22f, 1.0f, 0.78f, 0.57f);
        glColor3f(pc[i][0], pc[i][1], pc[i][2]);
        cubo(px[i], 0.55f, pz[i], 0.44f, 0.85f, 0.24f);
    }
}

// ============================================================
// PERSONA DIBUJADA
// ============================================================
void dibujarPersona(float x, float y, float z, float cr, float cg, float cb, float rotY = 0.0f) {
    glPushMatrix();
    glTranslatef(x, y, z);
    glRotatef(rotY, 0, 1, 0);
    esfera(0, 1.4f, 0, 0.22f, 1.0f, 0.78f, 0.57f);
    glColor3f(cr, cg, cb);
    cubo(0, 0.7f, 0, 0.44f, 0.85f, 0.24f);
    glColor3f(0.1f, 0.1f, 0.5f);
    cubo(-0.12f, -0.1f, 0, 0.12f, 0.65f, 0.12f);
    cubo( 0.12f, -0.1f, 0, 0.12f, 0.65f, 0.12f);
    glColor3f(1.0f, 0.78f, 0.57f);
    cubo(-0.32f, 0.8f, 0, 0.1f, 0.55f, 0.1f);
    cubo( 0.32f, 0.8f, 0, 0.1f, 0.55f, 0.1f);
    glPopMatrix();
}

void personas() {
    float colores[20][3] = {
        {0.9f,0.1f,0.1f},{0.1f,0.2f,0.8f},{0.0f,0.7f,0.2f},{0.9f,0.7f,0.0f},
        {0.9f,0.2f,0.7f},{0.9f,0.4f,0.0f},{0.3f,0.1f,0.8f},{0.0f,0.6f,0.6f},
        {0.8f,0.8f,0.1f},{0.6f,0.1f,0.1f},{0.1f,0.5f,0.1f},{0.8f,0.4f,0.6f},
        {0.5f,0.5f,0.0f},{0.0f,0.5f,0.9f},{0.9f,0.3f,0.0f},{0.4f,0.0f,0.7f},
        {0.2f,0.7f,0.5f},{0.7f,0.2f,0.2f},{0.3f,0.3f,0.8f},{0.8f,0.6f,0.1f}
    };
    // Zona central / fuente
    float posX[] = {-6,-4,-2,0,2,4,6, -5,-1,3,5,-3};
    float posZ[] = {-6,-5,-5,-4,0,-1,-2, 6,5,6,4,3};
    for (int i = 0; i < 12; i++)
        dibujarPersona(posX[i], 0, posZ[i], colores[i][0], colores[i][1], colores[i][2], i * 30.0f);

    // Piscinas adultos (borde oeste)
    dibujarPersona(-84, 0, -4, 0.9f, 0.5f, 0.1f, 90);
    dibujarPersona(-72, 0,  5, 0.2f, 0.8f, 0.5f, 0);
    dibujarPersona(-80, 0,  7, 0.8f, 0.2f, 0.4f, 45);
    dibujarPersona(-84, 0, 52, 0.1f, 0.6f, 0.8f, 135);
    dibujarPersona(-72, 0, 58, 0.9f, 0.1f, 0.5f, 270);

    // Piscina ninos (borde oeste, franja norte)
    dibujarPersona(-80, 0, -40, 0.9f, 0.8f, 0.1f, 60);
    dibujarPersona(-75, 0, -44, 0.3f, 0.7f, 0.9f, 180);

    // Restaurante
    dibujarPersona(62, 0, 20, 0.8f, 0.3f, 0.1f, 10);
    dibujarPersona(66, 0, 28, 0.1f, 0.6f, 0.8f, -20);
    dibujarPersona(70, 0, 24, 0.7f, 0.7f, 0.1f, 45);
    dibujarPersona(63, 0, 34, 0.9f, 0.2f, 0.6f, 90);

    // Zona infantil
    dibujarPersona(-48, 0, -8, 0.9f, 0.9f, 0.2f, 180);
    dibujarPersona(-52, 0, -15, 0.6f, 0.2f, 0.8f, 270);
    dibujarPersona(-55, 0, -5, 0.2f, 0.8f, 0.3f, 130);

    // Minigranja
    dibujarPersona(-50, 0, 35, 0.8f, 0.5f, 0.2f, 135);
    dibujarPersona(-40, 0, 40, 0.3f, 0.7f, 0.9f, 225);
    dibujarPersona(-48, 0, 28, 0.9f, 0.3f, 0.3f, 45);

    // Cancha futbol (esquina noreste)
    dibujarPersona(52, 0, -65, 0.1f, 0.7f, 0.1f, 0);
    dibujarPersona(60, 0, -62, 0.2f, 0.2f, 0.9f, 90);
    dibujarPersona(48, 0, -68, 0.9f, 0.1f, 0.1f, 180);

    // Cancha baloncesto
    dibujarPersona(63, 0, -22, 0.9f, 0.5f, 0.0f, 45);
    dibujarPersona(68, 0, -18, 0.0f, 0.5f, 0.9f, 135);

    // Taquilla (cola)
    for (int i = 0; i < 5; i++) {
        dibujarPersona(-12 - i * 2.2f, 0, -82, colores[i][0], colores[i][1], colores[i][2], 90);
        dibujarPersona( 12 + i * 2.2f, 0, -82, colores[i+5][0], colores[i+5][1], colores[i+5][2], -90);
    }

    // Escenario
    dibujarPersona(-70, 0, -78, 0.8f, 0.1f, 0.8f, 0);
    dibujarPersona(-63, 0, -80, 0.1f, 0.8f, 0.8f, 0);

    // Estacionamiento
    dibujarPersona(74, 0, 35, 0.5f, 0.5f, 0.9f, 90);
    dibujarPersona(78, 0, 42, 0.9f, 0.5f, 0.1f, 180);
}

// ============================================================
// LUCES NOCTURNAS
// ============================================================
void luces_nocturnas() {
    if (!modoNoche) return;
    float colF[][3] = {{1,0.3f,0.3f},{0.3f,0.3f,1},{0.3f,1,0.3f},{1,1,0.3f},{1,0.3f,1}};
    for (int i = 0; i < 5; i++) {
        float a = i * 72.0f * 3.14159f / 180.0f + anguloFuente * 3.14159f / 180.0f;
        glColor3f(colF[i][0], colF[i][1], colF[i][2]);
        esfera(cosf(a)*3.0f, 0.4f, sinf(a)*3.0f, 0.25f, colF[i][0], colF[i][1], colF[i][2]);
    }
    float timeS = tiempoGlobal * 0.08f;
    glColor3f(fabsf(sinf(timeS)), fabsf(cosf(timeS)), fabsf(sinf(timeS * 0.5f)));
    esfera(-65, 10.0f, -73, 0.5f,
           fabsf(sinf(timeS)), fabsf(cosf(timeS)), fabsf(sinf(timeS * 0.5f)));
    // Globos de color en piscinas (borde oeste)
    glColor3f(0.3f, 0.6f, 1.0f);
    esfera(-78, 2.0f,  0, 0.3f, 0.3f, 0.6f, 1.0f);
    esfera(-78, 2.0f, 55, 0.3f, 0.6f, 1.0f, 0.3f);
}

// ============================================================
// DISPLAY
// ============================================================
void display() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glLoadIdentity();
    glTranslatef(0, 0, zoom);
    glRotatef(anguloX, 1, 0, 0);
    glRotatef(anguloY, 0, 1, 0);

    suelo();
    caminos();
    cerca();
    farolas();
    entrada_principal();
    estacionamiento();
    piscinas_adultos();
    piscina_ninos();
    torre_tobogan();
    tobogan_curvo();
    tobogan_adultos2();
    persona_tobogan();
    cancha_futbol();
    cancha_baloncesto();
    restaurante();
    minigranja();
    juegos_ninos();
    escenario_concierto();
    personas();
    luces_nocturnas();

    glPushMatrix();
    glTranslatef(0, 0, 0);
    fuente_central();
    glPopMatrix();

    float palX[] = {-8, 8,-8, 8,-14,14,-16,16,-18,18,
                     -3, 3, 0,-5, 5, 35, 38,-38,-35,
                     -55,-55, 55, 55, 0, 0,-25, 25, 12,-12,
                      45, 45,-45,-45, 20,-20};
    float palZ[] = {-55,-55, 55, 55,-60,-60, 60, 60,-62, 62,
                     -70,-70,-72,-68,-68,-50,-50,-50,-50,
                      -30, 30,-30, 30, 70,-70, 75, 75, 70, 70,
                       10, 50, 10, 50,-70,-70};
    for (int i = 0; i < 34; i++) palmera(palX[i], palZ[i]);

    float arX[] = {
        -90,-90,-90,-90,-90,-90, 90, 90, 90, 90, 90, 90,
        -30,-40,-50,-60,-70,  30, 40, 50, 60, 70,
        -15, -5,  5, 15,-20, 20,-25, 25,
        -95,-95,-95, 80, 80, 80,
        -45,-45, 45, 45,-35, 35
    };
    float arZ[] = {
        -70,-45,-20,-15, 30, 70,-70,-45,-20,  5, 30, 55,
         75, 75, 75, 75, 75,  75, 75, 75, 75, 75,
        -80,-80,-80,-80,-82,-82,-85,-85,
         50, 25,  0, 50, 25,  0,
        -80,-60,-80,-60, 80, 80
    };
    int numArboles = 42;
    for (int i = 0; i < numArboles; i++) arbol(arX[i], arZ[i]);

    drawHUD();
    glutSwapBuffers();
}

// ============================================================
// ACTUALIZAR
// ============================================================
void actualizar(int value) {
    tiempoGlobal += 1.0f;
    movimientoAgua += 0.08f;
    if (movimientoAgua > 360) movimientoAgua = 0;
    anguloFuente += 0.5f;
    if (anguloFuente > 360) anguloFuente = 0;

    if (subiendoSubibaja) { anguloSubibaja += 0.5f; if (anguloSubibaja > 14.0f) subiendoSubibaja = false; }
    else { anguloSubibaja -= 0.5f; if (anguloSubibaja < -14.0f) subiendoSubibaja = true; }

    if (oscilandoDerecha) { oscilacionColumpio += 0.8f; if (oscilacionColumpio > 22.0f) oscilandoDerecha = false; }
    else { oscilacionColumpio -= 0.8f; if (oscilacionColumpio < -22.0f) oscilandoDerecha = true; }

    if (carrosMoviendose) {
        if (direccionAvanzar) { desplaceCarros += 0.07f; if (desplaceCarros > 9.0f) direccionAvanzar = false; }
        else { desplaceCarros -= 0.07f; if (desplaceCarros < -2.0f) direccionAvanzar = true; }
    }
    if (personaBajando) {
        movimientoPersona += 0.03f;
        if (movimientoPersona > 12.0f) { movimientoPersona = 12.0f; personaBajando = false; }
    }

    glutPostRedisplay();
    glutTimerFunc(16, actualizar, 0);
}

// ============================================================
// CONTROLES
// ============================================================
void mouse(int boton, int estado, int x, int y) {
    if (boton == GLUT_LEFT_BUTTON) { arrastrando = (estado == GLUT_DOWN); mouseX = x; mouseY = y; }
    if (boton == 3) zoom += 3;
    if (boton == 4) zoom -= 3;
    glutPostRedisplay();
}

void movimientoMouse(int x, int y) {
    if (arrastrando) {
        anguloY += (x - mouseX) * 0.5f;
        anguloX += (y - mouseY) * 0.5f;
        mouseX = x; mouseY = y;
        glutPostRedisplay();
    }
}

void teclado(unsigned char tecla, int x, int y) {
    if (tecla == '+') zoom += 3;
    if (tecla == '-') zoom -= 3;
    if (tecla == 'm' || tecla == 'M') carrosMoviendose = !carrosMoviendose;
    if (tecla == 'n' || tecla == 'N') {
        modoNoche = !modoNoche;
        if (modoNoche) {
            glClearColor(0.04f, 0.04f, 0.12f, 1.0f);
            GLfloat luzAmb[] = {0.08f, 0.08f, 0.16f, 1.0f};
            GLfloat luzDif[] = {0.25f, 0.25f, 0.45f, 1.0f};
            glLightfv(GL_LIGHT0, GL_AMBIENT, luzAmb);
            glLightfv(GL_LIGHT0, GL_DIFFUSE, luzDif);
        } else {
            glClearColor(0.53f, 0.81f, 0.98f, 1.0f);
            GLfloat luzAmb[] = {0.45f, 0.42f, 0.38f, 1.0f};
            GLfloat luzDif[] = {0.95f, 0.90f, 0.75f, 1.0f};
            glLightfv(GL_LIGHT0, GL_AMBIENT, luzAmb);
            glLightfv(GL_LIGHT0, GL_DIFFUSE, luzDif);
        }
    }
    if (tecla == 't' || tecla == 'T') { movimientoPersona = 0.0f; personaBajando = true; }
    if (tecla == 27) exit(0);
    glutPostRedisplay();
}

void menu(int opcion) {
    switch(opcion) {
        case 1: movimientoPersona = 0.0f; personaBajando = true; break;
        case 2: carrosMoviendose = !carrosMoviendose; break;
        case 3: teclado('n', 0, 0); break;
    }
    glutPostRedisplay();
}

// ============================================================
// INIT
// ============================================================
void init() {
    glClearColor(0.53f, 0.81f, 0.98f, 1.0f);
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
    glEnable(GL_COLOR_MATERIAL);
    glEnable(GL_NORMALIZE);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    GLfloat luzPos[] = {20.0f, 30.0f, -20.0f, 1.0f};
    GLfloat luzAmb[] = {0.45f, 0.42f, 0.38f, 1.0f};
    GLfloat luzDif[] = {0.95f, 0.90f, 0.75f, 1.0f};
    glLightfv(GL_LIGHT0, GL_POSITION, luzPos);
    glLightfv(GL_LIGHT0, GL_AMBIENT,  luzAmb);
    glLightfv(GL_LIGHT0, GL_DIFFUSE,  luzDif);

    glMatrixMode(GL_PROJECTION);
    gluPerspective(55, 1.75f, 1, 3000);
    glMatrixMode(GL_MODELVIEW);
}

// ============================================================
// MAIN
// ============================================================
int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(1400, 800);
    glutCreateWindow("Parque Acuaticon 3D - Edicion Completa v2");

    init();
    glutDisplayFunc(display);
    glutMouseFunc(mouse);
    glutMotionFunc(movimientoMouse);
    glutKeyboardFunc(teclado);
    glutTimerFunc(0, actualizar, 0);

    glutCreateMenu(menu);
    glutAddMenuEntry("Lanzarse por el tobogan", 1);
    glutAddMenuEntry("Mover/Detener carros",    2);
    glutAddMenuEntry("Alternar modo noche",     3);
    glutAttachMenu(GLUT_RIGHT_BUTTON);

    glutMainLoop();
    return 0;
}
