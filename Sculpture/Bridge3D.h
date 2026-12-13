#ifndef _Upp_Sculpture_Bridge3D_h_
#define _Upp_Sculpture_Bridge3D_h_

namespace Upp {

inline MeshTarget MakeMeshTarget(Model3D& model)
{
	MeshTarget t;
	t.identity        = &model;
	t.defaultcolor    = model.defaultcolor;
	t.flipwinding     = false;
	t.RegisterTexture = [&model](const Image& img)     { return model.AddTexture(img); };
	t.AddMaterial     = [&model](const ObjMaterial& m) {
		Model3D::Material mm;
		mm.name        = m.name;
		mm.ambient     = m.ambient;
		mm.diffuse     = m.diffuse;
		mm.specular    = m.specular;
		mm.shininess   = m.shininess;
		mm.alpha       = m.alpha;
		mm.illum       = m.illum;
		mm.texture     = m.texture;
		mm.specularmap = m.specularmap;
		mm.bumpmap     = m.bumpmap;
		mm.alphamask   = m.alphamask;
		mm.textureid   = m.textureid;
		return model.AddMaterial(mm);
	};
	t.AddVertex       = [&model](const ObjVertex& v) {
		int idx = model.vertices.GetCount();
		Model3D::Vertex vx;
		vx.position   = v.position;
		vx.normal     = v.normal;
		vx.texcoord   = v.texcoord;
		vx.color      = v.color;
		vx.materialid = v.materialid;
		vx.textureid  = v.textureid;
		model.AddVertex(vx);
		return idx;
	};
	t.GetPosition     = [&model](int idx)                   { return model.vertices[idx].position; };
	t.SetNormal       = [&model](int idx, const Point3D& n) { model.vertices[idx].normal = n; };
	t.AddTriangle     = [&model](int a, int b, int c)       { model.AddTriangle(a, b, c); };
	t.AddEdge         = [&model](int a, int b)              { model.AddEdge(a, b); };
	t.Finish          = [&model]()                          { model.InvalidateBvh(); };
	return t;
}

inline bool LoadModel(Function<Model3D *(const String& name)> getmodel,
                      const String& data, const String& basedir = Null)
{
	if(!getmodel)
		return false;
	return LoadMesh([&](const String& name, MeshTarget& out) {
		Model3D *m = getmodel(name);
		if(!m)
			return false;
		out = MakeMeshTarget(*m);
		return true;
	}, data, basedir);
}

inline bool LoadModel(Function<Model3D *(const String& name)> getmodel,
                      const String& data, const VectorMap<String, ObjMaterial>& mats)
{
	if(!getmodel)
		return false;
	return LoadMesh([&](const String& name, MeshTarget& out) {
		Model3D *m = getmodel(name);
		if(!m)
			return false;
		out = MakeMeshTarget(*m);
		return true;
	}, data, mats);
}

inline bool LoadModelFromFile(Function<Model3D *(const String& name)> getmodel, const String& path)
{
	String fp = GetFullPath(path);
	return LoadModel(pick(getmodel), LoadFileBOM(fp), GetFileFolder(fp));
}

inline bool LoadModel(Model3D& model, const String& data, const String& basedir = Null)
{
	model.Clear();
	MeshTarget t = MakeMeshTarget(model);
	return LoadMesh(t, data, basedir);
}

inline bool LoadModel(Model3D& model, const String& data, const VectorMap<String, ObjMaterial>& mats)
{
	model.Clear();
	MeshTarget t = MakeMeshTarget(model);
	return LoadMesh(t, data, mats);
}

inline bool LoadModelFromFile(Model3D& model, const String& path)
{
	model.Clear();
	MeshTarget t = MakeMeshTarget(model);
	return LoadMeshFromFile(t, path);
}

inline bool LoadModel(ArrayMap<String, Model3D>& models, const String& data, const String& basedir = Null)
{
	models.Clear();
	return LoadModel([&](const String& name) -> Model3D * { return &models.GetAdd(name); }, data, basedir);
}

inline bool LoadModel(ArrayMap<String, Model3D>& models, const String& data,
                      const VectorMap<String, ObjMaterial>& mats)
{
	models.Clear();
	return LoadModel([&](const String& name) -> Model3D * { return &models.GetAdd(name); }, data, mats);
}

inline bool LoadModelFromFile(ArrayMap<String, Model3D>& models, const String& path)
{
	models.Clear();
	return LoadModelFromFile([&](const String& name) -> Model3D * { return &models.GetAdd(name); }, path);
}

}

#endif