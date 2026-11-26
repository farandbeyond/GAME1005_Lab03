class Demo
{
public:
	virtual void Load(S3D_Renderer* renderer) {}
	virtual void Unload(S3D_Renderer* renderer) {}

	virtual void Update(S3D_Renderer* renderer) {}
	virtual void Draw(S3D_Renderer* renderer) {}
};

// Screen-space gradient
class Demo1 : public Demo
{
public:
	void Update(S3D_Renderer* renderer) final
	{
		float t = sinf(GetTime()) * 0.5f + 0.5f;
		//Color color = WHITE;
		//color.g++; // "Overflow"  -- wraps from highest (255) to lowest (0)
		//color.g--; // "Underflow" -- wraps from lowest (0) to 255 (highest)
		// If you pass a value less than 0.0 or greater than 1.0 to ColorFromNormalized, expect problems!
		for (int x = 0; x < renderer->width; x++)
		{
			for (int y = 0; y < renderer->height; y++)
			{
				float u = x / (float)(renderer->width  - 1);
				float v = y / (float)(renderer->height - 1);
				Color color = ColorFromNormalized({ u, v, t, 1.0f });
				S3D_SetPixelColor(renderer->color_buffer, x, y, color);
			}
		}
	}
};

// NDC circle
class Demo2 : public Demo
{
public:
	void Update(S3D_Renderer* renderer) final
	{
		for (int x = 0; x < renderer->width; x++)
		{
			for (int y = 0; y < renderer->height; y++)
			{
				float u = x / (float)(renderer->width - 1);
				float v = y / (float)(renderer->height - 1);
				Vector3 ndc = S3D_ScreenToNDC(renderer, { x, y }); // [-1..1]

				// Visualize how S3D_ScreenToNDC transforms uvs to screen centre
				//ndc = Vector3Clamp(ndc, Vector3Zeros, Vector3Ones);
				//Color color = ColorFromNormalized({ ndc.x, ndc.y, 0.0f, 1.0f });

				// ColorFromNormalized will overflow unless we clamp!
				float d = Vector3Length(ndc);
				d = fminf(d, 1.0f);
				Color color = ColorFromNormalized({ d, d, d, 1.0f });
				S3D_SetPixelColor(renderer->color_buffer, x, y, color);
			}
		}
	}
};

class Demo3 : public Demo
{
public:
	//screen size: 0,0 to 768,768
	int lineXRow = 100;
	int lineYCol = 56;

	int middleRectWidth = 50;
	int middleRectHeight = 25;

	int mouseCircleRadius = 10;
	//S3D_Rectangle fillRect = {Vector2i(50, 50), Vector2i(300, 300)};
	//S3D_Rectangle strokeRect = { Vector2i(500, 500), Vector2i(600, 700) };

	void Update(S3D_Renderer* renderer) final
	{
		S3D_ClearColor(renderer, BLACK);

		//S3D_SetPixelColor(renderer->color_buffer, 800, 800, RED);

		//debug code; now for the real lab
		////the -1 is needed to remain inbounds
		//S3D_DrawLineX(renderer, lineXRow, 0, renderer->width - 1, RED);
		//S3D_DrawLineY(renderer, lineYCol, 0, renderer->height - 1, GREEN);

		//S3D_DrawLine(renderer, 0, 0, renderer->width - 1, renderer->height / 2, YELLOW);

		//S3D_DrawRectangle(renderer, fillRect, ORANGE);
		//S3D_DrawRectangleLines(renderer, strokeRect, BLUE);

		//a border around the screen, using DrawRectangleLines
		S3D_DrawRectangleLines(renderer, {Vector2i(0,0), Vector2i(renderer->width-1, renderer->height-1)}, YELLOW);

		//a Horizontal and Vertical line using DrawLine X/Y
		//the -1 is needed to remain inbounds
		S3D_DrawLineX(renderer, lineXRow, 0, renderer->width - 1, RED);
		S3D_DrawLineY(renderer, lineYCol, 0, renderer->height - 1, GREEN);

		//a rectangle in the center of the screen with DrawRectangle
		Vector2 middleRectCenter = { renderer->width / 2, renderer->height / 2 };
		S3D_Rectangle middleRect = { Vector2i(middleRectCenter.x - middleRectWidth, middleRectCenter.y - middleRectHeight), Vector2i(middleRectCenter.x + middleRectWidth, middleRectCenter.y + middleRectHeight) };
		S3D_DrawRectangle(renderer, middleRect, ORANGE);

		//outline the above rectangle with drawrectanglelines
		S3D_DrawRectangleLines(renderer, middleRect, WHITE);

		//a circle at your mousecursor, using drawcircle, and an outline
		Vector2i mousePosition = S3D_GetMousePosition(renderer);
		//y is inverted from how I first expected; this was explained to me
		//mousePosition.y = renderer->height - mousePosition.y;
		//S3D_ClampToScreen(renderer, mousePosition);

		//clamp mousePosition into the screen based on Radius
		Vector2i clampedMousePosition = mousePosition;
		Vector2i min = { mouseCircleRadius, mouseCircleRadius };
		Vector2i max = { renderer->width - 1 - mouseCircleRadius, renderer->height - 1 - mouseCircleRadius };
		clampedMousePosition.x = clampedMousePosition.x < min.x ? min.x : clampedMousePosition.x;
		clampedMousePosition.x = clampedMousePosition.x > max.x ? max.x : clampedMousePosition.x;
		clampedMousePosition.y = clampedMousePosition.y < min.y ? min.y : clampedMousePosition.y;
		clampedMousePosition.y = clampedMousePosition.y > max.y ? max.y : clampedMousePosition.y;


		//if (S3D_CheckScreenContainsCircle(renderer, mousePosition.x, mousePosition.y, mouseCircleRadius)) {
		S3D_DrawCircle(renderer, clampedMousePosition.x, clampedMousePosition.y, mouseCircleRadius, PURPLE);
		S3D_DrawCircleLines(renderer, clampedMousePosition.x, clampedMousePosition.y, mouseCircleRadius, LIGHTGRAY);
		//}

		//a line, connecting the circle and the rectangle
		//S3D_Rectangle lineCheckRect;// = { Vector2i(middleRectCenter.x, middleRectCenter.y), Vector2i(mousePosition.x, mousePosition.y) };
		//lineCheckRect.min.x = (middleRectCenter.x < mousePosition.x) ? middleRectCenter.x : mousePosition.x;
		//lineCheckRect.min.y = (middleRectCenter.y < mousePosition.y) ? middleRectCenter.y : mousePosition.y;

		//lineCheckRect.max.x = (middleRectCenter.x > mousePosition.x) ? middleRectCenter.x : mousePosition.x;
		//lineCheckRect.max.y = (middleRectCenter.y > mousePosition.y) ? middleRectCenter.y : mousePosition.y;
		
		//if (S3D_CheckScreenContainsRec(renderer, lineCheckRect)) {
			//uncomment this line for some fun line dancing, courtesy of tan(theta)
		//S3D_DrawLine(renderer, lineCheckRect.min.x, lineCheckRect.min.y, lineCheckRect.max.x, lineCheckRect.max.y, BROWN);
		S3D_DrawLine(renderer, middleRectCenter.x, middleRectCenter.y, mousePosition.x, mousePosition.y, BROWN);
		//}
	}
};

class Demo4 : public Demo{
public:
	std::vector<Vector3> triangle_vertices;
	std::vector<Vector3> plane_vertices;
	std::vector<uint16_t> plane_indices;

	S3D_Mesh sphere;

	int rotAngleDegrees = 0;

	void Load(S3D_Renderer* renderer) final {
		TraceLog(LOG_INFO, "RENDER THIS SPHERE!!!");

		triangle_vertices.resize(3);
		triangle_vertices[0] = { 0.0f, 0.5f, 0.0f };
		triangle_vertices[1] = { -0.5f, -0.5f, 0.0f };
		triangle_vertices[2] = { 0.5f, -0.5f, 0.0f };

		plane_vertices.resize(4);
		plane_vertices[0] = { 0.75f,  0.75f, 0.0f };	// top-right
		plane_vertices[1] = { -0.75f,  0.75f, 0.0f };	// top-left
		plane_vertices[2] = { -0.75f, -0.75f, 0.0f };	// bottom-left
		plane_vertices[3] = { 0.75f, -0.75f, 0.0f };	// bottom-right

		plane_indices.resize(6);
		plane_indices[0] = 0;
		plane_indices[1] = 1;
		plane_indices[2] = 2;
		plane_indices[3] = 0;
		plane_indices[4] = 2;
		plane_indices[5] = 3;

		S3D_LoadMeshSphere(&sphere);
		
	}
	void Update(S3D_Renderer* renderer) final {
		S3D_ClearColor(renderer, BLACK);
		//S3D_DrawTriangleWireframes(renderer, triangle_vertices[0], triangle_vertices[1], triangle_vertices[2], RED);

		//for (size_t i = 0; i < plane_indices.size(); i += 3)
		//{
		//	uint16_t index0 = plane_indices[i + 0];
		//	uint16_t index1 = plane_indices[i + 1];
		//	uint16_t index2 = plane_indices[i + 2];

		//	Vector3 ndc0 = plane_vertices[index0];
		//	Vector3 ndc1 = plane_vertices[index1];
		//	Vector3 ndc2 = plane_vertices[index2];

		//	S3D_DrawTriangleWireframes(renderer, ndc0, ndc1, ndc2, RED);
		//}
		rotAngleDegrees++;
		//Matrix sphereMatrix = MatrixRotateXYZ({0.0f, 0.0f, DEG2RAD * rotAngleDegrees});
		Matrix rotation = 
			MatrixRotateY(30.0f * DEG2RAD * GetTime()) *
			MatrixRotateX(10.0f * DEG2RAD * GetTime()) *
			MatrixScale(0.5f, 0.5f, 0.5f);

		S3D_DrawMeshWireframes(renderer, sphere, rotation, RED);
	}
};

class Demo5 : public Demo {
protected:
	struct Planet {
		float radius;
		float rotationSpeed;
		float orbitSpeed;
		Vector3 startPosition;
		Vector3 currentPosition;
		Color color;
	};
	struct Moon {
		float radius;
		float rotationSpeed;
		float orbitSpeed;
		Vector3 startPosition;
		int planetParentIndex;
		Color color;
	};
	
	Planet planets[9];
	Moon moons[3];
	S3D_Mesh sphere;

	S3D_Camera camera;
public:
	void Load(S3D_Renderer* renderer) final {
		
		S3D_LoadMeshSphere(&sphere);
		//proj = MatrixOrtho(-10.0, 10.0, -10.0, 10.0, -10.0, 10.0);
		camera = S3D_Camera();
		
		S3D_CameraLookAt(&camera, { 75, 60, 45 }, Vector3Zeros, Vector3UnitY);
		S3D_CameraPerspective(&camera, 90.0f, renderer->width / (float)renderer->height, 0.01f, 1000.0f);

		Planet sun;
		sun.radius = 5.0f;
		sun.rotationSpeed = 1.0 / 48.0;
		sun.orbitSpeed = 0;
		sun.startPosition = Vector3(0, 0, 0);
		sun.color = ORANGE;

		Planet mercury;
		mercury.radius = 0.5f;
		mercury.rotationSpeed = 1.0 / 117.0;
		mercury.orbitSpeed = 1.0f / 0.5f;
		mercury.startPosition = Vector3(10, 0, 0);
		mercury.color = RED;

		Planet venus;
		venus.radius = 1.0f;
		venus.rotationSpeed = 1.0 / 486.0;
		venus.orbitSpeed = 1.0f / 0.8f;
		venus.startPosition = Vector3(20, 0, 0);
		venus.color = YELLOW;

		Planet earth;
		earth.radius = 2.0f;
		earth.rotationSpeed = 1.0 / 2.0;
		earth.orbitSpeed = 1.0f;
		earth.startPosition = Vector3(30, 0, 0);
		earth.color = GREEN;

		Planet mars;
		mars.radius = 1.5f;
		mars.rotationSpeed = 1.0 / 2.2;
		mars.orbitSpeed = 1.0f / 2.0f;
		mars.startPosition = Vector3(40, 0, 0);
		mars.color = MAROON;

		Planet jupiter;
		jupiter.radius = 4.0f;
		jupiter.rotationSpeed = 1.0 / 0.8;
		jupiter.orbitSpeed = 1.0f / 11.0f;
		jupiter.startPosition = Vector3(50, 0, 0);
		jupiter.color = YELLOW;

		Planet saturn;
		saturn.radius = 3.0f;
		saturn.rotationSpeed = 1.0;
		saturn.orbitSpeed = 1.0f / 29.0f;
		saturn.startPosition = Vector3(60, 0, 0);
		saturn.color = ORANGE;

		Planet uranus;
		uranus.radius = 3.5f;
		uranus.rotationSpeed = 1.0 / 1.6;
		uranus.orbitSpeed = 1.0f / 84.0f;
		uranus.startPosition = Vector3(70, 0, 0);
		uranus.color = PURPLE;

		Planet neptune;
		neptune.radius = 5.0f;
		neptune.rotationSpeed = 1.0 / 48.0;
		neptune.orbitSpeed = 1.0f / 164.0f;
		neptune.startPosition = Vector3(80, 0, 0);
		neptune.color = BLUE;

		planets[0] = sun;
		planets[1] = mercury;
		planets[2] = venus;
		planets[3] = earth;
		planets[4] = mars;
		planets[5] = jupiter;
		planets[6] = saturn;
		planets[7] = uranus;
		planets[8] = neptune;

		Moon earthMoon;
		earthMoon.radius = 0.5f;
		earthMoon.rotationSpeed = 1.0;
		earthMoon.orbitSpeed = 1.0f;
		earthMoon.planetParentIndex = 3;
		earthMoon.startPosition = planets[earthMoon.planetParentIndex].startPosition + Vector3(5.0, 0.0, 0.0);
		earthMoon.color = WHITE;

		Moon Io;
		Io.radius = 0.75f;
		Io.rotationSpeed = 0.1;
		Io.orbitSpeed = 0.1f;
		Io.planetParentIndex = 5;
		Io.startPosition = planets[Io.planetParentIndex].startPosition + Vector3(6.0, 0.0, 0.0);
		Io.color = GOLD;

		Moon Ganymede;
		Ganymede.radius = 1.25f;
		Ganymede.rotationSpeed = 0.8;
		Ganymede.orbitSpeed = 0.6f;
		Ganymede.planetParentIndex = 5;
		Ganymede.startPosition = planets[Ganymede.planetParentIndex].startPosition + Vector3(9.0, 0.0, 0.0);
		Ganymede.color = SKYBLUE;

		moons[0] = earthMoon;
		moons[1] = Io;
		moons[2] = Ganymede;
	}
	void Update(S3D_Renderer* renderer) final {
		S3D_ClearColor(renderer, BLACK);

		S3D_CameraUpdate(&camera, 50.0f, 50.0f);
		Matrix view = S3D_CameraViewMatrix(camera);
		Matrix proj = S3D_CameraProjMatrix(camera);
		float time = GetTime();
		
		Vector3 sunPosition = planets[0].startPosition;

		for (int planet = 0; planet < std::size(planets); planet++) {
		//int planet = 0;
			Vector3 planetPosition = planets[planet].startPosition;
			Vector3 transPos = planetPosition - sunPosition;
			Matrix world =
				MatrixScale(planets[planet].radius, planets[planet].radius, planets[planet].radius) *
				MatrixRotateZ(planets[planet].rotationSpeed * time) *
				MatrixTranslate(transPos.x, transPos.y, transPos.z) *
				MatrixRotateY(planets[planet].orbitSpeed * time);

			Matrix mvp = world * view * proj;
			S3D_DrawMeshWireframes(renderer, sphere, mvp, planets[planet].color);
		}

		for (int moon = 0; moon < std::size(moons); moon++) {
			int parentPlanet = moons[moon].planetParentIndex;


			Vector3 parentPosition = planets[parentPlanet].startPosition;
			Vector3 parentTransPos = parentPosition - sunPosition;

			Vector3 planetPosition = moons[moon].startPosition;
			Vector3 orbitOrigin = planets[moons[moon].planetParentIndex].startPosition;
			Vector3 transPos = planetPosition - orbitOrigin;
			
			Matrix world =
				//moon matrix
				MatrixScale(moons[moon].radius, moons[moon].radius, moons[moon].radius) *
				MatrixRotateZ(moons[moon].rotationSpeed * time) *
				MatrixTranslate(transPos.x, transPos.y, transPos.z) *
				MatrixRotateY(moons[moon].orbitSpeed * time) *

				//parent planet position matrix
				MatrixTranslate(parentTransPos.x, parentTransPos.y, parentTransPos.z) *
				MatrixRotateY(planets[parentPlanet].orbitSpeed * time);



			Matrix mvp = world * view * proj;
			S3D_DrawMeshWireframes(renderer, sphere, mvp, moons[moon].color);
		}
	}

};