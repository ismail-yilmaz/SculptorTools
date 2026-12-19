#include "HackMan.h"

static double WrapAngle(double a)
{
	const double twopi = M_PI * 2.0;
	while(a > M_PI)
		a -= twopi;
	while(a < -M_PI)
		a += twopi;
	return a;
}

static double LerpAngle(double a, double b, double t)
{
	return WrapAngle(a + WrapAngle(b - a) * clamp(t, 0.0, 1.0));
}

HackManScene::HackManScene()
: rows(0)
, cols(0)
, gaterow(8)
, gatecol(9)
, bonusrow(11)
, bonuscol(9)
, cellsize(1.0)
, startx(0.0)
, starty(0.0)
, hackdir(NONE)
, wantdir(NONE)
, facing(RIGHT)
, hackstartr(15)
, hackstartc(9)
, animphase(0.0)
, deathphase(0.0)
, gamestate(READY)
, score(0)
, highscore(0)
, lives(3)
, level(1)
, vulnstreak(0)
, nodesinitial(0)
, vulntimer(0.0)
, statetimer(1.6)
, modetimer(7.0)
, scattermode(true)
, bonusactive(false)
, bonusspawned(false)
, bonustimer(0.0)
, bonuspos(0.0, 0.0, 0.0)
, animtime(0.0)
, lasttick(msecs())
, hudtick(0)
, camdist(22.5)
, camyaw(0.0)
, campitch(1.16)
, fpyaw(0.0)
, fplookoffset(0.0)
, fpactive(false)
, transitioning(false)
, transt(0.0)
, transfromeye(0.0, 0.0, 0.0)
, transfromtarget(0.0, 0.0, 0.0)
, transfromfov(M_PI / 3.1)
, lasteye(0.0, 0.0, 0.0)
, lasttarget(0.0, 0.0, 0.0)
, lastfov(M_PI / 3.1)
, camleft(false)
, camright(false)
, camup(false)
, camdown(false)
, zoomin(false)
, zoomout(false)
, mousedrag(false)
, fpkeyheld(false)
{
	WantFocus();
	BuildModels();
	BuildMap(true);
	lasteye = StdEye();
	SetTimeCallback(-16, [this] { Update(); });
}

void HackManScene::ResetPositions()
{
	hackpos = CellCenter(hackstartr, hackstartc);
	hackpos.z = 0.44;
	hackdir = NONE;
	wantdir = NONE;
	facing = RIGHT;
	fpyaw = yawdir[facing];
	fplookoffset = 0.0;
	animphase = 0.0;
	deathphase = 0.0;
	vulntimer = 0.0;
	vulnstreak = 0;
	modetimer = 7.0;
	scattermode = true;
	gamestate = READY;
	statetimer = 1.6;

	double delayscale = max(0.35, 1.0 - (level - 1) * 0.12);
	double delays[4] = { 0.0, 1.8 * delayscale, 4.4 * delayscale, 7.2 * delayscale };

	for(int i = 0; i < bots.GetCount(); i++) {
		Bot& b = bots[i];
		b.row = b.startrow;
		b.col = b.startcol;
		b.pos = CellCenter(b.row, b.col);
		b.pos.z = 0.44;
		b.dir = (i == 0) ? LEFT : UP;
		b.state = (i == 0) ? ACTIVE : INCORE;
		b.docktimer = delays[i];
	}
}

void HackManScene::RestartGame()
{
	BuildMap(true);
	Refresh();
}

void HackManScene::AdvanceLevel()
{
	level++;
	BuildMap(false);
	Refresh();
}

void HackManScene::SpawnBurst(const Point3D& pos, Color c, int count, double speed, double size, double life)
{
	for(int i = 0; i < count; i++) {
		if(particles.GetCount() >= 220)
			particles.Remove(0);
		Particle& pt = particles.Add();
		double az = Randomf() * (M_PI * 2.0);
		double el = Randomf() * 1.2 - 0.1;
		double sp = speed * (0.45 + Randomf() * 0.75);
		pt.pos = pos;
		pt.vel = Point3D(cos(az) * cos(el) * sp,
		                 sin(az) * cos(el) * sp,
		                 sin(el) * sp + speed * 0.35);
		pt.color = c;
		pt.life = life * (0.65 + Randomf() * 0.55);
		pt.maxlife = pt.life;
		pt.size = size * (0.65 + Randomf() * 0.70);
	}
}

Point3D HackManScene::StdEye() const
{
	return Point3D(
		 camdist * cos(campitch) * sin(camyaw),
		-camdist * cos(campitch) * cos(camyaw),
		 camdist * sin(campitch)
	);
}

Point3D HackManScene::FpEye() const
{
	double bob = (hackdir != NONE && gamestate == PLAYING) ? 0.022 * sin(animphase * 1.15) : 0.0;
	Point3D fwd(cos(fpyaw), sin(fpyaw), 0.0);
	return hackpos - fwd * 0.06 + Point3D(0.0, 0.0, 0.06 + bob);
}

Point3D HackManScene::FpTarget(const Point3D& eye) const
{
	double vy = fpyaw + fplookoffset;
	Point3D fwd(cos(vy), sin(vy), -0.045);
	return eye + fwd * 6.0;
}

void HackManScene::TriggerTransition()
{
	transfromeye = lasteye;
	transfromtarget = lasttarget;
	transfromfov = lastfov;
	if(!fpactive)
		fplookoffset = 0.0;
	fpactive = !fpactive;
	transt = 0.0;
	transitioning = true;
	WhenHudChanged();
}

void HackManScene::HandleDirInput(int inputdir)
{
	if(gamestate == READY && statetimer < 1.35)
		statetimer = 0.0;

	if(fpactive) {
		int refdir = (hackdir != NONE) ? hackdir : facing;
		if(inputdir == UP) {
			wantdir = refdir;
		}
		else
		if(inputdir == DOWN) {
			wantdir = refdir ^ 2;
			if(hackdir == NONE)
				facing = wantdir;
		}
		else
		if(inputdir == LEFT) {
			int nd = (refdir + 1) & 3;
			wantdir = nd;
			if(hackdir == NONE)
				facing = nd;
		}
		else
		if(inputdir == RIGHT) {
			int nd = (refdir + 3) & 3;
			wantdir = nd;
			if(hackdir == NONE)
				facing = nd;
		}
	}
	else {
		int q = ((ffloor((camyaw + M_PI * 0.25) / (M_PI * 0.5)) % 4) + 4) % 4;
		int wd = (inputdir + q) & 3;
		wantdir = wd;
		if(hackdir == NONE)
			facing = wd;
	}
}

void HackManScene::StepPlayer(double dt)
{
	double speed = 5.0 + min(level - 1, 6) * 0.20;
	if(vulntimer > 0.0)
		speed *= 1.07;

	int r, c;
	CellCoords(hackpos, r, c);
	Point3D center = CellCenter(r, c);

	if(wantdir != NONE) {
		if(hackdir == NONE) {
			if(IsWalkable(r + dr[wantdir], c + dx[wantdir], false)) {
				hackdir = wantdir;
				facing = wantdir;
				wantdir = NONE;
			}
		}
		else
		if(wantdir == (hackdir ^ 2)) {
			hackdir = wantdir;
			facing = wantdir;
			wantdir = NONE;
		}
	}

	if(hackdir != NONE) {
		double step = speed * dt;
		double fx = double(dx[hackdir]);
		double fy = -double(dr[hackdir]);
		double sdist = (center.x - hackpos.x) * fx + (center.y - hackpos.y) * fy;
		bool turned = false;

		if(wantdir != NONE && wantdir != hackdir && wantdir != (hackdir ^ 2)) {
			if(sdist >= -0.09 && sdist <= step + 0.025 &&
			   IsWalkable(r + dr[wantdir], c + dx[wantdir], false)) {
				double rem = max(0.0, step - max(0.0, sdist));
				hackpos = center;
				hackdir = wantdir;
				facing = wantdir;
				wantdir = NONE;
				hackpos.x += dx[hackdir] * rem;
				hackpos.y -= dr[hackdir] * rem;
				turned = true;
			}
		}

		if(!turned) {
			if(!IsWalkable(r + dr[hackdir], c + dx[hackdir], false)) {
				if(sdist <= step) {
					hackpos = center;
					hackdir = NONE;
				}
				else {
					hackpos.x += fx * step;
					hackpos.y += fy * step;
				}
			}
			else {
				hackpos.x += fx * step;
				hackpos.y += fy * step;
				if(hackdir == LEFT || hackdir == RIGHT)
					hackpos.y = center.y;
				else
					hackpos.x = center.x;
			}
		}

		double maxx = startx + cols * cellsize;
		if(hackpos.x < startx)
			hackpos.x += cols * cellsize;
		else
		if(hackpos.x >= maxx)
			hackpos.x -= cols * cellsize;

		if(hackdir != NONE)
			animphase += dt * 13.5;
	}

	for(int i = nodes.GetCount() - 1; i >= 0; i--) {
		if(hackpos.Distance(nodes[i]) < 0.52) {
			Point3D ep = nodes[i];
			nodes.Remove(i);
			score += 10;
			if(score > highscore)
				highscore = score;
			SpawnBurst(ep, Color(86, 245, 220), 6, 2.2, 0.07, 0.34);

			if(!bonusspawned && nodesinitial - nodes.GetCount() >= 50) {
				bonusspawned = true;
				bonusactive = true;
				bonustimer = 12.0;
			}
		}
	}

	for(int i = cores.GetCount() - 1; i >= 0; i--) {
		if(hackpos.Distance(cores[i]) < 0.62) {
			Point3D ep = cores[i];
			cores.Remove(i);
			score += 50;
			if(score > highscore)
				highscore = score;
			vulnstreak = 0;
			vulntimer = max(3.5, 8.0 - (level - 1) * 0.65);
			for(auto& b : bots) {
				if(b.state == ACTIVE)
					b.dir ^= 2;
			}
			SpawnBurst(ep, Color(110, 235, 255), 18, 3.8, 0.11, 0.55);
			SpawnBurst(ep, Color(255, 168, 72), 10, 2.8, 0.09, 0.45);
		}
	}

	if(bonusactive) {
		bonustimer -= dt;
		if(bonustimer <= 0.0) {
			bonusactive = false;
		}
		else
		if(hackpos.Distance(bonuspos) < 0.62) {
			bonusactive = false;
			score += 100 * level;
			if(score > highscore)
				highscore = score;
			SpawnBurst(bonuspos, Color(255, 56, 86), 16, 3.4, 0.10, 0.55);
			SpawnBurst(bonuspos, Color(78, 255, 198), 8, 2.6, 0.08, 0.45);
		}
	}

	if(nodes.IsEmpty() && cores.IsEmpty()) {
		gamestate = LEVELCLEAR;
		statetimer = 2.0;
		hackdir = NONE;
		SpawnBurst(hackpos, Color(48, 242, 214), 26, 4.2, 0.11, 0.85);
		WhenHudChanged();
	}
}

void HackManScene::ChooseBotDir(Bot& b)
{
	int rev = b.dir ^ 2;
	int choices[4];
	int n = 0;
	for(int d = 0; d < 4; d++) {
		if(d != rev && IsWalkable(b.row + dr[d], b.col + dx[d], false))
			choices[n++] = d;
	}
	if(n == 0) {
		if(IsWalkable(b.row + dr[rev], b.col + dx[rev], false))
			b.dir = rev;
		return;
	}

	if(vulntimer > 0.0) {
		b.dir = choices[Random(n)];
		return;
	}

	int pr, pc;
	CellCoords(hackpos, pr, pc);
	int tr = b.scatterr;
	int tc = b.scatterc;

	if(!scattermode) {
		if(b.name[0] == 'T') {
			tr = pr;
			tc = pc;
		}
		else
		if(b.name[0] == 'P') {
			tr = pr + dr[facing] * 4;
			tc = pc + dx[facing] * 4;
		}
		else
		if(b.name[0] == 'C') {
			int ar = pr + dr[facing] * 2;
			int ac = pc + dx[facing] * 2;
			tr = ar + (ar - bots[0].row);
			tc = ac + (ac - bots[0].col);
		}
		else {
			int dist2 = sqr(pr - b.row) + sqr(pc - b.col);
			if(dist2 > 36) {
				tr = pr;
				tc = pc;
			}
		}
	}

	int best = choices[0];
	int bestd = INT_MAX;
	for(int i = 0; i < n; i++) {
		int d = choices[i];
		int nr = b.row + dr[d];
		int nc = b.col + dx[d];
		int dd = sqr(tr - nr) + sqr(tc - nc);
		if(dd < bestd) {
			bestd = dd;
			best = d;
		}
	}
	b.dir = best;
}

void HackManScene::ChooseReturnDir(Bot& b)
{
	int rev = b.dir ^ 2;
	int best = -1;
	int bestd = 9999;
	for(int d = 0; d < 4; d++) {
		if(d == rev)
			continue;
		int nr = b.row + dr[d];
		int nc = b.col + dx[d];
		if(nr < 0 || nr >= rows)
			continue;
		if(nc < 0)
			nc = cols - 1;
		else
		if(nc >= cols)
			nc = 0;
		if(dockdist[nr][nc] < bestd) {
			bestd = dockdist[nr][nc];
			best = d;
		}
	}
	if(best >= 0)
		b.dir = best;
	else
		b.dir = rev;
}

void HackManScene::StepBots(double dt)
{
	modetimer -= dt;
	if(modetimer <= 0.0 && vulntimer <= 0.0) {
		scattermode = !scattermode;
		modetimer = scattermode ? max(4.0, 7.0 - level * 0.5) : 20.0;
		for(auto& b : bots) {
			if(b.state == ACTIVE)
				b.dir ^= 2;
		}
	}

	double basespeed = 3.7 + min(level - 1, 6) * 0.24;
	Point3D gateout = CellCenter(gaterow - 1, gatecol);
	Point3D dockmid = CellCenter(gaterow + 1, gatecol);

	for(auto& b : bots) {
		b.bobphase += dt * 5.2;

		if(b.state == INCORE) {
			b.docktimer -= dt;
			b.pos.z = 0.44 + 0.055 * sin(b.bobphase);
			if(b.docktimer <= 0.0)
				b.state = EXITING;
			continue;
		}

		if(b.state == EXITING) {
			double es = 2.6;
			double step = es * dt;
			Point3D goal = (abs(b.pos.x - gateout.x) > 0.04) ? dockmid : gateout;
			Point3D to = goal - b.pos;
			double dist = to.Length();
			if(dist <= step) {
				b.pos = goal;
				if(goal.Distance(gateout) < 0.05) {
					b.row = gaterow - 1;
					b.col = gatecol;
					b.pos = gateout;
					b.dir = (Random(2) == 0) ? LEFT : RIGHT;
					b.state = ACTIVE;
				}
			}
			else {
				b.dir = (abs(to.x) > abs(to.y)) ? (to.x > 0 ? RIGHT : LEFT) : (to.y > 0 ? UP : DOWN);
				b.pos += to * (step / dist);
			}
			continue;
		}

		double speed = basespeed;
		if(b.state == RETURNING)
			speed = 8.4;
		else
		if(vulntimer > 0.0)
			speed = 2.55;
		else
		if(b.row == tunnelrow && (b.col <= 2 || b.col >= cols - 3))
			speed *= 0.68;

		if(b.state == RETURNING && b.row == gaterow - 1 && b.col == gatecol) {
			double step = speed * dt;
			Point3D to = dockmid - b.pos;
			double dist = to.Length();
			b.dir = DOWN;
			if(dist <= step) {
				b.pos = dockmid;
				b.row = gaterow + 1;
				b.col = gatecol;
				b.state = INCORE;
				b.docktimer = 0.85;
			}
			else {
				b.pos += to * (step / dist);
			}
			continue;
		}

		Point3D target = CellCenter(b.row + dr[b.dir], b.col + dx[b.dir]);
		Point3D to = target - b.pos;
		double dist = to.Length();
		double step = speed * dt;

		if(dist <= step) {
			b.pos = target;
			b.row += dr[b.dir];
			b.col += dx[b.dir];
			if(b.col < 0) {
				b.col = cols - 1;
				b.pos = CellCenter(b.row, b.col);
			}
			else
			if(b.col >= cols) {
				b.col = 0;
				b.pos = CellCenter(b.row, b.col);
			}

			if(b.state == RETURNING)
				ChooseReturnDir(b);
			else
				ChooseBotDir(b);
		}
		else {
			b.pos += to * (step / dist);
		}

		if(b.state == ACTIVE && b.pos.Distance(hackpos) < 0.62) {
			if(vulntimer > 0.0) {
				b.state = RETURNING;
				int pts = 200 << min(vulnstreak, 3);
				vulnstreak++;
				score += pts;
				if(score > highscore)
					highscore = score;
				SpawnBurst(b.pos, b.color, 18, 3.8, 0.10, 0.58);
				SpawnBurst(b.pos, White(), 10, 3.0, 0.08, 0.45);
			}
			else {
				gamestate = DYING;
				statetimer = 1.25;
				deathphase = 0.0;
				hackdir = NONE;
				SpawnBurst(hackpos, Color(36, 240, 212), 26, 4.0, 0.10, 0.90);
				WhenHudChanged();
				return;
			}
		}
	}
}

void HackManScene::StepParticles(double dt)
{
	for(int i = particles.GetCount() - 1; i >= 0; i--) {
		Particle& pt = particles[i];
		pt.life -= dt;
		if(pt.life <= 0.0) {
			particles.Remove(i);
			continue;
		}
		pt.vel.z -= 7.8 * dt;
		pt.pos += pt.vel * dt;
		if(pt.pos.z < 0.04) {
			pt.pos.z = 0.04;
			pt.vel.z = -pt.vel.z * 0.35;
			pt.vel.x *= 0.72;
			pt.vel.y *= 0.72;
		}
	}
}

void HackManScene::Update()
{
	int now = msecs();
	double dt = clamp((now - lasttick) * 0.001, 0.001, 0.05);
	lasttick = now;
	animtime += dt;

	if(transitioning) {
		transt += dt * 2.4;
		if(transt >= 1.0) {
			transt = 1.0;
			transitioning = false;
			WhenHudChanged();
		}
	}

	double targetyaw = yawdir[facing];
	if(fpactive || transitioning) {
		double turnrate = transitioning ? 10.5 : 12.5;
		double alpha = 1.0 - exp(-turnrate * dt);
		fpyaw = LerpAngle(fpyaw, targetyaw, alpha);

		if(fpactive && !mousedrag) {
			double peekinput = (camleft ? 1.0 : 0.0) - (camright ? 1.0 : 0.0);
			if(abs(peekinput) > 0.01) {
				fplookoffset = clamp(fplookoffset + peekinput * 2.8 * dt, -1.15, 1.15);
			}
			else {
				double spring = exp(-((hackdir != NONE) ? 10.0 : 6.5) * dt);
				fplookoffset *= spring;
			}
		}
	}
	else {
		fpyaw = targetyaw;
		fplookoffset = 0.0;
	}

	if(!fpactive && !transitioning) {
		camdist = clamp(camdist + ((zoomout ? 1.0 : 0.0) - (zoomin ? 1.0 : 0.0)) * 18.0 * dt, 6.0, 46.0);
		camyaw = WrapAngle(camyaw + ((camright ? 1.0 : 0.0) - (camleft ? 1.0 : 0.0)) * 1.9 * dt);
		campitch = clamp(campitch + ((camup ? 1.0 : 0.0) - (camdown ? 1.0 : 0.0)) * 1.4 * dt, 0.28, M_PI * 0.48);
	}

	if(gamestate == READY) {
		statetimer -= dt;
		if(statetimer <= 0.0) {
			gamestate = PLAYING;
			WhenHudChanged();
		}
	}
	else
	if(gamestate == PLAYING) {
		if(vulntimer > 0.0)
			vulntimer = max(0.0, vulntimer - dt);
		StepPlayer(dt);
		if(gamestate == PLAYING)
			StepBots(dt);
	}
	else
	if(gamestate == DYING) {
		statetimer -= dt;
		deathphase += dt * 1.1;
		if(statetimer <= 0.0) {
			lives--;
			if(lives <= 0) {
				gamestate = GAMEOVER;
				WhenHudChanged();
			}
			else {
				ResetPositions();
				WhenHudChanged();
			}
		}
	}
	else
	if(gamestate == LEVELCLEAR) {
		statetimer -= dt;
		if(statetimer <= 0.0)
			AdvanceLevel();
	}

	StepParticles(dt);

	if(now - hudtick >= 45) {
		hudtick = now;
		WhenHudChanged();
	}

	Refresh();
}

bool HackManScene::Key(dword key, int count)
{
	bool down = !(key & K_KEYUP);
	dword k = key & ~(K_KEYUP | K_ALT | K_CTRL | K_SHIFT);

	if(!down) {
		switch(k) {
		case K_LEFT:
			camleft = false;
			break;
		case K_RIGHT:
			camright = false;
			break;
		case K_UP:
			zoomin = false;
			camup = false;
			break;
		case K_DOWN:
			zoomout = false;
			camdown = false;
			break;
		case K_Q:
			camleft = false;
			break;
		case K_E:
			camright = false;
			break;
		case K_F:
			fpkeyheld = false;
			break;
		default:
			break;
		}
		return true;
	}

	if(key & K_CTRL) {
		switch(k) {
		case K_LEFT:
			camleft = true;
			break;
		case K_RIGHT:
			camright = true;
			break;
		case K_UP:
			zoomin = true;
			break;
		case K_DOWN:
			zoomout = true;
			break;
		default:
			break;
		}
		return true;
	}

	switch(k) {
		case K_LEFT:
		case K_A:
			if(gamestate == READY || gamestate == PLAYING)
				HandleDirInput(LEFT);
			break;
		case K_RIGHT:
		case 'D':
		case 'd':
			if(gamestate == READY || gamestate == PLAYING)
				HandleDirInput(RIGHT);
			break;
		case K_UP:
		case 'W':
		case 'w':
			if(gamestate == READY || gamestate == PLAYING)
				HandleDirInput(UP);
			break;
		case K_DOWN:
		case 'S':
		case 's':
			if(gamestate == READY || gamestate == PLAYING)
				HandleDirInput(DOWN);
			break;
		case 'Q':
		case 'q':
			camleft = true;
			break;
		case 'E':
		case 'e':
			camright = true;
			break;
		case 'F':
		case 'f':
			if(!fpkeyheld) {
				fpkeyheld = true;
				TriggerTransition();
			}
			break;
		case K_TAB:
			WhenToggleSidebar();
			break;
		case K_SPACE:
		case K_ENTER:
			if(gamestate == GAMEOVER)
				RestartGame();
			else
			if(gamestate == PLAYING) {
				gamestate = PAUSED;
				WhenHudChanged();
			}
			else
			if(gamestate == PAUSED) {
				gamestate = PLAYING;
				WhenHudChanged();
			}
			break;
		case 'R':
		case 'r':
			RestartGame();
			break;
		default:
			return false;
	}

	Refresh();
	return true;
}

void HackManScene::LostFocus()
{
	camleft = false;
	camright = false;
	camup = false;
	camdown = false;
	zoomin = false;
	zoomout = false;
	mousedrag = false;
	fpkeyheld = false;
	SculptorCtrl::LostFocus();
}

void HackManScene::MouseWheel(Point p, int zdelta, dword keyflags)
{
	if(!fpactive && !transitioning) {
		camdist = clamp(camdist - zdelta * 0.015, 6.0, 46.0);
		Refresh();
	}
}

void HackManScene::LeftDown(Point p, dword keyflags)
{
	SetFocus();
	mousedrag = true;
	mousep = p;
	SetCapture();
}

void HackManScene::LeftUp(Point p, dword keyflags)
{
	mousedrag = false;
	ReleaseCapture();
}

void HackManScene::MouseMove(Point p, dword keyflags)
{
	if(!mousedrag || transitioning)
		return;

	double dxm = double(p.x - mousep.x);
	double dym = double(p.y - mousep.y);
	mousep = p;

	double sens = 0.0055;
	if(fpactive) {
		fplookoffset = clamp(fplookoffset - dxm * sens, -1.15, 1.15);
	}
	else {
		camyaw = WrapAngle(camyaw + dxm * sens);
		campitch = clamp(campitch + dym * sens, 0.28, M_PI * 0.48);
	}
	Refresh();
}