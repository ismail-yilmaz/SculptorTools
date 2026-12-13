#ifndef _Upp_Sculpture_h_
#define _Upp_Sculpture_h_

#include <Draw/Draw.h>
#include <Xform3D/Xform3D.h>

namespace Upp {

struct ObjMaterial : Moveable<ObjMaterial> {
	String name;
	RGBA   ambient   = { 51, 51, 51, 255 };
	RGBA   diffuse   = { 204, 204, 204, 255 };
	RGBA   specular  = { 0, 0, 0, 255 };
	float  shininess = 32.0f;
	float  alpha     = 1.0f;
	int    illum     = 2;
	Image  texture;
	Image  specularmap;
	Image  bumpmap;
	Image  alphamask;
	int64  textureid = 0;

	RGBA GetColor() const
	{
		return { diffuse.r, diffuse.g, diffuse.b, (byte) clamp(fround(alpha * 255.0f), 0, 255) };
	}
};

struct ObjVertex : Moveable<ObjVertex> {
	Point3D position;
	Point3D normal;
	Pointf  texcoord;
	RGBA    color      = White();
	int     materialid = -1;
	int64   textureid  = 0;
};

struct MeshTarget {
	void                                     *identity     = nullptr;
	RGBA                                      defaultcolor = White();
	bool                                      flipwinding  = false;
	Function<int64(const Image& img)>         RegisterTexture;
	Function<int(const ObjMaterial& m)>       AddMaterial;
	Function<int(const ObjVertex& v)>         AddVertex;
	Function<Point3D(int idx)>                GetPosition;
	Function<void(int idx, const Point3D& n)> SetNormal;
	Function<void(int a, int b, int c)>       AddTriangle;
	Function<void(int a, int b)>              AddEdge;
	Function<void()>                          Finish;
};

bool LoadMtl(const String& data, const String& basedir, VectorMap<String, ObjMaterial>& materials);
bool LoadMtlFromFile(const String& path, VectorMap<String, ObjMaterial>& materials);
VectorMap<String, ObjMaterial> LoadObjMaterials(const String& objdata, const String& basedir);

bool LoadMesh(Function<bool(const String& name, MeshTarget& target)> gettarget,
              const String& data, const String& basedir = Null);
bool LoadMesh(Function<bool(const String& name, MeshTarget& target)> gettarget,
              const String& data, const VectorMap<String, ObjMaterial>& mats);
bool LoadMeshFromFile(Function<bool(const String& name, MeshTarget& target)> gettarget,
                      const String& path);

bool LoadMesh(MeshTarget& target, const String& data, const String& basedir = Null);
bool LoadMesh(MeshTarget& target, const String& data, const VectorMap<String, ObjMaterial>& mats);
bool LoadMeshFromFile(MeshTarget& target, const String& path);

}

#ifdef _Upp_Sculptor_h_
#include "Bridge3D.h"
#endif

#ifdef _Upp_SculptorCtrl_h_
#include "BridgeGL.h"
#endif

#endif