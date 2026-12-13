#include "SculptorCtrl.h"

#define LLOG(x) // RLOG("ModelGL: " << x)


namespace Upp {

namespace {

enum TexAlphaKind {
	TEX_OPAQUE,
	TEX_CUTOUT,
	TEX_TRANSLUCENT,
};

struct GlVertex {
	float px, py, pz;
	float nx, ny, nz;
	float tx, ty;
	byte  r, g, b, a;
};

struct SortTri {
	int   a;
	int   b;
	int   c;
	int64 tex;
	int   mat;
	bool  alpha;

	bool operator<(const SortTri& o) const
	{
		if(alpha != o.alpha)
			return !alpha;
		if(mat != o.mat)
			return mat < o.mat;
		return tex < o.tex;
	}
};

struct ModelEdgeSet {
	Index<uint64> seen;

	void Add(ModelGL& model, int va, int vb, int pa, int pb)
	{
		if(pa == pb)
			return;
		uint64 ek = ((uint64) min(pa, pb) << 32) | (uint32) max(pa, pb);
		int sc = seen.GetCount();
		if(seen.FindAdd(ek) == sc)
			model.AddEdge(va, vb);
	}
};

TexAlphaKind ClassifyTextureAlpha(const Image& img)
{
	if(img.IsEmpty() || img.GetKind() == IMAGE_OPAQUE)
		return TEX_OPAQUE;

	bool cut = false;
	for(const RGBA& px : img) {
		if(px.a > 0 && px.a < 255)
			return TEX_TRANSLUCENT;
		if(px.a == 0)
			cut = true;
	}
	return cut ? TEX_CUTOUT : TEX_OPAQUE;
}

Image UnpremultiplyTexture(const Image& img)
{
	Size sz = img.GetSize();
	if(sz.cx <= 0 || sz.cy <= 0)
		return img;

	ImageBuffer ib(sz);
	const RGBA *s = ~img;
	RGBA *d = ~ib;
	int n = sz.cx * sz.cy;
	for(int i = 0; i < n; i++) {
		byte a = s[i].a;
		if(a == 0)
			d[i] = RGBAZero();
		else
		if(a == 255)
			d[i] = s[i];
		else {
			d[i].r = (byte) min(255, (s[i].r * 255 + a / 2) / a);
			d[i].g = (byte) min(255, (s[i].g * 255 + a / 2) / a);
			d[i].b = (byte) min(255, (s[i].b * 255 + a / 2) / a);
			d[i].a = a;
		}
	}
	return ib;
}

inline float Axis(const Point3D& p, int ax)
{
	return ax == 0 ? p.x : (ax == 1 ? p.y : p.z);
}

float BoxArea(const Box3D& b)
{
	Point3D d = b.hi - b.lo;
	return 2.0f * (max(d.x, 0.0f) * max(d.y, 0.0f)
				+  max(d.y, 0.0f) * max(d.z, 0.0f)
				+  max(d.z, 0.0f) * max(d.x, 0.0f));
}

void ExpandBox(Box3D& dst, const Box3D& src)
{
	dst.Expand(src.lo);
	dst.Expand(src.hi);
}

GLuint CreateMeshVAO(GLuint vbo, GLuint ebo)
{
	if(!vbo || !ebo)
		return 0;

	GLuint vao = 0;
	glGenVertexArrays(1, &vao);
	glBindVertexArray(vao);

	glBindBuffer(GL_ARRAY_BUFFER, vbo);
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ebo);

	int st = sizeof(GlVertex);
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, st, (void *) 0);
	glEnableVertexAttribArray(0);
	glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, st, (void *)(3 * sizeof(float)));
	glEnableVertexAttribArray(1);
	glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, st, (void *)(6 * sizeof(float)));
	glEnableVertexAttribArray(2);
	glVertexAttribPointer(3, 4, GL_UNSIGNED_BYTE, GL_TRUE, st, (void *)(8 * sizeof(float)));
	glEnableVertexAttribArray(3);

	glBindVertexArray(0);
	glBindBuffer(GL_ARRAY_BUFFER, 0);
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);

	return vao;
}

VectorMap<int64, Vector<GLuint>> deadvaos;
Vector<GLuint>  deadbuffers;

void FlushDeadGL(int64 ctx)
{
	if(!ctx)
		return;
	int i = deadvaos.Find(ctx);
	if(i >= 0) {
		if(!deadvaos[i].IsEmpty())
			glDeleteVertexArrays(deadvaos[i].GetCount(), deadvaos[i].Begin());
		deadvaos.Remove(i);
	}
	if(!deadbuffers.IsEmpty()) {
		glDeleteBuffers(deadbuffers.GetCount(), deadbuffers.Begin());
		deadbuffers.Clear();
	}
}

void RetireVAOs(VectorMap<int64, GLuint>& vaos, int64 cur)
{
	for(int i = 0; i < vaos.GetCount(); i++) {
		GLuint vao = vaos[i];
		if(!vao)
			continue;
		int64 ctx = vaos.GetKey(i);
		if(ctx == cur)
			glDeleteVertexArrays(1, &vao);
		else
			deadvaos.GetAdd(ctx).Add(vao);
	}
	vaos.Clear();
}

void RetireBuffers(GLuint& vb, GLuint& ib, GLuint& eb)
{
	GLuint buf[3];
	int n = 0;
	if(vb) { buf[n++] = vb; vb = 0; }
	if(ib) { buf[n++] = ib; ib = 0; }
	if(eb) { buf[n++] = eb; eb = 0; }
	if(n == 0)
		return;
	if(GetCurrentGLContext())
		glDeleteBuffers(n, buf);
	else
		for(int i = 0; i < n; i++)
			deadbuffers.Add(buf[i]);
}

int BuildBvhNode(Vector<ModelGL::Bvh3::Node>& nodes, Vector<int>& indices, const Vector<Box3D>& tb,
													const Vector<Point3D>& tc, int beg, int end, int depth)
{
	constexpr int MAXLEAF  = 4;
	constexpr int MAXDEPTH = 60;
	constexpr int BINS     = 8;

	int ni = nodes.GetCount();
	nodes.Add();

	Box3D bx;
	bx.Clear();
	for(int i = beg; i < end; i++)
		ExpandBox(bx, tb[indices[i]]);
	nodes[ni].bounds = bx;

	int cnt = end - beg;
	if(cnt <= MAXLEAF || depth >= MAXDEPTH) {
		nodes[ni].left  = -1;
		nodes[ni].right = -1;
		nodes[ni].first = beg;
		nodes[ni].count = cnt;
		return ni;
	}

	Box3D cb;
	cb.Clear();
	for(int i = beg; i < end; i++)
		cb.Expand(tc[indices[i]]);

	int   bax = -1;
	int   bbn = -1;
	float bst = FLT_MAX;

	for(int ax = 0; ax < 3; ax++) {
		float lo = Axis(cb.lo, ax);
		float hi = Axis(cb.hi, ax);
		float sp = hi - lo;
		if(sp <= 1e-6f)
			continue;

		Box3D bbx[BINS];
		int   bc[BINS];
		for(int b = 0; b < BINS; b++) {
			bbx[b].Clear();
			bc[b] = 0;
		}

		float inv = BINS / sp;
		for(int i = beg; i < end; i++) {
			int ti = indices[i];
			int b  = clamp((int)((Axis(tc[ti], ax) - lo) * inv), 0, BINS - 1);
			ExpandBox(bbx[b], tb[ti]);
			bc[b]++;
		}

		Box3D lb[BINS - 1];
		Box3D rb[BINS - 1];
		int   lc[BINS - 1];
		int   rc[BINS - 1];

		Box3D acc;
		acc.Clear();
		int sum = 0;
		for(int b = 0; b < BINS - 1; b++) {
			if(bc[b] > 0)
				ExpandBox(acc, bbx[b]);
			sum += bc[b];
			lb[b] = acc;
			lc[b] = sum;
		}

		acc.Clear();
		sum = 0;
		for(int b = BINS - 1; b > 0; b--) {
			if(bc[b] > 0)
				ExpandBox(acc, bbx[b]);
			sum += bc[b];
			rb[b - 1] = acc;
			rc[b - 1] = sum;
		}

		for(int b = 0; b < BINS - 1; b++) {
			if(lc[b] == 0 || rc[b] == 0)
				continue;
			float cst = BoxArea(lb[b]) * lc[b] + BoxArea(rb[b]) * rc[b];
			if(cst < bst) {
				bst = cst;
				bax = ax;
				bbn = b;
			}
		}
	}

	int mid = beg;
	if(bax >= 0) {
		float lo  = Axis(cb.lo, bax);
		float inv = BINS / (Axis(cb.hi, bax) - lo);
		int   i   = beg;
		int   j   = end - 1;
		while(i <= j) {
			int b = clamp((int)((Axis(tc[indices[i]], bax) - lo) * inv), 0, BINS - 1);
			if(b <= bbn)
				i++;
			else {
				Swap(indices[i], indices[j]);
				j--;
			}
		}
		mid = i;
	}

	if(mid <= beg || mid >= end)
		mid = (beg + end) / 2;

	int li = BuildBvhNode(nodes, indices, tb, tc, beg, mid, depth + 1);
	int ri = BuildBvhNode(nodes, indices, tb, tc, mid, end, depth + 1);

	nodes[ni].left  = li;
	nodes[ni].right = ri;
	nodes[ni].first = -1;
	nodes[ni].count = 0;
	return ni;
}

}

ModelGL::Material::Material()
: ambient(Color(51, 51, 51))
, diffuse(White())
, specular(Black())
, shininess(32.0f)
, alpha(1.0f)
, illum(2)
, textureid(0)
, specularid(0)
, bumpid(0)
{
}

RGBA ModelGL::Material::GetColor() const
{
	RGBA c;
	if((textureid != 0 || !IsNull(texture)) && diffuse.r == 0 && diffuse.g == 0 && diffuse.b == 0) {
		c.r = 255;
		c.g = 255;
		c.b = 255;
	}
	else {
		c.r = diffuse.r;
		c.g = diffuse.g;
		c.b = diffuse.b;
	}
	c.a = (byte) clamp(fround(alpha * 255.0f), 0, 255);
	return c;
}

void ModelGL::Bvh3::Clear()
{
	nodes.Clear();
	indices.Clear();
	vertexcount = 0;
	trianglecount = 0;
	dirty = true;
}

void ModelGL::Bvh3::Build(const ModelGL& model)
{
	Clear();

	int vc = model.vertices.GetCount();
	int tc = model.triangles.GetCount();
	vertexcount = vc;
	trianglecount = tc;
	dirty = false;

	if(vc == 0 || tc == 0)
		return;

	Vector<Box3D>   tb;
	Vector<Point3D> tpc;
	tb.SetCount(tc);
	tpc.SetCount(tc);
	indices.Reserve(tc);

	for(int i = 0; i < tc; i++) {
		const ModelGL::Triangle& t = model.triangles[i];
		if(t.a < 0 || t.a >= vc || t.b < 0 || t.b >= vc || t.c < 0 || t.c >= vc)
			continue;

		const Point3D& p0 = model.vertices[t.a].position;
		const Point3D& p1 = model.vertices[t.b].position;
		const Point3D& p2 = model.vertices[t.c].position;

		Box3D bx;
		bx.Clear();
		bx.Expand(p0);
		bx.Expand(p1);
		bx.Expand(p2);

		tb[i]  = bx;
		tpc[i] = bx.Center();
		indices.Add(i);
	}

	if(indices.IsEmpty())
		return;

	nodes.Reserve(indices.GetCount() * 2);
	BuildBvhNode(nodes, indices, tb, tpc, 0, indices.GetCount(), 0);
}

ModelGL::Vertex::Vertex()
: color(White())
, textureid(0)
, materialid(-1)
{
}

ModelGL::Triangle::Triangle()
: a(0)
, b(0)
, c(0)
{
}

ModelGL::Triangle::Triangle(int pa, int pb, int pc)
: a(pa)
, b(pb)
, c(pc)
{
}

ModelGL::Edge::Edge()
: a(0)
, b(0)
{
}

ModelGL::Edge::Edge(int pa, int pb)
: a(pa)
, b(pb)
{
}

ModelGL::ModelGL()
: defaultcolor(White())
, hasalpha(false)
, compiled(false)
, vertexbuffer(0)
, indexbuffer(0)
, edgebuffer(0)
, edgecount(0)
, bounds(Null)
, boundsdirty(true)
{
}

ModelGL::~ModelGL()
{
	Clear();
}

void ModelGL::Clear()
{
	int64 ctx = GetCurrentGLContext();
	FlushDeadGL(ctx);
	RetireVAOs(vaos, ctx);
	RetireVAOs(edgevaos, ctx);
	RetireBuffers(vertexbuffer, indexbuffer, edgebuffer);
	edgecount = 0;

	batches.Clear();
	vertices.Clear();
	triangles.Clear();
	edges.Clear();
	edgemap.Clear();
	materials.Clear();
	textures.Clear();
	bvh.Clear();
	bounds = Null;
	boundsdirty = true;
	hasalpha = false;
	compiled = false;
}

void ModelGL::ClearEdges()
{
	edges.Clear();
	edgemap.Clear();
	edgecount = 0;
	compiled = false;
}

ModelGL& ModelGL::AddVertex(const Vertex& v)
{
	vertices.Add(v);
	if(v.color.a < 255)
		hasalpha = true;
	bvh.Invalidate();
	boundsdirty = true;
	compiled = false;
	return *this;
}

ModelGL& ModelGL::AddTriangle(int a, int b, int c)
{
	triangles.Add(Triangle(a, b, c));
	bvh.Invalidate();
	compiled = false;
	return *this;
}

ModelGL& ModelGL::AddEdge(int a, int b)
{
	if(a == b || a < 0 || b < 0)
		return *this;

	uint64 ek = ((uint64)(uint32) min(a, b) << 32) | (uint64)(uint32) max(a, b);
	int cnt = edgemap.GetCount();
	if(edgemap.FindAdd(ek) == cnt) {
		edges.Add(Edge(a, b));
		compiled = false;
	}
	return *this;
}

ModelGL& ModelGL::AddQuad(int a, int b, int c, int d)
{
	AddTriangle(a, b, c);
	AddTriangle(a, c, d);
	AddEdge(a, b);
	AddEdge(b, c);
	AddEdge(c, d);
	AddEdge(d, a);
	return *this;
}

ModelGL& ModelGL::AddQuad(const Vertex& a, const Vertex& b, const Vertex& c, const Vertex& d)
{
	int s = vertices.GetCount();
	AddVertex(a);
	AddVertex(b);
	AddVertex(c);
	AddVertex(d);
	return AddQuad(s, s + 1, s + 2, s + 3);
}

ModelGL& ModelGL::AddQuad(const Point3D& a, const Point3D& b, const Point3D& c, const Point3D& d,
						int64 tid, int mid)
{
	Point3D n = Normal(a, b, c);
	const Point3D pts[4] = { a, b, c, d };
	const Pointf  uvs[4] = { { 0.0f, 1.0f }, { 1.0f, 1.0f }, { 1.0f, 0.0f }, { 0.0f, 0.0f } };

	int s = vertices.GetCount();
	for(int i = 0; i < 4; i++) {
		Vertex vx;
		vx.position   = pts[i];
		vx.normal     = n;
		vx.texcoord   = uvs[i];
		vx.color      = defaultcolor;
		vx.materialid = mid;
		vx.textureid  = tid;
		AddVertex(vx);
	}
	return AddQuad(s, s + 1, s + 2, s + 3);
}

int64 ModelGL::AddTexture(const Image& img)
{
	if(IsNull(img))
		return 0;
	int64 id = img.GetSerialId();
	textures.GetAdd(id) = img;
	compiled = false;
	return id;
}

int ModelGL::AddMaterial(const Material& m)
{
	int idx = materials.GetCount();
	Material& dst = materials.Add(m);
	if(!IsNull(dst.texture) && dst.textureid == 0)
		dst.textureid = AddTexture(dst.texture);
	if(!IsNull(dst.specularmap) && dst.specularid == 0)
		dst.specularid = AddTexture(dst.specularmap);
	if(!IsNull(dst.bumpmap) && dst.bumpid == 0)
		dst.bumpid = AddTexture(dst.bumpmap);
	if(dst.alpha < 1.0f || ClassifyTextureAlpha(dst.texture) == TEX_TRANSLUCENT)
		hasalpha = true;
	compiled = false;
	return idx;
}

ModelGL& ModelGL::AddPlane(const Rectf& r, int64 tid)
{
	int i = vertices.GetCount();

	auto addv = [&](float x, float y, float u, float v) {
		Vertex& vert = vertices.Add();
		vert.position  = Point3D(x, y, 0.0f);
		vert.normal    = Point3D(0.0f, 0.0f, 1.0f);
		vert.texcoord  = Pointf(u, v);
		vert.color     = defaultcolor;
		vert.textureid = tid;
		if(vert.color.a < 255)
			hasalpha = true;
	};

	addv(r.left,  r.bottom, 0.0f, 0.0f);
	addv(r.right, r.bottom, 1.0f, 0.0f);
	addv(r.right, r.top,    1.0f, 1.0f);
	addv(r.left,  r.top,    0.0f, 1.0f);

	boundsdirty = true;

	return AddQuad(i, i + 1, i + 2, i + 3);
}

ModelGL& ModelGL::AddBox(const Box3D& box, int64 tid)
{
	const Point3D p[8] = {
		{ box.lo.x, box.lo.y, box.lo.z }, { box.hi.x, box.lo.y, box.lo.z },
		{ box.hi.x, box.hi.y, box.lo.z }, { box.lo.x, box.hi.y, box.lo.z },
		{ box.lo.x, box.lo.y, box.hi.z }, { box.hi.x, box.lo.y, box.hi.z },
		{ box.hi.x, box.hi.y, box.hi.z }, { box.lo.x, box.hi.y, box.hi.z }
	};

	const int f[6][4] = {
		{ 0, 3, 2, 1 }, { 1, 2, 6, 5 }, { 5, 6, 7, 4 },
		{ 4, 7, 3, 0 }, { 3, 7, 6, 2 }, { 4, 0, 1, 5 }
	};

	const Pointf uv[4] = { {0, 1}, {1, 1}, {1, 0}, {0, 0} };

	ModelEdgeSet edgeset;

	for(int i = 0; i < 6; i++) {
		Point3D n = Normal(p[f[i][0]], p[f[i][1]], p[f[i][2]]);
		int s = vertices.GetCount();

		for(int j = 0; j < 4; j++) {
			Vertex v;
			v.position = p[f[i][j]];
			v.normal = n;
			v.color = defaultcolor;
			v.texcoord = uv[j];
			v.textureid = tid;
			AddVertex(v);
		}

		AddTriangle(s, s + 1, s + 2);
		AddTriangle(s, s + 2, s + 3);

		for(int j = 0; j < 4; j++) {
			int k = (j + 1) & 3;
			edgeset.Add(*this, s + j, s + k, f[i][j], f[i][k]);
		}
	}
	return *this;
}

ModelGL& ModelGL::AddSphere(float radius, int slices, int stacks, int64 tid)
{
	int v0 = vertices.GetCount();

	for(int i = 0; i <= stacks; i++) {
		float lat = (float) M_PI * i / stacks;
		float sinlat = sin(lat);
		float coslat = cos(lat);

		for(int j = 0; j <= slices; j++) {
			float lon = 2.0f * (float) M_PI * j / slices;
			float sinlon = sin(lon);
			float coslon = cos(lon);

			Point3D p(radius * sinlat * coslon, radius * coslat, radius * sinlat * sinlon);

			Vertex v;
			v.position = p;
			v.normal = p.Normalized();
			v.texcoord = Pointf((float) j / slices, (float) i / stacks);
			v.color = defaultcolor;
			v.textureid = tid;

			AddVertex(v);
		}
	}

	for(int i = 0; i < stacks; i++) {
		for(int j = 0; j < slices; j++) {
			int nextj = j + 1;

			int id0 = v0 + i * (slices + 1) + j;
			int id1 = v0 + (i + 1) * (slices + 1) + j;
			int id2 = v0 + (i + 1) * (slices + 1) + nextj;
			int id3 = v0 + i * (slices + 1) + nextj;

			AddTriangle(id0, id2, id1);
			AddTriangle(id0, id3, id2);

			AddEdge(id0, id1);
			if(i > 0)
				AddEdge(id0, id3);
		}
	}

	return *this;
}

Box3D ModelGL::ComputeBounds() const
{
	if(vertices.IsEmpty())
		return Null;

	if(!boundsdirty)
		return bounds;

	Box3D box;
	box.Clear();

	for(const Vertex& v : vertices)
		box.Expand(v.position);

	bounds = box;
	boundsdirty = false;
	return bounds;
}

void ModelGL::SyncBvh() const
{
	if(!bvh.dirty && bvh.vertexcount == vertices.GetCount() && bvh.trianglecount == triangles.GetCount())
		return;

	bvh.Build(*this);
}

Ray3D::Hit ModelGL::Intersect(const Ray3D& ray, bool backface) const
{
	Ray3D::Hit best;
	int vc = vertices.GetCount();
	if(IsNull(ray) || vc == 0 || triangles.IsEmpty())
		return best;

	SyncBvh();
	if(bvh.IsEmpty())
		return best;

	int stk[64];
	int sp = 0;
	stk[sp++] = 0;

	while(sp > 0) {
		const Bvh3::Node& nd = bvh.nodes[stk[--sp]];
		if(!ray.Intersects(nd.bounds, best.distance))
			continue;

		if(nd.count > 0) {
			for(int i = 0; i < nd.count; i++) {
				int ti = bvh.indices[nd.first + i];
				const Triangle& t = triangles[ti];

				Ray3D::Hit h = ray.IntersectTriangle(
					vertices[t.a].position,
					vertices[t.b].position,
					vertices[t.c].position,
					backface,
					best.distance
				);
				if(h < best) {
					best = h;
					best.triangle = ti;
					Point3D n = vertices[t.a].normal * h.barycentric.x
							+ vertices[t.b].normal * h.barycentric.y
							+ vertices[t.c].normal * h.barycentric.z;
					if(n.Squared() > 1e-8f)
						best.normal = n.Normalized();
				}
			}
		}
		else
		if(nd.left >= 0 && nd.right >= 0) {
			float d1 = (bvh.nodes[nd.left].bounds.Center() - ray.origin).Squared();
			float d2 = (bvh.nodes[nd.right].bounds.Center() - ray.origin).Squared();
			if(d1 < d2) {
				if(sp < 64) stk[sp++] = nd.right;
				if(sp < 64) stk[sp++] = nd.left;
			}
			else {
				if(sp < 64) stk[sp++] = nd.left;
				if(sp < 64) stk[sp++] = nd.right;
			}
		}
		else
		if(nd.left >= 0) {
			if(sp < 64) stk[sp++] = nd.left;
		}
		else
		if(nd.right >= 0) {
			if(sp < 64) stk[sp++] = nd.right;
		}
	}

	return best;
}

Ray3D::Hit ModelGL::Intersect(const Ray3D& ray, const MatrixGL& transform, bool backface) const
{
	MatrixGL inv = transform.Inverse();
	if(IsNull(inv))
		return Null;

	Ray3D lray = ray * inv;
	if(IsNull(lray))
		return Null;

	return Intersect(lray, backface).Transformed(transform, ray.origin);
}

bool ModelGL::HitTest(const Ray3D& ray, bool backface) const
{
	int vc = vertices.GetCount();
	if(IsNull(ray) || vc == 0 || triangles.IsEmpty())
		return false;

	SyncBvh();
	if(bvh.IsEmpty())
		return false;

	int stk[64];
	int sp = 0;
	stk[sp++] = 0;

	while(sp > 0) {
		const Bvh3::Node& nd = bvh.nodes[stk[--sp]];
		if(!ray.Intersects(nd.bounds))
			continue;

		if(nd.count > 0) {
			for(int i = 0; i < nd.count; i++) {
				const Triangle& t = triangles[bvh.indices[nd.first + i]];
				if(ray.IntersectsTriangle(vertices[t.a].position, vertices[t.b].position, vertices[t.c].position, backface))
					return true;
			}
		}
		else {
			if(nd.right >= 0 && sp < 64)
				stk[sp++] = nd.right;
			if(nd.left >= 0 && sp < 64)
				stk[sp++] = nd.left;
		}
	}

	return false;
}

bool ModelGL::HitTest(const Ray3D& ray, const MatrixGL& transform, bool backface) const
{
	MatrixGL inv = transform.Inverse();
	if(IsNull(inv))
		return false;

	Ray3D lray = ray * inv;
	if(IsNull(lray))
		return false;

	return HitTest(lray, backface);
}

void ModelGL::Normalize(float target)
{
	if(vertices.IsEmpty())
		return;

	Box3D b = ComputeBounds();
	Point3D c = b.Center();
	Point3D d = b.hi - b.lo;

	float r = max(sqrt(d.x * d.x + d.y * d.y + d.z * d.z) * 0.5f, 0.001f);
	float s = target / r;

	for(Vertex& v : vertices) {
		v.position.x = (v.position.x - c.x) * s;
		v.position.y = (v.position.y - c.y) * s;
		v.position.z = (v.position.z - c.z) * s;
	}

	bvh.Invalidate();
	boundsdirty = true;
	compiled = false;
}

GLuint ModelGL::GetVAO()
{
	int64 ctx = GetCurrentGLContext();
	if(!ctx)
		return 0;

	FlushDeadGL(ctx);

	int i = vaos.Find(ctx);
	if(i >= 0)
		return vaos[i];

	GLuint vao = CreateMeshVAO(vertexbuffer, indexbuffer);
	if(vao)
		vaos.Add(ctx, vao);
	return vao;
}

GLuint ModelGL::GetEdgeVAO()
{
	int64 ctx = GetCurrentGLContext();
	if(!ctx)
		return 0;

	FlushDeadGL(ctx);

	int i = edgevaos.Find(ctx);
	if(i >= 0)
		return edgevaos[i];

	GLuint vao = CreateMeshVAO(vertexbuffer, edgebuffer);
	if(vao)
		edgevaos.Add(ctx, vao);
	return vao;
}

void ModelGL::Compile()
{
	if(compiled)
		return;

	boundsdirty = true;

	int64 ctx = GetCurrentGLContext();
	FlushDeadGL(ctx);
	RetireVAOs(vaos, ctx);
	RetireVAOs(edgevaos, ctx);
	RetireBuffers(vertexbuffer, indexbuffer, edgebuffer);
	edgecount = 0;

	batches.Clear();

	Index<int64> alphatex;
	for(int i = 0; i < textures.GetCount(); i++) {
		int64 id = textures.GetKey(i);
		const Image& img = textures[i];

		if(img.IsEmpty())
			continue;

		TexAlphaKind ak = ClassifyTextureAlpha(img);
		if(ak == TEX_TRANSLUCENT)
			alphatex.Add(id);

		if(GLPipeline::texturecache.Find(id) < 0) {
			Image tex = (ak == TEX_TRANSLUCENT) ? UnpremultiplyTexture(img) : img;
			GLuint tid;
			glGenTextures(1, &tid);
			glBindTexture(GL_TEXTURE_2D, tid);
			glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
			glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
			glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
			glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
			glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, tex.GetWidth(), tex.GetHeight(), 0, GL_BGRA, GL_UNSIGNED_BYTE, ~tex);
			glGenerateMipmap(GL_TEXTURE_2D);
			GLPipeline::texturecache.Add(id, tid);
		}
	}

	int vc = vertices.GetCount();
	Vector<GlVertex> vd;
	vd.Reserve(vc);

	for(const Vertex& v : vertices) {
		GlVertex& d = vd.Add();
		d.px = v.position.x;
		d.py = v.position.y;
		d.pz = v.position.z;
		d.nx = v.normal.x;
		d.ny = v.normal.y;
		d.nz = v.normal.z;
		d.tx = v.texcoord.x;
		d.ty = v.texcoord.y;
		d.r = v.color.r;
		d.g = v.color.g;
		d.b = v.color.b;
		d.a = v.color.a;
	}

	glGenBuffers(1, &vertexbuffer);
	glBindBuffer(GL_ARRAY_BUFFER, vertexbuffer);
	glBufferData(GL_ARRAY_BUFFER, vd.GetCount() * sizeof(GlVertex), vd.Begin(), GL_STATIC_DRAW);

	Vector<SortTri> tri;
	tri.Reserve(triangles.GetCount());

	for(const Triangle& t : triangles) {
		if(t.a < 0 || t.a >= vc || t.b < 0 || t.b >= vc || t.c < 0 || t.c >= vc)
			continue;
		SortTri& s = tri.Add();
		s.a = t.a;
		s.b = t.b;
		s.c = t.c;
		const Vertex& va = vertices[s.a];
		s.tex = va.textureid;
		s.mat = va.materialid;
		s.alpha = va.color.a < 255
			|| vertices[s.b].color.a < 255
			|| vertices[s.c].color.a < 255
			|| (s.tex != 0 && alphatex.Find(s.tex) >= 0);
	}

	Sort(tri);

	Vector<int> id;
	id.Reserve(tri.GetCount() * 3);

	int64 ctex = -1;
	int   cmat = -2;
	bool  calpha = false;
	int   bid = -1;

	for(const SortTri& tr : tri) {
		if(bid < 0 || tr.tex != ctex || tr.mat != cmat || tr.alpha != calpha) {
			ctex = tr.tex;
			cmat = tr.mat;
			calpha = tr.alpha;
			batches.Add();
			bid = batches.GetCount() - 1;
			batches[bid].textureid = ctex;
			batches[bid].materialid = cmat;
			batches[bid].offset = id.GetCount();
			batches[bid].count = 0;
			batches[bid].alpha = calpha;
			if(calpha)
				hasalpha = true;
		}

		id.Add(tr.a);
		id.Add(tr.b);
		id.Add(tr.c);

		batches[bid].count += 3;
	}

	glGenBuffers(1, &indexbuffer);
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, indexbuffer);
	glBufferData(GL_ELEMENT_ARRAY_BUFFER, id.GetCount() * sizeof(int), id.Begin(), GL_STATIC_DRAW);

	if(!edges.IsEmpty()) {
		Vector<int> eid;
		eid.Reserve(edges.GetCount() * 2);
		for(const Edge& e : edges) {
			if(e.a < 0 || e.a >= vc || e.b < 0 || e.b >= vc)
				continue;
			eid.Add(e.a);
			eid.Add(e.b);
		}
		edgecount = eid.GetCount();
		if(edgecount > 0) {
			glGenBuffers(1, &edgebuffer);
			glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, edgebuffer);
			glBufferData(GL_ELEMENT_ARRAY_BUFFER, eid.GetCount() * sizeof(int), eid.Begin(), GL_STATIC_DRAW);
		}
	}

	glBindBuffer(GL_ARRAY_BUFFER, 0);
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);

	compiled = true;

	GetVAO();
	if(edgebuffer)
		GetEdgeVAO();
}

}