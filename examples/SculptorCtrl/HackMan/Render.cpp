#include "HackMan.h"

static double SmoothStep(double t)
{
	t = clamp(t, 0.0, 1.0);
	return t * t * (3.0 - 2.0 * t);
}

static void BuildWireCube(ModelGL& m, float h, float t, Color c)
{
	m.Clear();
	m.SetDefaultColor(c);
	for(int sx = -1; sx <= 1; sx += 2) {
		for(int sy = -1; sy <= 1; sy += 2) {
			float cx = sx * h;
			float cy = sy * h;
			m.AddBox({ cx - t, cy - t, -h - t, cx + t, cy + t, h + t });
		}
	}
	for(int sy = -1; sy <= 1; sy += 2) {
		for(int sz = -1; sz <= 1; sz += 2) {
			float cy = sy * h;
			float cz = sz * h;
			m.AddBox({ -h, cy - t, cz - t, h, cy + t, cz + t });
		}
	}
	for(int sx = -1; sx <= 1; sx += 2) {
		for(int sz = -1; sz <= 1; sz += 2) {
			float cx = sx * h;
			float cz = sz * h;
			m.AddBox({ cx - t, -h, cz - t, cx + t, h, cz + t });
		}
	}
}

static void BuildWireRing(ModelGL& m, float h, float t, Color c)
{
	m.Clear();
	m.SetDefaultColor(c);
	m.AddBox({ -h - t, -h - t, -t,  h + t, -h + t, t });
	m.AddBox({ -h - t,  h - t, -t,  h + t,  h + t, t });
	m.AddBox({ -h - t, -h,     -t, -h + t,  h,     t });
	m.AddBox({  h - t, -h,     -t,  h + t,  h,     t });
}

static void BuildSpikyCore(ModelGL& m, Color c)
{
	m.Clear();
	m.SetDefaultColor(c);
	m.AddSphere(0.21f, 12, 10);
	m.AddBox({ -0.35f, -0.052f, -0.052f, 0.35f, 0.052f, 0.052f });
	m.AddBox({ -0.052f, -0.35f, -0.052f, 0.052f, 0.35f, 0.052f });
	m.AddBox({ -0.052f, -0.052f, -0.35f, 0.052f, 0.052f, 0.35f });
}

void HackManScene::BuildModels()
{
	boardmodel.Clear();
	boardmodel.SetDefaultColor(Color(10, 14, 29));
	boardmodel.AddBox({ -0.5f, -0.5f, -0.72f, 0.5f, 0.5f, 0.0f });

	boardframemodel.Clear();
	boardframemodel.SetDefaultColor(Color(28, 48, 108));
	boardframemodel.AddBox({ -0.5f, -0.5f, 0.0f, 0.5f, 0.5f, 1.0f });

	dockfloormodel.Clear();
	dockfloormodel.SetDefaultColor(Color(28, 14, 36));
	dockfloormodel.AddBox({ -1.5f, -0.5f, 0.0f, 1.5f, 0.5f, 0.018f });

	gridlinemodel.Clear();
	gridlinemodel.SetDefaultColor(Color(20, 32, 68));
	gridlinemodel.AddBox({ -0.5f, -0.5f, 0.0f, 0.5f, 0.5f, 1.0f });

	wallbasemodel.Clear();
	wallbasemodel.SetDefaultColor(Color(16, 36, 118));
	wallbasemodel.AddBox({ -0.5f, -0.5f, 0.0f, 0.5f, 0.5f, 1.0f });

	walltrimmodel.Clear();
	walltrimmodel.SetDefaultColor(Color(45, 168, 255));
	walltrimmodel.AddBox({ -0.5f, -0.5f, 0.0f, 0.5f, 0.5f, 1.0f });

	walluppermodel.Clear();
	walluppermodel.SetDefaultColor(Color(22, 54, 175));
	walluppermodel.AddBox({ -0.5f, -0.5f, 0.0f, 0.5f, 0.5f, 1.0f });

	wallcapmodel.Clear();
	wallcapmodel.SetDefaultColor(Color(78, 192, 255));
	wallcapmodel.AddBox({ -0.5f, -0.5f, 0.0f, 0.5f, 0.5f, 1.0f });

	wallflashmodel.Clear();
	wallflashmodel.SetDefaultColor(Color(215, 240, 255));
	wallflashmodel.AddBox({ -0.5f, -0.5f, 0.0f, 0.5f, 0.5f, 1.0f });

	gatemodel.Clear();
	gatemodel.SetDefaultColor(Color(255, 110, 220));
	gatemodel.AddBox({ -0.5f, -0.07f, -0.07f, 0.5f, 0.07f, 0.07f });

	portalmodel.Clear();
	portalmodel.SetDefaultColor(Color(65, 235, 255));
	portalmodel.AddBox({ -0.5f, -0.5f, 0.0f, 0.5f, 0.5f, 1.0f });

	nodemodel.Clear();
	nodemodel.SetDefaultColor(Color(255, 224, 152));
	nodemodel.AddSphere(0.11f, 10, 8);

	coremodel.Clear();
	coremodel.SetDefaultColor(Color(235, 252, 255));
	coremodel.AddSphere(0.22f, 14, 12);

	corehalomodel.Clear();
	corehalomodel.SetDefaultColor(Color(255, 168, 72));
	corehalomodel.AddBox({ -0.34f, -0.032f, -0.032f, 0.34f, 0.032f, 0.032f });

	BuildWireCube(playerframemodel, 0.22f, 0.022f, Color(28, 238, 212));

	playercoremodel.Clear();
	playercoremodel.SetDefaultColor(Color(186, 255, 246));
	playercoremodel.AddSphere(0.16f, 14, 10);

	playerarrowmodel.Clear();
	playerarrowmodel.SetDefaultColor(Color(96, 255, 224));
	playerarrowmodel.AddBox({ -0.11f, -0.024f, -0.024f, 0.11f, 0.024f, 0.024f });

	Color bcolors[4] = {
		{ 255, 58, 76 },
		{ 255, 108, 224 },
		{ 255, 168, 44 },
		{ 178, 232, 62 }
	};
	for(int i = 0; i < 4; i++)
		BuildSpikyCore(botbodymodel[i], bcolors[i]);

	BuildWireRing(botringmodel, 0.28f, 0.018f, Color(218, 238, 255));
	BuildSpikyCore(botvulnmodel, Color(42, 102, 255));
	BuildSpikyCore(botflashmodel, Color(232, 240, 255));

	botbeaconmodel.Clear();
	botbeaconmodel.SetDefaultColor(Color(240, 248, 255));
	botbeaconmodel.AddSphere(0.11f, 10, 8);

	BuildWireRing(botbeaconringmodel, 0.20f, 0.018f, Color(102, 212, 255));

	shadowmodel.Clear();
	shadowmodel.SetDefaultColor(Color(4, 6, 14));
	shadowmodel.AddSphere(1.0f, 10, 6);

	sparkmodel.Clear();
	sparkmodel.SetDefaultColor(Color(186, 255, 246));
	sparkmodel.AddBox({ -0.5f, -0.5f, -0.5f, 0.5f, 0.5f, 0.5f });

	bonusmodel.Clear();
	bonusmodel.SetDefaultColor(Color(255, 56, 86));
	bonusmodel.AddBox({ -0.15f, -0.15f, -0.15f, 0.15f, 0.15f, 0.15f });

	bonushalomodel.Clear();
	bonushalomodel.SetDefaultColor(Color(78, 255, 198));
	bonushalomodel.AddBox({ -0.30f, -0.024f, -0.024f, 0.30f, 0.024f, 0.024f });
}

void HackManScene::Render(GLScene& gls)
{
	Sizef sz = GetSize();
	if(sz.cx <= 0.0 || sz.cy <= 0.0)
		return;

	Color bg = Color(6, 9, 20);
	if(vulntimer > 0.0 && gamestate == PLAYING) {
		double pulse = 0.5 + 0.5 * sin(animtime * 7.0);
		bg = Blend(bg, Color(16, 12, 46), fround(pulse * 170));
	}
	else
	if(gamestate == DYING) {
		bg = Blend(bg, Color(38, 8, 14), fround(clamp(deathphase, 0.0, 1.0) * 140));
	}
	gls.ClearBuffer(bg);

	Point3D stdeye = StdEye();
	Point3D stdtarget(0.0, 0.0, 0.0);
	double  stdfov = M_PI / 3.1;

	Point3D fpeye = FpEye();
	Point3D fptarget = FpTarget(fpeye);
	double  fpfov = M_PI / 2.65 + ((vulntimer > 0.0 && gamestate == PLAYING) ? 0.06 : 0.0);

	Point3D eye;
	Point3D target;
	double  fov;
	bool    hideplayer = false;
	double  fpblend = 0.0;

	if(transitioning) {
		double s = SmoothStep(transt);
		Point3D dsteye = fpactive ? fpeye : stdeye;
		Point3D dsttarget = fpactive ? fptarget : stdtarget;
		double  dstfov = fpactive ? fpfov : stdfov;
		eye = transfromeye * (1.0 - s) + dsteye * s;
		target = transfromtarget * (1.0 - s) + dsttarget * s;
		fov = transfromfov * (1.0 - s) + dstfov * s;
		fpblend = fpactive ? s : (1.0 - s);
		hideplayer = fpactive && (s > 0.78);
	}
	else
	if(fpactive) {
		eye = fpeye;
		target = fptarget;
		fov = fpfov;
		fpblend = 1.0;
		hideplayer = true;
	}
	else {
		eye = stdeye;
		target = stdtarget;
		fov = stdfov;
	}

	lasteye = eye;
	lasttarget = target;
	lastfov = fov;

	double nearplane = (fpblend > 0.4) ? 0.1 : 0.25;
	gls.Perspective(fov, sz.cx / sz.cy, nearplane, 130.0);
	gls.LookAt(eye, target, Point3D(0.0, 0.0, 1.0));

	gls.ClearLights();

	if(fpblend > 0.35) {
		Color headcol = (vulntimer > 0.0)
			? Blend(Color(215, 238, 255), Color(165, 135, 255), fround((0.5 + 0.5 * sin(animtime * 8.0)) * 220))
			: Color(210, 255, 245);
		gls.AddLight(eye + Point3D(0.0, 0.0, 0.35), headcol);
		gls.AddLight(Point3D(0.0, 0.0, 16.0), Color(95, 118, 175));
		gls.AddLight(Point3D(-6.0, -10.0, 14.0), Color(65, 85, 140));
	}
	else {
		gls.AddLight(Point3D(-6.0, -11.0, 18.0), Color(225, 232, 255));
		gls.AddLight(Point3D(9.0, 10.0, 15.0), Color(105, 128, 195));
		gls.AddLight(Point3D(0.0, 0.0, 12.0), Color(72, 84, 128));
	}

	RenderBoard(gls);
	RenderWalls(gls);
	RenderNodes(gls);
	RenderBonus(gls);
	RenderPlayer(gls, hideplayer);
	RenderBots(gls);
	RenderParticles(gls);
}

void HackManScene::RenderBoard(GLScene& gls)
{
	double bw = cols * cellsize;
	double bh = rows * cellsize;

	{
		GLScene::Scope __(gls);
		gls.Scale(Point3D(bw, bh, 1.0));
		gls.Render(boardmodel);
	}

	for(const auto& gl : gridlines) {
		GLScene::Scope __(gls);
		Point3D c = gl.Center();
		Point3D s = gl.Size();
		gls.Translate(Point3D(c.x, c.y, 0.0));
		gls.Scale(Point3D(s.x, s.y, s.z));
		gls.Render(gridlinemodel);
	}

	{
		GLScene::Scope __(gls);
		gls.Translate(CellCenter(gaterow + 1, gatecol) - Point3D(0.0, 0.0, 0.44));
		gls.Render(dockfloormodel);
	}

	{
		double rim = 0.32;
		double slabz = -0.72;
		double slabh = 0.72;

		{
			GLScene::Scope __(gls);
			gls.Translate(Point3D(0.0, starty + rim * 0.5, slabz));
			gls.Scale(Point3D(bw + rim * 2.0, rim, slabh));
			gls.Render(boardframemodel);
		}
		{
			GLScene::Scope __(gls);
			gls.Translate(Point3D(0.0, starty - bh - rim * 0.5, slabz));
			gls.Scale(Point3D(bw + rim * 2.0, rim, slabh));
			gls.Render(boardframemodel);
		}

		double topy0 = starty - tunnelrow * cellsize;
		double topy1 = starty;
		double boty0 = starty - bh;
		double boty1 = starty - (tunnelrow + 1) * cellsize;
		for(int side = 0; side < 2; side++) {
			double sx = (side == 0) ? (startx - rim * 0.5) : (startx + bw + rim * 0.5);
			{
				GLScene::Scope __(gls);
				gls.Translate(Point3D(sx, (topy0 + topy1) * 0.5, slabz));
				gls.Scale(Point3D(rim, topy1 - topy0, slabh));
				gls.Render(boardframemodel);
			}
			{
				GLScene::Scope __(gls);
				gls.Translate(Point3D(sx, (boty0 + boty1) * 0.5, slabz));
				gls.Scale(Point3D(rim, boty1 - boty0, slabh));
				gls.Render(boardframemodel);
			}
		}
	}

	double ty = starty - (tunnelrow + 0.5) * cellsize;
	for(int side = 0; side < 2; side++) {
		double px = (side == 0) ? (startx - 0.08) : (startx + bw + 0.08);
		for(int ps = -1; ps <= 1; ps += 2) {
			GLScene::Scope __(gls);
			gls.Translate(Point3D(px, ty + ps * 0.52, 0.0));
			gls.Scale(Point3D(0.14, 0.14, 1.18));
			gls.Render(portalmodel);
		}
		GLScene::Scope __(gls);
		gls.Translate(Point3D(px, ty, 1.06));
		gls.Scale(Point3D(0.18, 1.20, 0.14));
		gls.Render(portalmodel);
	}

	{
		GLScene::Scope __(gls);
		double pulse = 0.85 + 0.25 * sin(animtime * 7.0);
		Point3D gp = CellCenter(gaterow, gatecol);
		gls.Translate(Point3D(gp.x, gp.y, 0.52));
		gls.Scale(Point3D(0.96, pulse, pulse));
		gls.Render(gatemodel);
	}
}

void HackManScene::RenderWalls(GLScene& gls)
{
	bool flash = (gamestate == LEVELCLEAR) && (ffloor(animtime * 6.5) % 2 == 0);
	ModelGL& cap = flash ? wallflashmodel : wallcapmodel;
	ModelGL& trm = flash ? wallflashmodel : walltrimmodel;

	for(const auto& wall : walls) {
		Point3D c = wall.Center();
		Point3D s = wall.Size();

		{
			GLScene::Scope __(gls);
			gls.Translate(Point3D(c.x, c.y, 0.0));
			gls.Scale(Point3D(s.x, s.y, 0.34));
			gls.Render(wallbasemodel);
		}
		{
			GLScene::Scope __(gls);
			gls.Translate(Point3D(c.x, c.y, 0.34));
			gls.Scale(Point3D(s.x, s.y, 0.08));
			gls.Render(trm);
		}
		{
			GLScene::Scope __(gls);
			gls.Translate(Point3D(c.x, c.y, 0.42));
			gls.Scale(Point3D(s.x, s.y, 0.44));
			gls.Render(walluppermodel);
		}
	}

	const double lip = 0.04;
	for(int r = 0; r < rows; r++) {
		for(int c = 0; c < cols; c++) {
			if(map[r][c] != '#')
				continue;

			double x0 = startx + c * cellsize;
			double x1 = x0 + cellsize;
			double y1 = starty - r * cellsize;
			double y0 = y1 - cellsize;

			if(c == 0 || map[r][c - 1] != '#')
				x0 += lip;
			if(c == cols - 1 || map[r][c + 1] != '#')
				x1 -= lip;
			if(r == 0 || map[r - 1][c] != '#')
				y1 -= lip;
			if(r == rows - 1 || map[r + 1][c] != '#')
				y0 += lip;

			GLScene::Scope __(gls);
			gls.Translate(Point3D((x0 + x1) * 0.5, (y0 + y1) * 0.5, 0.86));
			gls.Scale(Point3D(x1 - x0, y1 - y0, 0.10));
			gls.Render(cap);
		}
	}
}

void HackManScene::RenderNodes(GLScene& gls)
{
	for(const auto& p : nodes) {
		{
			GLScene::Scope __(gls);
			gls.Translate(Point3D(p.x, p.y, 0.016));
			gls.Scale(Point3D(0.13, 0.13, 0.014));
			gls.Render(shadowmodel);
		}
		{
			GLScene::Scope __(gls);
			double bob = 0.025 * sin(animtime * 3.6 + p.x * 0.7 + p.y * 0.7);
			gls.Translate(Point3D(p.x, p.y, p.z + bob));
			gls.Render(nodemodel);
		}
	}

	double pulse = 0.88 + 0.22 * sin(animtime * 6.5);
	for(const auto& p : cores) {
		{
			GLScene::Scope __(gls);
			gls.Translate(Point3D(p.x, p.y, 0.018));
			gls.Scale(Point3D(0.24, 0.24, 0.016));
			gls.Render(shadowmodel);
		}
		{
			GLScene::Scope __(gls);
			gls.Translate(Point3D(p.x, p.y, p.z + 0.04 * sin(animtime * 4.5)));
			gls.Scale(Point3D(pulse, pulse, pulse));
			gls.Render(coremodel);
		}
		{
			GLScene::Scope __(gls);
			gls.Translate(Point3D(p.x, p.y, p.z + 0.04 * sin(animtime * 4.5)));
			gls.Rotate(0.45, animtime * 2.4, animtime * 1.9);
			gls.Render(corehalomodel);
		}
		{
			GLScene::Scope __(gls);
			gls.Translate(Point3D(p.x, p.y, p.z + 0.04 * sin(animtime * 4.5)));
			gls.Rotate(-0.45, -animtime * 2.1, animtime * 1.5 + M_PI * 0.5);
			gls.Render(corehalomodel);
		}
	}
}

void HackManScene::RenderBonus(GLScene& gls)
{
	if(!bonusactive)
		return;

	double bob = 0.04 * sin(animtime * 5.0);
	Point3D bp(bonuspos.x, bonuspos.y, bonuspos.z + bob);
	{
		GLScene::Scope __(gls);
		gls.Translate(Point3D(bp.x, bp.y, 0.018));
		gls.Scale(Point3D(0.28, 0.28, 0.016));
		gls.Render(shadowmodel);
	}
	{
		GLScene::Scope __(gls);
		gls.Translate(bp);
		{
			GLScene::Scope ___(gls);
			gls.Rotate(M_PI * 0.25, M_PI * 0.25, animtime * 2.2);
			gls.Render(bonusmodel);
		}
		{
			GLScene::Scope ___(gls);
			gls.Rotate(0.55, animtime * 2.8, -animtime * 1.7);
			gls.Render(bonushalomodel);
		}
	}
}

void HackManScene::RenderPlayer(GLScene& gls, bool hideplayer)
{
	if(hideplayer)
		return;

	if(gamestate == DYING && deathphase > 1.1)
		return;

	double scale = (gamestate == DYING) ? max(0.05, 1.0 - deathphase * 0.72) : 1.0;
	double spin  = (gamestate == DYING) ? deathphase * 7.5 : 0.0;
	double pulse = (gamestate == DYING)
		? max(0.10, 1.0 - deathphase * 0.85)
		: ((hackdir != NONE) ? (0.86 + 0.20 * sin(animphase * 0.9)) : (0.90 + 0.12 * sin(animtime * 4.5)));
	double bob   = (gamestate == DYING) ? 0.0 : 0.03 * sin(animtime * 4.2);
	double rotsp = (hackdir != NONE) ? 2.6 : 1.1;

	{
		GLScene::Scope __(gls);
		gls.Translate(Point3D(hackpos.x, hackpos.y, 0.018));
		gls.Scale(Point3D(0.36 * scale, 0.36 * scale, 0.018));
		gls.Render(shadowmodel);
	}

	GLScene::Scope __(gls);
	gls.Translate(Point3D(hackpos.x, hackpos.y, hackpos.z + bob));
	gls.Rotate(0.0, 0.0, yawdir[facing] + spin);
	gls.Scale(Point3D(scale, scale, (gamestate == DYING) ? scale * 0.55 : scale));

	{
		GLScene::Scope ___(gls);
		gls.Rotate(animtime * rotsp, animtime * rotsp * 0.72, animtime * rotsp * 0.45);
		gls.Render(playerframemodel);
	}
	{
		GLScene::Scope ___(gls);
		gls.Scale(Point3D(pulse, pulse, pulse));
		gls.Render(playercoremodel);
	}
	{
		GLScene::Scope ___(gls);
		gls.Translate(Point3D(0.3605, 0.0639, 0.0));
		gls.Rotate(0.0, 0.0, -0.62);
		gls.Render(playerarrowmodel);
	}
	{
		GLScene::Scope ___(gls);
		gls.Translate(Point3D(0.3605, -0.0639, 0.0));
		gls.Rotate(0.0, 0.0, 0.62);
		gls.Render(playerarrowmodel);
	}
}

void HackManScene::RenderBots(GLScene& gls)
{
	if(gamestate == DYING && deathphase > 0.6)
		return;

	for(int i = 0; i < bots.GetCount(); i++) {
		const Bot& b = bots[i];
		bool vuln  = (vulntimer > 0.0 && b.state != RETURNING && b.state != INCORE);
		bool flash = vuln && vulntimer < 2.2 && (ffloor(animtime * 8.5) % 2 == 0);
		ModelGL& body = vuln ? (flash ? botflashmodel : botvulnmodel) : botbodymodel[i];
		double bob = 0.04 * sin(b.bobphase);

		if(b.state != RETURNING) {
			GLScene::Scope __(gls);
			gls.Translate(Point3D(b.pos.x, b.pos.y, 0.018));
			gls.Scale(Point3D(0.34, 0.34, 0.018));
			gls.Render(shadowmodel);
		}

		GLScene::Scope __(gls);
		gls.Translate(Point3D(b.pos.x, b.pos.y, b.pos.z + bob));
		gls.Rotate(0.0, 0.0, yawdir[b.dir]);

		if(b.state != RETURNING) {
			double spin = vuln ? (animtime * 1.1) : (animtime * 2.4 + i * 0.9);
			double wobble = vuln ? 0.35 * sin(animtime * 9.0 + i) : 0.0;
			{
				GLScene::Scope ___(gls);
				gls.Rotate(spin * 0.8 + wobble, spin, spin * 0.55);
				gls.Render(body);
			}
			{
				GLScene::Scope ___(gls);
				gls.Rotate(0.68, -spin * 0.9, spin * 0.4);
				gls.Render(botringmodel);
			}
		}
		else {
			{
				GLScene::Scope ___(gls);
				gls.Render(botbeaconmodel);
			}
			{
				GLScene::Scope ___(gls);
				gls.Rotate(animtime * 5.2, animtime * 3.6, 0.0);
				gls.Render(botbeaconringmodel);
			}
		}
	}
}

void HackManScene::RenderParticles(GLScene& gls)
{
	for(const auto& pt : particles) {
		double s = pt.size * clamp(pt.life / max(0.001, pt.maxlife), 0.0, 1.0);
		GLScene::Scope __(gls);
		gls.Translate(pt.pos);
		gls.Scale(Point3D(s, s, s));
		gls.Rotate(animtime * 4.0, animtime * 3.0, 0.0);
		gls.Render(sparkmodel);
	}
}