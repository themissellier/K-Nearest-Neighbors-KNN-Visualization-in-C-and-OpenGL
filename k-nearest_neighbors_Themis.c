// K nearest neighbors, Themis SELLIER

#include <GLFW/glfw3.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
//#include <GL/glut.h>
#include <math.h>

//  GLOBAL VARIABLES --------------------------------------
const int false=0;
const int true=1;

//size of window
int sizeWin_x=700;
int sizeWin_y=700;

int nb_cross = 200; //number of crosses
int nb_points = 3; //number of k nearest neighbors

//structure for the object's position
typedef struct {
    double x;
    double y;
} Pos;

//global variable for mouse position
Pos mouse = {-2, -2};


//  CROSSES MANAGEMENT ----------------------------------------
void drawCross(Pos pos){
    //draw white crosses at the position pos
    glBegin(GL_LINES);
    glColor3f(1, 1, 1);
    glVertex2f(pos.x-0.01, pos.y+0.0); // Start point of the line
    glVertex2f(pos.x+0.01, pos.y+0.0);  // End point of the line
    glEnd();

    glBegin(GL_LINES);
    glColor3f(1, 1, 1);
    glVertex2f(pos.x+0, pos.y-0.01); // Start point of the line
    glVertex2f(pos.x+0, pos.y+0.01);  // End point of the line
    glEnd();
}

void drawCrossInCircle(Pos pos){
    //permet de dessiner en orange les nb_points croix les plus proches de la derniere position cliquee de la souris
    //draw orange crosses
    glBegin(GL_LINES);
    glColor3f(1, 0.5, 0);
    glVertex2f(pos.x-0.01, pos.y+0.0); // Start point of the line
    glVertex2f(pos.x+0.01, pos.y+0.0);  // End point of the line
    glEnd();

    glBegin(GL_LINES);
    glColor3f(1, 0.5, 0);
    glVertex2f(pos.x+0, pos.y-0.01); // Start point of the line
    glVertex2f(pos.x+0, pos.y+0.01);  // End point of the line
    glEnd();
}

void randomCross(Pos* positions){
    //definit aleatoirement les positions des nb_cross croix et les entre dans le tableau de positions passe en parametre
    srand(time(NULL));

    for (int i = 0; i < nb_cross ; i++){
        positions[i].x = 2.0 * ((double)rand() / RAND_MAX) - 1.0;
        positions[i].y = 2.0 * ((double)rand() / RAND_MAX) - 1.0;
    }

}

void drawRandomCross(Pos* positions){
    //dessine toutes les croix entrees dans le tableau positions en blanc
    for (int i = 0; i < nb_cross ; i++){
        drawCross(positions[i]);
    }
}

//  GESTION DES INTERACTIONS -----------------------------------
void drawCircle(double cx, double cy, double radius) {
    //dessine un cercle a la position (cx,cy) de rayon radius et en blanc
    int nbSegments = 100;//nombre de segments pour dessiner un cercle a partir de lignes droites
    glBegin(GL_LINE_LOOP);//cette partie permet de dessiner tous les segments our creer un cercle
    glColor3f(1, 1, 1);
    for (int i = 0; i < nbSegments; i++) {
        double angle = 2.0 * 3.1415 * (double)i / (double)nbSegments; // Angle in radians
        double x = radius * cos(angle); // Calculate the x component
        double y = radius * sin(angle); // Calculate the y component

        glVertex2f(x + cx, y + cy); // Output vertex
    }
    glEnd();
}

void mouse_button_callback(GLFWwindow* window, int button, int action, int mods)
{
  if(button==GLFW_MOUSE_BUTTON_LEFT && action==GLFW_PRESS){
    double xpos, ypos;
    glfwGetCursorPos(window, &xpos, &ypos);

    mouse.x = (xpos/sizeWin_x)*2-1; //pour passer en systeme de coordonnées openGL
    mouse.y = 1-(ypos/sizeWin_y)*2;
    }
}

void scroll_callback(GLFWwindow* window, double xoffset, double yoffset)
{
    if (yoffset < 0 && nb_points < nb_cross) {
        nb_points++;
    } else if (yoffset > 0 && nb_points > 1) {
        nb_points--;
    }
}

double distance_point_mouse(Pos point){
    return (sqrt(((point.x-mouse.x)*(point.x-mouse.x))+((point.y-mouse.y)*(point.y-mouse.y))));
}

void sort_positions_distance(Pos* positions){
    Pos temp;

    for (int i = 0; i<nb_cross; i++){
        for (int j = i+1; j<nb_cross; j++){
            if (distance_point_mouse(positions[i]) > distance_point_mouse(positions[j])){
                temp.x = positions[i].x;
                temp.y = positions[i].y;
                positions[i].x = positions[j].x;
                positions[i].y = positions[j].y;
                positions[j].x = temp.x;
                positions[j].y = temp.y;
            }
        }
    }
}

void drawLinesCross(Pos* positions){
    for (int i = 0; i<nb_points; i++){
        glBegin(GL_LINES);
        glColor3f(1, 0.5, 0);
        glVertex2f(mouse.x, mouse.y); // Start point of the line
        glVertex2f(positions[i].x, positions[i].y);  // End point of the line
        glEnd();
    }
}

// GESTION DE LA FENETRE --------------------------------------
void resize(GLFWwindow* window, int w, int h)
{
    glViewport(0,0,w,h);
    sizeWin_x = w;
    sizeWin_y = h;
}

void display(GLFWwindow* window, Pos* positions)
{
  glClearColor(0.04, 0.01, 0.4, 0.5);
  glClear(GL_COLOR_BUFFER_BIT);

  drawRandomCross(positions);

  if (mouse.x>=-1 && mouse.x<=1 && mouse.y>=-1 && mouse.y<=1){
    sort_positions_distance(positions);
    drawCircle(mouse.x,mouse.y, distance_point_mouse(positions[nb_points-1]));
    for (int i = 0; i<nb_points; i++){
       drawCrossInCircle(positions[i]);
    }
    drawLinesCross(positions);
  }
}

////////////////////////////////////////////////////////////////
//  MAIN -------------------------------------------------------
////////////////////////////////////////////////////////////////

int main(void)
{
    // au cas ou ...
  srand(time(NULL));

  // initialisation du sous-systeme graphique
  if(!glfwInit())
    return -1;

  //cree une fenetre
  GLFWwindow* window=glfwCreateWindow(sizeWin_x,sizeWin_y,"K nearest neighbors - Themis SELLIER", NULL, NULL);
  if(!window)
  {
    glfwTerminate();
    return -1;
  }

  //fenetre active
  glfwMakeContextCurrent(window);

  //preparer le dessin des croix
  Pos* positions = (Pos*)malloc(nb_cross * sizeof(Pos));
  randomCross(positions);

  glfwSetMouseButtonCallback(window,mouse_button_callback);
  glfwSetWindowSizeCallback(window, resize);
  glfwSetScrollCallback(window, scroll_callback);

  //main loop
  double speed=1./50.; //en secondes
  double last_update=glfwGetTime();
  double next_update=glfwGetTime()+speed;

  int do_redisplay=true;

  while(!glfwWindowShouldClose(window))
  {
    if(do_redisplay)
    {
      display(window, positions);
      do_redisplay=false;
      glfwSwapBuffers(window);
    }

    //process events
    glfwPollEvents();

    // animation automatique (si necessaire)
    double now = glfwGetTime();

    if(now>=next_update)
    {
      last_update=now;
      next_update=last_update+speed;
      do_redisplay=1;
    }
  }

  glfwTerminate();
  free(positions);

  return 0;
}
