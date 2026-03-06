#include <glut.h> //
#include <stdio.h> //for printing input/output

int ww = 600, wh = 400; //adges width and height
int xi, yi, xf, yf;

void drawLine(GLint x1, GLint y1, GLint x2, GLint y2)
{
	glPointSize(2.0);

	glBegin(GL_POINTS);

	glVertex2i(x1, y1);	//plotting the first point

	int dy=y2 - y1;
	int dx=x2 - x1;

	GLint y;
	float m = dy / (float)dx;
	float c = y1 - x1 * m;
	printf("m = %f   ,    c = %f \n", m, c);

	if (x2<x1){
	
	}
	else{
		for (GLint x = x1 + 1; x <= x2; x++) {
			y = m * x + c;
			glVertex2i(x, y);	//plotting points
		}
	}
	

	glEnd();
}

void display()
{
	drawLine(xi, yi, xf, yf);
	glFlush(); //what ever buffer called to draw object
}

void mouse(int btn, int state, int x, int y) //(left/right),(click,release),(x,y cordinates where it's happen)
{
	if (btn == GLUT_LEFT_BUTTON)
		if (state == GLUT_DOWN)
		{
			xi = x;
			yi = (wh - y);
		}
		else if (state == GLUT_UP) {
			xf = x;
			yf = (wh - y);
			glutPostRedisplay(); //redraw line as previous line also there
		}
	if (btn == GLUT_RIGHT_BUTTON) {
		glClear(GL_COLOR_BUFFER_BIT);//clear the draw line it only apear after draw a line only
		glFlush();
	}
}

void myinit()
{
	glViewport(0, 0, ww, wh);
	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();
	gluOrtho2D(0.0, (GLdouble)ww, 0.0, (GLdouble)wh);
	glMatrixMode(GL_MODELVIEW);

	glClearColor(0.0, 0.0, 1.0, 1.0);
	glColor3f(1.0, 1.0, 0.0);
	glClear(GL_COLOR_BUFFER_BIT);
}

int main(int argc, char** argv)
{
	glutInit(&argc, argv);
	glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
	glutInitWindowSize(ww, wh);
	glutCreateWindow("Lines");

	glutDisplayFunc(display); //displaying objects
	glutMouseFunc(mouse); //when ever user doing something with mouse 
	myinit();
	glutMainLoop();

	return 0;
}