#include "Internal.h"

namespace Upp {

bool LoadMesh(Function<bool(const String& name, MeshTarget& target)> gettarget,
              const String& data, const String& basedir)
{
	if(!gettarget || data.IsEmpty())
		return false;

	if(IsBinaryStl(data))
		return LoadBinaryStl(pick(gettarget), data);

	CParser p(data);
	p.NoSkipComments();
	if(p.IsId("solid"))
		return LoadAsciiStl(pick(gettarget), data);

	VectorMap<String, ObjMaterial> mats;
	if(!IsNull(basedir))
		mats = LoadObjMaterials(data, basedir);
	return LoadObjData(pick(gettarget), data, mats);
}

bool LoadMesh(Function<bool(const String& name, MeshTarget& target)> gettarget,
              const String& data, const VectorMap<String, ObjMaterial>& mats)
{
	if(!gettarget || data.IsEmpty())
		return false;

	if(IsBinaryStl(data))
		return LoadBinaryStl(pick(gettarget), data);

	CParser p(data);
	p.NoSkipComments();
	if(p.IsId("solid"))
		return LoadAsciiStl(pick(gettarget), data);

	return LoadObjData(pick(gettarget), data, mats);
}

bool LoadMeshFromFile(Function<bool(const String& name, MeshTarget& target)> gettarget,
                      const String& path)
{
	String fp = GetFullPath(path);
	return LoadMesh(pick(gettarget), LoadFileBOM(fp), GetFileFolder(fp));
}

bool LoadMesh(MeshTarget& target, const String& data, const String& basedir)
{
	return LoadMesh([&](const String&, MeshTarget& out) {
		out = target;
		return true;
	}, data, basedir);
}

bool LoadMesh(MeshTarget& target, const String& data, const VectorMap<String, ObjMaterial>& mats)
{
	return LoadMesh([&](const String&, MeshTarget& out) {
		out = target;
		return true;
	}, data, mats);
}

bool LoadMeshFromFile(MeshTarget& target, const String& path)
{
	String fp = GetFullPath(path);
	return LoadMesh(target, LoadFileBOM(fp), GetFileFolder(fp));
}

}