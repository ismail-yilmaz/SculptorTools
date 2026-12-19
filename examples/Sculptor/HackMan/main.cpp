#include "HackMan.h"

struct HackManWindow : TopWindow {
	HackManScene  scene;
	HudTopBar     hudtop;
	HudSideBar    hudside;
	ParentCtrl    body;
	SplitterFrame sideframe;

	HackManWindow();
	void RefreshHud();
	void ToggleSidebar();
};

HackManWindow::HackManWindow()
{
	Title("3D Hack-Man");
	Sizeable().Zoomable().CenterScreen().SetRect(0, 0, 1220, 800);

	hudtop.scene = &scene;
	hudside.scene = &scene;

	body.AddFrame(sideframe.Right(hudside, 204));
	body.Add(scene.SizePos());

	Add(hudtop.HSizePos().TopPos(0, 56));
	Add(body.HSizePos().VSizePos(56, 0));

	scene.WhenHudChanged = [this] { RefreshHud(); };
	scene.WhenToggleSidebar = [this] { ToggleSidebar(); };
	hudtop.WhenToggleSidebar = [this] { ToggleSidebar(); };

	scene.SetFocus();
}

void HackManWindow::RefreshHud()
{
	hudtop.Refresh();
	if(hudside.IsShown())
		hudside.Refresh();
}

void HackManWindow::ToggleSidebar()
{
	bool show = !hudside.IsShown();
	if(show && hudside.GetSize().cx < 40)
		sideframe.Right(hudside, 204);
	hudside.Show(show);
	sideframe.Show(show);
	hudtop.sidebaropen = show;
	body.RefreshLayout();
	hudtop.Refresh();
	scene.SetFocus();
}

GUI_APP_MAIN
{
	HackManWindow().Run();
}