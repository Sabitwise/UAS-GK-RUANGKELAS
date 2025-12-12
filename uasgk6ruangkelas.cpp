#define _USE_MATH_DEFINES
#include <cmath>
#include <glut.h>
#include <stdlib.h>
#include <iostream>
using namespace std;

// ============================
// DIMENSI RUANGAN
// ============================
const float FLOOR_X_MIN = -25.0f;
const float FLOOR_X_MAX = 25.0f;
const float FLOOR_Y_MIN = -40.0f;
const float FLOOR_Y_MAX = 40.0f;
const float FLOOR_Z = 0.0f;
const float CEIL_Z = 50.0f;

// Translasi meja & kursi
float table_tx = 0.0f, table_ty = 0.0f, table_tz = 0.0f;
float chair_tx = 0.0f, chair_ty = -5.0f, chair_tz = 0.0f;

// Rotasi proyektor
float projector_rot_x = 0.0f;
float projector_rot_y = 0.0f;
float projector_rot_z = 0.0f;

// Skalasi awal papan tulis
float papanScale = 1.0f;

// Skalasi awal jendela kanan
float windowScaleX = 1.0f;
float windowScaleY = 1.0f;
float windowScaleZ = 1.0f;

// Kontrol kamera
float cam_angle_x = 10.0f;
float cam_angle_y = 90.0f;
float cam_dist = 70.0f;
int last_mouse_x = -1, last_mouse_y = -1;
bool mouse_left_down = false;

// ============================
// PENCERAHAN
// ============================

// Lampu ruangan (global) = LIGHT0
GLfloat light_pos[] = { 50.0f, 60.0f, 120.0f, 1.0f };
GLfloat ambient0[] = { 0.15f, 0.15f, 0.15f, 1.0f };
GLfloat diffuse0[] = { 0.35f, 0.35f, 0.35f, 1.0f };
GLfloat specular0[] = { 0.0f, 0.0f, 0.0f, 1.0f };

// Lampu proyektor = LIGHT1 (POINT LIGHT)
GLfloat light_proj_pos[] = { 0.0f, FLOOR_Y_MAX - 5.0f, 45.0f, 1.0f }; // update di drawProjector()

// Data morphing
struct Vertex3 {
    float x, y, z;
};

Vertex3 morphSrc[4];     // panel awal
Vertex3 morphDst[4];     // panel target
float   morph_t = 0.0f;  // 0..1
bool    morph_forward = true;
bool    morph_anim = true;

// ============================
// RESET POSISI
// ============================
void resetPositions() {
    table_tx = 0.0f; table_ty = 0.0f; table_tz = 0.0f;
    chair_tx = 0.0f; chair_ty = -5.0f; chair_tz = 0.0f;
    cam_angle_x = 10.0f;
    cam_angle_y = 90.0f;
    cam_dist = 70.0f;

    morph_t = 0.0f;
    morph_forward = true;
    morph_anim = true;
}

// ============================
// QUAD GENERIC
// ============================
void drawQuad3D(float x1, float y1, float z1,
    float x2, float y2, float z2,
    float x3, float y3, float z3,
    float x4, float y4, float z4)
{
    float ux = x2 - x1, uy = y2 - y1, uz = z2 - z1;
    float vx = x3 - x1, vy = y3 - y1, vz = z3 - z1;
    float nx = uy * vz - uz * vy;
    float ny = uz * vx - ux * vz;
    float nz = ux * vy - uy * vx;

    glNormal3f(nx, ny, nz);
    glBegin(GL_QUADS);
    glVertex3f(x1, y1, z1);
    glVertex3f(x2, y2, z2);
    glVertex3f(x3, y3, z3);
    glVertex3f(x4, y4, z4);
    glEnd();
}

// ============================
// LANTAI & ATAP
// ============================
void drawFloorAndCeiling() {

    GLfloat floorColor[] = { 0.45f, 0.45f, 0.45f, 1.0f };
    glMaterialfv(GL_FRONT, GL_AMBIENT_AND_DIFFUSE, floorColor);

    drawQuad3D(FLOOR_X_MIN, FLOOR_Y_MAX, FLOOR_Z,
        FLOOR_X_MAX, FLOOR_Y_MAX, FLOOR_Z,
        FLOOR_X_MAX, FLOOR_Y_MIN, FLOOR_Z,
        FLOOR_X_MIN, FLOOR_Y_MIN, FLOOR_Z);

    GLfloat ceilColor[] = { 0.25f, 0.25f, 0.25f, 1.0f };
    glMaterialfv(GL_FRONT, GL_AMBIENT_AND_DIFFUSE, ceilColor);

    drawQuad3D(FLOOR_X_MIN, FLOOR_Y_MAX, CEIL_Z,
        FLOOR_X_MAX, FLOOR_Y_MAX, CEIL_Z,
        FLOOR_X_MAX, FLOOR_Y_MIN, CEIL_Z,
        FLOOR_X_MIN, FLOOR_Y_MIN, CEIL_Z);
}

// ============================
// DINDING
// ============================
void drawWalls() {

    // Dinding belakang
    GLfloat wall1[] = { 0.35f, 0.32f, 0.32f, 1.0f };
    glMaterialfv(GL_FRONT, GL_AMBIENT_AND_DIFFUSE, wall1);
    drawQuad3D(FLOOR_X_MIN, FLOOR_Y_MAX, FLOOR_Z,
        FLOOR_X_MAX, FLOOR_Y_MAX, FLOOR_Z,
        FLOOR_X_MAX, FLOOR_Y_MAX, CEIL_Z,
        FLOOR_X_MIN, FLOOR_Y_MAX, CEIL_Z);

    // Dinding kiri
    GLfloat wall2[] = { 0.4f, 0.4f, 0.45f, 1.0f };
    glMaterialfv(GL_FRONT, GL_AMBIENT_AND_DIFFUSE, wall2);
    drawQuad3D(FLOOR_X_MIN, FLOOR_Y_MAX, FLOOR_Z,
        FLOOR_X_MIN, FLOOR_Y_MAX, CEIL_Z,
        FLOOR_X_MIN, FLOOR_Y_MIN, CEIL_Z,
        FLOOR_X_MIN, FLOOR_Y_MIN, FLOOR_Z);

    // Dinding kanan
    GLfloat wall3[] = { 0.45f, 0.45f, 0.4f, 1.0f };
    glMaterialfv(GL_FRONT, GL_AMBIENT_AND_DIFFUSE, wall3);
    drawQuad3D(FLOOR_X_MAX, FLOOR_Y_MAX, FLOOR_Z,
        FLOOR_X_MAX, FLOOR_Y_MIN, FLOOR_Z,
        FLOOR_X_MAX, FLOOR_Y_MIN, CEIL_Z,
        FLOOR_X_MAX, FLOOR_Y_MAX, CEIL_Z);
}

// =================================
// BINGKAI FOTO (DINDING BELAKANG)
// =================================
void drawFrame(float cx, float cy, float z, float w, float h) {

    float left = cx - w / 2.0f, right = cx + w / 2.0f;
    float top = z + h / 2.0f, bottom = z - h / 2.0f;

    glPushMatrix();

    GLfloat frameColor[] = { 0.55f, 0.35f, 0.2f, 1.0f };
    glMaterialfv(GL_FRONT, GL_AMBIENT_AND_DIFFUSE, frameColor);

    // Urutan vertex: normal menghadap -Y (ke dalam ruangan)
    drawQuad3D(left, cy, top,
        left, cy, bottom,
        right, cy, bottom,
        right, cy, top);

    GLfloat innerColor[] = { 0.8f, 0.8f, 0.9f, 1.0f };
    glMaterialfv(GL_FRONT, GL_AMBIENT_AND_DIFFUSE, innerColor);

    float inset = 0.08f * w;
    drawQuad3D(left + inset, cy - 0.1f, top - inset,
        left + inset, cy - 0.1f, bottom + inset,
        right - inset, cy - 0.1f, bottom + inset,
        right - inset, cy - 0.1f, top - inset);

    glPopMatrix();
}

// ================================
// PAPAN TULIS (DINDING BELAKANG)
// ================================
void drawChalkboard(float cx, float cy, float z, float w, float h) {

    glPushMatrix();
    glTranslatef(cx, cy, z);
    glScalef(papanScale, papanScale, papanScale);

    // Batas atas dan bawah papan tulis
    float top = h / 2.0f;
    float bottom = -h / 2.0f;

    // Detail bidang utama (papan tulis)
    GLfloat boardColor[] = { 0.0f, 0.3f, 0.0f, 1.0f };
    glMaterialfv(GL_FRONT, GL_AMBIENT_AND_DIFFUSE, boardColor);

    drawQuad3D(
        -w / 2.0f, 0, top,
        -w / 2.0f, 0, bottom,
        w / 2.0f, 0, bottom,
        w / 2.0f, 0, top
    );

    // Detail tempat kapur (bidang kecil di bawah papan tulis)
    GLfloat trayColor[] = { 0.6f, 0.6f, 0.6f, 1.0f };
    glMaterialfv(GL_FRONT, GL_AMBIENT_AND_DIFFUSE, trayColor);

    float tray_h = 0.6f;

    drawQuad3D(
        -w / 2.0f, 0, bottom,
        -w / 2.0f, -0.2f, bottom - tray_h,
        w / 2.0f, -0.2f, bottom - tray_h,
        w / 2.0f, 0, bottom
    );

    glPopMatrix();
}

// ============================
// BOX GENERATOR
// ============================
void drawBox(float sx, float sy, float sz) {

    float hx = sx / 2.0f, hy = sy / 2.0f, hz = sz / 2.0f;

    glBegin(GL_QUADS);

    glNormal3f(0, 0, 1);
    glVertex3f(-hx, -hy, hz); glVertex3f(hx, -hy, hz);
    glVertex3f(hx, hy, hz);   glVertex3f(-hx, hy, hz);

    glNormal3f(0, 0, -1);
    glVertex3f(-hx, -hy, -hz); glVertex3f(-hx, hy, -hz);
    glVertex3f(hx, hy, -hz);   glVertex3f(hx, -hy, -hz);

    glNormal3f(0, 1, 0);
    glVertex3f(-hx, hy, -hz); glVertex3f(-hx, hy, hz);
    glVertex3f(hx, hy, hz);   glVertex3f(hx, hy, -hz);

    glNormal3f(0, -1, 0);
    glVertex3f(-hx, -hy, -hz); glVertex3f(hx, -hy, -hz);
    glVertex3f(hx, -hy, hz);   glVertex3f(-hx, -hy, hz);

    glNormal3f(-1, 0, 0);
    glVertex3f(-hx, -hy, -hz); glVertex3f(-hx, -hy, hz);
    glVertex3f(-hx, hy, hz);   glVertex3f(-hx, hy, -hz);

    glNormal3f(1, 0, 0);
    glVertex3f(hx, -hy, -hz); glVertex3f(hx, hy, -hz);
    glVertex3f(hx, hy, hz);    glVertex3f(hx, -hy, hz);

    glEnd();
}

// ============================
// MEJA
// ============================
void drawTable() {
    glPushMatrix();
    glTranslatef(table_tx, table_ty, table_tz);

    GLfloat topColor[] = { 0.76f, 0.54f, 0.34f, 1.0f };
    glMaterialfv(GL_FRONT, GL_AMBIENT_AND_DIFFUSE, topColor);

    glPushMatrix();
    glTranslatef(0.0f, 0.0f, 6.0f);
    glScalef(12.0f, 6.0f, 1.0f);
    drawBox(1, 1, 1);
    glPopMatrix();

    GLfloat legColor[] = { 0.5f, 0.35f, 0.2f, 1.0f };
    glMaterialfv(GL_FRONT, GL_AMBIENT_AND_DIFFUSE, legColor);

    float lx = 5, ly = 2, lw = 0.6f, lh = 6;

    glPushMatrix(); glTranslatef(-lx, -ly, lh / 2); drawBox(lw, lw, lh); glPopMatrix();
    glPushMatrix(); glTranslatef(lx, -ly, lh / 2); drawBox(lw, lw, lh); glPopMatrix();
    glPushMatrix(); glTranslatef(-lx, ly, lh / 2); drawBox(lw, lw, lh); glPopMatrix();
    glPushMatrix(); glTranslatef(lx, ly, lh / 2); drawBox(lw, lw, lh); glPopMatrix();

    glPopMatrix();
}

// ============================
// KURSI
// ============================
void drawChair() {

    glPushMatrix();
    glTranslatef(chair_tx, chair_ty, chair_tz);

    GLfloat seatColor[] = { 0.64f, 0.4f, 0.25f, 1.0f };
    glMaterialfv(GL_FRONT, GL_AMBIENT_AND_DIFFUSE, seatColor);

    glPushMatrix();
    glTranslatef(0, 0, 4);
    drawBox(4, 4, 0.6f);
    glPopMatrix();

    GLfloat backColor[] = { 0.55f, 0.35f, 0.22f, 1.0f };
    glMaterialfv(GL_FRONT, GL_AMBIENT_AND_DIFFUSE, backColor);

    glPushMatrix();
    glTranslatef(0, -1.8f, 7.5f);
    drawBox(4, 0.6f, 6);
    glPopMatrix();

    GLfloat footColor[] = { 0.35f, 0.22f, 0.12f, 1.0f };
    glMaterialfv(GL_FRONT, GL_AMBIENT_AND_DIFFUSE, footColor);

    float lw = 0.35f, lh = 4.0f;

    glPushMatrix(); glTranslatef(-1.5f, -1.5f, lh / 2); drawBox(lw, lw, lh); glPopMatrix();
    glPushMatrix(); glTranslatef(1.5f, -1.5f, lh / 2); drawBox(lw, lw, lh); glPopMatrix();
    glPushMatrix(); glTranslatef(-1.5f, 1.5f, lh / 2); drawBox(lw, lw, lh); glPopMatrix();
    glPushMatrix(); glTranslatef(1.5f, 1.5f, lh / 2); drawBox(lw, lw, lh); glPopMatrix();

    glPopMatrix();
}

// ============================
// PROYEKTOR
// ============================
void drawProjector() {
    float projX = 0.0f;
    float projY = FLOOR_Y_MAX - 5.0f; // dekat dinding belakang
    float projZ = 45.0f;              // menggantung di bawah plafon

    glPushMatrix();

    // Rotasi proyektor
    glTranslatef(projX, projY, projZ);      // pindahkan ke pivot
    glRotatef(projector_rot_x, 1, 0, 0);
    glRotatef(projector_rot_y, 0, 1, 0);
    glRotatef(projector_rot_z, 0, 0, 1);
    glTranslatef(-projX, -projY, -projZ);   // balikkan posisi

    // Tiang gantungan dari plafon
    GLfloat stemColor[] = { 0.25f, 0.25f, 0.25f, 1.0f };
    glMaterialfv(GL_FRONT, GL_AMBIENT_AND_DIFFUSE, stemColor);
    glPushMatrix();
    glTranslatef(projX, projY, (CEIL_Z + projZ) / 2.0f);
    drawBox(0.7f, 0.7f, CEIL_Z - projZ);
    glPopMatrix();

    // Body proyektor
    GLfloat bodyColor[] = { 0.9f, 0.9f, 0.95f, 1.0f };
    glMaterialfv(GL_FRONT, GL_AMBIENT_AND_DIFFUSE, bodyColor);
    glPushMatrix();
    glTranslatef(projX, projY, projZ);
    glScalef(6.0f, 4.0f, 2.0f);
    drawBox(1, 1, 1);
    glPopMatrix();

    // Lensa menghadap papan tulis
    GLfloat lensColor[] = { 0.4f, 0.6f, 0.9f, 1.0f };
    glMaterialfv(GL_FRONT, GL_AMBIENT_AND_DIFFUSE, lensColor);
    glPushMatrix();
    glTranslatef(projX, projY - 2.5f, projZ);
    drawBox(1.2f, 1.0f, 1.0f);
    glPopMatrix();

    glPopMatrix();

    // Update posisi POINT LIGHT di depan lensa
    light_proj_pos[0] = projX;
    light_proj_pos[1] = projY - 2.0f;
    light_proj_pos[2] = projZ - 1.0f;
}

// ============================
// JENDELA KANAN 
// ============================
void drawRightWindow() {

    glPushMatrix();

    // Pivot skalasi = pusat jendela (x tetap)
    glTranslatef(FLOOR_X_MAX - 0.05f, 0.0f, 25.0f);
    glScalef(1.0f, windowScaleY, windowScaleZ);   // hanya Y & Z
    glTranslatef(-(FLOOR_X_MAX - 0.05f), 0.0f, -25.0f);

    float x = FLOOR_X_MAX - 0.05f;
    float cy = 0.0f;
    float zc = 25.0f;
    float wy = 14.0f;
    float hz = 14.0f;

    float y1 = cy - wy / 2.0f;
    float y2 = cy + wy / 2.0f;
    float z1 = zc - hz / 2.0f;
    float z2 = zc + hz / 2.0f;

    // Frame kayu
    GLfloat frameColor[] = { 0.45f, 0.3f, 0.15f, 1.0f };
    glMaterialfv(GL_FRONT, GL_AMBIENT_AND_DIFFUSE, frameColor);
    drawQuad3D(x, y1, z2, x, y2, z2, x, y2, z1, x, y1, z1);

    // Kaca jendela
    GLfloat glassColor[] = { 0.6f, 0.8f, 0.95f, 0.8f };
    glMaterialfv(GL_FRONT, GL_AMBIENT_AND_DIFFUSE, glassColor);

    float inset = 1.0f;
    drawQuad3D(x - 0.1f,
        y1 + inset, z2 - inset,
        x - 0.1f,
        y2 - inset, z2 - inset,
        x - 0.1f,
        y2 - inset, z1 + inset,
        x - 0.1f,
        y1 + inset, z1 + inset);

    glPopMatrix();
}

// ================================
// INISIALISASI GEOMETRI MORPHING
// ================================
void initMorphGeometry() {
    float wall_y = FLOOR_Y_MAX - 0.1f;

    // Bentuk awal: kotak 6x6 di bawah
    float w1 = 6.0f, h1 = 6.0f;
    float cx1 = 17.0f, zc1 = 10.0f;
    float l1 = cx1 - w1 / 2, r1 = cx1 + w1 / 2;
    float t1 = zc1 + h1 / 2, b1 = zc1 - h1 / 2;

    morphSrc[0] = { l1, wall_y, t1 };
    morphSrc[1] = { r1, wall_y, t1 };
    morphSrc[2] = { r1, wall_y, b1 };
    morphSrc[3] = { l1, wall_y, b1 };

    // Target: panel lebar 10x4 di atas
    float w2 = 10.0f, h2 = 4.0f;
    float cx2 = 17.0f, zc2 = 35.0f;
    float l2 = cx2 - w2 / 2, r2 = cx2 + w2 / 2;
    float t2 = zc2 + h2 / 2, b2 = zc2 - h2 / 2;

    morphDst[0] = { l2, wall_y, t2 };
    morphDst[1] = { r2, wall_y, t2 };
    morphDst[2] = { r2, wall_y, b2 };
    morphDst[3] = { l2, wall_y, b2 };
}

// ============================
// PANEL YANG MORPHING
// ============================
void drawMorphPanel() {
    // Warna ikut berubah
    GLfloat startCol[] = { 0.9f, 0.5f, 0.2f, 1.0f };
    GLfloat endCol[] = { 0.2f, 0.6f, 0.9f, 1.0f };
    GLfloat mixCol[4];

    for (int i = 0; i < 4; ++i) {
        mixCol[i] = (1.0f - morph_t) * startCol[i] + morph_t * endCol[i];
    }
    glMaterialfv(GL_FRONT, GL_AMBIENT_AND_DIFFUSE, mixCol);

    glNormal3f(0.0f, -1.0f, 0.0f); // menghadap ke dalam ruangan

    glBegin(GL_QUADS);

    // Urutan: kiri-atas, kiri-bawah, kanan-bawah, kanan-atas
    for (int idx : {0, 3, 2, 1}) {
        float x = (1.0f - morph_t) * morphSrc[idx].x + morph_t * morphDst[idx].x;
        float y = (1.0f - morph_t) * morphSrc[idx].y + morph_t * morphDst[idx].y;
        float z = (1.0f - morph_t) * morphSrc[idx].z + morph_t * morphDst[idx].z;
        glVertex3f(x, y, z);
    }
    glEnd();
}

// ============================
// OBJEK DALAM RUANG
// ============================
void drawSceneObjects() {
    float wall_y = FLOOR_Y_MAX - 0.1f;

    // Papan tulis
    drawChalkboard(-8.0f, wall_y, 25.0f, 16.0f, 16.0f);

    // Bingkai foto
    drawFrame(7.0f, wall_y, 30.0f, 6.0f, 6.0f);
    drawFrame(7.0f, wall_y, 15.0f, 6.0f, 6.0f);
    drawFrame(17.0f, wall_y, 40.0f, 6.0f, 6.0f);
    drawFrame(17.0f, wall_y, 25.0f, 6.0f, 6.0f);

    // Panel morphing
    drawMorphPanel();

    // Proyektor & jendela kanan
    drawProjector();
    drawRightWindow();
}

// ============================
// DISPLAY
// ============================
void display() {

    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glLoadIdentity();

    float camX = cam_dist * sinf(cam_angle_y * M_PI / 180.0f) * cosf(cam_angle_x * M_PI / 180.0f);
    float camY = cam_dist * cosf(cam_angle_y * M_PI / 180.0f) * cosf(cam_angle_x * M_PI / 180.0f);
    float camZ = cam_dist * sinf(cam_angle_x * M_PI / 180.0f);

    gluLookAt(camX, camY - 20, camZ + CEIL_Z / 2,
        0, 0, CEIL_Z / 2,
        0, 0, 1);

    // Posisi lampu-lampu
    glLightfv(GL_LIGHT0, GL_POSITION, light_pos);       // lampu ruangan
    glLightfv(GL_LIGHT1, GL_POSITION, light_proj_pos);  // lampu proyektor (point light)

    drawFloorAndCeiling();
    drawWalls();
    drawSceneObjects();
    drawTable();
    drawChair();

    glutSwapBuffers();
}

// ============================
// RESHAPE
// ============================
void reshape(int w, int h) {
    if (h == 0) h = 1;
    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(60.0f, (float)w / h, 1.0f, 1000.0f);
    glMatrixMode(GL_MODELVIEW);
}

// ============================
// KEYBOARD
// ============================
void keyboard(unsigned char key, int x, int y) {

    float step = 1.0f;

    switch (key) {
    case 27: exit(0); break;
    case '+': cam_dist -= 5; if (cam_dist < 10) cam_dist = 10; break;
    case '-': cam_dist += 5; break;
    case 'r': resetPositions(); break;

        // Gerak kursi
    case 'w': chair_ty += step; break;
    case 's': chair_ty -= step; break;
    case 'a': chair_tx -= step; break;
    case 'd': chair_tx += step; break;

        // Rotasi proyektor
    case '1': projector_rot_x += 5; break;
    case '2': projector_rot_x -= 5; break;
    case '3': projector_rot_y += 5; break;
    case '4': projector_rot_y -= 5; break;
    case '5': projector_rot_z += 5; break;
    case '6': projector_rot_z -= 5; break;

        // Skalasi papan tulis
    case 'b':
        papanScale += 0.1f;
        if (papanScale > 1.3f) papanScale = 1.3f;
        break;
    case 'k':
        papanScale -= 0.1f;
        if (papanScale < 0.5f) papanScale = 0.5f;
        break;

        // Skalasi jendela kanan
    case 'z':
        if (windowScaleY < 1.8f) {
            windowScaleY += 0.1f;
            windowScaleZ += 0.1f;
        }
        break;

    case 'x':
        if (windowScaleY > 0.5f) {
            windowScaleY -= 0.1f;
            windowScaleZ -= 0.1f;
        }
        break;

        // Kontrol morph
    case 'm':   // pause atau resume animasi
        morph_anim = !morph_anim;
        break;
    case '[':   // morph mundur
        morph_t -= 0.05f;
        if (morph_t < 0.0f) morph_t = 0.0f;
        break;
    case ']':   // morph maju
        morph_t += 0.05f;
        if (morph_t > 1.0f) morph_t = 1.0f;
        break;

        // ON atau OFF lampu proyektor (LIGHT1)
    case 'l':
    case 'L':
        if (glIsEnabled(GL_LIGHT1))
            glDisable(GL_LIGHT1);
        else
            glEnable(GL_LIGHT1);
        break;
    }
    glutPostRedisplay();
}

// ============================
// SPECIAL KEYS
// ============================
void specialKeys(int key, int x, int y) {
    float step = 1;

    switch (key) {
    case GLUT_KEY_LEFT:  table_tx -= step; break;
    case GLUT_KEY_RIGHT: table_tx += step; break;
    case GLUT_KEY_UP:    table_ty += step; break;
    case GLUT_KEY_DOWN:  table_ty -= step; break;
    }
    glutPostRedisplay();
}

// ============================
// MOUSE
// ============================
void mouseButton(int b, int s, int x, int y) {
    if (b == GLUT_LEFT_BUTTON) {
        mouse_left_down = (s == GLUT_DOWN);
        last_mouse_x = x;
        last_mouse_y = y;
    }
}

void mouseMotion(int x, int y) {
    if (!mouse_left_down) return;
    cam_angle_y += (x - last_mouse_x) * 0.5f;
    cam_angle_x += (y - last_mouse_y) * 0.5f;

    if (cam_angle_x > 89) cam_angle_x = 89;
    if (cam_angle_x < -89) cam_angle_x = -89;

    last_mouse_x = x;
    last_mouse_y = y;
    glutPostRedisplay();
}

// ==============================
// TIMER UNTUK ANIMASI MORPHING 
// ==============================
void update(int value) {
    if (morph_anim) {
        float speed = 0.01f;
        if (morph_forward) morph_t += speed;
        else               morph_t -= speed;

        if (morph_t >= 1.0f) {
            morph_t = 1.0f;
            morph_forward = false;
        }
        if (morph_t <= 0.0f) {
            morph_t = 0.0f;
            morph_forward = true;
        }
    }
    glutPostRedisplay();
    glutTimerFunc(16, update, 0);   // ~60 FPS
}

// ============================
// INIT
// ============================
void initGL() {

    glEnable(GL_DEPTH_TEST);
    glShadeModel(GL_SMOOTH);
    glEnable(GL_NORMALIZE);

    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
    glEnable(GL_LIGHT1);

    // Lampu ruangan (LIGHT0) -> ambient + diffuse lembut
    glLightfv(GL_LIGHT0, GL_AMBIENT, ambient0);
    glLightfv(GL_LIGHT0, GL_DIFFUSE, diffuse0);
    glLightfv(GL_LIGHT0, GL_SPECULAR, specular0);

    // Lampu proyektor (LIGHT1) sebagai POINT LIGHT yang kuat
    GLfloat projAmb[] = { 0.0f, 0.0f, 0.0f, 1.0f };
    GLfloat projDiff[] = { 0.9f, 0.9f, 1.0f, 1.0f };
    GLfloat projSpec[] = { 1.0f, 1.0f, 1.0f, 1.0f };

    glLightfv(GL_LIGHT1, GL_AMBIENT, projAmb);
    glLightfv(GL_LIGHT1, GL_DIFFUSE, projDiff);
    glLightfv(GL_LIGHT1, GL_SPECULAR, projSpec);

    // Aturan atenuasi (biar kuat di area depan papan tulis)
    glLightf(GL_LIGHT1, GL_CONSTANT_ATTENUATION, 1.0f);
    glLightf(GL_LIGHT1, GL_LINEAR_ATTENUATION, 0.01f);
    glLightf(GL_LIGHT1, GL_QUADRATIC_ATTENUATION, 0.001f);

    GLfloat mat_spec[] = { 0.3f,0.3f,0.3f,1.0f };
    glMaterialfv(GL_FRONT, GL_SPECULAR, mat_spec);
    glMaterialf(GL_FRONT, GL_SHININESS, 20.0f);

    glClearColor(0.8f, 0.9f, 1.0f, 1.0f);

    initMorphGeometry();
}

// ============================
// MAIN
// ============================
int main(int argc, char** argv) {

    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGBA | GLUT_DEPTH);
    glutInitWindowSize(1200, 800);
    glutCreateWindow("Ruang Kelas (Kelompok Superwomen) - UAS Lab Grafkom 6");

    initGL();
    resetPositions();

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutKeyboardFunc(keyboard);
    glutSpecialFunc(specialKeys);
    glutMouseFunc(mouseButton);
    glutMotionFunc(mouseMotion);
    glutTimerFunc(16, update, 0);

    glutMainLoop();
    return 0;
}