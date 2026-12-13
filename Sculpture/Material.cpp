#include "Internal.h"

namespace Upp {

namespace {

RGBA FloatsToRGBA(double r, double g, double b, byte a = 255)
{
	return {
		(byte) clamp(fround(r * 255.0), 0, 255),
		(byte) clamp(fround(g * 255.0), 0, 255),
		(byte) clamp(fround(b * 255.0), 0, 255),
		a
	};
}

String ExtractMapPath(const String& rest)
{
	String s = TrimBoth(rest);
	if(s.IsEmpty())
		return String();

	const char *p = ~s;
	const char *e = s.End();

	while(p < e) {
		while(p < e && (byte)*p <= ' ')
			p++;
		if(p >= e)
			break;

		if(*p == '-') {
			const char *fs = p;
			while(p < e && (byte)*p > ' ')
				p++;
			String opt(fs, p);
			int skip = 0;
			if(opt == "-bm" || opt == "-boost" || opt == "-clamp" || opt == "-imfchan" || opt == "-texres")
				skip = 1;
			else
			if(opt == "-s" || opt == "-o" || opt == "-t")
				skip = 3;
			else
			if(opt == "-mm")
				skip = 2;

			for(int a = 0; a < skip; a++) {
				while(p < e && (byte)*p <= ' ')
					p++;
				const char *ns = p;
				while(p < e && (byte)*p > ' ')
					p++;
				if(opt == "-clamp" || opt == "-imfchan")
					continue;
				char *ep = nullptr;
				strtod(String(ns, p), &ep);
				if(ep == ns) {
					p = ns;
					break;
				}
			}
		}
		else {
			String tail = TrimBoth(String(p, e));
			if(tail.GetCount() >= 2 && tail[0] == '"' && *tail.Last() == '"')
				return TrimBoth(tail.Mid(1, tail.GetCount() - 2));
			return tail;
		}
	}

	return String();
}

String FindFileCaseInsensitive(const String& dir, const String& name)
{
	if(IsNull(dir) || name.IsEmpty())
		return String();

	String exact = NormalizePath(AppendFileName(dir, name));
	if(FileExists(exact))
		return exact;

	String lname = ToLower(name);
	for(FindFile ff(AppendFileName(dir, "*")); ff; ff.Next()) {
		if(ff.IsFile() && ToLower(ff.GetName()) == lname)
			return ff.GetPath();
	}
	return String();
}

String ResolveAssetPath(const String& dir, const String& raw)
{
	String rel = TrimBoth(raw);
	if(rel.GetCount() >= 2 && rel[0] == '"' && *rel.Last() == '"')
		rel = rel.Mid(1, rel.GetCount() - 2);
	if(rel.IsEmpty())
		return String();

	rel = NativePath(rel);
	if(IsFullPath(rel)) {
		String np = NormalizePath(rel);
		if(FileExists(np))
			return np;
	}

	if(!IsNull(dir)) {
		String cand = NormalizePath(AppendFileName(dir, rel));
		if(FileExists(cand))
			return cand;

		String sub = FindFileCaseInsensitive(GetFileFolder(cand), GetFileName(cand));
		if(!sub.IsEmpty())
			return sub;

		String flat = FindFileCaseInsensitive(dir, GetFileName(rel));
		if(!flat.IsEmpty())
			return flat;
	}

	return String();
}

Image LoadMaterialTexture(const String& rawname, const String& dir, VectorMap<String, Image>& cache)
{
	if(rawname.IsEmpty())
		return Image();

	int ci = cache.Find(rawname);
	if(ci >= 0)
		return cache[ci];

	String fp = ResolveAssetPath(dir, rawname);
	Image img = !fp.IsEmpty() ? StreamRaster::LoadFileAny(fp) : Image();
	return cache.Add(rawname, img);
}

Image ApplyAlphaMask(const Image& base, const Image& mask)
{
	if(IsNull(mask))
		return base;

	if(IsNull(base)) {
		Size sz = mask.GetSize();
		if(sz.cx <= 0 || sz.cy <= 0)
			return Image();

		ImageBuffer ib(sz);
		const RGBA *s = ~mask;
		RGBA *d = ~ib;
		int n = sz.cx * sz.cy;
		for(int i = 0; i < n; i++) {
			byte a = (byte)((s[i].r * 77 + s[i].g * 150 + s[i].b * 29) >> 8);
			d[i] = { a, a, a, a };
		}
		ib.SetKind(IMAGE_ALPHA);
		return ib;
	}

	Size sz = base.GetSize();
	if(sz.cx <= 0 || sz.cy <= 0)
		return base;

	Image m = mask.GetSize() == sz ? mask : Rescale(mask, sz);
	if(IsNull(m))
		return base;

	bool pm = base.GetKind() == IMAGE_ALPHA;
	ImageBuffer ib(sz);
	const RGBA *s = ~base;
	const RGBA *k = ~m;
	RGBA *d = ~ib;
	int n = sz.cx * sz.cy;
	for(int i = 0; i < n; i++) {
		byte a = (byte)((k[i].r * 77 + k[i].g * 150 + k[i].b * 29) >> 8);
		byte na = (byte)((s[i].a * a + 127) / 255);
		if(pm && s[i].a > 0) {
			byte r = (byte) min(255, (s[i].r * 255 + s[i].a / 2) / s[i].a);
			byte g = (byte) min(255, (s[i].g * 255 + s[i].a / 2) / s[i].a);
			byte b = (byte) min(255, (s[i].b * 255 + s[i].a / 2) / s[i].a);
			d[i] = {
				(byte)((r * na + 127) / 255),
				(byte)((g * na + 127) / 255),
				(byte)((b * na + 127) / 255),
				na
			};
		}
		else {
			d[i] = {
				(byte)((s[i].r * na + 127) / 255),
				(byte)((s[i].g * na + 127) / 255),
				(byte)((s[i].b * na + 127) / 255),
				na
			};
		}
	}
	ib.SetKind(IMAGE_ALPHA);
	return ib;
}

void FinalizeMaterialTextures(ObjMaterial& m, const String& diffname, const String& specname,
                              const String& bumpname, const String& alphaname, const String& dir,
                              VectorMap<String, Image>& texcache)
{
	m.texture     = LoadMaterialTexture(diffname, dir, texcache);
	m.specularmap = LoadMaterialTexture(specname, dir, texcache);
	m.bumpmap     = LoadMaterialTexture(bumpname, dir, texcache);
	m.alphamask   = LoadMaterialTexture(alphaname, dir, texcache);

	if(!IsNull(m.alphamask))
		m.texture = ApplyAlphaMask(m.texture, m.alphamask);

	if(IsNull(m.texture) && !diffname.IsEmpty() && m.diffuse.r == 0 && m.diffuse.g == 0 && m.diffuse.b == 0)
		m.diffuse = Color(200, 200, 200);
}

void ReadMtlRgb(CParser& p, int ln, double& r, double& g, double& b)
{
	if(p.GetLine() != ln || !p.IsDouble2())
		return;
	r = p.ReadDouble();
	g = (p.GetLine() == ln && p.IsDouble2()) ? p.ReadDouble() : r;
	b = (p.GetLine() == ln && p.IsDouble2()) ? p.ReadDouble() : r;
}

}

bool LoadMtl(const String& data, const String& basedir, VectorMap<String, ObjMaterial>& materials)
{
	if(data.IsEmpty())
		return false;

	VectorMap<String, Image> texcache;
	ObjMaterial *cur = nullptr;
	String diffname, specname, bumpname, alphaname;
	int anonidx = 0;
	bool any = false;

	auto flushmat = [&]() {
		if(!cur)
			return;
		FinalizeMaterialTextures(*cur, diffname, specname, bumpname, alphaname, basedir, texcache);
		cur = nullptr;
		diffname.Clear();
		specname.Clear();
		bumpname.Clear();
		alphaname.Clear();
	};

	CParser p(data);
	p.NoSkipComments();
	p.Spaces();

	try {
		while(!p.IsEof()) {
			if(p.PeekChar() == '#' || !p.IsId()) {
				p.SkipLine();
				p.Spaces();
				continue;
			}

			int ln = p.GetLine();
			String kw = p.ReadId();

			if(kw == "newmtl") {
				flushmat();
				String nm = p.GetLine() == ln ? ReadLineRest(p) : String();
				if(nm.IsEmpty())
					nm = Format("Material_%d", anonidx++);
				cur = &materials.GetAdd(nm);
				*cur = ObjMaterial();
				cur->name = nm;
				any = true;
			}
			else
			if(cur) {
				if(kw == "Ka") {
					double r = 0.2, g = 0.2, b = 0.2;
					ReadMtlRgb(p, ln, r, g, b);
					if(r > 0.001 || g > 0.001 || b > 0.001)
						cur->ambient = FloatsToRGBA(r, g, b);
				}
				else
				if(kw == "Kd") {
					double r = 1.0, g = 1.0, b = 1.0;
					ReadMtlRgb(p, ln, r, g, b);
					cur->diffuse = FloatsToRGBA(r, g, b);
				}
				else
				if(kw == "Ks") {
					double r = 0.0, g = 0.0, b = 0.0;
					ReadMtlRgb(p, ln, r, g, b);
					cur->specular = FloatsToRGBA(r, g, b);
				}
				else
				if(kw == "Ns" && p.GetLine() == ln && p.IsDouble2()) {
					double v = p.ReadDouble();
					if(v > 0.0)
						cur->shininess = (float) min(v, 512.0);
				}
				else
				if(kw == "d" && p.GetLine() == ln && p.IsDouble2())
					cur->alpha = (float) clamp(p.ReadDouble(), 0.0, 1.0);
				else
				if(kw == "Tr" && p.GetLine() == ln && p.IsDouble2())
					cur->alpha = (float) clamp(1.0 - p.ReadDouble(), 0.0, 1.0);
				else
				if(kw == "illum" && p.GetLine() == ln && p.IsInt()) {
					int iv = p.ReadInt();
					if(iv > 0)
						cur->illum = iv;
				}
				else
				if(kw == "map_Kd" && p.GetLine() == ln)
					diffname = ExtractMapPath(ReadLineRest(p));
				else
				if(kw == "map_Ks" && p.GetLine() == ln)
					specname = ExtractMapPath(ReadLineRest(p));
				else
				if((kw == "map_bump" || kw == "bump") && p.GetLine() == ln)
					bumpname = ExtractMapPath(ReadLineRest(p));
				else
				if(kw == "map_d" && p.GetLine() == ln)
					alphaname = ExtractMapPath(ReadLineRest(p));
			}

			if(p.GetLine() == ln) {
				p.SkipLine();
				p.Spaces();
			}
		}
	}
	catch(const CParser::Error& e) {
		LLOG("MTL parsing error: " << e);
	}

	flushmat();
	return any;
}

bool LoadMtlFromFile(const String& path, VectorMap<String, ObjMaterial>& materials)
{
	String fp = GetFullPath(path);
	return LoadMtl(LoadFileBOM(fp), GetFileFolder(fp), materials);
}

VectorMap<String, ObjMaterial> LoadObjMaterials(const String& objdata, const String& basedir)
{
	VectorMap<String, ObjMaterial> out;
	if(objdata.IsEmpty() || IsNull(basedir))
		return out;

	Index<String> loaded;
	auto parsemtl = [&](const String& mtlpath) {
		if(mtlpath.IsEmpty() || loaded.Find(mtlpath) >= 0 || !FileExists(mtlpath))
			return;
		loaded.Add(mtlpath);
		LoadMtl(LoadFileBOM(mtlpath), GetFileFolder(mtlpath), out);
	};

	CParser p(objdata);
	p.NoSkipComments();
	p.Spaces();

	while(!p.IsEof()) {
		int ln = p.GetLine();
		if(p.Id("mtllib")) {
			String rest = p.GetLine() == ln ? ReadLineRest(p) : String();
			if(!rest.IsEmpty()) {
				String single = ResolveAssetPath(basedir, rest);
				if(!single.IsEmpty())
					parsemtl(single);
				else {
					Vector<String> libs = Split(rest, CharFilterWhitespace);
					for(const String& lib : libs)
						parsemtl(ResolveAssetPath(basedir, lib));
				}
			}
		}
		else {
			p.SkipLine();
			p.Spaces();
		}
	}

	if(loaded.IsEmpty()) {
		for(FindFile ff(AppendFileName(basedir, "*")); ff; ff.Next())
			if(ff.IsFile() && ToLower(GetFileExt(ff.GetName())) == ".mtl")
				parsemtl(ff.GetPath());
	}

	return out;
}

}