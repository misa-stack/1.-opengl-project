#include <iostream>
#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <math.h>
#include <glm/glm.hpp>
#include <glm/gtx/matrix_transform_2d.hpp>

#include "../src_utils/utils.h"

using namespace std;

GLFWwindow * glfw_window = NULL;
bool keep_running = true;

void glfw_error_callback(int error, const char * description)
{
	cout << "GLFW error " << error << ": " << description << endl;
}

void glfw_key_callback(GLFWwindow * window, int key, int scancode, int action, int mods)
{
	if (key == GLFW_KEY_ESCAPE && action == GLFW_PRESS)
	{
		keep_running = false;
	}
}

void glfw_mouse_click_callback(GLFWwindow * window, int button, int action, int mods)
{

}

void glfw_mouse_move_callback(GLFWwindow * window, double xpos, double ypos)
{

}

bool createWindow(int width, int height, string title, bool vsync, bool core = true)
{
	if (glfw_window) return false;
	if (!glfwInit()) return false;
	
	glfwSetErrorCallback(glfw_error_callback);

	if(core)
	{
		glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
		glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 2);
		glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
	}

	// create window using GLFW
	if (!(glfw_window = glfwCreateWindow(width, height, title.c_str(), NULL, NULL)))
	{
		glfwTerminate();
		return false;
	}
	
	cout << "GLFW " << glfwGetVersionString() << endl;
	
	glfwSetKeyCallback(glfw_window, glfw_key_callback);
	glfwSetMouseButtonCallback(glfw_window, glfw_mouse_click_callback);
	glfwSetCursorPosCallback(glfw_window, glfw_mouse_move_callback);
	
	glfwMakeContextCurrent(glfw_window);
	
	if (vsync) glfwSwapInterval(1); // <-- VSYNC on
	
	cout << "OpenGL version: " << glGetString(GL_VERSION) << endl;
	cout << "Renderer: " << glGetString(GL_RENDERER) << endl;
	cout << "Vendor: " << glGetString(GL_VENDOR) << endl;
	cout << "Shading language: " << glGetString(GL_SHADING_LANGUAGE_VERSION) << endl;
	
	// load OpenGL functions using GLEW
	if (glewInit() != GLEW_OK)
	{
		glfwDestroyWindow(glfw_window);
		glfw_window = NULL;
		glfwTerminate();
	}
	
	cout << "GLEW" << endl;
	
	return true;
}

void init()
{
	/* Barva pozadí */
	glClearColor(0.1, 0.1, 0.15, 1);

	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();
	makeFrustum(45, 1280.0 / 720, 0.1, 1000);

}



void bod(int x, int y, int z)
{
	const double angleX = 0.0;
	const double angleY = 0.0;
	const double angleZ = 0.0;
	const double pi = 3.14159265358979323846;
	const double radiansX = angleX * pi / 180.0;
	const double radiansY = angleY * pi / 180.0;
	const double radiansZ = angleZ * pi / 180.0;

	const double yAfterX = y * cos(radiansX) - z * sin(radiansX);
	const double zAfterX = y * sin(radiansX) + z * cos(radiansX);
	const double xAfterY = x * cos(radiansY) + zAfterX * sin(radiansY);
	const double zAfterY = -x * sin(radiansY) + zAfterX * cos(radiansY);
	const double rotatedX = xAfterY * cos(radiansZ) - yAfterX * sin(radiansZ);
	const double rotatedY = xAfterY * sin(radiansZ) + yAfterX * cos(radiansZ);

	//	glVertex2i(static_cast<int>(rotatedX*200/(500-zAfterY)) +640,static_cast<int>(rotatedY*200/(500-zAfterY)) +360);
	glVertex3f(x, y, z+1);
}
/*
 *
 * x=x *200/(400-hloubka)
 * y=y *200(400-hloubka)
 *
 *
 *
 *
*/


float alpha = 0;


void render(double dt)
{

	glMatrixMode(GL_MODELVIEW);
	glLoadIdentity();


	glTranslated(0,0,-10);
	glRotated(alpha,1,1,0);
	alpha += 1;
	glDepthFunc(GL_LEQUAL);
	glEnable(GL_DEPTH_TEST);

	//glBegin(GL_LINE_STRIP);

	//glMatrixMode(GL_MODELVIEW);
	//glRotated(0.99,0,0,0);
	//glLoadIdentity();

	glBegin(GL_LINE_STRIP);
	int r = 200;
	int x = 640;
	int y = 360;


	/*for(int z = 0;z <r;z++)
	{
		glColor3ub(255, 0, 0);
		glVertex2i(x+z, y);
		glVertex2i(x+z, y-sqrt(r*r-z*z));
		glVertex2i(x-z, y);
		glVertex2i(x-z, y-sqrt(r*r-z*z));
		glVertex2i(x-z, y);
		glVertex2i(x-z, y+sqrt(r*r-z*z));
		glVertex2i(x+z, y);
		glVertex2i(x+z, y+sqrt(r*r-z*z));
		/*
	    cara(x+z,y,x+z,y-sqrt(r*r-z*z));
	    cara(x-z,y,x-z,y-sqrt(r*r-z*z));
	    cara(x-z,y,x-z,y+sqrt(r*r-z*z));
	    cara(x+z,y,x+z,y+sqrt(r*r-z*z));

	}*/

	glEnd();

	GLfloat vertices[]=
	{
		1,1,1,
		1,-1,1,
		-1,-1,1,
		-1,1,1,

		1,1,-1,
		1,-1,-1,
		-1,-1,-1,
		-1,1,-1,

		1,1,1,
		1,1,-1,
		1,-1,-1,
		1,-1,1,

		-1,1,1,
		-1,1,-1,
		-1,-1,-1,
		-1,-1,1,

		1,-1,1,
		1,-1,-1,
		-1,-1,-1,
		-1,-1,1,

		1,1,1,
		1,1,-1,
		-1,1,-1,
		-1,1,1,



	};
	GLint indices[]=
	{
		0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,
	};
	/*
glVertex3f(1,1,1);
	glVertex3f(1,-1,1);
	glVertex3f(-1,-1,1);
	glVertex3f(-1,1,1);

	glColor3f(0, 0, 1);
	glVertex3f(1,1,-1);
	glVertex3f(1,-1,-1);
	glVertex3f(-1,-1,-1);
	glVertex3f(-1,1,-1);



	glColor3f(0.5,0.5,0);
	glVertex3f(1,1,1);
	glVertex3f(1,1,-1);
	glVertex3f(1,-1,-1);
	glVertex3f(1,-1,1);

	glColor3f(1,0,0);
	glVertex3f(-1,1,1);
	glVertex3f(-1,1,-1);
	glVertex3f(-1,-1,-1);
	glVertex3f(-1,-1,1);


	glColor3f(0, 1, 0);
	glVertex3f(1,-1,1);
	glVertex3f(1,-1,-1);
	glVertex3f(-1,-1,-1);
	glVertex3f(-1,-1,1);

	glColor3f(1,0,1);
	glVertex3f(1,1,1);
	glVertex3f(1,1,-1);
	glVertex3f(-1,1,-1);
	glVertex3f(-1,1,1);
*/
	GLfloat colors[] =
	{
		0,0,0,
		0,0,0,
		0,0,0,
		0,0,0,

		0,0,1,
		0,0,1,
		0,0,1,
		0,0,1,

		0.5,0.5,0,
		0.5,0.5,0,
		0.5,0.5,0,
		0.5,0.5,0,

		1,0,0,
		1,0,0,
		1,0,0,
		1,0,0,

		0,1,0,
		0,1,0,
		0,1,0,
		0,1,0,

		1,0,1,
		1,0,1,
		1,0,1,
		1,0,1,



	};


	glEnableClientState(GL_VERTEX_ARRAY);
	glEnableClientState(GL_COLOR_ARRAY);

	glVertexPointer(3, GL_FLOAT, 0, vertices);
	glColorPointer(3, GL_FLOAT, 0, colors);
	glDrawElements(GL_QUADS,sizeof(indices)/sizeof(indices[0]),GL_UNSIGNED_INT,indices);

	glDisableClientState(GL_COLOR_ARRAY);
	glDisableClientState(GL_VERTEX_ARRAY);



			/*
			bod(1,1,1);
			bod(-1,1,1);
			bod(-1,-1,1);
			bod(1,-1,1);
			bod(1,1,1);
			bod(1,1,-1);
			bod(-1,1,-1);
			bod(-1,-1,-1);
			bod(1,-1,-1);
			bod(1,1,-1);
			*/
			glEnd();
			glBegin(GL_TRIANGLES);
			glColor3f(0,0,0);

			glVertex3f(1,1,1);
			glVertex3f(-1,1,1);
			glVertex3f(0,2,0);

			glColor3f(0, 0, 1);
			glVertex3f(1,1,-1);
			glVertex3f(-1,1,-1);
			glVertex3f(0,2,0);

			glColor3f(1, 0, 0);
			glVertex3f(-1,1,1);
			glVertex3f(-1,1,-1);
			glVertex3f(0,2,0);

			glColor3f(0.5,0.5,0);
			glVertex3f(1,1,1);
			glVertex3f(1,1,-1);
			glVertex3f(0,2,0);



glEnd();





}

int main()
{
	if(!createWindow(1280, 720, "OpenGL", true, false)) return -1;
	
	init();
	
	/* Hlavní smyčka */
	double delta = 0;
	double old_time = glfwGetTime();
	double total_time = 0;
	int ticks = 0;
	double max_delta = 0;
	while (keep_running && !glfwWindowShouldClose(glfw_window))
	{
		// process input
		glfwPollEvents();
		
		// render frame
		glClearColor(255,255,255,0);
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
		render(delta);
		glfwSwapBuffers(glfw_window);
		
		// measure how long it took
		double new_time = glfwGetTime();
		delta = new_time - old_time;
		old_time = new_time;
		
		ticks++;
		total_time += delta;
		
		if(delta > max_delta)
			max_delta = delta;
		
		// write out FPS
		if(total_time > 3.0)
		{
			double fps = ticks / total_time;
			cout << "FPS: " << fps << " (" << (total_time / ticks * 100) << " ms), max " << (max_delta * 100) << " ms" << endl;
			
			total_time = 0;
			ticks = 0;
			max_delta = 0;
		}
	}
	
	glfwDestroyWindow(glfw_window);
	glfw_window = NULL;
	
	glfwTerminate();
	
	cout << "Finished." << endl;
	return 0;
}
