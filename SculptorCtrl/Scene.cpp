#include "SculptorCtrl.h"

#define LLOG(x) // RLOG("GLScene: " << x)

namespace Upp {

GLScene::GLScene(GLPipeline& pipeline)
: glpipeline(pipeline)
{
}

Size GLScene::GetSize() const
{
	return glpipeline.viewsize;
}

GLScene& GLScene::Cull(bool b)
{
	glpipeline.culling = b;
	return *this;
}

bool GLScene::IsCulling() const
{
	return glpipeline.culling;
}

GLScene& GLScene::Wireframe(bool b)
{
	glpipeline.wireframe = b;
	return *this;
}

bool GLScene::IsWireFrame() const
{
	return glpipeline.wireframe;
}

GLScene& GLScene::QuadWireframe(bool b)
{
	glpipeline.quadwire = b;
	return *this;
}

bool GLScene::IsQuadWireframe() const
{
	return glpipeline.quadwire;
}

GLScene& GLScene::Shading(bool b)
{
	glpipeline.shading = b;
	return *this;
}

bool GLScene::IsShading() const
{
	return glpipeline.shading;
}

GLScene& GLScene::AlphaBlend(bool b)
{
	glpipeline.alphablend = b;
	return *this;
}

bool GLScene::IsAlphaBlending() const
{
	return glpipeline.alphablend;
}

GLScene& GLScene::Bilinear(bool b)
{
	glpipeline.bilinear = b;
	return *this;
}

bool GLScene::IsBilinear() const
{
	return glpipeline.bilinear;
}

GLScene& GLScene::MipMap(bool b)
{
	glpipeline.mipmap = b;
	return *this;
}

bool GLScene::IsMipMapping() const
{
	return glpipeline.mipmap;
}

GLScene& GLScene::DepthBias(int bias)
{
	glpipeline.depthbias = max(0, bias);
	return *this;
}

int GLScene::GetDepthBias() const
{
	return glpipeline.depthbias;
}

void GLScene::Frustum(const Rectf& v, float fnear, float ffar)
{
	glpipeline.projection = MatrixGL::Frustum(v, fnear, ffar);
}

void GLScene::Perspective(float fov, float aspect, float znear, float zfar)
{
	glpipeline.projection = MatrixGL::Perspective(fov, aspect, znear, zfar);
}

void GLScene::Orthographic(const Rectf& view, float znear, float zfar)
{
	glpipeline.projection = MatrixGL::Orthographic(view, znear, zfar);
}

void GLScene::Isometric(const Rectf& view, float fnear, float ffar)
{
	glpipeline.projection = MatrixGL::Isometric(view, fnear, ffar);
}

void GLScene::Isometric(float zoom, float aspectratio, float fnear, float ffar)
{
	glpipeline.projection = MatrixGL::Isometric(zoom, aspectratio, fnear, ffar);
}

void GLScene::LookAt(const Point3D& eye, const Point3D& center, const Point3D& up)
{
	MatrixGL lookat = MatrixGL::LookAt(eye, center, up);
	glpipeline.modelview *= lookat;
	glpipeline.view      *= lookat;
}

void GLScene::PushMatrix()
{
	glpipeline.modelviewstack.Add(glpipeline.modelview);
}

void GLScene::PopMatrix()
{
	if(glpipeline.modelviewstack.GetCount()) {
		glpipeline.modelview = glpipeline.modelviewstack.Top();
		glpipeline.modelviewstack.Drop();
	}
}

GLScene& GLScene::Identity()
{
	glpipeline.modelview = MatrixGL::Identity();
	glpipeline.view      = MatrixGL::Identity();
	return *this;
}

GLScene& GLScene::Translate(float x, float y, float z)
{
	glpipeline.modelview *= MatrixGL::Translation(x, y, z);
	return *this;
}

GLScene& GLScene::Translate(const Point3D& p)
{
	return Translate(p.x, p.y, p.z);
}

GLScene& GLScene::Rotate(float rx, float ry, float rz)
{
	glpipeline.modelview *= MatrixGL::Rotation(rx, ry, rz);
	return *this;
}

GLScene& GLScene::Rotate(const Point3D& p)
{
	return Rotate(p.x, p.y, p.z);
}

GLScene& GLScene::Rotate(const Quaternion& q)
{
	glpipeline.modelview *= q.GetMatrixGL();
	return *this;
}

GLScene& GLScene::Scale(float sx, float sy, float sz)
{
	glpipeline.modelview *= MatrixGL::Scale(sx, sy, sz);
	return *this;
}

GLScene& GLScene::Scale(const Point3D& p)
{
	return Scale(p.x, p.y, p.z);
}

GLScene& GLScene::Scale(float scale)
{
	glpipeline.modelview *= MatrixGL::Scale(scale);
	return *this;
}

void GLScene::SetLight(const Point3D& dir, const RGBA& color)
{
	glpipeline.lights.Clear();
	AddLight(dir, color);
}

GLScene& GLScene::AddLight(const Point3D& dir, const RGBA& color)
{
	GLPipeline::LightSource& l = glpipeline.lights.Add();
	l.dir = dir.Normalized();
	l.color = color;
	return *this;
}

void GLScene::ClearLights()
{
	glpipeline.lights.Clear();
}

GLScene& GLScene::AddOverlay(const Point& pos_, const Image& img, GLScene::Overlay align, float z)
{
	Point pos = pos_;
	Size isz = img.GetSize();

	switch(align) {
	case Overlay::TopCenter:
		pos.x -= isz.cx / 2;
		break;
	case Overlay::TopRight:
		pos.x -= isz.cx;
		break;
	case Overlay::Center:
		pos.x -= isz.cx / 2;
		pos.y -= isz.cy / 2;
		break;
	case Overlay::BottomLeft:
		pos.y -= isz.cy;
		break;
	case Overlay::BottomCenter:
		pos.x -= isz.cx / 2;
		pos.y -= isz.cy;
		break;
	case Overlay::BottomRight:
		pos.x -= isz.cx;
		pos.y -= isz.cy;
		break;
	case Overlay::TopLeft:
	default:
		break;
	}

	GLPipeline::OverlayItem& o = glpipeline.overlays.Add();
	o.pos = pos;
	o.img = img;
	o.z = z;
	return *this;
}

GLScene& GLScene::AddOverlay(int x, int y, const Image& img, GLScene::Overlay align, float z)
{
	return AddOverlay(Point(x, y), img, align, z);
}

GLScene& GLScene::AddOverlay(const Point3D& pos, Size viewsize, const Image& img, GLScene::Overlay align, bool ztest)
{
	Point4D vpos = Point4D(pos.x, pos.y, pos.z, 1.0f) * glpipeline.modelview;
	Point4D clip = vpos * glpipeline.projection;
	if(clip.w <= 0.0f)
		return *this;

	float invw = 1.0f / clip.w;
	float ndcx = clip.x * invw;
	float ndcy = clip.y * invw;
	float ndcz = clip.z * invw;

	if(ndcz < -1.0f || ndcz > 1.0f)
		return *this;

	if(ndcx < -1.2f || ndcx > 1.2f || ndcy < -1.2f || ndcy > 1.2f)
		return *this;

	int sx = (int)((ndcx + 1.0f) * 0.5f * viewsize.cx);
	int sy = (int)((1.0f - (ndcy + 1.0f) * 0.5f) * viewsize.cy);

	if(!ztest)
		return AddOverlay(Point(sx, sy), img, align, -1.0f);

	// Apply a depth bias to prevent the quad from slicing into the mesh
	float biasz = ndcz;
	if(glpipeline.projection.w.w == 0.0f) {
		Point4D bclip = Point4D(vpos.x, vpos.y, vpos.z * 0.999f, vpos.w) * glpipeline.projection;
		if(bclip.w > 0.0f)
			biasz = bclip.z / bclip.w;
	}
	else
		biasz = ndcz - 1e-4f;

	return AddOverlay(Point(sx, sy), img, align, max(-1.0f, biasz));
}

GLScene& GLScene::AddOverlay(float x, float y, float z, Size viewsize, const Image& img, GLScene::Overlay align, bool ztest)
{
	return AddOverlay(Point3D(x, y, z), viewsize, img, align, ztest);
}

GLScene& GLScene::AddOverlay(const Point3D& pos, const Image& img, GLScene::Overlay align, bool ztest)
{
	return AddOverlay(pos, glpipeline.viewsize, img, align, ztest);
}

void GLScene::ClearOverlays()
{
	glpipeline.overlays.Clear();
}

Ray3D GLScene::ScreenToRay(Point p, Size viewsize, const MatrixGL& projection, const MatrixGL& modelview)
{
	return Ray3D::UnProject(Pointf(p), Rectf(Sizef(viewsize)), projection, modelview);
}

Ray3D GLScene::ScreenToRay(Point p, Size viewsize) const
{
	return ScreenToRay(p, viewsize, glpipeline.projection, glpipeline.modelview);
}

Ray3D::Hit GLScene::Pick(Point p, Size viewsize, const ModelGL& model, bool backface) const
{
	return model.Intersect(ScreenToRay(p, viewsize), backface);
}

Ray3D::Hit GLScene::Pick(Point p, Size viewsize, const ModelGL& model, const MatrixGL& transform, bool backface) const
{
	return model.Intersect(ScreenToRay(p, viewsize), transform, backface);
}

bool GLScene::HitTest(Point p, Size viewsize, const ModelGL& model, bool backface) const
{
	return model.HitTest(ScreenToRay(p, viewsize), backface);
}

bool GLScene::HitTest(Point p, Size viewsize, const ModelGL& model, const MatrixGL& transform, bool backface) const
{
	return model.HitTest(ScreenToRay(p, viewsize), transform, backface);
}

void GLScene::Uniform(const String& name, float v)
{
	glpipeline.floats.GetAdd(name) = v;
}

void GLScene::Uniform(const String& name, const Point3D& v)
{
	glpipeline.vec3s.GetAdd(name) = v;
}

void GLScene::Uniform(const String& name, const RGBA& v)
{
	glpipeline.rgbas.GetAdd(name) = v;
}

void GLScene::UseShader(const String& name)
{
	if(name.IsEmpty()) {
		glpipeline.curprogram = 0;
	}
	else {
		int i = glpipeline.userprograms.Find(name);
		if(i >= 0)
			glpipeline.curprogram = glpipeline.userprograms[i];
		else
			glpipeline.curprogram = 0;
	}
}

void GLScene::ClearBuffer(const RGBA& c)
{
	glClearDepth(1);
	glClearColor(c.r / 255.0f, c.g / 255.0f, c.b / 255.0f, c.a / 255.0f);
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT | GL_STENCIL_BUFFER_BIT);
}

void GLScene::Clear()
{
	glpipeline.Clear();
}

void GLScene::Reset()
{
	glpipeline.Reset();
}

Image GLScene::GetImage(Size sz)
{
	while(glGetError() != GL_NO_ERROR)
		;

	ImageBuffer ib(sz);
	glReadPixels(0, 0, sz.cx, sz.cy, GL_BGRA, GL_UNSIGNED_BYTE, (GLvoid*) ~ib);

	if(glGetError() != GL_NO_ERROR)
		return Image();

	Buffer<RGBA> tmp(sz.cx);
	for(int y = 0; y < sz.cy / 2; y++) {
		memcpy(tmp, ib[y], sz.cx * sizeof(RGBA));
		memcpy(ib[y], ib[sz.cy - 1 - y], sz.cx * sizeof(RGBA));
		memcpy(ib[sz.cy - 1 - y], tmp, sz.cx * sizeof(RGBA));
	}

	for(RGBA& t : ib)
		t.a = 255;

	return Image(ib);
}

void GLScene::Render(ModelGL& model)
{
	if(!model.compiled)
		model.Compile();

	if(!model.vertexbuffer)
		return;

	glEnable(GL_DEPTH_TEST);
	glDepthFunc(GL_LESS);

	GLuint prog = glpipeline.curprogram ? glpipeline.curprogram : glpipeline.defprogram;
	glUseProgram(prog);

	const GLPipeline::ProgUniforms& pu = GLPipeline::GetProgUniforms(prog);

	if(pu.umodelview >= 0)
		glUniformMatrix4fv(pu.umodelview, 1, GL_FALSE, &glpipeline.modelview.x.x);
	if(pu.uprojection >= 0)
		glUniformMatrix4fv(pu.uprojection, 1, GL_FALSE, &glpipeline.projection.x.x);

	if(pu.unormalmatrix >= 0) {
		MatrixGL nmat = glpipeline.modelview.Inverse();
		glUniformMatrix4fv(pu.unormalmatrix, 1, GL_TRUE, &nmat.x.x);
	}

	int lightcount = min(glpipeline.lights.GetCount(), 32);
	if(pu.ulightcount >= 0)
		glUniform1i(pu.ulightcount, lightcount);

	for(int i = 0; i < lightcount; i++) {
		if(pu.ulightdir[i] >= 0) {
			Point3D vdir = glpipeline.ToViewDirection(glpipeline.lights[i].dir);
			glUniform3f(pu.ulightdir[i], vdir.x, vdir.y, vdir.z);
		}
		if(pu.ulightcol[i] >= 0)
			glUniform4f(pu.ulightcol[i], glpipeline.lights[i].color.r / 255.f, glpipeline.lights[i].color.g / 255.f, glpipeline.lights[i].color.b / 255.f, 1.0f);
	}

	for(const auto& [key, val] : ~glpipeline.floats) {
		GLint loc = GLPipeline::GetCustomUniform(prog, key);
		if(loc >= 0)
			glUniform1f(loc, val);
	}

	for(const auto& [key, pt] : ~glpipeline.vec3s) {
		GLint loc = GLPipeline::GetCustomUniform(prog, key);
		if(loc >= 0)
			glUniform3f(loc, pt.x, pt.y, pt.z);
	}

	for(const auto& [key, c] : ~glpipeline.rgbas) {
		GLint loc = GLPipeline::GetCustomUniform(prog, key);
		if(loc >= 0)
			glUniform4f(loc, c.r / 255.f, c.g / 255.f, c.b / 255.f, c.a / 255.f);
	}

	if(pu.utex >= 0)
		glUniform1i(pu.utex, 0);

	GLuint vao = model.GetVAO();
	glBindVertexArray(vao);

	GLint utx = pu.uusetex;
	GLint dwr = pu.udrawwire;

	GLint uhasmat  = GLPipeline::GetCustomUniform(prog, "uHasMaterial");
	GLint umatamb  = GLPipeline::GetCustomUniform(prog, "uMatAmbient");
	GLint umatdiff = GLPipeline::GetCustomUniform(prog, "uMatDiffuse");
	GLint umatspec = GLPipeline::GetCustomUniform(prog, "uMatSpecular");
	GLint umatshin = GLPipeline::GetCustomUniform(prog, "uMatShininess");
	GLint umatalph = GLPipeline::GetCustomUniform(prog, "uMatAlpha");
	GLint umatillm = GLPipeline::GetCustomUniform(prog, "uMatIllum");

	// Reusable draw loop for handling multi-pass execution
	auto draw = [&](bool alphapass, bool allbatches) {
		for(const ModelGL::Batch& b : model.batches) {
			if(!allbatches && b.alpha != alphapass)
				continue;

			if(b.materialid >= 0 && b.materialid < model.materials.GetCount()) {
				const ModelGL::Material& m = model.materials[b.materialid];
				if(uhasmat >= 0)
					glUniform1i(uhasmat, 1);

				if(umatamb >= 0)
					glUniform3f(umatamb, m.ambient.r / 255.f, m.ambient.g / 255.f, m.ambient.b / 255.f);

				if(umatdiff >= 0)
					glUniform4f(umatdiff, m.diffuse.r / 255.f, m.diffuse.g / 255.f, m.diffuse.b / 255.f, m.alpha);

				if(umatspec >= 0)
					glUniform3f(umatspec, m.specular.r / 255.f, m.specular.g / 255.f, m.specular.b / 255.f);

				if(umatshin >= 0)
					glUniform1f(umatshin, m.shininess);

				if(umatalph >= 0)
					glUniform1f(umatalph, m.alpha);

				if(umatillm >= 0)
					glUniform1i(umatillm, m.illum);
			}
			else {
				if(uhasmat >= 0)
					glUniform1i(uhasmat, 0);

				if(umatamb >= 0)
					glUniform3f(umatamb, 0.2f, 0.2f, 0.2f);

				if(umatdiff >= 0)
					glUniform4f(umatdiff, 1.0f, 1.0f, 1.0f, 1.0f);

				if(umatspec >= 0)
					glUniform3f(umatspec, 0.0f, 0.0f, 0.0f);

				if(umatshin >= 0)
					glUniform1f(umatshin, 0.0f);

				if(umatalph >= 0)
					glUniform1f(umatalph, 1.0f);

				if(umatillm >= 0)
					glUniform1i(umatillm, 2);
			}

			bool usetex = false;
			if(b.textureid != 0) {
				if(int i = GLPipeline::texturecache.Find(b.textureid); i >= 0) {
					glActiveTexture(GL_TEXTURE0);
					GLuint tid = (GLuint) GLPipeline::texturecache[i];
					glBindTexture(GL_TEXTURE_2D, tid);
					glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, glpipeline.mipmap ? GL_LINEAR_MIPMAP_LINEAR : (glpipeline.bilinear ? GL_LINEAR : GL_NEAREST));
					glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, glpipeline.bilinear ? GL_LINEAR : GL_NEAREST);
					glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
					glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
					usetex = true;
				}
			}
			if(utx >= 0)
				glUniform1i(utx, usetex ? 1 : 0);
			glDrawElements(GL_TRIANGLES, b.count, GL_UNSIGNED_INT, (void*)(intptr_t)(b.offset * sizeof(int)));
		}
	};
	
	auto drawedges = [&]() -> bool {
		if(!model.HasEdges())
			return false;
		GLuint evao = model.GetEdgeVAO();
		if(!evao)
			return false;
		if(utx >= 0)
			glUniform1i(utx, 0);
		glBindVertexArray(evao);
		glDrawElements(GL_LINES, model.edgecount, GL_UNSIGNED_INT, nullptr);
		glBindVertexArray(vao);
		return true;
	};

	bool shd = glpipeline.shading;
	bool wir = glpipeline.wireframe;
	int  bias = glpipeline.depthbias;

	if(!shd && !wir)
		shd = true;

	auto drawsolid = [&](bool alphapass, bool allbatches) {
		glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
		bool off = bias > 0 || wir;
		if(off) {
			glEnable(GL_POLYGON_OFFSET_FILL);
			if(bias > 0)
				glPolygonOffset(-2.0f * bias, -4.0f * bias);
			else
				glPolygonOffset(1.5f, 2.0f);
		}
		if(bias > 0)
			glDepthFunc(GL_LEQUAL);
		if(dwr >= 0)
			glUniform1i(dwr, 0);
		draw(alphapass, allbatches);
		if(bias > 0)
			glDepthFunc(GL_LESS);
		if(off)
			glDisable(GL_POLYGON_OFFSET_FILL);
	};

	auto drawwire = [&]() {
		if(glpipeline.culling) {
			glEnable(GL_CULL_FACE);
			glCullFace(GL_BACK);
		}
		else
			glDisable(GL_CULL_FACE);

		bool blend = glpipeline.alphablend;
		bool dmask = !shd && !blend;
		if(blend) {
			glEnable(GL_BLEND);
			glBlendFuncSeparate(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA, GL_ONE, GL_ONE_MINUS_SRC_ALPHA);
		}
		else
			glDisable(GL_BLEND);

		glDepthMask(dmask ? GL_TRUE : GL_FALSE);
		glDepthFunc(GL_LEQUAL);

		if(bias > 0) {
			glEnable(GL_POLYGON_OFFSET_LINE);
			glPolygonOffset(-2.0f * (bias + 1), -4.0f * (bias + 1));
		}

		if(dwr >= 0)
			glUniform1i(dwr, 1);

		if(glpipeline.quadwire && model.HasEdges()) {
			glDepthRange(0.0, max(0.0, 1.0 - 1.5e-5 * (bias + 1)));
			if(!drawedges()) {
				glDepthRange(0.0, 1.0);
				glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
				draw(false, true);
			}
			glDepthRange(0.0, 1.0);
		}
		else {
			glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
			draw(false, true);
		}

		if(bias > 0)
			glDisable(GL_POLYGON_OFFSET_LINE);
		
		glDepthFunc(GL_LESS);
		glDepthMask(GL_TRUE);
		if(blend)
			glDisable(GL_BLEND);
	};

	GLint oldfront = GL_CCW;
	glGetIntegerv(GL_FRONT_FACE, &oldfront);
	glFrontFace(glpipeline.modelview.Determinant() < 0.0f ? GL_CW : GL_CCW);

	if(shd) {
		if(glpipeline.alphablend) {
			// Two-Pass OIT
			glEnable(GL_BLEND);
			glBlendFuncSeparate(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA, GL_ONE, GL_ONE_MINUS_SRC_ALPHA);
			glDepthMask(GL_FALSE);
			glEnable(GL_CULL_FACE);
			glCullFace(GL_FRONT);
			drawsolid(false, true); // Pass 1: Inner geometry
			glCullFace(GL_BACK);
			drawsolid(false, true); // Pass 2: Outer geometry
			glDepthMask(GL_TRUE);
			glDisable(GL_BLEND);
			if(!glpipeline.culling)
				glDisable(GL_CULL_FACE);
		}
		else {
			glDisable(GL_BLEND);
			glDepthMask(GL_TRUE);
			if(glpipeline.culling) {
				glEnable(GL_CULL_FACE);
				glCullFace(GL_BACK);
			}
			else
				glDisable(GL_CULL_FACE);
			drawsolid(false, false);

			if(model.HasTransparency()) {
				glEnable(GL_BLEND);
				glBlendFuncSeparate(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA, GL_ONE, GL_ONE_MINUS_SRC_ALPHA);
				glDepthMask(GL_FALSE);
				glEnable(GL_CULL_FACE);
				glCullFace(GL_FRONT);
				drawsolid(true, false);
				glCullFace(GL_BACK);
				drawsolid(true, false);
				if(!glpipeline.culling)
					glDisable(GL_CULL_FACE);
				glDepthMask(GL_TRUE);
				glDisable(GL_BLEND);
			}
		}
	}

	if(wir)
		drawwire();

	glFrontFace((GLenum) oldfront);

	// Restore safe default polygon mode state
	glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);

	glBindVertexArray(0);
	glUseProgram(0);
}

}