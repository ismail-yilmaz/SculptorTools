#include "HackMan.h"

extern const int    dx[4]     = { 1, 0, -1, 0 }; // RIGHT, UP, LEFT, DOWN
extern const int    dr[4]     = { 0, -1, 0, 1 };
extern const double yawdir[4] = { 0.0, M_PI * 0.5, M_PI, -M_PI * 0.5 };
extern const int    tunnelrow = 11;

void HackManScene::ComputeDockDistances()
{
	dockdist.Clear();
	dockdist.SetCount(rows);
	for(int r = 0; r < rows; r++)
		dockdist[r].SetCount(cols, 999);

	int targetr = max(0, gaterow - 1);
	int targetc = gatecol;
	dockdist[targetr][targetc] = 0;

	Vector<Point> q;
	q.Add(Point(targetc, targetr));
	for(int i = 0; i < q.GetCount(); i++) {
		Point cur = q[i];
		int cd = dockdist[cur.y][cur.x];
		for(int d = 0; d < 4; d++) {
			int nr = cur.y + dr[d];
			int nc = cur.x + dx[d];
			if(nr < 0 || nr >= rows)
				continue;
			if(nc < 0)
				nc = cols - 1;
			else
			if(nc >= cols)
				nc = 0;
			if(map[nr][nc] == '#' || map[nr][nc] == '-')
				continue;
			if(dockdist[nr][nc] > cd + 1) {
				dockdist[nr][nc] = cd + 1;
				q.Add(Point(nc, nr));
			}
		}
	}
}

void HackManScene::BuildMap(bool resetscore)
{
	walls.Clear();
	gridlines.Clear();
	nodes.Clear();
	cores.Clear();
	bots.Clear();
	particles.Clear();

	static const char* layout[] = {
		"###################",
		"#o..#.........#..o#",
		"#.#.#.###.###.#.#.#",
		"#.#...#.....#...#.#",
		"#...#.#.#.#.#.#...#",
		"#.###...#.#...###.#",
		"#...###.# #.###...#",
		"#.#.#    T    #.#.#",
		"#.#.#  ##-##  #.#.#",
		"#...#  #BBB#  #...#",
		"####.  #####  .####",
		"    .         .    ",
		"####.# ##### #.####",
		"#....#.......#....#",
		"#.####.#####.####.#",
		"#o#......H......#o#",
		"#.#.###.#.#.###.#.#",
		"#...###.#.#.###...#",
		"#.#####.#.#.#####.#",
		"#.................#",
		"###################"
	};

	rows = __countof(layout);
	cols = int(strlen(layout[0]));
	map.Clear();
	for(int r = 0; r < rows; r++)
		map.Add(layout[r]);

	startx = -cols * cellsize * 0.5;
	starty =  rows * cellsize * 0.5;

	double minx = startx;
	double maxx = startx + cols * cellsize;
	double miny = starty - rows * cellsize;
	double maxy = starty;

	for(int c = 0; c <= cols; c++) {
		double gx = startx + c * cellsize;
		gridlines.Add(Box3D(Point3D(max(minx, gx - 0.015), miny, 0.0),
		                    Point3D(min(maxx, gx + 0.015), maxy, 0.012)));
	}
	for(int r = 0; r <= rows; r++) {
		double gy = starty - r * cellsize;
		gridlines.Add(Box3D(Point3D(minx, max(miny, gy - 0.015), 0.0),
		                    Point3D(maxx, min(maxy, gy + 0.015), 0.012)));
	}

	Color bcolors[4] = {
		{ 255, 58, 76 },
		{ 255, 108, 224 },
		{ 255, 168, 44 },
		{ 178, 232, 62 }
	};
	const char* bnames[4] = { "TRACER", "PROXY", "CIPHER", "DAEMON" };
	int scatrows[4] = { 1, 1, 19, 19 };
	int scatcols[4] = { 17, 1, 17, 1 };

	bots.SetCount(4);
	int bidx = 1;

	for(int r = 0; r < rows; r++) {
		for(int c = 0; c < cols; c++) {
			char ch = map[r][c];
			Point3D p = CellCenter(r, c);
			if(ch == '.') {
				p.z = 0.28;
				nodes.Add(p);
			}
			else
			if(ch == 'o') {
				p.z = 0.34;
				cores.Add(p);
			}
			else
			if(ch == '-') {
				gaterow = r;
				gatecol = c;
			}
			else
			if(ch == 'H') {
				hackstartr = r;
				hackstartc = c;
			}
			else
			if(ch == 'T') {
				Bot& b = bots[0];
				b.startrow = r;
				b.startcol = c;
				b.scatterr = scatrows[0];
				b.scatterc = scatcols[0];
				b.color = bcolors[0];
				b.name = bnames[0];
				b.bobphase = 0.0;
			}
			else
			if(ch == 'B' && bidx < 4) {
				Bot& b = bots[bidx];
				b.startrow = r;
				b.startcol = c;
				b.scatterr = scatrows[bidx];
				b.scatterc = scatcols[bidx];
				b.color = bcolors[bidx];
				b.name = bnames[bidx];
				b.bobphase = bidx * 1.4;
				bidx++;
			}
		}
	}

	nodesinitial = nodes.GetCount();
	bonuspos = CellCenter(bonusrow, bonuscol);
	bonuspos.z = 0.30;
	bonusactive = false;
	bonusspawned = false;
	bonustimer = 0.0;

	Vector<Vector<bool>> used;
	used.SetCount(rows);
	for(int r = 0; r < rows; r++)
		used[r].SetCount(cols, false);

	for(int r = 0; r < rows; r++) {
		for(int c = 0; c < cols; c++) {
			if(map[r][c] != '#' || used[r][c])
				continue;

			int w = 1;
			while(c + w < cols && map[r][c + w] == '#' && !used[r][c + w])
				w++;

			int h = 1;
			while(r + h < rows && map[r + h][c] == '#' && !used[r + h][c])
				h++;

			if(w >= h) {
				h = 1;
				for(int dc = 0; dc < w; dc++)
					used[r][c + dc] = true;
			}
			else {
				w = 1;
				for(int drs = 0; drs < h; drs++)
					used[r + drs][c] = true;
			}

			double x0 = startx + c * cellsize;
			double x1 = x0 + w * cellsize;
			double y1 = starty - r * cellsize;
			double y0 = y1 - h * cellsize;
			walls.Add(Box3D(Point3D(x0, y0, 0.0), Point3D(x1, y1, 0.96)));
		}
	}

	ComputeDockDistances();

	if(resetscore) {
		score = 0;
		lives = 3;
		level = 1;
	}

	ResetPositions();
	WhenHudChanged();
}

bool HackManScene::IsWall(int r, int c) const
{
	if(r < 0 || r >= rows || c < 0 || c >= cols)
		return true;
	return map[r][c] == '#';
}

bool HackManScene::IsWalkable(int r, int c, bool allowgate) const
{
	if(r < 0 || r >= rows)
		return false;
	if(c < 0 || c >= cols)
		return r == tunnelrow;
	char ch = map[r][c];
	if(ch == '#')
		return false;
	if(ch == '-' && !allowgate)
		return false;
	return true;
}

Point3D HackManScene::CellCenter(int r, int c) const
{
	return Point3D(
		startx + c * cellsize + cellsize * 0.5,
		starty - r * cellsize - cellsize * 0.5,
		0.44
	);
}

void HackManScene::CellCoords(const Point3D& p, int& r, int& c) const
{
	c = clamp(ffloor((p.x - startx) / cellsize), 0, cols - 1);
	r = clamp(ffloor((starty - p.y) / cellsize), 0, rows - 1);
}