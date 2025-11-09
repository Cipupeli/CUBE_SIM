#include "screen.h"
#include <SDL3/SDL.h>
#include <numeric>
#include "line_function.cpp"

using namespace std;

int main()
{
	Screen screen;

	// rand points
	/*
	for(int i = 0; i < 100; i++)
	{
		screen.pixel((float)(rand() % SCREEN_W), (float)(rand() % SCREEN_H));
	}
	*/
	//square
	/*
	line(screen, 50, 50, 250, 50);
	line(screen, 250, 50, 250, 250);
	line(screen, 250, 250, 50, 250);
	line(screen, 50, 250, 50, 50);
	*/

	vector<vec3> points
	{
		{300,300,300},
		{500,300,300},
		{500,500,300},
		{300,500,300},

		{300,300,500},
		{500,300,500},
		{500,500,500},
		{300,500,500}
	};


	//calculate centroid
	vec3 centeroid = { 0,0,0 };
	for(vec3& p : points)
	{
		centeroid.x += p.x;
		centeroid.y += p.y;
		centeroid.z += p.z;
	}

	centeroid.x /= points.size();
	centeroid.y /= points.size();
	centeroid.z /= points.size();

	vector<connection> cube_lines
	{
		{0,1},
		{1,2},
		{2,3},
		{3,0},
		{4,5},
		{5,6},
		{6,7},
		{7,4},
		{0,4},
		{1,5},
		{2,6},
		{3,7}
	};

	while(true)
	{
		for (vec3& p : points)
		{
			p.x -= centeroid.x;
			p.y -= centeroid.y;
			p.z -= centeroid.z;
			rotate(p, 0.02, 0.01, 0.04);
			p.x += centeroid.x;
			p.y += centeroid.y;
			p.z += centeroid.z;
			screen.pixel(p.x, p.y);
		}
		for(connection& l : cube_lines)
		{
			line(screen, points[l.a].x, points[l.a].y, points[l.b].x, points[l.b].y);
		}

		screen.show();
		screen.clear();
		screen.input();
	}
	return 0;
}