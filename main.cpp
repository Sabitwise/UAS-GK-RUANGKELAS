#include <iostream>
#include <cmath>
#if defined(__APPLE__)
#include <cstdio>
#include <GLUT/glut.h>
#else
#endif

// dimensi ruangan
const float FLOOR_X_MIN = -25.0f;
const float FLOOR_X_MAX = 25.0f;
const float FLOOR_Y_MIN = -40.0f;
const float FLOOR_Y_MAX = 40.0f;
const float FLOOR_Z = 0.0f;
const float CEIL_Z = 50.0F;

// deklarasi variabel untuk translasi meja dan kursi
float table_tx = 0.0f, table_ty = 0.0f, table_tz = 0.0f;
float chair_tx = 0.0f, chair_ty = -5.0f, chair_tz = 0.0f; 

// variabel untuk kontrol kamera
float cam_angle_x = 10.0f; 
float cam_angle_y = 90.0f; 
float cam_dist = 70.0f;
int last_mouse_x = -1, last_mouse_y = -1;
bool mouse_left_down = false;

//untuk pencahayaan
GLfloat light_pos[] = {50.0f, 60.0f, 120.0f, 1.0f};
GLfloat ambient[] = {0.25f, 0.25f, 0.25f, 1.0f};
GLfloat diffuse[] = {0.8f, 0.8f, 0.8f, 1.0f};
GLfloat specular[] = {0.9f, 0.9f, 0.9f, 1.0f};

void resetPositions() {
    table_tx = 0.0f; table_ty = 0.0f; table_tz = 0.0f;
    chair_tx = 0.0f; chair_ty = -5.0f; chair_tz = 0.0f;
    cam_angle_x = 10.0f; 
    cam_angle_y = 90.0f; 
    cam_dist = 70.0f; 
}

void drawQuad3D(float x1, float y1, float z1,
                float x2, float y2, float z2,
                float x3, float y3, float z3,
                float x4, float y4, float z4){
    float ux = x2 - x1, uy = y2 - y1, uz = z2 - z1;
    float vx = x3 - x1, vy = y3 - y1, vz = z3 - z1;
    float nx = uy*vz - uz*vy;
    float ny = uz*vx - ux*vz;
    float nz = ux*vy - uy*vx;
    glNormal3f(nx, ny, nz);
    glBegin(GL_QUADS);
        glVertex3f(x1, y1, z1);
        glVertex3f(x2, y2, z2);
        glVertex3f(x3, y3, z3);
        glVertex3f(x4, y4, z4);
    glEnd();
}

// gambar lantai dan atap
void drawFloorAndCeiling(){
    //lantai
    glMaterialfv(GL_FRONT, GL_AMBIENT_AND_DIFFUSE, (GLfloat[]){0.85f, 0.85f, 0.8f, 1.0f});
    drawQuad3D(FLOOR_X_MIN, FLOOR_Y_MAX, FLOOR_Z,
            FLOOR_X_MAX, FLOOR_Y_MAX, FLOOR_Z,
            FLOOR_X_MAX, FLOOR_Y_MIN, FLOOR_Z,
            FLOOR_X_MIN, FLOOR_Y_MIN, FLOOR_Z);
    
    //atap
    glMaterialfv(GL_FRONT, GL_AMBIENT_AND_DIFFUSE, (GLfloat[]){0.95f, 0.95f, 0.95f, 1.0f});
    drawQuad3D(FLOOR_X_MIN, FLOOR_Y_MAX, CEIL_Z,
            FLOOR_X_MAX, FLOOR_Y_MAX, CEIL_Z,
            FLOOR_X_MAX, FLOOR_Y_MIN, CEIL_Z,
            FLOOR_X_MIN, FLOOR_Y_MIN, CEIL_Z);
}

// dinding ruangan
void drawWalls(){
    glMaterialfv(GL_FRONT, GL_AMBIENT_AND_DIFFUSE, (GLfloat[]){0.95f, 0.9f, 0.9f, 1.0f});
    drawQuad3D(FLOOR_X_MIN, FLOOR_Y_MAX, FLOOR_Z,
            FLOOR_X_MAX, FLOOR_Y_MAX, FLOOR_Z,
            FLOOR_X_MAX, FLOOR_Y_MAX, CEIL_Z,
            FLOOR_X_MIN, FLOOR_Y_MAX, CEIL_Z);

    glMaterialfv(GL_FRONT, GL_AMBIENT_AND_DIFFUSE, (GLfloat[]){0.9f, 0.9f, 0.95f, 1.0f});
    drawQuad3D(FLOOR_X_MIN, FLOOR_Y_MAX, FLOOR_Z,
            FLOOR_X_MIN, FLOOR_Y_MAX, CEIL_Z,
            FLOOR_X_MIN, FLOOR_Y_MIN, CEIL_Z,
            FLOOR_X_MIN, FLOOR_Y_MIN, FLOOR_Z);

    glMaterialfv(GL_FRONT, GL_AMBIENT_AND_DIFFUSE, (GLfloat[]){0.95f, 0.95f, 0.9f, 1.0f});
    drawQuad3D(FLOOR_X_MAX, FLOOR_Y_MAX, FLOOR_Z,
            FLOOR_X_MAX, FLOOR_Y_MIN, FLOOR_Z,
            FLOOR_X_MAX, FLOOR_Y_MIN, CEIL_Z,
            FLOOR_X_MAX, FLOOR_Y_MAX, CEIL_Z);
}

//gambar bingkai foto
void drawFrame(float cx, float cy, float z, float w, float h){
    float left = cx - w/2.0f, right = cx + w/2.0f;
    float top = z + h/2.0f, bottom = z - h/2.0f;
    
    glPushMatrix();
    glMaterialfv(GL_FRONT, GL_AMBIENT_AND_DIFFUSE, (GLfloat[]){0.55f,0.35f,0.2f,1.0f});
    // Wajah luar bingkai
    drawQuad3D(left, cy, top,
                right, cy, top,
                right, cy, bottom,
                left, cy, bottom);

    float inset = 0.08f * w;
    glMaterialfv(GL_FRONT, GL_AMBIENT_AND_DIFFUSE, (GLfloat[]){0.95f,0.95f,1.0f,1.0f});
    drawQuad3D(left+inset, cy-0.1f, top-inset, // Sedikit didorong ke depan (cy-0.1f)
                right-inset, cy-0.1f, top-inset,
                right-inset, cy-0.1f, bottom+inset,
                left+inset, cy-0.1f, bottom+inset);
    glPopMatrix();
}

// gambar papan tulis
void drawChalkboard(float cx, float cy, float z, float w, float h) {
    float top = z + h/2.0f, bottom = z - h/2.0f;

    glMaterialfv(GL_FRONT, GL_AMBIENT_AND_DIFFUSE, (GLfloat[]){0.05f,0.25f,0.05f,1.0f});
    drawQuad3D(cx - w/2.0f, cy, top,
            cx + w/2.0f, cy, top,
            cx + w/2.0f, cy, bottom,
            cx - w/2.0f, cy, bottom);

    glMaterialfv(GL_FRONT, GL_AMBIENT_AND_DIFFUSE, (GLfloat[]){0.6f,0.6f,0.6f,1.0f});
    float tray_h = 0.6f;
    drawQuad3D(cx - w/2.0f, cy, bottom,
            cx + w/2.0f, cy, bottom,
            cx + w/2.0f, cy - 0.2f, bottom - tray_h, 
            cx - w/2.0f, cy - 0.2f, bottom - tray_h);
}

//fungsi gambar kotak
void drawBox(float sx, float sy, float sz) {
    float hx = sx/2.0f, hy = sy/2.0f, hz = sz/2.0f;
    glBegin(GL_QUADS);

    glNormal3f(0,0,1);
    glVertex3f(-hx, -hy, hz); glVertex3f( hx, -hy, hz); glVertex3f( hx,  hy, hz); glVertex3f(-hx,  hy, hz);
    
    glNormal3f(0,0,-1);
    glVertex3f(-hx, -hy, -hz); glVertex3f(-hx,  hy, -hz); glVertex3f( hx,  hy, -hz); glVertex3f( hx, -hy, -hz);

    glNormal3f(0,1,0);
    glVertex3f(-hx, hy, -hz); glVertex3f(-hx, hy,  hz); glVertex3f( hx, hy,  hz); glVertex3f( hx, hy, -hz);

    glNormal3f(0,-1,0);
    glVertex3f(-hx, -hy, -hz); glVertex3f( hx, -hy, -hz); glVertex3f( hx, -hy,  hz); glVertex3f(-hx, -hy,  hz);

    glNormal3f(-1,0,0);
    glVertex3f(-hx, -hy, -hz); glVertex3f(-hx, -hy,  hz); glVertex3f(-hx,  hy,  hz); glVertex3f(-hx,  hy, -hz);

    glNormal3f(1,0,0);
    glVertex3f(hx, -hy, -hz); glVertex3f(hx,  hy, -hz); glVertex3f(hx,  hy,  hz); glVertex3f(hx, -hy,  hz);
    glEnd();
}

// gambar meja
void drawTable() {
    glPushMatrix();

    glTranslatef(table_tx, table_ty, table_tz);

    glPushMatrix();
        glTranslatef(0.0f, 0.0f, 6.0f); 
        glScalef(12.0f, 6.0f, 1.0f);
        glMaterialfv(GL_FRONT, GL_AMBIENT_AND_DIFFUSE, (GLfloat[]){0.76f,0.54f,0.34f,1.0f});
        drawBox(1.0f, 1.0f, 1.0f); 
    glPopMatrix();

      // untuk kaki meja
    glMaterialfv(GL_FRONT, GL_AMBIENT_AND_DIFFUSE, (GLfloat[]){0.5f,0.35f,0.2f,1.0f});
    float leg_x = 5.0f, leg_y = 2.0f;
    float leg_w = 0.6f, leg_h = 6.0f;
    glPushMatrix(); glTranslatef(-leg_x, -leg_y, leg_h/2.0f); drawBox(leg_w, leg_w, leg_h); glPopMatrix();
    glPushMatrix(); glTranslatef( leg_x, -leg_y, leg_h/2.0f); drawBox(leg_w, leg_w, leg_h); glPopMatrix();
    glPushMatrix(); glTranslatef(-leg_x,  leg_y, leg_h/2.0f); drawBox(leg_w, leg_w, leg_h); glPopMatrix();
    glPushMatrix(); glTranslatef( leg_x,  leg_y, leg_h/2.0f); drawBox(leg_w, leg_w, leg_h); glPopMatrix();

    glPopMatrix();
}

// gambar kursi
void drawChair() {
    glPushMatrix();
     //kursi untuk translasi
    glTranslatef(chair_tx, chair_ty, chair_tz);

      // bagian tempat duduk
    glPushMatrix();
        glTranslatef(0.0f, 0.0f, 4.0f);
        glMaterialfv(GL_FRONT, GL_AMBIENT_AND_DIFFUSE, (GLfloat[]){0.64f,0.4f,0.25f,1.0f});
        drawBox(4.0f, 4.0f, 0.6f);
    glPopMatrix();

      // untuk sandaran
    glPushMatrix();
        glTranslatef(0.0f, -1.8f, 7.5f);
        glMaterialfv(GL_FRONT, GL_AMBIENT_AND_DIFFUSE, (GLfloat[]){0.55f,0.35f,0.22f,1.0f});
        drawBox(4.0f, 0.6f, 6.0f);
    glPopMatrix();

      // untuk kaki kursi
    float leg_w = 0.35f, leg_h = 4.0f;
    glMaterialfv(GL_FRONT, GL_AMBIENT_AND_DIFFUSE, (GLfloat[]){0.35f,0.22f,0.12f,1.0f});
    glPushMatrix(); glTranslatef(-1.5f, -1.5f, leg_h/2.0f); drawBox(leg_w, leg_w, leg_h); glPopMatrix();
    glPushMatrix(); glTranslatef( 1.5f, -1.5f, leg_h/2.0f); drawBox(leg_w, leg_w, leg_h); glPopMatrix();
    glPushMatrix(); glTranslatef(-1.5f,  1.5f, leg_h/2.0f); drawBox(leg_w, leg_w, leg_h); glPopMatrix();
    glPushMatrix(); glTranslatef( 1.5f,  1.5f, leg_h/2.0f); drawBox(leg_w, leg_w, leg_h); glPopMatrix();
    glPopMatrix();
}

// fungsi gambar objek di dalam ruangan
void drawSceneObjects() {
    float wall_y = FLOOR_Y_MAX - 0.1f; 

    // papan tulis
    float board_w = 16.0f; 
    float board_h = 16.0f; 
    float board_cx = -8.0f;
    float board_z = 25.0f;
    drawChalkboard(board_cx, wall_y, board_z, board_w, board_h); 

    // bingkai foto
    float frame_w = 6.0f, frame_h = 6.0f; 
    float x_col1 = 7.0f; 
    float x_col2 = 17.0f; 

    drawFrame(x_col1, wall_y, 30.0f, frame_w, frame_h); 
    drawFrame(x_col1, wall_y, 15.0f, frame_w, frame_h);  
    drawFrame(x_col2, wall_y, 40.0f, frame_w, frame_h);
    drawFrame(x_col2, wall_y, 25.0f, frame_w, frame_h);
}

void display(){
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    float camX = cam_dist * sinf(cam_angle_y * M_PI/180.0f) * cosf(cam_angle_x * M_PI/180.0f);
    float camY = cam_dist * cosf(cam_angle_y * M_PI/180.0f) * cosf(cam_angle_x * M_PI/180.0f);
    float camZ = cam_dist * sinf(cam_angle_x * M_PI/180.0f);
    
    float targetX = 0.0f;
    float targetY = 0.0f;
    float targetZ = CEIL_Z / 2.0f; 

    float cam_offsetX = 0.0f;
    float cam_offsetY = FLOOR_Y_MIN - 20.0f; 
    float cam_offsetZ = targetZ;

    gluLookAt(camX + cam_offsetX, camY + cam_offsetY, camZ + cam_offsetZ,
        targetX, targetY, targetZ,  
        0.0f, 0.0f, 1.0f);

    glLightfv(GL_LIGHT0, GL_POSITION, light_pos);

    drawFloorAndCeiling();
    drawWalls();
    drawSceneObjects();
    
    drawTable();
    drawChair();

    glDisable(GL_LIGHTING);
    glEnable(GL_LIGHTING);

    glutSwapBuffers();
}

void reshape(int w, int h){
    if (h==0) h =1;
    float aspect = (float)w/(float)h;
    glViewport(0,0,w,h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(60.0f, aspect, 1.0f, 1000.0f);
    glMatrixMode(GL_MODELVIEW);
}

void keyboard(unsigned char key, int x, int y){
    float step = 1.0f;
    switch(key){
        case 27: exit(0); break;
        case '+': cam_dist -= 5.0f; if (cam_dist < 10.0f) cam_dist = 10.0f; break;
        case '-': cam_dist += 5.0f; break;
        case 'r': resetPositions(); break;

        //kontrol untuk translasi kursi
        case 'w' : chair_ty += step; break;
        case 's' : chair_ty -= step; break;
        case 'a' : chair_tx -= step; break;
        case 'd' : chair_tx += step; break;
        default: break;
    }
    glutPostRedisplay();
}

//translasi untuk meja
void specialKeys(int key, int x, int y){
    float step = 1.0f;
    switch(key){
        case GLUT_KEY_LEFT: table_tx -= step; break; 
        case GLUT_KEY_RIGHT: table_tx += step; break; 
        case GLUT_KEY_UP: table_ty += step; break; 
        case GLUT_KEY_DOWN: table_ty -= step; break;
        default: break;
    }
    glutPostRedisplay();
}

void mouseButton(int button, int state, int x, int y){
    if (button == GLUT_LEFT_BUTTON){
        if(state == GLUT_DOWN){
            mouse_left_down = true;
            last_mouse_x = x; last_mouse_y = y;
        }else{
            mouse_left_down = false;
        }
    }
}

void mouseMotion(int x, int y){
    if (!mouse_left_down) return;
    int dx = x - last_mouse_x;
    int dy = y - last_mouse_y;
    last_mouse_x = x; last_mouse_y = y;
    cam_angle_y += dx * 0.5f;
    cam_angle_x += dy * 0.5f;
    if (cam_angle_x > 89.0f) cam_angle_x = 89.0f;
    if (cam_angle_x < -89.0f) cam_angle_x = -89.0f;
    glutPostRedisplay();
}

void initGL(){
    glEnable(GL_DEPTH_TEST);
    glShadeModel(GL_SMOOTH);
    glEnable(GL_NORMALIZE);

    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
    glLightfv(GL_LIGHT0, GL_AMBIENT, ambient);
    glLightfv(GL_LIGHT0, GL_DIFFUSE, diffuse);
    glLightfv(GL_LIGHT0, GL_SPECULAR, specular);

    GLfloat mat_spec[] = {0.3f,0.3f,0.3f,1.0f};
    glMaterialfv(GL_FRONT, GL_SPECULAR, mat_spec);
    glMaterialf(GL_FRONT, GL_SHININESS, 20.0f);

    //latar belakang sketsa
    glClearColor(0.8f, 0.9f, 1.0f, 1.0f); 
}

int main(int argc, char** argv){
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGBA | GLUT_DEPTH);
    glutInitWindowSize(1200, 800);
    glutCreateWindow("Ruang Kelas - Grafika Komputer");

    initGL();
    resetPositions(); 

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutKeyboardFunc(keyboard);
    glutSpecialFunc(specialKeys); 
    glutMouseFunc(mouseButton);
    glutMotionFunc(mouseMotion);

    glutMainLoop();
    return 0;
}