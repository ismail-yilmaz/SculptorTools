#include "Internal.h"

namespace Upp {

namespace {

float ReadFloatLe(const byte *p)
{
	float v;
	memcpy(&v, p, sizeof(float));
	return v;
}

Point3D ReadPoint3DLe(const byte *p)
{
	return Point3D(ReadFloatLe(p), ReadFloatLe(p + 4), ReadFloatLe(p + 8));
}

struct StlVertexKey : Moveable<StlVertexKey> {
	int px, py, pz;
	int nx, ny, nz;

	hash_t GetHashValue() const
	{
		return CombineHash(px, py, pz).Do(nx).Do(ny).Do(nz);
	}

	bool operator==(const StlVertexKey& b) const
	{
		return px == b.px && py == b.py && pz == b.pz && nx == b.nx && ny == b.ny && nz == b.nz;
	}
};

int AddStlVertex(MeshTarget& t, int& vertexcount, VectorMap<StlVertexKey, int>& vmap,
                 const Point3D& pos, const Point3D& norm)
{
	StlVertexKey key;
	key.px = fround(pos.x * 100000.0);
	key.py = fround(pos.y * 100000.0);
	key.pz = fround(pos.z * 100000.0);
	key.nx = fround(norm.x * 10000.0);
	key.ny = fround(norm.y * 10000.0);
	key.nz = fround(norm.z * 10000.0);

	int q = vmap.Find(key);
	if(q >= 0)
		return vmap[q];

	ObjVertex vx;
	vx.position = pos;
	vx.normal   = norm;
	vx.texcoord = Pointf(0.0f, 0.0f);
	vx.color    = t.defaultcolor;
	int idx = t.AddVertex ? t.AddVertex(vx) : vertexcount;
	vertexcount = max(vertexcount, idx + 1);
	vmap.Add(key, idx);
	return idx;
}

}

bool IsBinaryStl(const String& data)
{
	if(data.GetCount() < 84)
		return false;
	uint32 cnt = Peek32le(~data + 80);
	return cnt > 0 && (int64) 84 + (int64) cnt * 50 == data.GetCount();
}

bool LoadBinaryStl(Function<bool(const String& name, MeshTarget& target)> gettarget, const String& data)
{
	MeshTarget t;
	if(!gettarget("default", t) || !t.AddTriangle)
		return false;

	uint32 cnt = Peek32le(~data + 80);
	const byte *ptr = (const byte *) ~data + 84;
	VectorMap<StlVertexKey, int> vmap;
	int vertexcount = 0;
	bool any = false;

	for(uint32 i = 0; i < cnt; i++, ptr += 50) {
		Point3D n  = UnitVector(ReadPoint3DLe(ptr));
		Point3D v0 = ReadPoint3DLe(ptr + 12);
		Point3D v1 = ReadPoint3DLe(ptr + 24);
		Point3D v2 = ReadPoint3DLe(ptr + 36);

		if(IsNull(n))
			n = UnitVector(CrossProduct(v1 - v0, v2 - v0));
		if(IsNull(n))
			n = Point3D(0.0f, 1.0f, 0.0f);

		int a = AddStlVertex(t, vertexcount, vmap, v0, n);
		int b = AddStlVertex(t, vertexcount, vmap, v1, n);
		int c = AddStlVertex(t, vertexcount, vmap, v2, n);
		if(t.flipwinding)
			t.AddTriangle(a, c, b);
		else
			t.AddTriangle(a, b, c);
		any = true;
	}

	if(t.Finish)
		t.Finish();
	return any;
}

bool LoadAsciiStl(Function<bool(const String& name, MeshTarget& target)> gettarget, const String& src)
{
	CParser p(src);
	p.NoSkipComments();

	int sln = p.GetLine();
	if(!p.Id("solid"))
		return false;

	String name = p.GetLine() == sln ? ReadLineRest(p) : String();
	if(name.IsEmpty())
		name = "default";

	MeshTarget t;
	if(!gettarget(name, t) || !t.AddTriangle)
		return false;

	VectorMap<StlVertexKey, int> vmap;
	int vertexcount = 0;
	bool any = false;

	try {
		while(!p.IsEof()) {
			if(p.Id("endsolid"))
				break;

			if(p.Id("facet")) {
				Point3D n(0.0f, 1.0f, 0.0f);
				if(p.Id("normal")) {
					float nx = (float) p.ReadDouble();
					float ny = (float) p.ReadDouble();
					float nz = (float) p.ReadDouble();
					Point3D u = UnitVector(Point3D(nx, ny, nz));
					if(!IsNull(u))
						n = u;
				}

				if(p.Id("outer") && p.Id("loop")) {
					Point3D v[3];
					int vc = 0;
					while(!p.IsEof() && !p.Id("endloop")) {
						if(p.Id("vertex")) {
							float x = (float) p.ReadDouble();
							float y = (float) p.ReadDouble();
							float z = (float) p.ReadDouble();
							if(vc < 3)
								v[vc++] = Point3D(x, y, z);
						}
						else {
							p.SkipLine();
							p.Spaces();
						}
					}
					if(vc == 3) {
						Point3D fn = UnitVector(CrossProduct(v[1] - v[0], v[2] - v[0]));
						Point3D vn = IsNull(fn) ? n : fn;
						int a = AddStlVertex(t, vertexcount, vmap, v[0], vn);
						int b = AddStlVertex(t, vertexcount, vmap, v[1], vn);
						int c = AddStlVertex(t, vertexcount, vmap, v[2], vn);
						if(t.flipwinding)
							t.AddTriangle(a, c, b);
						else
							t.AddTriangle(a, b, c);
						any = true;
					}
				}
				p.Id("endfacet");
			}
			else {
				p.SkipLine();
				p.Spaces();
			}
		}
	}
	catch(const CParser::Error& e) {
		LLOG("ASCII STL parsing error: " << e);
		return false;
	}

	if(t.Finish)
		t.Finish();
	return any;
}

}