#ifndef _HackMan_HackMan_h_
#define _HackMan_HackMan_h_

#include <CtrlLib/CtrlLib.h>
#include <SculptorCtrl/SculptorCtrl.h>

using namespace Upp;

extern const int    dx[4];
extern const int    dr[4];
extern const double yawdir[4];
extern const int    tunnelrow;

struct HackManScene : SculptorCtrl {
	enum Dir {
		NONE  = -1,
		RIGHT = 0,
		UP    = 1,
		LEFT  = 2,
		DOWN  = 3
	};

	enum GameState {
		READY,
		PLAYING,
		PAUSED,
		DYING,
		LEVELCLEAR,
		GAMEOVER
	};

	enum BotState {
		INCORE,
		EXITING,
		ACTIVE,
		RETURNING
	};

	struct Bot : Moveable<Bot> {
		String  name;
		Color   color;
		int     startrow  = 0;
		int     startcol  = 0;
		int     row       = 0;
		int     col       = 0;
		int     scatterr  = 0;
		int     scatterc  = 0;
		int     dir       = LEFT;
		int     state     = INCORE;
		Point3D pos;
		double  bobphase  = 0.0;
		double  docktimer = 0.0;
	};

	struct Particle : Moveable<Particle> {
		Point3D pos;
		Point3D vel;
		Color   color;
		double  life    = 0.0;
		double  maxlife = 0.0;
		double  size    = 0.0;
	};

	int     rows;
	int     cols;
	int     gaterow;
	int     gatecol;
	int     bonusrow;
	int     bonuscol;
	double  cellsize;
	double  startx;
	double  starty;

	int     hackdir;
	int     wantdir;
	int     facing;
	int     hackstartr;
	int     hackstartc;
	double  animphase;
	double  deathphase;

	int     gamestate;
	int     score;
	int     highscore;
	int     lives;
	int     level;
	int     vulnstreak;
	int     nodesinitial;
	double  vulntimer;
	double  statetimer;
	double  modetimer;
	bool    scattermode;

	bool    bonusactive;
	bool    bonusspawned;
	double  bonustimer;
	Point3D bonuspos;

	double  animtime;
	int     lasttick;
	int     hudtick;

	double  camdist;
	double  camyaw;
	double  campitch;
	double  fpyaw;
	double  fplookoffset;
	bool    fpactive;
	bool    transitioning;
	double  transt;
	Point3D transfromeye;
	Point3D transfromtarget;
	double  transfromfov;
	Point3D lasteye;
	Point3D lasttarget;
	double  lastfov;

	bool    camleft;
	bool    camright;
	bool    camup;
	bool    camdown;
	bool    zoomin;
	bool    zoomout;
	bool    mousedrag;
	bool    fpkeyheld;

	// Containers & runtime state
	Vector<String>      map;
	Vector<Vector<int>> dockdist;
	Vector<Box3D>       walls;
	Vector<Box3D>       gridlines;
	Vector<Point3D>     nodes;
	Vector<Point3D>     cores;
	Vector<Bot>         bots;
	Vector<Particle>    particles;
	Point3D             hackpos;
	Point               mousep;

	// Models
	ModelGL boardmodel;
	ModelGL boardframemodel;
	ModelGL dockfloormodel;
	ModelGL gridlinemodel;
	ModelGL wallbasemodel;
	ModelGL walltrimmodel;
	ModelGL walluppermodel;
	ModelGL wallcapmodel;
	ModelGL wallflashmodel;
	ModelGL gatemodel;
	ModelGL portalmodel;
	ModelGL nodemodel;
	ModelGL coremodel;
	ModelGL corehalomodel;
	ModelGL playerframemodel;
	ModelGL playercoremodel;
	ModelGL playerarrowmodel;
	ModelGL botbodymodel[4];
	ModelGL botringmodel;
	ModelGL botvulnmodel;
	ModelGL botflashmodel;
	ModelGL botbeaconmodel;
	ModelGL botbeaconringmodel;
	ModelGL shadowmodel;
	ModelGL sparkmodel;
	ModelGL bonusmodel;
	ModelGL bonushalomodel;

	Event<> WhenHudChanged;
	Event<> WhenToggleSidebar;

	HackManScene();

	// Map
	void    ComputeDockDistances();
	void    BuildMap(bool resetscore);
	bool    IsWall(int r, int c) const;
	bool    IsWalkable(int r, int c, bool allowgate) const;
	Point3D CellCenter(int r, int c) const;
	void    CellCoords(const Point3D& p, int& r, int& c) const;

	// Game
	void    ResetPositions();
	void    RestartGame();
	void    AdvanceLevel();
	void    SpawnBurst(const Point3D& pos, Color c, int count, double speed, double size, double life);
	Point3D StdEye() const;
	Point3D FpEye() const;
	Point3D FpTarget(const Point3D& eye) const;
	void    TriggerTransition();
	void    HandleDirInput(int inputdir);
	void    StepPlayer(double dt);
	void    ChooseBotDir(Bot& b);
	void    ChooseReturnDir(Bot& b);
	void    StepBots(double dt);
	void    StepParticles(double dt);
	void    Update();

	bool    Key(dword key, int count) override;
	void    LostFocus() override;
	void    MouseWheel(Point p, int zdelta, dword keyflags) override;
	void    LeftDown(Point p, dword keyflags) override;
	void    LeftUp(Point p, dword keyflags) override;
	void    MouseMove(Point p, dword keyflags) override;

	// Render
	void    BuildModels();
	void    Render(GLScene& gls) override;
	void    RenderBoard(GLScene& gls);
	void    RenderWalls(GLScene& gls);
	void    RenderNodes(GLScene& gls);
	void    RenderBonus(GLScene& gls);
	void    RenderPlayer(GLScene& gls, bool hideplayer);
	void    RenderBots(GLScene& gls);
	void    RenderParticles(GLScene& gls);
};

struct HudTopBar : Ctrl {
	HackManScene* scene;
	bool          sidebaropen;
	Rect          togglerect;
	Event<>       WhenToggleSidebar;

	HudTopBar();
	void LeftDown(Point p, dword keyflags) override;
	void Paint(Draw& w) override;
};

struct HudSideBar : Ctrl {
	HackManScene* scene;

	HudSideBar();
	void LeftDown(Point p, dword keyflags) override;
	void Paint(Draw& w) override;
};

#endif