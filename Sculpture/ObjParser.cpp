#include "Internal.h"

namespace Upp {

namespace {

int ResolveObjIndex(int idx, int count)
{
	if(idx > 0)
		return idx <= count ? idx - 1 : -1;
	if(idx < 0) {
		int i = count + idx;
		return i >= 0 && i < count ? i : -1;
	}
	return -1;
}

struct VertexKey : Moveable<VertexKey> {
	int   v;
	int   vt;
	int   vn;
	int   mat;
	int64 tex;

	hash_t GetHashValue() const
	{
		return CombineHash(v, vt, vn).Do(mat).Do(tex);
	}

	bool operator==(const VertexKey& b) const
	{
		return v == b.v && vt == b.vt && vn == b.vn &&
		       mat == b.mat && tex == b.tex;
	}
};

struct PolyEdge : Moveable<PolyEdge> {
	int va, vb;
	int pa, pb;
};

struct MeshBuilder {
	MeshTarget                target;
	VectorMap<VertexKey, int> vmap;
	Vector<ObjMaterial>       boundmats;
	Index<uint64>             edges;
	Vector<PolyEdge>          triedges;
	bool                      haspolys = false;
	bool                      matbound = false;
	int                       matbase = -1;
	int                       curmat = -1;
	int64                     curtex = 0;
	RGBA                      curcol = White();
	String                    curmatname;
	int                       vertexcount = 0;

	void Init(MeshTarget&& t)
	{
		target = pick(t);
		curcol = target.defaultcolor;
	}

	void BindMaterials(const VectorMap<String, ObjMaterial>& mats)
	{
		if(matbound || mats.IsEmpty())
			return;
		matbound = true;
		matbase = 0;
		boundmats.SetCount(mats.GetCount());
		for(int i = 0; i < mats.GetCount(); i++) {
			ObjMaterial mm = mats[i];
			if(mm.textureid == 0 && !IsNull(mm.texture) && target.RegisterTexture)
				mm.textureid = target.RegisterTexture(mm.texture);
			int idx = target.AddMaterial ? target.AddMaterial(mm) : i;
			if(i == 0)
				matbase = idx;
			boundmats[i] = pick(mm);
		}
	}

	void SetMaterial(const String& name, const VectorMap<String, ObjMaterial>& mats)
	{
		curmatname = TrimBoth(name);
		BindMaterials(mats);
		int mi = mats.Find(curmatname);
		if(mi >= 0 && mi < boundmats.GetCount()) {
			const ObjMaterial& mm = boundmats[mi];
			curmat = target.AddMaterial ? matbase + mi : -1;
			curtex = mm.textureid;
			curcol = mm.GetColor();
		}
		else {
			curmat = -1;
			curtex = 0;
			curcol = target.defaultcolor;
		}
	}

	int AddVertex(int v, int vt, int vn, const Point3D& pos, const Point3D& norm, const Pointf& uv)
	{
		auto emit = [&]() {
			ObjVertex vx;
			vx.position   = pos;
			vx.normal     = norm;
			vx.texcoord   = uv;
			vx.color      = curcol;
			vx.materialid = curmat;
			vx.textureid  = curtex;
			int idx = target.AddVertex ? target.AddVertex(vx) : vertexcount;
			vertexcount = max(vertexcount, idx + 1);
			return idx;
		};

		if(vn < 0)
			return emit();

		VertexKey key;
		key.v   = v;
		key.vt  = vt;
		key.vn  = vn;
		key.mat = curmat;
		key.tex = curtex;

		int q = vmap.Find(key);
		if(q >= 0)
			return vmap[q];

		int idx = emit();
		vmap.Add(key, idx);
		return idx;
	}

	void AddEdge(int va, int vb, int pa, int pb)
	{
		if(!target.AddEdge || pa == pb || va < 0 || vb < 0)
			return;
		uint64 ek = ((uint64)(uint32) min(pa, pb) << 32) | (uint64)(uint32) max(pa, pb);
		int sc = edges.GetCount();
		if(edges.FindAdd(ek) == sc)
			target.AddEdge(va, vb);
	}

	void AddLine(const Vector<int>& lv, const Vector<int>& pv)
	{
		int n = lv.GetCount();
		for(int i = 0; i + 1 < n; i++)
			AddEdge(lv[i], lv[i + 1], pv[i], pv[i + 1]);
	}

	void AddFace(const Vector<int>& fv, const Vector<int>& pv, bool facehasvn)
	{
		int n = fv.GetCount();
		if(n < 3 || !target.AddTriangle)
			return;

		for(int i = 1; i + 1 < n; i++) {
			int a = fv[0];
			int b = target.flipwinding ? fv[i + 1] : fv[i];
			int c = target.flipwinding ? fv[i] : fv[i + 1];
			target.AddTriangle(a, b, c);

			if(!facehasvn && target.GetPosition && target.SetNormal) {
				if(a >= 0 && a < vertexcount && b >= 0 && b < vertexcount && c >= 0 && c < vertexcount) {
					Point3D p0 = target.GetPosition(a);
					Point3D p1 = target.GetPosition(b);
					Point3D p2 = target.GetPosition(c);
					Point3D fn = (p1 - p0) % (p2 - p0);
					Point3D un = fn.Squared() > 1e-12f ? fn.Normalized() : Point3D(0.0f, 1.0f, 0.0f);
					target.SetNormal(a, un);
					target.SetNormal(b, un);
					target.SetNormal(c, un);
				}
			}
		}

		if(n >= 4) {
			haspolys = true;
			for(int i = 0; i < n; i++) {
				int j = (i + 1) % n;
				AddEdge(fv[i], fv[j], pv[i], pv[j]);
			}
		}
		else
		if(haspolys) {
			for(int i = 0; i < 3; i++) {
				int j = (i + 1) % 3;
				AddEdge(fv[i], fv[j], pv[i], pv[j]);
			}
		}
		else {
			for(int i = 0; i < 3; i++) {
				int j = (i + 1) % 3;
				PolyEdge& pe = triedges.Add();
				pe.va = fv[i];
				pe.vb = fv[j];
				pe.pa = pv[i];
				pe.pb = pv[j];
			}
		}
	}

	void Finish()
	{
		if(haspolys) {
			for(const PolyEdge& e : triedges)
				AddEdge(e.va, e.vb, e.pa, e.pb);
		}
		triedges.Clear();
		if(target.Finish)
			target.Finish();
	}
};

struct FaceCorner {
	int v  = -1;
	int vt = -1;
	int vn = -1;
};

Point3D ComputePolygonNormal(const Vector<Point3D>& pos, const Vector<FaceCorner>& fc, bool flipwinding)
{
	Point3D n(0.0f, 0.0f, 0.0f);
	int cnt = fc.GetCount();
	for(int i = 0; i < cnt; i++) {
		if(fc[i].v < 0 || fc[(i + 1) % cnt].v < 0)
			continue;
		const Point3D& a = pos[fc[i].v];
		const Point3D& b = pos[fc[(i + 1) % cnt].v];
		n.x += (a.y - b.y) * (a.z + b.z);
		n.y += (a.z - b.z) * (a.x + b.x);
		n.z += (a.x - b.x) * (a.y + b.y);
	}
	if(flipwinding)
		n = -n;
	Point3D u = UnitVector(n);
	return IsNull(u) ? Point3D(0.0f, 1.0f, 0.0f) : u;
}

}

String ReadLineRest(CParser& p)
{
	const char *b = p.GetPtr();
	const char *e = b;
	while(*e && *e != '\r' && *e != '\n' && *e != '#')
		e++;
	String s = TrimBoth(String(b, e));
	p.SkipLine();
	p.Spaces();
	return s;
}

bool LoadObjData(Function<bool(const String& name, MeshTarget& target)> gettarget, const String& src,
                 const VectorMap<String, ObjMaterial>& mats)
{
	int est = max(src.GetCount() / 48, 64);
	Vector<Point3D> pos;
	Vector<Pointf>  uvs;
	Vector<Point3D> norms;
	pos.Reserve(est);
	uvs.Reserve(est);
	norms.Reserve(est);

	ArrayMap<void *, MeshBuilder> builders;
	MeshBuilder *cur = nullptr;
	uintptr_t anonid = 1;

	auto selectmesh = [&](const String& name) -> MeshBuilder * {
		String nm = TrimBoth(name);
		if(nm.IsEmpty())
			nm = "default";
		MeshTarget t;
		if(!gettarget(nm, t))
			return nullptr;
		void *id = t.identity ? t.identity : (void *)(anonid++);
		int q = builders.Find(id);
		if(q >= 0)
			return &builders[q];
		MeshBuilder& b = builders.Add(id);
		b.Init(pick(t));
		return &b;
	};

	auto ensuremesh = [&]() -> MeshBuilder * {
		if(!cur)
			cur = selectmesh("default");
		return cur;
	};

	Vector<FaceCorner> corners;
	Vector<int> fverts;
	Vector<int> pverts;

	CParser parser(src);
	parser.NoSkipComments();
	parser.Spaces();

	try {
		while(!parser.IsEof()) {
			int ln = parser.GetLine();
			if(parser.Id("v")) {
				float x = (float) parser.ReadDouble();
				float y = (float) parser.ReadDouble();
				float z = (float) parser.ReadDouble();
				pos.Add(Point3D(x, y, z));
				if(parser.GetLine() == ln) {
					parser.SkipLine();
					parser.Spaces();
				}
			}
			else
			if(parser.Id("vt")) {
				float x = (float) parser.ReadDouble();
				float y = (parser.GetLine() == ln && parser.IsDouble2()) ? (float) parser.ReadDouble() : 0.0f;
				uvs.Add(Pointf(x, 1.0f - y));
				if(parser.GetLine() == ln) {
					parser.SkipLine();
					parser.Spaces();
				}
			}
			else
			if(parser.Id("vn")) {
				float x = (float) parser.ReadDouble();
				float y = (float) parser.ReadDouble();
				float z = (float) parser.ReadDouble();
				norms.Add(Point3D(x, y, z));
				if(parser.GetLine() == ln) {
					parser.SkipLine();
					parser.Spaces();
				}
			}
			else
			if(parser.Id("o") || parser.Id("g")) {
				String nm = parser.GetLine() == ln ? ReadLineRest(parser) : String();
				MeshBuilder *mb = selectmesh(nm);
				if(mb) {
					if(cur && mb != cur) {
						if(!cur->curmatname.IsEmpty())
							mb->SetMaterial(cur->curmatname, mats);
						else {
							mb->curmatname.Clear();
							mb->curmat = -1;
							mb->curtex = 0;
							mb->curcol = mb->target.defaultcolor;
						}
					}
					cur = mb;
				}
			}
			else
			if(parser.Id("usemtl")) {
				String mn = parser.GetLine() == ln ? ReadLineRest(parser) : String();
				MeshBuilder *mb = ensuremesh();
				if(mb)
					mb->SetMaterial(mn, mats);
			}
			else
			if(parser.Id("f")) {
				corners.Clear();
				while(parser.GetLine() == ln && parser.IsInt()) {
					int vi = parser.ReadInt();
					int ti = 0;
					int ni = 0;

					if(parser.PeekChar() == '/') {
						parser.GetChar();
						if(parser.IsInt())
							ti = parser.ReadInt();
						if(parser.PeekChar() == '/') {
							parser.GetChar();
							if(parser.IsInt())
								ni = parser.ReadInt();
						}
					}
					parser.Spaces();

					FaceCorner fc;
					fc.v  = ResolveObjIndex(vi, pos.GetCount());
					fc.vt = (ti != 0) ? ResolveObjIndex(ti, uvs.GetCount()) : -1;
					fc.vn = (ni != 0) ? ResolveObjIndex(ni, norms.GetCount()) : -1;
					if(fc.v >= 0)
						corners.Add(fc);
				}

				if(parser.GetLine() == ln) {
					parser.SkipLine();
					parser.Spaces();
				}

				if(corners.GetCount() >= 3) {
					MeshBuilder *mb = ensuremesh();
					if(!mb)
						return false;

					bool hasvn = FindMatch(corners, [](const FaceCorner& c) { return c.vn >= 0; }) >= 0;
					bool missingvn = FindMatch(corners, [](const FaceCorner& c) { return c.vn < 0; }) >= 0;

					Point3D fnorm = (hasvn && missingvn)
					                ? ComputePolygonNormal(pos, corners, mb->target.flipwinding)
					                : Point3D(0.0f, 1.0f, 0.0f);

					fverts.Clear();
					pverts.Clear();
					fverts.Reserve(corners.GetCount());
					pverts.Reserve(corners.GetCount());

					for(int ci = 0; ci < corners.GetCount(); ci++) {
						const FaceCorner& fc = corners[ci];
						Point3D n  = (fc.vn >= 0 && fc.vn < norms.GetCount()) ? norms[fc.vn] : fnorm;
						Pointf  uv = (fc.vt >= 0 && fc.vt < uvs.GetCount()) ? uvs[fc.vt] : Pointf(0.0f, 0.0f);
						fverts.Add(mb->AddVertex(fc.v, fc.vt, fc.vn, pos[fc.v], n, uv));
						pverts.Add(fc.v);
					}
					mb->AddFace(fverts, pverts, hasvn);
				}
			}
			else
			if(parser.Id("l")) {
				corners.Clear();
				while(parser.GetLine() == ln && parser.IsInt()) {
					int vi = parser.ReadInt();
					int ti = 0;

					if(parser.PeekChar() == '/') {
						parser.GetChar();
						if(parser.IsInt())
							ti = parser.ReadInt();
					}
					parser.Spaces();

					FaceCorner fc;
					fc.v  = ResolveObjIndex(vi, pos.GetCount());
					fc.vt = (ti != 0) ? ResolveObjIndex(ti, uvs.GetCount()) : -1;
					if(fc.v >= 0)
						corners.Add(fc);
				}

				if(parser.GetLine() == ln) {
					parser.SkipLine();
					parser.Spaces();
				}

				if(corners.GetCount() >= 2) {
					MeshBuilder *mb = ensuremesh();
					if(!mb)
						return false;

					fverts.Clear();
					pverts.Clear();
					fverts.Reserve(corners.GetCount());
					pverts.Reserve(corners.GetCount());

					for(int ci = 0; ci < corners.GetCount(); ci++) {
						const FaceCorner& fc = corners[ci];
						Pointf uv = (fc.vt >= 0 && fc.vt < uvs.GetCount()) ? uvs[fc.vt] : Pointf(0.0f, 0.0f);
						fverts.Add(mb->AddVertex(fc.v, fc.vt, -1, pos[fc.v], Point3D(0.0f, 1.0f, 0.0f), uv));
						pverts.Add(fc.v);
					}
					mb->AddLine(fverts, pverts);
				}
			}
			else {
				parser.SkipLine();
				parser.Spaces();
			}
		}
	}
	catch(const CParser::Error& e) {
		LLOG("OBJ model parsing error: " << e);
		return false;
	}

	for(MeshBuilder& mb : builders)
		mb.Finish();

	return !builders.IsEmpty();
}

}