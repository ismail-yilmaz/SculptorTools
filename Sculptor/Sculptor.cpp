#include "Sculptor.h"

#define LLOG(x) // RLOG("Sculptor: " << x)

namespace Upp {

namespace {
	
inline TexAlphaKind ClassifyTextureAlpha_2(const Image& img)
{
	if(img.IsEmpty() || img.IsOpaque())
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

inline bool IsFiniteClip(const Point4D& p)
{
	return IsFin(p.x) && IsFin(p.y) && IsFin(p.z) && IsFin(p.w);
}

}

Sculptor::Sculptor()
: size(0, 0)
, scissor(Null)
, opacity(1.0f)
, parallel(false)
, culling(true)
, wireframe(false)
, wireframeoverlay(false)
, shading(true)
, alphablend(false)
, bilinear(false)
, mipmap(false)
, flipv(false)
{
	matrixstack.Add(Matrix4D::Identity());
	projection = view = Matrix4D::Identity();
	ambientlight = { 50, 50, 50, 255 };
	edgecolor = RGBAZero();
}

Sculptor::Sculptor(Size sz, const RGBA& paper)
: Sculptor()
{
	SetCanvas(sz, paper);
}

void Sculptor::Clear()
{
	size = Size(0, 0);
	colorbuffer.Clear();
	zbuffer.Clear();
	primitives.Clear();
	lineprimitives.Clear();
	materials.Clear();
	textures.Clear();
	mipmaps.Clear();
	texalphakinds.Clear();
	overlays.Clear();
	matrixstack.Clear();
	matrixstack.Add(Matrix4D::Identity());
	projection = view = Matrix4D::Identity();
	ambientlight = { 50, 50, 50, 255 };
	edgecolor = RGBAZero();
	toscreen.Clear();
}

void Sculptor::SetCanvas(Size sz, const RGBA& paper)
{
	colorbuffer.Create(sz);
	if(size != sz || zbuffer.IsEmpty()) {
		size = sz;
		zbuffer.Alloc(sz.cx * sz.cy);
	}

	ClearCanvas(paper);
}

void Sculptor::ClearCanvas(const RGBA& paper)
{
	ClearColorBuffer(paper);
	ClearDepthBuffer();
}

void Sculptor::ClearColorBuffer(const RGBA& paper)
{
	if(colorbuffer.IsEmpty())
		return;

	Fill(colorbuffer, paper, colorbuffer.GetLength());
}

void Sculptor::ClearDepthBuffer()
{
	if(zbuffer.IsEmpty())
		return;

	float* zb = ~zbuffer;
	Fill(zb, zb + size.cx * size.cy, 1e20f);
}

Image Sculptor::GetImage()
{
	return colorbuffer;
}

const Vector<Sculptor::Primitive>& Sculptor::GetPrimitives() const
{
	return primitives;
}

void Sculptor::Perspective(float fov, float aspect, float znear, float zfar)
{
	projection = Matrix4D::Perspective(fov, aspect, znear, zfar);
}

void Sculptor::Orthographic(const Rectf& v, float znear, float zfar)
{
	projection = Matrix4D::Orthographic(v, znear, zfar);
}

void Sculptor::Frustum(const Rectf& v, float fnear, float ffar)
{
	projection = Matrix4D::Frustum(v, fnear, ffar);
}

void Sculptor::Isometric(const Rectf& v, float fnear, float ffar)
{
	projection = Matrix4D::Isometric(v, fnear, ffar);
}

void Sculptor::Isometric(float zoom, float aspectratio, float fnear, float ffar)
{
	projection = Matrix4D::Isometric(zoom, aspectratio, fnear, ffar);
}

void Sculptor::LookAt(const Point3D& eye, const Point3D& center, const Point3D& up)
{
	view = Matrix4D::LookAt(eye, center, up);
}

void Sculptor::PushMatrix()
{
	Matrix4D top = matrixstack.Top();
	matrixstack.Add(top);
}

void Sculptor::PopMatrix()
{
	if(matrixstack.GetCount() > 1)
		matrixstack.Drop();
}

Sculptor& Sculptor::Identity()
{
	matrixstack.Top() = Matrix4D::Identity();
	return *this;
}

Sculptor& Sculptor::Translate(float x, float y, float z)
{
	matrixstack.Top() = Matrix4D::Translation(x, y, z) * matrixstack.Top();
	return *this;
}

Sculptor& Sculptor::Rotate(float rx, float ry, float rz)
{
	matrixstack.Top() = Matrix4D::Rotation(rx, ry, rz) * matrixstack.Top();
	return *this;
}

Sculptor& Sculptor::Rotate(const Quaternion& q)
{
	matrixstack.Top() = q.GetMatrix() * matrixstack.Top();
	return *this;
}

Sculptor& Sculptor::Scale(float sx, float sy, float sz)
{
	matrixstack.Top() = Matrix4D::Scale(sx, sy, sz) * matrixstack.Top();
	return *this;
}

void Sculptor::SetLight(const Point3D& dir, const RGBA& color)
{
	ClearLights();
	AddLight(dir, color);
}

Sculptor& Sculptor::AddLight(const Point3D& dir, const RGBA& color)
{
	LightSource& l = lights.Add();
	l.dir = dir.Normalized();
	l.color = color;
	return *this;
}

void Sculptor::ClearLights()
{
	lights.Clear();
}

void Sculptor::SetTextureSampler(Function<RGBA(const Fragment&)> fn)
{
	texturesampler = fn;
}

void Sculptor::SetPixelShader(Function<RGBA(const Fragment&, RGBA)> fn)
{
	pixelshader = fn;
}

Sculptor& Sculptor::AddPostFilter(Event<ImageBuffer&, Buffer<float>&, Size> fn)
{
	postfilters.Add(fn);
	return *this;
}

void Sculptor::ClearPostFilters()
{
	postfilters.Clear();
}

void Sculptor::SetNDCConverter(Function<Pointf(const Point3D&)> f)
{
	toscreen = f;
}

Sculptor& Sculptor::AddOverlay(const Point& pos, const Image& img, Overlay align, float z)
{
	Size isz = img.GetSize();
	Point p = pos;

	switch(align) {
	case Overlay::TopCenter:
		p.x -= isz.cx / 2;
		break;
	case Overlay::TopRight:
		p.x -= isz.cx;
		break;
	case Overlay::CenterLeft:
		p.y -= isz.cy / 2;
		break;
	case Overlay::Center:
		p.x -= isz.cx / 2;
		p.y -= isz.cy / 2;
		break;
	case Overlay::CenterRight:
		p.x -= isz.cx;
		p.y -= isz.cy / 2;
		break;
	case Overlay::BottomLeft:
		p.y -= isz.cy;
		break;
	case Overlay::BottomCenter:
		p.x -= isz.cx / 2;
		p.y -= isz.cy;
		break;
	case Overlay::BottomRight:
		p.x -= isz.cx;
		p.y -= isz.cy;
		break;
	case Overlay::TopLeft:
	default:
		break;
	}

	OverlayItem& m = overlays.Add();
	m.pos = p;
	m.img = img;
	m.align = align;
	m.z = z;

	return *this;
}

Sculptor& Sculptor::AddOverlay(int x, int y, const Image& img, Overlay align, float z)
{
	return AddOverlay(Point(x, y), img, align, z);
}

Sculptor& Sculptor::AddOverlay(const Point3D& pos, Size viewsize, const Image& img, Overlay align, bool ztest)
{
	if(viewsize.cx <= 0 || viewsize.cy <= 0)
		return *this;

	Matrix4D modelview = matrixstack.Top() * view;
	Matrix4D mvp = modelview * projection;
	
	Point4D clip = Point4D(pos, 1.0) * mvp;
	if(!IsFiniteClip(clip) || clip.w <= 1e-6f)
		return *this;
	Point3D ndc = clip.ToPoint3DAffine();
	if(!IsFin(ndc.x) || !IsFin(ndc.y) || !IsFin(ndc.z))
		return *this;
	
	if(ndc.z < -1.0f || ndc.z > 1.0f)
		return *this;
		
	if(ndc.x < -1.2f || ndc.x > 1.2f || ndc.y < -1.2f || ndc.y > 1.2f)
		return *this;
		
	Pointf sp;
	if(toscreen)
		sp = toscreen(ndc);
	else
		sp = Pointf((ndc.x + 1.0f) * 0.5f * viewsize.cx, (1.0f - ndc.y) * 0.5f * viewsize.cy);
	if(!IsFin(sp.x) || !IsFin(sp.y)
	|| (double)sp.x < (double)INT_MIN || (double)sp.x > (double)INT_MAX
	|| (double)sp.y < (double)INT_MIN || (double)sp.y > (double)INT_MAX)
		return *this;
		
	int sx = (int)sp.x;
	int sy = (int)sp.y;
	
	if(!ztest)
		return AddOverlay(Point(sx, sy), img, align);

	return AddOverlay(Point(sx, sy), img, align, ndc.z - 1e-4f);
}

Sculptor& Sculptor::AddOverlay(float x, float y, float z, Size viewsize, const Image& img, Overlay align, bool ztest)
{
	return AddOverlay(Point3D(x, y, z), viewsize, img, align, ztest);
}

void Sculptor::ClearOverlays()
{
	overlays.Clear();
}

Ray3D Sculptor::ScreenToRay(Point p, Size viewsize, const Matrix4D& projection, const Matrix4D& modelview)
{
	if(viewsize.cx <= 0 || viewsize.cy <= 0)
		return Null;

	return Ray3D::UnProject(Pointf(p.x + 0.5f, p.y + 0.5f), Rectf((Sizef)viewsize), projection, modelview);
}

Ray3D Sculptor::ScreenToRay(Point p, Size viewsize) const
{
	return ScreenToRay(p, viewsize, projection, matrixstack.Top() * view);
}

Ray3D::Hit Sculptor::Pick(Point p, Size viewsize, const Model3D& model, bool backface) const
{
	return model.Intersect(ScreenToRay(p, viewsize), backface);
}

Ray3D::Hit Sculptor::Pick(Point p, Size viewsize, const Model3D& model, const Matrix4D& transform, bool backface) const
{
	return model.Intersect(ScreenToRay(p, viewsize), transform, backface);
}

bool Sculptor::HitTest(Point p, Size viewsize, const Model3D& model, bool backface) const
{
	return model.HitTest(ScreenToRay(p, viewsize), backface);
}

bool Sculptor::HitTest(Point p, Size viewsize, const Model3D& model, const Matrix4D& transform, bool backface) const
{
	return model.HitTest(ScreenToRay(p, viewsize), transform, backface);
}

const Image* Sculptor::StoreTexture(const Image& img, const Vector<Image>* mips, const Vector<Image>*& outmips)
{
	outmips = nullptr;
	if(IsNull(img))
		return nullptr;

	int64 id = img.GetSerialId();
	Image& dst = textures.GetAdd(id);
	dst = img;

	if(mips && !mips->IsEmpty()) {
		Vector<Image>& mdst = mipmaps.GetAdd(id);
		if(mdst.IsEmpty())
			mdst <<= *mips;
		outmips = &mdst;
	}

	return &dst;
}

struct ClipVert {
	Point4D clippos;
	Point3D viewpos;
	Point3D normal;
	RGBA    color;
	Pointf  texcoord;
};

static void BlendOver(RGBA& dst, const RGBA& src)
{
	if(src.a == 0)
		return;
	if(src.a == 255) {
		dst = src;
		return;
	}

	int inva = 255 - src.a;
	int64 outa = (int64)src.a * 255 + (int64)dst.a * inva;
	if(outa == 0) {
		dst = RGBAZero();
		return;
	}

	dst.r = (byte)(((int64)src.r * src.a * 255 + (int64)dst.r * dst.a * inva + outa / 2) / outa);
	dst.g = (byte)(((int64)src.g * src.a * 255 + (int64)dst.g * dst.a * inva + outa / 2) / outa);
	dst.b = (byte)(((int64)src.b * src.a * 255 + (int64)dst.b * dst.a * inva + outa / 2) / outa);
	dst.a = (byte)((outa + 127) / 255);
}

static ClipVert LerpVert(const ClipVert& a, const ClipVert& b, double t)
{
	ClipVert r;

	r.clippos.x = Lerp(a.clippos.x, b.clippos.x, t);
	r.clippos.y = Lerp(a.clippos.y, b.clippos.y, t);
	r.clippos.z = Lerp(a.clippos.z, b.clippos.z, t);
	r.clippos.w = Lerp(a.clippos.w, b.clippos.w, t);

	r.viewpos  = Lerp(a.viewpos, b.viewpos, t);
	r.normal   = Lerp(a.normal, b.normal, t);
	r.texcoord = Lerp(a.texcoord, b.texcoord, t);

	int cr = a.color.r + int((b.color.r - a.color.r) * t);
	int cg = a.color.g + int((b.color.g - a.color.g) * t);
	int cb = a.color.b + int((b.color.b - a.color.b) * t);
	int ca = a.color.a + int((b.color.a - a.color.a) * t);

	r.color.r = clamp(cr, 0, 255);
	r.color.g = clamp(cg, 0, 255);
	r.color.b = clamp(cb, 0, 255);
	r.color.a = clamp(ca, 0, 255);

	return r;
}

static double ClipPlaneDist(const ClipVert& v, int plane, double eps)
{
	double w = v.clippos.w;
	switch(plane) {
		case 0: return w - eps;
		case 1: return w + v.clippos.x;
		case 2: return w - v.clippos.x;
		case 3: return w + v.clippos.y;
		case 4: return w - v.clippos.y;
		case 5: return w + v.clippos.z;
		case 6: return w - v.clippos.z;
	}
	return 0.0;
}

static int ClipPoly(const ClipVert* src, int incount, ClipVert* dst, int plane, double eps)
{
	int outcount = 0;
	for(int i = 0; i < incount; i++) {
		const ClipVert& cur = src[i];
		const ClipVert& nxt = src[(i + 1) % incount];

		double dcur = ClipPlaneDist(cur, plane, eps);
		double dnxt = ClipPlaneDist(nxt, plane, eps);
		bool curin = dcur >= 0.0;
		bool nxtin = dnxt >= 0.0;

		if(curin)
			dst[outcount++] = cur;

		if(curin != nxtin) {
			double denom = dcur - dnxt;
			double t = abs(denom) > 1e-14 ? clamp(dcur / denom, 0.0, 1.0) : 0.0;
			dst[outcount++] = LerpVert(cur, nxt, t);
		}
	}
	return outcount;
}

static bool ClipLine(ClipVert& a, ClipVert& b, double eps)
{
	if(!IsFiniteClip(a.clippos) || !IsFiniteClip(b.clippos))
		return false;

	for(int plane = 0; plane < 7; plane++) {
		double da = ClipPlaneDist(a, plane, eps);
		double db = ClipPlaneDist(b, plane, eps);
		if(da < 0.0 && db < 0.0)
			return false;
		if(da < 0.0) {
			double denom = da - db;
			double t = abs(denom) > 1e-14 ? clamp(da / denom, 0.0, 1.0) : 0.0;
			a = LerpVert(a, b, t);
		}
		else
		if(db < 0.0) {
			double denom = da - db;
			double t = abs(denom) > 1e-14 ? clamp(da / denom, 0.0, 1.0) : 0.0;
			b = LerpVert(a, b, t);
		}
	}
	return true;
}

void Sculptor::Render(const Model3D& m)
{
	Matrix4D modelview = matrixstack.Top() * view;
	Matrix4D mvp = modelview * projection;
	bool isortho = abs(projection.w.w) > 1e-6f;
	bool flipwinding = modelview.Determinant() < 0.0f;

	int matbase = materials.GetCount();
	materials.Append(m.materials);

	// Normals need the inverse-transpose of modelview's linear part, not
	// modelview itself; the two only coincide under rotation, translation
	// and uniform scale. Non-uniform Scale() would otherwise skew lighting.
	// Computed once per Render() call, not per vertex.
	Matrix4D normalmat;
	bool hasnormalmat = false;
	if(shading) {
		normalmat = modelview.Inverse();
		hasnormalmat = !normalmat.IsNullInstance();
	}

	int vcount = m.vertices.GetCount();
	Vector<Point4D> cc;
	Vector<Point3D> vc;
	Vector<Point3D> vn;
	Vector<RGBA> lcol;

	cc.SetCount(vcount);
	vc.SetCount(vcount);
	vn.SetCount(vcount);
	lcol.SetCount(vcount);

	auto process = [&](int i) {
		const Model3D::Vertex& v = m.vertices[i];
		Point4D p(v.position, 1.0);
		cc[i] = p * mvp;
		vc[i] = v.position * modelview;
		lcol[i] = v.color;

		Point3D n(0, 0, 0);
		if(hasnormalmat) {
			// Inverse-transpose applied to a row vector means dotting the
			// normal with the ROWS of normalmat (not its columns, as
			// position transforms do) - that row-dot is the transpose step.
			n.x = v.normal.x * normalmat.x.x + v.normal.y * normalmat.x.y + v.normal.z * normalmat.x.z;
			n.y = v.normal.x * normalmat.y.x + v.normal.y * normalmat.y.y + v.normal.z * normalmat.y.z;
			n.z = v.normal.x * normalmat.z.x + v.normal.y * normalmat.z.y + v.normal.z * normalmat.z.z;
			n.Normalize();
		}
		vn[i] = n;
	};

	if(parallel && vcount > 100) {
		CoFor(vcount, process);
	}
	else {
		for(int i = 0; i < vcount; ++i)
			process(i);
	}

	auto GetScreenPos = [&](const ClipVert& cv) -> Pointf {
		Point3D p = cv.clippos.ToPoint3DAffine();
		if(toscreen)
			return toscreen(p);
		return Pointf((p.x + 1.0) * 0.5 * size.cx, (1.0 - p.y) * 0.5 * size.cy);
	};

	auto SanitizeUV = [](const Pointf& uv) -> Pointf {
		if(IsNull(uv) || !IsFin(uv.x) || !IsFin(uv.y))
			return Pointf(0.0, 0.0);
		return uv;
	};

	auto HasMatTex = [&](int idx) -> bool {
		if(idx < 0 || idx >= m.materials.GetCount())
			return false;
		const Model3D::Material& mt = m.materials[idx];
		return mt.textureid != 0 || !IsNull(mt.texture);
	};

	double neareps = 1e-6;
	bool hasedges = m.HasEdges();

	if(hasedges && (wireframe || wireframeoverlay || m.triangles.IsEmpty())) {
		bool hasedgecol = edgecolor.a > 0;
		for(int i = 0; i < m.edges.GetCount(); i++) {
			const Model3D::Edge& e = m.edges[i];
			if(e.a < 0 || e.a >= vcount || e.b < 0 || e.b >= vcount)
				continue;

			ClipVert ca, cb;
			ca.clippos = cc[e.a];
			ca.viewpos = vc[e.a];
			ca.normal = vn[e.a];
			ca.color = hasedgecol ? edgecolor : lcol[e.a];
			ca.texcoord = SanitizeUV(m.vertices[e.a].texcoord);

			cb.clippos = cc[e.b];
			cb.viewpos = vc[e.b];
			cb.normal = vn[e.b];
			cb.color = hasedgecol ? edgecolor : lcol[e.b];
			cb.texcoord = SanitizeUV(m.vertices[e.b].texcoord);

			if(!ClipLine(ca, cb, neareps))
				continue;

			LinePrimitive& lp = lineprimitives.Add();
			lp.screenpos[0] = GetScreenPos(ca);
			lp.screenpos[1] = GetScreenPos(cb);
			lp.viewz[0] = ca.viewpos.z;
			lp.viewz[1] = cb.viewpos.z;
			lp.ndcz[0] = ca.clippos.z / ca.clippos.w;
			lp.ndcz[1] = cb.clippos.z / cb.clippos.w;
			lp.colors[0] = ca.color;
			lp.colors[1] = cb.color;
		}
		if(wireframe && !wireframeoverlay)
			return;
	}

	for(int i = 0; i < m.triangles.GetCount(); i++) {
		const Model3D::Triangle& t = m.triangles[i];
		if(t.a < 0 || t.a >= vcount || t.b < 0 || t.b >= vcount || t.c < 0 || t.c >= vcount)
			continue;
		if(!IsFiniteClip(cc[t.a]) || !IsFiniteClip(cc[t.b]) || !IsFiniteClip(cc[t.c]))
			continue;

		Point3D v0 = vc[t.a];
		Point3D v1 = vc[t.b];
		Point3D v2 = vc[t.c];

		// Front faces wind counterclockwise when seen from outside: Normal(v0, v1, v2) points toward
		// the viewer. Every geometry source must emit triangles in this order.
		if(culling) {
			if(isortho) {
				double ax = cc[t.b].x - cc[t.a].x;
				double ay = cc[t.b].y - cc[t.a].y;
				double bx = cc[t.c].x - cc[t.a].x;
				double by = cc[t.c].y - cc[t.a].y;
				double area2 = ax * by - ay * bx;
				if(flipwinding ? area2 >= 0.0 : area2 <= 0.0)
					continue;
			}
			else {
				Point3D n = Normal(v0, v1, v2);
				float facing = DotProduct(v0, n);
				if(flipwinding ? facing <= 0.0f : facing >= 0.0f)
					continue;
			}
		}

		ClipVert cv[3];
		cv[0].clippos = cc[t.a]; cv[0].viewpos = v0; cv[0].normal = vn[t.a]; cv[0].color = lcol[t.a]; cv[0].texcoord = SanitizeUV(m.vertices[t.a].texcoord);
		cv[1].clippos = cc[t.b]; cv[1].viewpos = v1; cv[1].normal = vn[t.b]; cv[1].color = lcol[t.b]; cv[1].texcoord = SanitizeUV(m.vertices[t.b].texcoord);
		cv[2].clippos = cc[t.c]; cv[2].viewpos = v2; cv[2].normal = vn[t.c]; cv[2].color = lcol[t.c]; cv[2].texcoord = SanitizeUV(m.vertices[t.c].texcoord);

		ClipVert cp1[12];
		ClipVert cp2[12];
		for(int k = 0; k < 3; k++)
			cp1[k] = cv[k];

		ClipVert* src = cp1;
		ClipVert* dst = cp2;
		int nc = 3;

		for(int p = 0; p < 7; p++) {
			nc = ClipPoly(src, nc, dst, p, neareps);
			if(nc < 3)
				break;
			Swap(src, dst);
		}

		if(nc < 3)
			continue;

		int ma = m.vertices[t.a].materialid;
		int mb = m.vertices[t.b].materialid;
		int mc0 = m.vertices[t.c].materialid;
		int mid = ma;
		if(mb >= 0 && mb == mc0)
			mid = mb;
		else
		if(ma < 0)
			mid = mb >= 0 ? mb : mc0;

		if(!HasMatTex(mid)) {
			if(HasMatTex(ma))
				mid = ma;
			else
			if(HasMatTex(mb))
				mid = mb;
			else
			if(HasMatTex(mc0))
				mid = mc0;
		}

		int resolvedmid = -1;
		const Model3D::Material* mat = nullptr;
		if(mid >= 0 && mid < m.materials.GetCount()) {
			resolvedmid = matbase + mid;
			mat = &materials[resolvedmid];
		}

		int64 ta = m.vertices[t.a].textureid;
		int64 tb = m.vertices[t.b].textureid;
		int64 tc0 = m.vertices[t.c].textureid;
		int64 tid = ta;
		if(tb != 0 && tb == tc0)
			tid = tb;
		else
		if(tid == 0)
			tid = tb != 0 ? tb : tc0;

		if((tid == 0 || m.textures.Find(tid) < 0) && mat && mat->textureid != 0)
			tid = mat->textureid;

		const Image* rawtex = nullptr;
		const Vector<Image>* rawmips = nullptr;

		if(tid != 0) {
			if(int tix = m.textures.Find(tid); tix >= 0)
				rawtex = &m.textures[tix];

			if(mipmap)
				rawmips = m.GetMipMaps(tid);
		}
		if((!rawtex || IsNull(*rawtex)) && mat && !IsNull(mat->texture))
			rawtex = &mat->texture;

		const Vector<Image>* mips = nullptr;
		const Image* tex = rawtex ? StoreTexture(*rawtex, rawmips, mips) : nullptr;

		const Image* smap = nullptr;
		const Image* bmap = nullptr;
		const Image* amask = nullptr;
		const Vector<Image>* dummy = nullptr;

		if(mat) {
			const Image* rawsmap = nullptr;
			if(mat->specularid != 0) {
				if(int six = m.textures.Find(mat->specularid); six >= 0)
					rawsmap = &m.textures[six];
			}
			if((!rawsmap || IsNull(*rawsmap)) && !IsNull(mat->specularmap))
				rawsmap = &mat->specularmap;
			if(rawsmap)
				smap = StoreTexture(*rawsmap, nullptr, dummy);

			const Image* rawbmap = nullptr;
			if(mat->bumpid != 0) {
				if(int bix = m.textures.Find(mat->bumpid); bix >= 0)
					rawbmap = &m.textures[bix];
			}
			if((!rawbmap || IsNull(*rawbmap)) && !IsNull(mat->bumpmap))
				rawbmap = &mat->bumpmap;
			if(rawbmap)
				bmap = StoreTexture(*rawbmap, nullptr, dummy);

			if(!IsNull(mat->alphamask))
				amask = StoreTexture(mat->alphamask, nullptr, dummy);
		}

		RGBA mc = mat ? mat->GetColor() : (RGBA) White();
		bool hasmatcol = mat && (mc.r != 255 || mc.g != 255 || mc.b != 255 || mc.a != 255);

		TexAlphaKind tak = TEX_OPAQUE;
		if(tex) {
			int64 id = tex->GetSerialId();
			int ix = texalphakinds.Find(id);
			if(ix >= 0)
				tak = texalphakinds[ix];
			else {
				tak = ClassifyTextureAlpha_2(*tex);
				texalphakinds.Add(id, tak);
			}
		}

		auto ApplyMatColor = [&](RGBA vc0) -> RGBA {
			if(tex && vc0.r == 0 && vc0.g == 0 && vc0.b == 0) {
				vc0.r = mc.r;
				vc0.g = mc.g;
				vc0.b = mc.b;
			}
			if(!hasmatcol)
				return vc0;
			// Sculpture's LoadMesh already bakes ObjMaterial::GetColor() into vertex
			// colors; only apply mc to channels still at default White() so OBJ
			// materials are not multiplied twice while manual Model3D meshes still get mc.
			if(vc0.r == 255 && vc0.g == 255 && vc0.b == 255) {
				vc0.r = mc.r;
				vc0.g = mc.g;
				vc0.b = mc.b;
			}
			if(vc0.a == 255)
				vc0.a = mc.a;
			return vc0;
		};

		for(int k = 0; k < nc - 2; k++) {
			const ClipVert& a = src[0];
			const ClipVert& b = src[k + 1];
			const ClipVert& c = src[k + 2];

			Pointf sa = GetScreenPos(a);
			Pointf sb = GetScreenPos(b);
			Pointf sc = GetScreenPos(c);
			if(!IsFin(sa.x) || !IsFin(sa.y) || !IsFin(sb.x) || !IsFin(sb.y) || !IsFin(sc.x) || !IsFin(sc.y))
				continue;

			Primitive& prim = primitives.Add();

			prim.screenpos[0] = sa;
			prim.screenpos[1] = sb;
			prim.screenpos[2] = sc;

			prim.inversew[0] = 1.0 / a.clippos.w;
			prim.inversew[1] = 1.0 / b.clippos.w;
			prim.inversew[2] = 1.0 / c.clippos.w;

			prim.ndcz[0] = a.clippos.z * prim.inversew[0];
			prim.ndcz[1] = b.clippos.z * prim.inversew[1];
			prim.ndcz[2] = c.clippos.z * prim.inversew[2];

			prim.viewpos[0] = a.viewpos;
			prim.viewpos[1] = b.viewpos;
			prim.viewpos[2] = c.viewpos;

			prim.texcoords[0] = a.texcoord;
			prim.texcoords[1] = b.texcoord;
			prim.texcoords[2] = c.texcoord;

			prim.colors[0] = ApplyMatColor(a.color);
			prim.colors[1] = ApplyMatColor(b.color);
			prim.colors[2] = ApplyMatColor(c.color);

			prim.normals[0] = a.normal;
			prim.normals[1] = b.normal;
			prim.normals[2] = c.normal;

			prim.texture = tex;
			prim.mipmaps = mips;
			prim.specularmap = smap;
			prim.bumpmap = bmap;
			prim.alphamask = amask;
			prim.materialid = resolvedmid;

			bool hasalpha = prim.colors[0].a < 255
				|| prim.colors[1].a < 255
				|| prim.colors[2].a < 255
				|| mc.a < 255
				|| tak == TEX_TRANSLUCENT
				|| ((bilinear || (mipmap && mips)) && tak == TEX_CUTOUT)
				|| amask != nullptr;

			prim.wireframe = (wireframe || wireframeoverlay) && !hasedges;
			prim.translucent = alphablend && hasalpha;
			prim.cutout = tak == TEX_CUTOUT || amask != nullptr;
			prim.shading = shading;
			prim.orthographic = isortho;
		}
	}
}

void Sculptor::ClearScene()
{
	primitives.Trim(0);
	lineprimitives.Trim(0);
	materials.Trim(0);
	textures.Clear();
	mipmaps.Clear();
	texalphakinds.Clear();
	overlays.Trim(0);
	matrixstack.Trim(0);
	matrixstack.Add(Matrix4D::Identity());
	projection = Matrix4D::Identity();
	view = Matrix4D::Identity();
}

void Sculptor::Rasterize()
{
	if((primitives.IsEmpty() && lineprimitives.IsEmpty()) || colorbuffer.IsEmpty())
		return;

	// Wrapper for sorting translucent polygons back-to-front
	struct TransPrim {
		int id;
		float z;
		bool operator<(const TransPrim& b) const {
			return z > b.z; // Sort descending (larger Z rendered first)
		}
	};

	// Resolve alpha per fragment if callbacks or any primitive can produce transparency.
	bool fragmentalpha = alphablend && (opacity < 1.0f || pixelshader || texturesampler);
	if(alphablend && !fragmentalpha)
		for(const Primitive& prim : primitives)
			if(prim.translucent || prim.cutout) {
				fragmentalpha = true;
				break;
			}
	Vector<int> opaque;
	Vector<int> all;
	Vector<TransPrim> trans;

	// Segregate geometry
	for(int i = 0; i < primitives.GetCount(); i++) {
		if(primitives[i].wireframe && !wireframeoverlay)
			continue;
		if(fragmentalpha)
			all.Add(i);
		else
		if(primitives[i].translucent) {
			const Primitive& prim = primitives[i];
			float zp = (prim.ndcz[0] + prim.ndcz[1] + prim.ndcz[2]) / 3.0f;
			if(!IsFin(zp))
				continue;
			TransPrim tp;
			tp.id = i;
			tp.z = zp;
			trans.Add(tp);
		}
		else
			opaque.Add(i);
	}

	StableSort(trans);

	Vector<int> transl;
	for(const TransPrim& t : trans)
		transl.Add(t.id);

	int cores = 1;
	if(parallel)
		cores = max(1, CPU_Cores());

	Vector<Vector<BlendFragment>> bandfragments;
	if(fragmentalpha)
		bandfragments.SetCount(cores);

	int bandh = (size.cy + cores - 1) / cores;

	auto DrawBand = [&](int c) {
		int ys = c * bandh;
		int ye = ys + bandh - 1;
		ye = min(size.cy - 1, ye);

		auto DrawPrisms = [&](const Vector<int>& list, Vector<BlendFragment>* fragments) {
			for(int i = 0; i < list.GetCount(); i++) {
				const Primitive& prim = primitives[list[i]];
				float y0 = prim.screenpos[0].y;
				float y1 = prim.screenpos[1].y;
				float y2 = prim.screenpos[2].y;

				float minpy = min(y0, min(y1, y2));
				float maxpy = max(y0, max(y1, y2));
				if(!IsFin(minpy) || !IsFin(maxpy) || maxpy < 0.0f || minpy > size.cy - 1.0f)
					continue;

				int miny = (int)floor(max(0.0f, minpy));
				int maxy = (int)ceil(min((float)size.cy - 1.0f, maxpy));

				if(maxy < ys || miny > ye)
					continue;

				int clipmin = max(miny, ys);
				int clipmax = min(maxy, ye);

				RasterizeTriangle(prim, size, clipmin, clipmax, fragments);
			}
		};

		if(fragmentalpha)
			DrawPrisms(all, &bandfragments[c]);
		else {
			// Opaque pass populates Z-buffer
			DrawPrisms(opaque, nullptr);

			// Translucent pass evaluates against Z-buffer but writes color only
			DrawPrisms(transl, nullptr);
		}
	};

	if(parallel && cores > 1)
		CoFor(cores, DrawBand);
	else
		DrawBand(0);

	if(fragmentalpha) {
		// Composite partial-alpha fragments only after the opaque Z-buffer is complete.
		Vector<BlendFragment> blendfragments;
		int total = 0;
		for(const Vector<BlendFragment>& fragments : bandfragments)
			total += fragments.GetCount();
		blendfragments.Reserve(total);
		for(Vector<BlendFragment>& fragments : bandfragments)
			blendfragments.AppendPick(pick(fragments));

		StableSort(blendfragments, [](const BlendFragment& a, const BlendFragment& b) {
			return a.depth > b.depth;
		});

		RGBA* cb = ~colorbuffer;
		float* zb = ~zbuffer;
		for(const BlendFragment& sf : blendfragments) {
			int idx = sf.position.y * size.cx + sf.position.x;
			if(sf.depth < zb[idx])
				BlendOver(cb[idx], sf.color);
		}
	}

	// Wireframe & edge overlay
	float zbias = wireframeoverlay && !wireframe ? 1e-4f : 0.0f;
	auto fade = [&](RGBA c) -> RGBA {
		if(alphablend && opacity < 1.0f)
			c.a = (byte)clamp(fround(c.a * opacity), 0, 255);
		return c;
	};
	for(const LinePrimitive& lp : lineprimitives)
		RasterizeLine(size, lp.screenpos[0], lp.ndcz[0] - zbias, lp.screenpos[1], lp.ndcz[1] - zbias, fade(lp.colors[0]), fade(lp.colors[1]));

	bool hasedgecol = edgecolor.a > 0;
	for(const Primitive& prim : primitives) {
		if(prim.wireframe) {
			RGBA c0 = fade(hasedgecol ? edgecolor : prim.colors[0]);
			RGBA c1 = fade(hasedgecol ? edgecolor : prim.colors[1]);
			RGBA c2 = fade(hasedgecol ? edgecolor : prim.colors[2]);
			RasterizeLine(size, prim.screenpos[0], prim.ndcz[0] - zbias, prim.screenpos[1], prim.ndcz[1] - zbias, c0, c1);
			RasterizeLine(size, prim.screenpos[1], prim.ndcz[1] - zbias, prim.screenpos[2], prim.ndcz[2] - zbias, c1, c2);
			RasterizeLine(size, prim.screenpos[2], prim.ndcz[2] - zbias, prim.screenpos[0], prim.ndcz[0] - zbias, c2, c0);
		}
	}

	// Process queued UI & 3D Overlays
	StableSort(overlays, [](const auto& a, const auto& b) { return a.z > b.z; });

	for(const OverlayItem& ov : overlays) {
		const Image& img = ov.img;
		if(IsNull(img))
			continue;
			
		Size isz = img.GetSize();
		int sx = ov.pos.x;
		int sy = ov.pos.y;
		float z = ov.z;
		
		for(int y = 0; y < isz.cy; y++) {
			int dy = sy + y;
			if(dy < 0 || dy >= size.cy)
				continue;
				
			const RGBA* sp = img[y];
			RGBA* dp = colorbuffer[dy];
			float* zp = &zbuffer[dy * size.cx];
			
			for(int x = 0; x < isz.cx; x++) {
				int dx = sx + x;
				if(dx < 0 || dx >= size.cx)
					continue;
					
				if(z <= zp[dx]) {
					RGBA sc = sp[x];
					if(sc.a == 255)
						dp[dx] = sc;
					else
						BlendOver(dp[dx], sc);
				}
			}
		}
	}

	for(const auto& postfilter : postfilters)
		postfilter(colorbuffer, zbuffer, size);
}

void Sculptor::RasterizeTriangle(const Primitive& prim, Size size, int clipminy, int clipmaxy, Vector<BlendFragment>* blendfragments)
{
	if(size.cx <= 0 || size.cy <= 0)
		return;

	float px0 = prim.screenpos[0].x;
	float px1 = prim.screenpos[1].x;
	float px2 = prim.screenpos[2].x;
	float py0 = prim.screenpos[0].y;
	float py1 = prim.screenpos[1].y;
	float py2 = prim.screenpos[2].y;
	if(!IsFin(px0) || !IsFin(px1) || !IsFin(px2) || !IsFin(py0) || !IsFin(py1) || !IsFin(py2))
		return;

	float minpx = min(px0, min(px1, px2));
	float maxpx = max(px0, max(px1, px2));
	if(maxpx < 0.0f || minpx > size.cx - 1.0f)
		return;

	int minx = (int)floor(max(0.0f, minpx));
	int maxx = (int)ceil(min((float)size.cx - 1.0f, maxpx));

	int miny = clipminy;
	int maxy = clipmaxy;

	if(!IsNull(scissor)) {
		minx = max(minx, scissor.left);
		maxx = min(maxx, scissor.right - 1);
		miny = max(miny, scissor.top);
		maxy = min(maxy, scissor.bottom - 1);
	}

	if(minx > maxx || miny > maxy)
		return; // Completely clipped out by scissor box

	auto edge = [](const Pointf& a, const Pointf& b, double px, double py) -> double {
		double dx = b.x - a.x;
		double dy = b.y - a.y;
		return dx * (py - a.y) - dy * (px - a.x);
	};

	double area = edge(prim.screenpos[0], prim.screenpos[1], prim.screenpos[2].x, prim.screenpos[2].y);
	if(!IsFin(area) || abs(area) < 1e-9)
		return;

	bool cw = (area < 0.0);
	bool hastex = (prim.texture != nullptr && !IsNull(*prim.texture));
	bool hasbump = (prim.bumpmap != nullptr && !IsNull(*prim.bumpmap));
	bool hasuv = hastex || prim.specularmap != nullptr || hasbump || prim.alphamask != nullptr || texturesampler || pixelshader;

	const Model3D::Material* mat = nullptr;
	if(prim.materialid >= 0 && prim.materialid < materials.GetCount())
		mat = &materials[prim.materialid];

	bool dospec = mat && mat->illum >= 2
			&& (mat->specular.r > 0 || mat->specular.g > 0 || mat->specular.b > 0 || prim.specularmap != nullptr);

	// Vertex normals are transformed into view space in Render(). Light
	// directions are supplied in world space, so transform them once per
	// triangle before using them for diffuse and specular lighting.
	Vector<LightSource> viewlights;
	viewlights.Reserve(lights.GetCount());
	for(const LightSource& ls : lights) {
		LightSource& vl = viewlights.Add();
		Point4D d = Point4D(ls.dir, 0.0f) * view;
		vl.dir = Point3D(d.x, d.y, d.z).Normalized();
		vl.color = ls.color;
	}

	float uw0 = prim.texcoords[0].x * prim.inversew[0];
	float vw0 = prim.texcoords[0].y * prim.inversew[0];
	float uw1 = prim.texcoords[1].x * prim.inversew[1];
	float vw1 = prim.texcoords[1].y * prim.inversew[1];
	float uw2 = prim.texcoords[2].x * prim.inversew[2];
	float vw2 = prim.texcoords[2].y * prim.inversew[2];

	float w0_dx = prim.screenpos[1].y - prim.screenpos[2].y;
	float w0_dy = prim.screenpos[2].x - prim.screenpos[1].x;
	float w1_dx = prim.screenpos[2].y - prim.screenpos[0].y;
	float w1_dy = prim.screenpos[0].x - prim.screenpos[2].x;
	float w2_dx = prim.screenpos[0].y - prim.screenpos[1].y;
	float w2_dy = prim.screenpos[1].x - prim.screenpos[0].x;

	float xw0 = prim.viewpos[0].x * prim.inversew[0];
	float yw0 = prim.viewpos[0].y * prim.inversew[0];
	float zw0 = prim.viewpos[0].z * prim.inversew[0];

	float xw1 = prim.viewpos[1].x * prim.inversew[1];
	float yw1 = prim.viewpos[1].y * prim.inversew[1];
	float zw1 = prim.viewpos[1].z * prim.inversew[1];

	float xw2 = prim.viewpos[2].x * prim.inversew[2];
	float yw2 = prim.viewpos[2].y * prim.inversew[2];
	float zw2 = prim.viewpos[2].z * prim.inversew[2];

	float diwp_dx = 0, diwp_dy = 0;
	float duwp_dx = 0, dvwp_dx = 0;
	float duwp_dy = 0, dvwp_dy = 0;
	float dxwp_dx = 0, dywp_dx = 0, dzwp_dx = 0;
	float dxwp_dy = 0, dywp_dy = 0, dzwp_dy = 0;

	bool needuvderiv = (hastex && mipmap && prim.mipmaps && prim.mipmaps->GetCount() > 0) || (prim.shading && hasbump);
	if(needuvderiv) {
		diwp_dx = (w0_dx * prim.inversew[0] + w1_dx * prim.inversew[1] + w2_dx * prim.inversew[2]) / area;
		diwp_dy = (w0_dy * prim.inversew[0] + w1_dy * prim.inversew[1] + w2_dy * prim.inversew[2]) / area;

		duwp_dx = (w0_dx * uw0 + w1_dx * uw1 + w2_dx * uw2) / area;
		dvwp_dx = (w0_dx * vw0 + w1_dx * vw1 + w2_dx * vw2) / area;

		duwp_dy = (w0_dy * uw0 + w1_dy * uw1 + w2_dy * uw2) / area;
		dvwp_dy = (w0_dy * vw0 + w1_dy * vw1 + w2_dy * vw2) / area;
	}

	if(prim.shading && hasbump) {
		dxwp_dx = (w0_dx * xw0 + w1_dx * xw1 + w2_dx * xw2) / area;
		dywp_dx = (w0_dx * yw0 + w1_dx * yw1 + w2_dx * yw2) / area;
		dzwp_dx = (w0_dx * zw0 + w1_dx * zw1 + w2_dx * zw2) / area;

		dxwp_dy = (w0_dy * xw0 + w1_dy * xw1 + w2_dy * xw2) / area;
		dywp_dy = (w0_dy * yw0 + w1_dy * yw1 + w2_dy * yw2) / area;
		dzwp_dy = (w0_dy * zw0 + w1_dy * zw1 + w2_dy * zw2) / area;
	}

	const Image* curtex = prim.texture;

	auto SampleImage = [&](const Image& img, float su, float sv, bool premultiplied = false) -> RGBA {
		if(!IsFin(su))
			su = 0.0f;
		if(!IsFin(sv))
			sv = 0.0f;
		su = su - floor(su);
		sv = sv - floor(sv);
		float fv = flipv ? (1.0f - sv) : sv;
		fv -= floor(fv);
		Size isz = img.GetSize();
		if(isz.cx <= 0 || isz.cy <= 0)
			return White();
		const RGBA* ip = ~img;
		if(bilinear) {
			float upx = su * isz.cx - 0.5f;
			float vpx = fv * isz.cy - 0.5f;

			int xt0 = (int)floor(upx);
			int yt0 = (int)floor(vpx);
			float fx = upx - xt0;
			float fy = vpx - yt0;

			int xt1 = xt0 + 1;
			int yt1 = yt0 + 1;
			xt0 %= isz.cx;
			xt1 %= isz.cx;
			yt0 %= isz.cy;
			yt1 %= isz.cy;
			if(xt0 < 0) xt0 += isz.cx;
			if(xt1 < 0) xt1 += isz.cx;
			if(yt0 < 0) yt0 += isz.cy;
			if(yt1 < 0) yt1 += isz.cy;

			RGBA c00 = ip[yt0 * isz.cx + xt0];
			RGBA c10 = ip[yt0 * isz.cx + xt1];
			RGBA c01 = ip[yt1 * isz.cx + xt0];
			RGBA c11 = ip[yt1 * isz.cx + xt1];

			float w00 = (1.0f - fx) * (1.0f - fy);
			float w10 = fx * (1.0f - fy);
			float w01 = (1.0f - fx) * fy;
			float w11 = fx * fy;

			RGBA res;
			if(premultiplied) {
				float alpha = w00 * c00.a + w10 * c10.a + w01 * c01.a + w11 * c11.a;
				res.a = (byte)clamp(fround(alpha), 0, 255);
				if(alpha > 1e-6f) {
					float red = (w00 * c00.r * c00.a + w10 * c10.r * c10.a + w01 * c01.r * c01.a + w11 * c11.r * c11.a) / alpha;
					float green = (w00 * c00.g * c00.a + w10 * c10.g * c10.a + w01 * c01.g * c01.a + w11 * c11.g * c11.a) / alpha;
					float blue = (w00 * c00.b * c00.a + w10 * c10.b * c10.a + w01 * c01.b * c01.a + w11 * c11.b * c11.a) / alpha;
					res.r = (byte)clamp(fround(red), 0, 255);
					res.g = (byte)clamp(fround(green), 0, 255);
					res.b = (byte)clamp(fround(blue), 0, 255);
				}
				else
					res.r = res.g = res.b = 0;
			}
			else {
				auto blnd = [&](int a, int b, int c, int d) {
					float top = a * (1.0f - fx) + b * fx;
					float bot = c * (1.0f - fx) + d * fx;
					return (byte)clamp(fround(top * (1.0f - fy) + bot * fy), 0, 255);
				};
				res.r = blnd(c00.r, c10.r, c01.r, c11.r);
				res.g = blnd(c00.g, c10.g, c01.g, c11.g);
				res.b = blnd(c00.b, c10.b, c01.b, c11.b);
				res.a = blnd(c00.a, c10.a, c01.a, c11.a);
			}
			return res;
		}
		int tx = clamp((int)(su * isz.cx), 0, isz.cx - 1);
		int ty = clamp((int)(fv * isz.cy), 0, isz.cy - 1);
		return ip[ty * isz.cx + tx];
	};

	float cr0 = prim.colors[0].r * prim.inversew[0];
	float cg0 = prim.colors[0].g * prim.inversew[0];
	float cb0 = prim.colors[0].b * prim.inversew[0];
	float ca0 = prim.colors[0].a * prim.inversew[0];

	float cr1 = prim.colors[1].r * prim.inversew[1];
	float cg1 = prim.colors[1].g * prim.inversew[1];
	float cb1 = prim.colors[1].b * prim.inversew[1];
	float ca1 = prim.colors[1].a * prim.inversew[1];

	float cr2 = prim.colors[2].r * prim.inversew[2];
	float cg2 = prim.colors[2].g * prim.inversew[2];
	float cb2 = prim.colors[2].b * prim.inversew[2];
	float ca2 = prim.colors[2].a * prim.inversew[2];

	float nx0 = prim.normals[0].x * prim.inversew[0];
	float ny0 = prim.normals[0].y * prim.inversew[0];
	float nz0 = prim.normals[0].z * prim.inversew[0];

	float nx1 = prim.normals[1].x * prim.inversew[1];
	float ny1 = prim.normals[1].y * prim.inversew[1];
	float nz1 = prim.normals[1].z * prim.inversew[1];

	float nx2 = prim.normals[2].x * prim.inversew[2];
	float ny2 = prim.normals[2].y * prim.inversew[2];
	float nz2 = prim.normals[2].z * prim.inversew[2];

	double invarea = 1.0 / area;

	for(int y = miny; y <= maxy; y++) {
		RGBA* cb = colorbuffer[y];
		float* zb = &zbuffer[y * size.cx];

		for(int x = minx; x <= maxx; x++) {
			double xp = x + 0.5;
			double yp = y + 0.5;

			double ew0 = edge(prim.screenpos[1], prim.screenpos[2], xp, yp);
			double ew1 = edge(prim.screenpos[2], prim.screenpos[0], xp, yp);
			double ew2 = edge(prim.screenpos[0], prim.screenpos[1], xp, yp);

			if(cw) {
				if(ew0 > 0.0 || ew1 > 0.0 || ew2 > 0.0)
					continue;
			}
			else {
				if(ew0 < 0.0 || ew1 < 0.0 || ew2 < 0.0)
					continue;
			}

			double dw0 = ew0 * invarea;
			double dw1 = ew1 * invarea;
			double dw2 = ew2 * invarea;

			double diwp = dw0 * prim.inversew[0] + dw1 * prim.inversew[1] + dw2 * prim.inversew[2];
			if(diwp <= 1e-12)
				continue;
			float zp = (float)(dw0 * prim.ndcz[0] + dw1 * prim.ndcz[1] + dw2 * prim.ndcz[2]);

			if(zp < zb[x]) {
				float w0 = (float)dw0;
				float w1 = (float)dw1;
				float w2 = (float)dw2;
				float iwp = (float)diwp;

				float vr = (w0 * cr0 + w1 * cr1 + w2 * cr2) / iwp;
				float vg = (w0 * cg0 + w1 * cg1 + w2 * cg2) / iwp;
				float vb = (w0 * cb0 + w1 * cb1 + w2 * cb2) / iwp;
				float va = (w0 * ca0 + w1 * ca1 + w2 * ca2) / iwp;

				int sr = 0, sg = 0, sb = 0, sa = clamp(fround(va), 0, 255);

				RGBA vcol;
				vcol.r = clamp((int)vr, 0, 255);
				vcol.g = clamp((int)vg, 0, 255);
				vcol.b = clamp((int)vb, 0, 255);
				vcol.a = sa;

				float u = 0, v = 0;
				float dudx = 0, dvdx = 0, dudy = 0, dvdy = 0;

				if(hasuv) {
					u = (w0 * uw0 + w1 * uw1 + w2 * uw2) / iwp;
					v = (w0 * vw0 + w1 * vw1 + w2 * vw2) / iwp;
					if(!IsFin(u))
						u = 0.0f;
					if(!IsFin(v))
						v = 0.0f;
					if(needuvderiv) {
						dudx = (duwp_dx - u * diwp_dx) / iwp;
						dvdx = (dvwp_dx - v * diwp_dx) / iwp;
						dudy = (duwp_dy - u * diwp_dy) / iwp;
						dvdy = (dvwp_dy - v * diwp_dy) / iwp;
					}
				}

				// Normal is needed by built-in lighting AND by either hook, so
				// interpolate/normalize it once here instead of duplicating the
				// work per consumer. Same reasoning for the fragment's view-space
				// position (fp), needed by hooks, specular highlights, and bump mapping.
				bool wantnormal = prim.shading || pixelshader || texturesampler;
				Point3D np;
				if(wantnormal) {
					float nx = (w0 * nx0 + w1 * nx1 + w2 * nx2) / iwp;
					float ny = (w0 * ny0 + w1 * ny1 + w2 * ny2) / iwp;
					float nz = (w0 * nz0 + w1 * nz1 + w2 * nz2) / iwp;

					if(float nlen = sqrt(nx*nx + ny*ny + nz*nz); nlen > 1e-5) {
						nx /= nlen;
						ny /= nlen;
						nz /= nlen;
					}
					np = Point3D(nx, ny, nz);
				}

				Point3D fp;
				if(texturesampler || pixelshader || (prim.shading && (dospec || hasbump))) {
					float fx = (w0 * xw0 + w1 * xw1 + w2 * xw2) / iwp;
					float fy = (w0 * yw0 + w1 * yw1 + w2 * yw2) / iwp;
					float fz = (w0 * zw0 + w1 * zw1 + w2 * zw2) / iwp;
					fp = Point3D(fx, fy, fz);
				}

				if(prim.shading && hasbump) {
					Size bsz = prim.bumpmap->GetSize();
					if(bsz.cx > 0 && bsz.cy > 0) {
						auto Height = [](RGBA c) -> float {
							return (c.r * 77 + c.g * 150 + c.b * 29) / (255.0f * 256.0f);
						};
						float du = 1.0f / bsz.cx;
						float dv = 1.0f / bsz.cy;
						float h0 = Height(SampleImage(*prim.bumpmap, u, v));
						float hu = Height(SampleImage(*prim.bumpmap, u + du, v));
						float hv = Height(SampleImage(*prim.bumpmap, u, v + dv));

						float dhdx = (hu - h0) * bsz.cx * dudx + (hv - h0) * bsz.cy * dvdx;
						float dhdy = (hu - h0) * bsz.cx * dudy + (hv - h0) * bsz.cy * dvdy;

						Point3D dp_dx((dxwp_dx - fp.x * diwp_dx) / iwp,
									(dywp_dx - fp.y * diwp_dx) / iwp,
									(dzwp_dx - fp.z * diwp_dx) / iwp);
						Point3D dp_dy((dxwp_dy - fp.x * diwp_dy) / iwp,
									(dywp_dy - fp.y * diwp_dy) / iwp,
									(dzwp_dy - fp.z * diwp_dy) / iwp);

						Point3D r1 = CrossProduct(dp_dy, np);
						Point3D r2 = CrossProduct(np, dp_dx);
						float det = DotProduct(dp_dx, r1);
						if(abs(det) > 1e-8f) {
							Point3D sg = (r1 * dhdx + r2 * dhdy) * (1.0f / det);
							np = (np - sg).Normalized();
						}
					}
				}

				float su = u - floor(u);
				float sv = v - floor(v);
				float fv = flipv ? (1.0f - sv) : sv;
				fv -= floor(fv);

				auto MakeFragment = [&]() -> Fragment {
					Fragment fr;
					fr.viewpos    = fp;
					fr.normal     = np;
					fr.texcoord   = Pointf(su, fv);
					fr.color      = vcol;
					fr.texture    = curtex;
					fr.mipmaps    = prim.mipmaps;
					fr.material   = mat;
					fr.materialid = prim.materialid;
					return fr;
				};

				if(hastex || texturesampler) {
					if(mipmap && prim.mipmaps && prim.mipmaps->GetCount() > 0) {
						Size basesz = (*prim.mipmaps)[0].GetSize();
						float px_u = dudx * basesz.cx;
						float px_v = dvdx * basesz.cy;
						float py_u = dudy * basesz.cx;
						float py_v = dvdy * basesz.cy;

						float lsq_x = px_u * px_u + px_v * px_v;
						float lsq_y = py_u * py_u + py_v * py_v;

						float minlsq = min(lsq_x, lsq_y);
						float maxlsq = max(lsq_x, lsq_y);
						float L = max(minlsq, maxlsq * (1.0f / 64.0f));
						int miplevel = 0;
						if(IsFin(L) && L > 1.0f) {
							miplevel = (int)(log2(L) * 0.5f);
						}
						miplevel = clamp(miplevel, 0, prim.mipmaps->GetCount() - 1);
						curtex = &(*prim.mipmaps)[miplevel];
					}

					RGBA tc = texturesampler ? texturesampler(MakeFragment())
											: SampleImage(*curtex, su, sv, true);

					vr = (tc.r * int(vr)) / 255.0f;
					vg = (tc.g * int(vg)) / 255.0f;
					vb = (tc.b * int(vb)) / 255.0f;
					sa = (tc.a * sa) / 255;
				}

				if(prim.alphamask) {
					RGBA am = SampleImage(*prim.alphamask, su, sv);
					byte ma = am.a < 255 ? am.a : (byte)Grayscale(am);
					sa = (sa * ma) / 255;
				}

				if((prim.translucent || prim.cutout) && sa == 0)
					continue;

				if(pixelshader) {
					RGBA base;
					base.r = clamp((int) vr, 0, 255);
					base.g = clamp((int) vg, 0, 255);
					base.b = clamp((int) vb, 0, 255);
					base.a = sa;

					RGBA shaded = pixelshader(MakeFragment(), base);

					sr = shaded.r;
					sg = shaded.g;
					sb = shaded.b;
					sa = shaded.a;
				}
				else
				if(prim.shading) {
					if(mat && mat->illum == 0) {
						sr = clamp((int) vr, 0, 255);
						sg = clamp((int) vg, 0, 255);
						sb = clamp((int) vb, 0, 255);
					}
					else {
						int lr = 0, lg = 0, lb = 0;
						if(lights.IsEmpty()) {
							lr = (int) vr;
							lg = (int) vg;
							lb = (int) vb;
						}
						else {
							if(mat && (mat->ambient.r > 0 || mat->ambient.g > 0 || mat->ambient.b > 0)) {
								lr = int(vr * ambientlight.r * mat->ambient.r / (255.0f * 255.0f));
								lg = int(vg * ambientlight.g * mat->ambient.g / (255.0f * 255.0f));
								lb = int(vb * ambientlight.b * mat->ambient.b / (255.0f * 255.0f));
							}
							else {
								lr = int(vr * ambientlight.r / 255.0f);
								lg = int(vg * ambientlight.g / 255.0f);
								lb = int(vb * ambientlight.b / 255.0f);
							}

							Point3D viewdir(0, 0, 1);
							int specr = 0, specg = 0, specb = 0;
							if(dospec) {
								if(!prim.orthographic && fp.Squared() > 1e-8f)
									viewdir = (-fp).Normalized();
								specr = mat->specular.r;
								specg = mat->specular.g;
								specb = mat->specular.b;
								if(prim.specularmap) {
									RGBA sc = SampleImage(*prim.specularmap, su, sv);
									if(specr == 0 && specg == 0 && specb == 0) {
										specr = sc.r;
										specg = sc.g;
										specb = sc.b;
									}
									else {
										specr = (specr * sc.r) / 255;
										specg = (specg * sc.g) / 255;
										specb = (specb * sc.b) / 255;
									}
								}
							}

							for(int j = 0; j < viewlights.GetCount(); j++) {
								const LightSource& ls = viewlights[j];
								float intensity = max(0.0f, DotProduct(ls.dir, np));

								lr += int(vr * ls.color.r * intensity / 255.0f);
								lg += int(vg * ls.color.g * intensity / 255.0f);
								lb += int(vb * ls.color.b * intensity / 255.0f);

								if(dospec && intensity > 0.0f) {
									Point3D hs = ls.dir + viewdir;
									if(hs.Squared() > 1e-8f) {
										Point3D hv = hs.Normalized();
										float ndoth = max(0.0f, DotProduct(np, hv));
										if(ndoth > 0.0f) {
											float sp = pow(ndoth, max(1.0f, mat->shininess));
											lr += int(specr * ls.color.r * sp / 255.0f);
											lg += int(specg * ls.color.g * sp / 255.0f);
											lb += int(specb * ls.color.b * sp / 255.0f);
										}
									}
								}
							}
						}

						sr = min(255, lr);
						sg = min(255, lg);
						sb = min(255, lb);
					}
				}
				else {
					sr = min(255, max(0, int(vr)));
					sg = min(255, max(0, int(vg)));
					sb = min(255, max(0, int(vb)));
				}

				if(alphablend && opacity < 1.0f)
					sa = clamp(fround(sa * opacity), 0, 255);
				
				if(sa == 0)
					continue;

				if(blendfragments) {
					if(sa == 255) {
						zb[x] = zp;
						cb[x].r = sr;
						cb[x].g = sg;
						cb[x].b = sb;
						cb[x].a = 255;
					}
					else {
						BlendFragment& sf = blendfragments->Add();
						sf.position = Point(x, y);
						sf.depth = zp;
						sf.color.r = (byte)sr;
						sf.color.g = (byte)sg;
						sf.color.b = (byte)sb;
						sf.color.a = (byte)sa;
					}
				}
				else
				if(prim.translucent) {
					RGBA src = { (byte)sb, (byte)sg, (byte)sr, (byte)sa };
					BlendOver(cb[x], src);
				}
				else {
					zb[x] = zp;
					cb[x].r = sr;
					cb[x].g = sg;
					cb[x].b = sb;
					cb[x].a = 255;
				}
			}
		}
	}
}

void Sculptor::RasterizeLine(Size size, const Pointf& p0, float z0, const Pointf& p1, float z1, RGBA c0, RGBA c1)
{
	if(!IsFin(p0.x) || !IsFin(p0.y) || !IsFin(p1.x) || !IsFin(p1.y) || !IsFin(z0) || !IsFin(z1))
		return;

	float fx0 = p0.x, fy0 = p0.y, fz0 = z0;
	float fx1 = p1.x, fy1 = p1.y, fz1 = z1;

	float xmin = 0, xmax = size.cx - 1;
	float ymin = 0, ymax = size.cy - 1;

	if(!IsNull(scissor)) {
		xmin = max(0.0f, (float) scissor.left);
		xmax = min((float) size.cx - 1, (float)(scissor.right - 1));
		ymin = max(0.0f, (float) scissor.top);
		ymax = min((float) size.cy - 1, (float)(scissor.bottom - 1));
	}

	auto ComputeOutCode = [&](float x, float y) -> int {
		int code = 0;

		if(x < xmin)
			code |= 1;
		else
		if(x > xmax)
			code |= 2;
		if(y < ymin)
			code |= 4;
		else
		if(y > ymax)
			code |= 8;
		
		return code;
	};

	int out0 = ComputeOutCode(fx0, fy0);
	int out1 = ComputeOutCode(fx1, fy1);
	bool accept = false;
	int iter = 0;

	while(iter++ < 16) {
		if(!(out0 | out1)) {
			accept = true;
			break;
		}
		else
		if(out0 & out1) {
			break;
		}
		else {
			float x = 0, y = 0, z = 0;
			int out = out0 ? out0 : out1;
			float t = 0;

			if(out & 8) {
				t = (ymax - fy0) / (fy1 - fy0);
				x = fx0 + (fx1 - fx0) * t;
				y = ymax;
			}
			else
			if(out & 4) {
				t = (ymin - fy0) / (fy1 - fy0);
				x = fx0 + (fx1 - fx0) * t;
				y = ymin;
			}
			else
			if(out & 2) {
				t = (xmax - fx0) / (fx1 - fx0);
				y = fy0 + (fy1 - fy0) * t;
				x = xmax;
			}
			else
			if(out & 1) {
				t = (xmin - fx0) / (fx1 - fx0);
				y = fy0 + (fy1 - fy0) * t;
				x = xmin;
			}
			z = fz0 + (fz1 - fz0) * t;

			if(out == out0) {
				fx0 = x; fy0 = y; fz0 = z;
				out0 = ComputeOutCode(fx0, fy0);
			}
			else {
				fx1 = x; fy1 = y; fz1 = z;
				out1 = ComputeOutCode(fx1, fy1);
			}
		}
	}

	if(!accept)
		return;

	int x0 = (int) fx0;
	int y0 = (int) fy0;
	int x1 = (int) fx1;
	int y1 = (int) fy1;

	int dx = abs(x1 - x0);
	int sx = -1;
	if(x0 < x1)
		sx = 1;

	int dy = -abs(y1 - y0);
	int sy = -1;
	if(y0 < y1)
		sy = 1;

	int err = dx + dy;
	int e2 = 0;

	int steps = max(dx, -dy);
	float dz = steps > 0 ? (fz1 - fz0) / steps : 0.0f;
	float dr = steps > 0 ? (float)(c1.r - c0.r) / steps : 0.0f;
	float dg = steps > 0 ? (float)(c1.g - c0.g) / steps : 0.0f;
	float db = steps > 0 ? (float)(c1.b - c0.b) / steps : 0.0f;
	float da = steps > 0 ? (float)(c1.a - c0.a) / steps : 0.0f;

	float z = fz0;
	float cr = c0.r;
	float cg = c0.g;
	float cb0 = c0.b;
	float ca = c0.a;

	RGBA* cb = ~colorbuffer;
	float* zb = ~zbuffer;

	while(true) {
		if(x0 >= 0 && x0 < size.cx && y0 >= 0 && y0 < size.cy) {
			int idx = y0 * size.cx + x0;
			if(z < zb[idx]) {
				RGBA lc;
				lc.r = (byte) clamp(fround(cr), 0, 255);
				lc.g = (byte) clamp(fround(cg), 0, 255);
				lc.b = (byte) clamp(fround(cb0), 0, 255);
				lc.a = (byte) clamp(fround(ca), 0, 255);
				if(lc.a == 255) {
					zb[idx] = z;
					cb[idx] = lc;
				}
				else
				if(lc.a > 0)
					BlendOver(cb[idx], lc);
			}
		}

		if(x0 == x1 && y0 == y1)
			break;

		e2 = 2 * err;

		if(e2 >= dy) {
			err = err + dy;
			x0 = x0 + sx;
		}

		if(e2 <= dx) {
			err = err + dx;
			y0 = y0 + sy;
		}

		z += dz;
		cr += dr;
		cg += dg;
		cb0 += db;
		ca += da;
	}
}

}