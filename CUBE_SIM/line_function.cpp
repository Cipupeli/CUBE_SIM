
void line(Screen& screen, float x1, float y1, float x2, float y2)
{
	float dx = x2 - x1;
	float dy = y2 - y1;
	float length = sqrt(dx * dx + dy * dy);
	float angle = atan2(dy, dx);
	for (float i = 0; i < length; i++)
	{
		screen.pixel(
			x1 + cos(angle) * i,
			y1 + sin(angle) * i);
		/*
		float x = i;
		float y = (dy * (x - x1)) / dx + y1;   Lucreaza, dar e ceva cu scale ul, si trebuie precizat cazul cand x2-x1 = 0
		screen.pixel(x, y);
		*/
	}
}

struct vec3
{
	float x, y, z;
};

void rotate(vec3& point, float x , float y , float z ) // x, y, z sunt unghiuri de rotatie in jurul aei respective;
{
	float rad = 0;

	rad = x;
	point.y = cos(rad) * point.y - sin(rad) * point.z;
	point.z = sin(rad) * point.y + cos(rad) * point.z;

	rad = y;
	point.x = cos(rad) * point.x + sin(rad) * point.z;
	point.z = -sin(rad) * point.x + cos(rad) * point.z;

	rad = z;
	point.x = cos(rad) * point.x - sin(rad) * point.y;
	point.y = sin(rad) * point.x + cos(rad) * point.y;

}