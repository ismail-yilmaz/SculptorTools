#include "Labyrinth.h"

using namespace Upp;

LabyrinthScene::LabyrinthScene()
: boardtiltx(0)
, boardtilty(0)
, ballrotx(0)
, ballroty(0)
, camdist(20.0f)
, camyaw(0.0f)
, campitch(1.38f)
, tiltleft(false)
, tiltright(false)
, tiltup(false)
, tiltdown(false)
, camleft(false)
, camright(false)
, zoomin(false)
, zoomout(false)
, mousedrag(false)
{
	WantFocus();
	BuildModels();
	BuildMap();
	SetTimeCallback(-16, [this] { Update(); });
}

void LabyrinthScene::BuildModels()
{
	ballmodel.Clear();
	ballmodel.SetDefaultColor(Yellow());
	ballmodel.AddSphere(0.5f, 16, 16);

	boardmodel.Clear();
	boardmodel.SetDefaultColor(LtGray());
	boardmodel.AddBox({ -10, -10, -0.5f, 10, 10, 0 });

	wallmodel.Clear();
	wallmodel.SetDefaultColor(Gray());
	wallmodel.AddBox({ -0.5f, -0.5f, -0.5f, 0.5f, 0.5f, 0.5f });

	goalmodel.Clear();
	goalmodel.SetDefaultColor(Red());
	goalmodel.AddBox({ -0.8f, -0.8f, 0, 0.8f, 0.8f, 0.2f });
}

void LabyrinthScene::BuildMap()
{
	walls.Clear();

	static const Vector<String> map = {
		"####################",
		"#S        #        #",
		"# ##### # ##### ## #",
		"# #   # #     #    #",
		"# # # ##### # #### #",
		"#   #     # #      #",
		"##### ### # ###### #",
		"#     #   #        #",
		"# ##### ##### #### #",
		"# #     #     #    #",
		"# # ##### ##### ## #",
		"# #     #   #      #",
		"# ##### ### ###### #",
		"# #     #          #",
		"# # ##### ######## #",
		"# # #     #        #",
		"# # ##### # ###### #",
		"# #       #        #",
		"# ############### G#",
		"####################"
	};

	float cellsize = 1.0f;
	float startx = 10.0f;
	float starty = 10.0f;

	int rc = map.GetCount();
	Vector<Vector<bool>> used;
	used.SetCount(rc);

	for(int r = 0; r < rc; r++) {
		const String& row = map[r];
		used[r].SetCount(row.GetCount(), false);
		for(int c = 0; c < row.GetCount(); c++) {
			float x = startx - c * cellsize - cellsize * 0.5f;
			float y = starty - r * cellsize - cellsize * 0.5f;
			if(row[c] == 'S') {
				ballpos = Point3D(x, y, 0.5f);
				ballvel = Point3D(0, 0, 0);
			}
			else
			if(row[c] == 'G')
				goalpos = Point3D(x, y, 0);
		}
	}

	for(int r = 0; r < rc; r++) {
		for(int c = 0; c < map[r].GetCount(); c++) {
			if(map[r][c] != '#' || used[r][c])
				continue;

			int w = 1;
			while(c + w < map[r].GetCount() && map[r][c + w] == '#' && !used[r][c + w])
				w++;

			int h = 1;
			while(r + h < rc && c < map[r + h].GetCount() && map[r + h][c] == '#' && !used[r + h][c])
				h++;

			if(w >= h) {
				h = 1;
				for(int dc = 0; dc < w; dc++)
					used[r][c + dc] = true;
			}
			else {
				w = 1;
				for(int dr = 0; dr < h; dr++)
					used[r + dr][c] = true;
			}

			float x1 = startx - c * cellsize;
			float x0 = x1 - w * cellsize;
			float y1 = starty - r * cellsize;
			float y0 = y1 - h * cellsize;
			walls.Add(Box3D(Point3D(x0, y0, 0.0f), Point3D(x1, y1, 1.0f)));
		}
	}
}

void LabyrinthScene::Update()
{
	float dt = 0.016f;
	float tiltspeed = 1.5f;
	float maxtilt = 0.4f;

	camyaw += (camright - camleft) * 1.5f * dt;
	camdist = clamp(camdist + (zoomout - zoomin) * 15.0f * dt, 10.0f, 50.0f);

	float tiltforward = (tiltup - tiltdown) * tiltspeed * dt;
	float tiltside    = (tiltright - tiltleft) * tiltspeed * dt;

	boardtiltx += -tiltforward * cos(camyaw) - tiltside * sin(camyaw);
	boardtilty += -tiltforward * sin(camyaw) + tiltside * cos(camyaw);

	if(!tiltup && !tiltdown && !tiltleft && !tiltright && !mousedrag) {
		boardtiltx *= 0.92f;
		boardtilty *= 0.92f;
	}

	boardtiltx = clamp(boardtiltx, -maxtilt, maxtilt);
	boardtilty = clamp(boardtilty, -maxtilt, maxtilt);

	float gravity = 120.0f;
	ballvel.x += sin(boardtilty) * gravity * dt;
	ballvel.y -= sin(boardtiltx) * gravity * dt;

	ballvel.x *= 0.98f;
	ballvel.y *= 0.98f;

	float oldx = ballpos.x;
	float oldy = ballpos.y;

	ballpos.x += ballvel.x * dt;
	ballpos.y += ballvel.y * dt;

	float visualradius = 0.5f;
	float collisionradius = visualradius;

	// Iterative geometric physics resolution for smooth sliding and corner bouncing
	for(int iter = 0; iter < 3; iter++) {
		for(const auto& wall : walls) {
			float cx = clamp(ballpos.x, wall.lo.x, wall.hi.x);
			float cy = clamp(ballpos.y, wall.lo.y, wall.hi.y);
			float dx = ballpos.x - cx;
			float dy = ballpos.y - cy;
			float distsq = sqr(dx) + sqr(dy);

			if(distsq < sqr(collisionradius)) {
				float dist = sqrt(distsq);
				if(dist > 1e-4f) {
					float overlap = collisionradius - dist;
					float nx = dx / dist;
					float ny = dy / dist;

					// Push the ball exactly out of the wall
					ballpos.x += nx * overlap;
					ballpos.y += ny * overlap;

					// Reflect velocity along the collision normal
					float dot = ballvel.x * nx + ballvel.y * ny;
					if(dot < 0) {
						float bounce = 0.3f; // Dampened bounce
						ballvel.x -= (1.0f + bounce) * dot * nx;
						ballvel.y -= (1.0f + bounce) * dot * ny;
					}
				}
			}
		}
	}

	ballpos.z = 0.5f;

	ballrotx -= (ballpos.y - oldy) / visualradius;
	ballroty += (ballpos.x - oldx) / visualradius;

	float boardlimit = 9.5f - visualradius;

	if(abs(ballpos.x) > boardlimit) {
		ballpos.x = clamp(ballpos.x, -boardlimit, boardlimit);
		ballvel.x *= -0.4f;
	}
	if(abs(ballpos.y) > boardlimit) {
		ballpos.y = clamp(ballpos.y, -boardlimit, boardlimit);
		ballvel.y *= -0.4f;
	}

	if(ballpos.Distance(goalpos) < 1.0f) {
		BuildMap();
		ballvel = Point3D(0, 0, 0);
	}

	Refresh();
}

void LabyrinthScene::Render(GLScene& gls)
{
	Sizef sz = GetSize();
	if(sz.cy == 0)
		return;

	gls.ClearBuffer(Black());

	gls.Perspective(M_PI / 3.0f, sz.cx / sz.cy, 0.1f, 100.0f);

	Point3D camera = {
		 camdist * cos(campitch) * sin(camyaw),
		-camdist * cos(campitch) * cos(camyaw),
		 camdist * sin(campitch)
	};

	gls.LookAt(camera, Point3D(0, 0, 0), Point3D(0, 0, 1));

	gls.ClearLights();
	gls.AddLight(Point3D(-5, -10, 15), White());
	gls.AddLight(Point3D(5, 10, 15), Gray());
	gls.AddLight(Point3D(0, 0, -5), LtGray());

	RenderBoard(gls);
	RenderGoal(gls);
	RenderWalls(gls);
	RenderBall(gls);
}

void LabyrinthScene::RenderBoard(GLScene& gls)
{
	// Scope is global here, so we can move the whole board in sync.
	gls.Rotate(boardtiltx, boardtilty, 0);
	gls.Render(boardmodel);
}

void LabyrinthScene::RenderGoal(GLScene& gls)
{
	GLScene::Scope __(gls);
	gls.Translate(goalpos);
	gls.Render(goalmodel);
}

void LabyrinthScene::RenderWalls(GLScene& gls)
{
	for(const auto& wall : walls) {
		GLScene::Scope __(gls);
		gls.Translate(wall.Center());
		gls.Scale(wall.Size());
		gls.Render(wallmodel);
	}
}

void LabyrinthScene::RenderBall(GLScene& gls)
{
	GLScene::Scope __(gls);
	gls.Translate(ballpos);
	gls.Rotate(ballrotx, ballroty, 0);
	gls.Render(ballmodel);
}

bool LabyrinthScene::Key(dword key, int count)
{
	bool down = !(key & K_KEYUP);
	dword k = key & ~(K_KEYUP | K_ALT | K_CTRL | K_SHIFT);

	if(key & K_CTRL) {
		switch(k) {
			case K_LEFT:
				camleft = down;
				break;
			case K_RIGHT:
				camright = down;
				break;
			case K_UP:
				zoomin = down;
				break;
			case K_DOWN:
				zoomout = down;
				break;
			default:
				break;
		}
	}
	else {
		switch(k) {
			case K_LEFT:
				tiltleft = down;
				break;
			case K_RIGHT:
				tiltright = down;
				break;
			case K_UP:
				tiltup = down;
				break;
			case K_DOWN:
				tiltdown = down;
				break;
			default:
				break;
		}
	}

	Refresh();
	return true;
}

void LabyrinthScene::MouseWheel(Point p, int zdelta, dword keyflags)
{
	camdist = clamp(camdist - zdelta * 0.005f, 10.0f, 50.0f);
	Refresh();
}

void LabyrinthScene::LeftDown(Point p, dword keyflags)
{
	mousedrag = true;
	mousep = p;
	SetCapture();
}

void LabyrinthScene::LeftUp(Point p, dword keyflags)
{
	mousedrag = false;
	ReleaseCapture();
}

void LabyrinthScene::MouseMove(Point p, dword keyflags)
{
	if(mousedrag) {
		float dx = (float)(p.x - mousep.x);
		float dy = (float)(p.y - mousep.y);
		mousep = p;

		float sensitivity = 0.002f;

		float tiltforward = -dy * sensitivity;
		float tiltside    = dx * sensitivity;

		boardtiltx = clamp(boardtiltx - tiltforward * cos(camyaw) - tiltside * sin(camyaw), -0.4f, 0.4f);
		boardtilty = clamp(boardtilty - tiltforward * sin(camyaw) + tiltside * cos(camyaw), -0.4f, 0.4f);
	}
}

GUI_APP_MAIN
{
	TopWindow app;
	app.Title("Labyrinth Game (OpenGL version, using SculptorCtrl)");
	app.Sizeable().Zoomable().CenterScreen().SetRect(0, 0, 1024, 768);

	LabyrinthScene gamescene;
	app.Add(gamescene.SizePos());
	app.Run();
}