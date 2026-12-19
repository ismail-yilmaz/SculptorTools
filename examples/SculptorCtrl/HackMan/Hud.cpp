#include "HackMan.h"

struct LegendItem {
	const char *key;
	const char *action;
};

static const LegendItem fpkeys[] = {
	{ "W / Up",    "Forward" },
	{ "S / Down",  "Reverse 180" },
	{ "A / Left",  "Turn Left" },
	{ "D / Right", "Turn Right" },
	{ "Q/E, Drag", "Peek Angle" },
	{ "F",         "Overhead View" },
	{ "Space",     "Pause / Resume" },
	{ "R / Tab",   "Restart / Radar" },
};

static const LegendItem ovkeys[] = {
	{ "Arrows",    "Move" },
	{ "W A S D",   "Move" },
	{ "Q/E, Drag", "Orbit Camera" },
	{ "Wheel",     "Zoom" },
	{ "F",         "First-Person" },
	{ "Space",     "Pause / Resume" },
	{ "R / Tab",   "Restart / Radar" },
};

static String BuildLegendQtf(const LegendItem *items, int count, Color keycol, Color actcol)
{
	String kf = Format("*+75@(%d.%d.%d)", keycol.GetR(), keycol.GetG(), keycol.GetB());
	String af = Format("+75@(%d.%d.%d)",  actcol.GetR(), actcol.GetG(), actcol.GetB());

	String qtf = "\1{{42:58f0g0 ";
	for(int i = 0; i < count; i++) {
		if(i > 0)
			qtf << ":: ";
		qtf << '[' << kf << ' ' << DeQtf(items[i].key) << "]:: "
			<< '[' << af << ' ' << DeQtf(items[i].action) << ']';
	}
	qtf << "}}";
	return qtf;
}

static void DrawHackIcon(Draw& w, int cx, int cy, int r, Color frame, Color core)
{
	Point outer[4] = {
		Point(cx, cy - r),
		Point(cx + r, cy),
		Point(cx, cy + r),
		Point(cx - r, cy)
	};
	int ir = max(2, r - 2);
	Point inner[4] = {
		Point(cx, cy - ir),
		Point(cx + ir, cy),
		Point(cx, cy + ir),
		Point(cx - ir, cy)
	};
	int cr = max(2, r / 2 - 1);
	w.DrawPolygon(outer, 4, frame, 0, Null);
	w.DrawPolygon(inner, 4, Color(8, 12, 26), 0, Null);
	w.DrawEllipse(cx - cr, cy - cr, cr * 2, cr * 2, core, 0, Null);
}

HudTopBar::HudTopBar()
: scene(nullptr)
, sidebaropen(true)
, togglerect(0, 0, 0, 0)
{
}

void HudTopBar::LeftDown(Point p, dword keyflags)
{
	if(togglerect.Contains(p))
		WhenToggleSidebar();
	if(scene)
		scene->SetFocus();
}

void HudTopBar::Paint(Draw& w)
{
	Size sz = GetSize();
	w.DrawRect(sz, Color(8, 12, 26));
	w.DrawRect(0, sz.cy - 2, sz.cx, 2, Color(38, 118, 255));
	if(!scene)
		return;

	Font flbl = SansSerifZ(10).Bold();
	Font fnum = SansSerifZ(20).Bold();
	Font fmid = SansSerifZ(13).Bold();

	w.DrawText(16, 6, "SCORE", flbl, Color(110, 148, 220));
	w.DrawText(16, 20, Format("%06d", scene->score), fnum, Color(86, 248, 224));

	w.DrawText(142, 6, "HIGH", flbl, Color(110, 148, 220));
	w.DrawText(142, 20, Format("%06d", scene->highscore), fnum, Color(230, 240, 255));

	String badge;
	Color badgecol = Color(56, 168, 255);
	if(scene->gamestate == HackManScene::READY) {
		badge = "READY!";
		badgecol = Color(48, 240, 214);
	}
	else
	if(scene->gamestate == HackManScene::PAUSED) {
		badge = "PAUSED";
		badgecol = Color(180, 195, 220);
	}
	else
	if(scene->gamestate == HackManScene::GAMEOVER) {
		badge = "GAME OVER  [R]";
		badgecol = Color(255, 76, 86);
	}
	else
	if(scene->gamestate == HackManScene::LEVELCLEAR) {
		badge = "SECTOR CLEAR!";
		badgecol = Color(90, 255, 168);
	}
	else
	if(scene->vulntimer > 0.0) {
		badge = Format("OVERRIDE  %.1f`s", scene->vulntimer);
		badgecol = Color(96, 220, 255);
	}
	else
	if(scene->transitioning) {
		badge = "TRANSITIONING...";
		badgecol = Color(170, 130, 255);
	}
	else
	if(scene->fpactive) {
		badge = "FIRST-PERSON VIEW";
		badgecol = Color(72, 230, 255);
	}
	else {
		badge = "OVERHEAD VIEW";
		badgecol = Color(86, 168, 255);
	}

	Size tsz = GetTextSize(badge, fmid);
	int bw = max(172, tsz.cx + 28);
	int bx = (sz.cx - bw) / 2;
	int by = 10;
	w.DrawRect(bx, by, bw, 28, Color(16, 26, 54));
	w.DrawRect(bx, by, bw, 1, badgecol);
	w.DrawRect(bx, by + 27, bw, 1, badgecol);
	w.DrawText(bx + (bw - tsz.cx) / 2, by + (28 - tsz.cy) / 2, badge, fmid, badgecol);

	if(scene->vulntimer > 0.0) {
		double frac = clamp(scene->vulntimer / 8.0, 0.0, 1.0);
		int pw = fround(bw * frac);
		w.DrawRect(bx, by + 32, bw, 5, Color(22, 32, 62));
		w.DrawRect(bx, by + 32, pw, 5, scene->vulntimer < 2.2 ? Color(255, 110, 120) : Color(64, 210, 255));
	}

	int rx = sz.cx - 16;
	int btw = 68;
	int bth = 24;
	togglerect = RectC(rx - btw, 16, btw, bth);
	Color btcol = sidebaropen ? Color(72, 230, 255) : Color(110, 148, 220);
	Color btbg = sidebaropen ? Color(20, 42, 82) : Color(14, 22, 46);
	w.DrawRect(togglerect, btbg);
	w.DrawRect(togglerect.left, togglerect.top, btw, 1, btcol);
	w.DrawRect(togglerect.left, togglerect.bottom - 1, btw, 1, btcol);
	w.DrawRect(togglerect.left, togglerect.top, 1, bth, btcol);
	w.DrawRect(togglerect.right - 1, togglerect.top, 1, bth, btcol);
	String blbl = "RADAR";
	Size bsz = GetTextSize(blbl, flbl);
	w.DrawText(togglerect.left + (btw - bsz.cx) / 2, togglerect.top + (bth - bsz.cy) / 2, blbl, flbl, btcol);

	rx = togglerect.left - 16;
	String lvl = Format("LVL %d", scene->level);
	Size lsz = GetTextSize(lvl, fmid);
	w.DrawText(rx - lsz.cx, 18, lvl, fmid, Color(168, 215, 255));

	int lx = rx - lsz.cx - 26;
	for(int i = 0; i < scene->lives; i++)
		DrawHackIcon(w, lx - i * 26, 28, 9, Color(28, 238, 212), Color(186, 255, 246));
}

HudSideBar::HudSideBar()
: scene(nullptr)
{
}

void HudSideBar::LeftDown(Point p, dword keyflags)
{
	if(scene)
		scene->SetFocus();
}

void HudSideBar::Paint(Draw& w)
{
	Size sz = GetSize();
	w.DrawRect(sz, Color(8, 12, 26));
	w.DrawRect(0, 0, 2, sz.cy, Color(28, 72, 165));
	if(!scene || scene->rows <= 0 || scene->cols <= 0 || sz.cx < 48)
		return;

	Font fhdr = SansSerifZ(10).Bold();
	Font ftxt = SansSerifZ(10);

	w.DrawText(14, 12, "TACTICAL RADAR", fhdr, Color(110, 165, 255));

	int pad = 14;
	int cw = (sz.cx - pad * 2) / scene->cols;
	if(cw < 1)
		return;
	int ch = cw;
	int mw = cw * scene->cols;
	int mh = ch * scene->rows;
	int ox = (sz.cx - mw) / 2;
	int oy = 30;

	for(int r = 0; r < scene->rows; r++) {
		for(int c = 0; c < scene->cols; c++) {
			char m = scene->map[r][c];
			int x = ox + c * cw;
			int y = oy + r * ch;
			if(m == '#')
				w.DrawRect(x, y, cw, ch, Color(28, 78, 210));
			else
			if(m == '-')
				w.DrawRect(x, y + ch / 3, cw, max(2, ch / 3), Color(255, 110, 220));
		}
	}

	for(const auto& p : scene->nodes) {
		int px = ox + fround(((p.x - scene->startx) / (scene->cols * scene->cellsize)) * mw);
		int py = oy + fround(((scene->starty - p.y) / (scene->rows * scene->cellsize)) * mh);
		w.DrawRect(px - 1, py - 1, 2, 2, Color(255, 216, 130));
	}

	for(const auto& p : scene->cores) {
		int px = ox + fround(((p.x - scene->startx) / (scene->cols * scene->cellsize)) * mw);
		int py = oy + fround(((scene->starty - p.y) / (scene->rows * scene->cellsize)) * mh);
		int pr = (ffloor(scene->animtime * 6.0) % 2 == 0) ? 3 : 2;
		w.DrawEllipse(px - pr, py - pr, pr * 2, pr * 2, Color(180, 248, 255), 0, Null);
	}

	if(scene->bonusactive) {
		int fx = ox + fround(((scene->bonuspos.x - scene->startx) / (scene->cols * scene->cellsize)) * mw);
		int fy = oy + fround(((scene->starty - scene->bonuspos.y) / (scene->rows * scene->cellsize)) * mh);
		w.DrawEllipse(fx - 3, fy - 3, 6, 6, Color(255, 56, 86), 0, Null);
	}

	// Heading cone aligned with camera view yaw in FPV or facing in Overhead
	int pmx = ox + fround(((scene->hackpos.x - scene->startx) / (scene->cols * scene->cellsize)) * mw);
	int pmy = oy + fround(((scene->starty - scene->hackpos.y) / (scene->rows * scene->cellsize)) * mh);
	double vy = scene->fpyaw + scene->fplookoffset;
	Point cone[3];
	cone[0] = Point(pmx, pmy);
	cone[1] = Point(pmx + fround(cos(vy + 0.44) * 26), pmy - fround(sin(vy + 0.44) * 26));
	cone[2] = Point(pmx + fround(cos(vy - 0.44) * 26), pmy - fround(sin(vy - 0.44) * 26));
	w.DrawPolygon(cone, 3, Color(24, 66, 68), 0, Null);

	for(const auto& b : scene->bots) {
		int gx = ox + fround(((b.pos.x - scene->startx) / (scene->cols * scene->cellsize)) * mw);
		int gy = oy + fround(((scene->starty - b.pos.y) / (scene->rows * scene->cellsize)) * mh);
		Color gc = (b.state == HackManScene::RETURNING)
			? White()
			: ((scene->vulntimer > 0.0 && b.state != HackManScene::INCORE) ? Color(64, 108, 255) : b.color);
		w.DrawEllipse(gx - 3, gy - 3, 6, 6, gc, 0, Null);
	}

	Point marker[4] = {
		Point(pmx, pmy - 4),
		Point(pmx + 4, pmy),
		Point(pmx, pmy + 4),
		Point(pmx - 4, pmy)
	};
	w.DrawPolygon(marker, 4, Color(28, 238, 212), 0, Null);

	int ly = oy + mh + 22;
	w.DrawText(14, ly, "BOTS", fhdr, Color(110, 165, 255));
	ly += 18;
	for(const auto& b : scene->bots) {
		w.DrawEllipse(16, ly + 3, 8, 8, b.color, 0, Null);
		w.DrawText(30, ly, b.name, ftxt, Color(220, 232, 250));
		const char* st = "CHASE";
		Color sc = Color(255, 130, 130);
		if(b.state == HackManScene::INCORE) {
			st = "WAIT";
			sc = Color(145, 160, 195);
		}
		else
		if(b.state == HackManScene::EXITING) {
			st = "EXIT";
			sc = Color(255, 210, 100);
		}
		else
		if(b.state == HackManScene::RETURNING) {
			st = "RETURN";
			sc = Color(230, 240, 255);
		}
		else
		if(scene->vulntimer > 0.0) {
			st = "VULN";
			sc = Color(96, 220, 255);
		}
		else
		if(scene->scattermode) {
			st = "SCAT";
			sc = Color(165, 215, 255);
		}
		Size ssz = GetTextSize(st, fhdr);
		w.DrawText(sz.cx - 14 - ssz.cx, ly, st, fhdr, sc);
		ly += 18;
	}

	ly += 14;
	w.DrawText(14, ly, Format("NODES  %d / %d", scene->nodes.GetCount(), scene->nodesinitial),
			fhdr, Color(86, 248, 224));
	ly += 24;

	w.DrawText(14, ly, scene->fpactive ? "FPV CONTROLS" : "OVERHEAD CONTROLS", fhdr, Color(110, 165, 255));
	ly += 16;
	const LegendItem *list = scene->fpactive ? fpkeys : ovkeys;
	int cnt = scene->fpactive ? __countof(fpkeys) : __countof(ovkeys);
	int keyw = 0;
	for(int i = 0; i < cnt; i++)
		keyw = max(keyw, GetTextSize(list[i].key, ftxt).cx);
	int actx = 14 + keyw + 12;
	for(int i = 0; i < cnt; i++) {
		w.DrawText(14, ly, list[i].key, ftxt, Color(210, 226, 250));
		w.DrawText(actx, ly, list[i].action, ftxt, Color(160, 184, 218));
		ly += 15;
	}
}