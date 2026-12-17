#include <iostream>
#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <math.h>
#include <glm/glm.hpp>
#include <glm/gtx/matrix_transform_2d.hpp>

#include "../src_utils/utils.h"

using namespace std;
int direction = 1;
float speed = 1;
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
	if(key == GLFW_KEY_R && action == GLFW_PRESS)
	{
		direction = direction *-1;
	}
	if(key == GLFW_KEY_UP && action == GLFW_PRESS)
	{

		speed -= 0.2;
		if(speed < 0.1f)
			speed = 0.1f;
	}
	if(key == GLFW_KEY_DOWN && action == GLFW_PRESS)
	{
		speed += 0.2;
		if(speed>2 )
			speed=2;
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
unsigned int shader_program;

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
GLfloat uvs[] =
{
	0,0, 0,1, 1,1, 1,0,
	0,0, 0,1, 1,1, 1,0,
	0,0, 0,1, 1,1, 1,0,
	0,0, 0,1, 1,1, 1,0,
	0,0, 0,1, 1,1, 1,0,
	0,0, 0,1, 1,1, 1,0,

};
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
void init()
{

	/* Barva pozadí */
	glClearColor(0.1, 0.1, 0.15, 1);

	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();
	makeFrustum(45, 1280.0 / 720, 0.1, 1000);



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


	static const char * vertex_shader_source = R"###(
	    #version 120

	    varying vec3 color;
	    varying vec2 uv;

	    void main()
	    {
		gl_Position = gl_ModelViewProjectionMatrix * gl_Vertex;
		color = gl_Color.rgb;
		uv = gl_MultiTexCoord0.xy;
	    }
	)###";

	static const char * fragment_shader_source = R"###(
	    #version 120

	    varying vec3 color;
	    varying vec2 uv;

	    uniform float angle = 0;

	    void main()
	    {
		float dist_from_center = max(abs(uv.x - 0.5), abs(uv.y - 0.5)); //length(vec2(0.5, 0.5) - uv) / (sqrt(2) * 0.5);
		float wave_coef = sin(dist_from_center * 6.28 * 10 + angle / 360.0 * 6.28 * 4) / 2.0 + 0.5;
		wave_coef *= wave_coef;

		gl_FragColor = vec4(color*5 * wave_coef + (1.0 - color) * (0.24 - wave_coef), 1);
	    }
	)###";


	/* Nejprve zkompilujeme vertex shader. */
	GLuint vertex_shader = glCreateShader(GL_VERTEX_SHADER);
	glShaderSource(vertex_shader, 1, &vertex_shader_source, NULL);
	glCompileShader(vertex_shader);

	int res;
	glGetShaderiv(vertex_shader, GL_COMPILE_STATUS, &res);
	if(res == 0)
	{
		int len;
		char msg[1024];
		glGetShaderInfoLog(vertex_shader, 1024, &len, msg);

		cout << "Shader compilation error:" << endl;
		cout << msg << endl;
	}

	/* Potom zkompilujeme fragment shader. */
	GLuint fragment_shader = glCreateShader(GL_FRAGMENT_SHADER);
	glShaderSource(fragment_shader, 1, &fragment_shader_source, NULL);
	glCompileShader(fragment_shader);

	glGetShaderiv(fragment_shader, GL_COMPILE_STATUS, &res);
	if(res == 0)
	{
		int len;
		char msg[1024];
		glGetShaderInfoLog(fragment_shader, 1024, &len, msg);

		cout << "Shader compilation error:" << endl;
		cout << msg << endl;
	}



	/* Když máme oba shadery přeložené, spojíme je do jednoho shader programu. */
	shader_program = glCreateProgram();
	glAttachShader(shader_program, vertex_shader);
	glAttachShader(shader_program, fragment_shader);
	glLinkProgram(shader_program);

	glGetProgramiv(shader_program, GL_LINK_STATUS, &res);
	if(res == 0)
	{
		int len;
		char msg[1024];
		glGetProgramInfoLog(shader_program, 1024, &len, msg);

		cout << "Shader linking error:" << endl;
		cout << msg << endl;
	}

	glValidateProgram(shader_program);
	glGetProgramiv(shader_program, GL_LINK_STATUS, &res);

	if(res == 0)
	{
		int len;
		char msg[1024];
		glGetProgramInfoLog(shader_program, 1024, &len, msg);

		cout << "Shader validation error:" << endl;
		cout << msg << endl;
	}




	/* Nezapomeň uklidit a to třeba i dynamické proměnné při načítání shaderů ze souboru. */
	glDeleteShader(vertex_shader);
	glDeleteShader(fragment_shader);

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
 *	glTranslated(0,0,-10);

 *
 *
*/

//cx+ r*sin(0)
//int x = 10t -5;
float alpha = 0;
double distanceTravelled = 0;

void render(double dt)
{
	glMatrixMode(GL_MODELVIEW);
	glLoadIdentity();

	const double width = 11.2;
	const double height = 5.4;
	const double perimeter = 2 * (width + height);

	// Distance along the rectangle, independent of FPS.
	distanceTravelled = fmod(distanceTravelled + direction * 10.0 * dt / speed, perimeter);
	if (distanceTravelled < 0)
		distanceTravelled += perimeter;

	double x, y, angle;
	if (distanceTravelled < width)
	{
		// Top left -> top right
		double t = distanceTravelled / width;
		x = -width / 2 + width * t;
		y = height / 2;
		angle = 90 * t;
	}
	else if (distanceTravelled < width + height)
	{
		// Top right -> bottom right
		double t = (distanceTravelled - width) / height;
		x = width / 2;
		y = height / 2 - height * t;
		angle = 90 + 90 * t;
	}
	else if (distanceTravelled < 2 * width + height)
	{
		// Bottom right -> bottom left
		double t = (distanceTravelled - width - height) / width;
		x = width / 2 - width * t;
		y = -height / 2;
		angle = 180 + 90 * t;
	}
	else
	{
		// Bottom left -> top left
		double t = (distanceTravelled - 2 * width - height) / height;
		x = -width / 2;
		y = -height / 2 + height * t;
		angle = 270 + 90 * t;
	}

	// Translate first, then rotate around the cube's own center.
	glTranslated(x, y, -11.2);
	glRotated(-angle, 0, 0, 1);

	alpha += 1;
	glDepthFunc(GL_LEQUAL);
	glEnable(GL_DEPTH_TEST);


	//glBegin(GL_LINE_STRIP);

	//glMatrixMode(GL_MODELVIEW);
	//glRotated(0.99,0,0,0);
	//glLoadIdentity();
	/*
	glBegin(GL_LINE_STRIP);
	int r = 200;
	int x = 640;
	int y = 360;


	for(int z = 0;z <r;z++)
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


	glEnd();
glEnd();



	}*/

	glEnableClientState(GL_VERTEX_ARRAY);
	glEnableClientState(GL_COLOR_ARRAY);
	glEnableClientState(GL_TEXTURE_COORD_ARRAY);

	glVertexPointer(3, GL_FLOAT, 0, vertices);
	glColorPointer(3, GL_FLOAT, 0, colors);
	glTexCoordPointer(2,GL_FLOAT,0,uvs);

	glUseProgram(shader_program);

	glDrawElements(GL_QUADS,sizeof(indices)/sizeof(indices[0]),GL_UNSIGNED_INT,indices);

	glUseProgram(0);

	glDisableClientState(GL_COLOR_ARRAY);
	glDisableClientState(GL_VERTEX_ARRAY);
	glDisableClientState(GL_TEXTURE_COORD_ARRAY);

	/* Před prací s uniform nazapomenout na use shaderu. */
	glUseProgram(shader_program);

	/* Zeptáme se, kde v paměti shaderu proměnná leží. */
	unsigned int location;
	location = glGetUniformLocation(shader_program, "angle");

	/* A potom do ni pošleme hodnotu z C++ proměnné. */
	glUniform1f(location, alpha*10);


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

			*/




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

	/*
	 *cx +r*cos(0)
	 *
	 *
	 *
	 *
	*/
	
	glfwDestroyWindow(glfw_window);
	glfw_window = NULL;
	
	glfwTerminate();
	
	cout << "Finished." << endl;
	return 0;
}
