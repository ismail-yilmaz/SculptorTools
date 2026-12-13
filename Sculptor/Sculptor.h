#ifndef _Upp_Sculptor_h_
#define _Upp_Sculptor_h_

#include <Draw/Draw.h>
#include <Xform3D/Xform3D.h>

namespace Upp {

enum TexAlphaKind {
    TEX_OPAQUE,
    TEX_CUTOUT,
    TEX_TRANSLUCENT,
};

struct Model3D : Moveable<Model3D> {
public:
    struct Material : Moveable<Material> {
        String name;
        RGBA   ambient;
        RGBA   diffuse;
        RGBA   specular;
        float  shininess;
        float  alpha;
        int    illum;
        Image  texture;
        Image  specularmap;
        Image  bumpmap;
        Image  alphamask;
        int64  textureid;
        int64  specularid;
        int64  bumpid;

        Material();
        RGBA GetColor() const;
    };

    struct Vertex : Moveable<Vertex> {
        Point3D              position;
        Point3D              normal;
        Pointf               texcoord;
        RGBA                 color;
        int64                textureid;
        int                  materialid;
        Vertex();
    };
    
    struct Triangle : Moveable<Triangle> {
        int a;
        int b;
        int c;
        Triangle();
        Triangle(int pa, int pb, int pc);
    };

    struct Edge : Moveable<Edge> {
        int a;
        int b;
        Edge();
        Edge(int pa, int pb);
    };

    struct Bvh3 : Moveable<Bvh3> {
        struct Node : Moveable<Node> {
            Box3D bounds;
            int   left;
            int   right;
            int   first;
            int   count;
        };

        Vector<Node> nodes;
        Vector<int>  indices;
        int          vertexcount = 0;
        int          trianglecount = 0;
        bool         dirty = true;

        void Clear();
        void Invalidate()    { dirty = true; }
        bool IsEmpty() const { return nodes.IsEmpty(); }
        void Build(const Model3D& model);
    };

    Vector<Vertex>                          vertices;
    Vector<Triangle>                        triangles;
    Vector<Edge>                            edges;
    Index<uint64>                           edgemap;
    Vector<Material>                        materials;
    VectorMap<int64, Image>                 textures;
    mutable VectorMap<int64, Vector<Image>> mipmaps;
    RGBA                                    defaultcolor;
    bool                                    hasalpha;
    mutable Bvh3                            bvh;
    mutable Box3D                           bounds;
    mutable bool                            boundsdirty;

    void                                    Clear();
    void                                    ClearEdges();

    bool                                    IsEmpty() const                  { return vertices.IsEmpty(); }
    bool                                    HasEdges() const                 { return !edges.IsEmpty(); }
    bool                                    HasTransparency() const          { return hasalpha; }
    bool                                    HasAlpha() const                 { return hasalpha; }

    int                                     GetVertexCount() const           { return vertices.GetCount(); }
    int                                     GetTriangleCount() const         { return triangles.GetCount(); }
    int                                     GetEdgeCount() const             { return edges.GetCount(); }
    int                                     GetMaterialCount() const         { return materials.GetCount(); }
    
    Model3D&                                SetDefaultColor(const RGBA& c)   { defaultcolor = c; return *this; }
    void                                    Normalize(float radius = 1.0f);
    Model3D&                                AddVertex(const Vertex& v);
    Model3D&                                AddTriangle(int a, int b, int c);
    Model3D&                                AddEdge(int a, int b);
    Model3D&                                AddQuad(int a, int b, int c, int d);
    Model3D&                                AddQuad(const Vertex& a, const Vertex& b, const Vertex& c, const Vertex& d);
    Model3D&                                AddQuad(const Point3D& a, const Point3D& b, const Point3D& c, const Point3D& d,
                                                    int64 tid = 0, int mid = -1);
    int64                                   AddTexture(const Image& img);
    const Vector<Image>*                    GetMipMaps(int64 id) const;
    int                                     AddMaterial(const Material& m);
    Model3D&                                AddPlane(const Rectf& r, int64 tid = 0);
    Model3D&                                AddBox(const Box3D& box, int64 tid = 0);
    Model3D&                                AddSphere(float radius, int slices = 32, int stacks = 16, int64 tid = 0);
    Box3D                                   ComputeBounds() const;
    Point3D                                 GetCenter() const;

    void                                    InvalidateBvh()                  { bvh.Invalidate(); boundsdirty = true; }
    void                                    SyncBvh() const;

    Ray3D::Hit                              Intersect(const Ray3D& ray, bool backface = false) const;
    Ray3D::Hit                              Intersect(const Ray3D& ray, const Matrix4D& transform, bool backface = false) const;
    bool                                    HitTest(const Ray3D& ray, bool backface = false) const;
    bool                                    HitTest(const Ray3D& ray, const Matrix4D& transform, bool backface = false) const;
    
    Model3D();
};

class Sculptor {
public:
    enum class Overlay {
        TopLeft,
        TopCenter,
        TopRight,
        CenterLeft,
        Center,
        CenterRight,
        BottomLeft, BottomCenter, BottomRight
    };

    struct OverlayItem : Moveable<OverlayItem> {
        Point   pos;
        Image   img;
        Overlay align;
        float   z;
    };

    struct Primitive : Moveable<Primitive> {
        Pointf               screenpos[3];
        float                inversew[3];
        float                ndcz[3];
        Point3D              viewpos[3];
        Pointf               texcoords[3];
        RGBA                 colors[3];
        Point3D              normals[3];
        const Image*         texture;
        const Vector<Image>* mipmaps;
        const Image*         specularmap;
        const Image*         bumpmap;
        const Image*         alphamask;
        int                  materialid;
        bool                 wireframe:1;
        bool                 translucent:1;
        bool                 cutout:1;
        bool                 shading:1;
        bool                 orthographic:1;
    };

    struct LinePrimitive : Moveable<LinePrimitive> {
        Pointf  screenpos[2];
        float   viewz[2];
        float   ndcz[2];
        RGBA    colors[2];
    };

    struct Fragment : Moveable<Fragment> {
        Point3D                  viewpos;
        Point3D                  normal;
        Pointf                   texcoord;
        RGBA                     color;
        const Image*             texture;
        const Vector<Image>*     mipmaps;
        const Model3D::Material* material;
        int                      materialid;
    };

public:
    Sculptor();
    Sculptor(Size sz, const RGBA& paper);
    virtual ~Sculptor()                                                                {}

    Sculptor&                Co(bool b = true)                                         { parallel = b; return *this; }
    bool                     IsCo() const                                              { return parallel; }
    
    Sculptor&                Cull(bool b = true)                                       { culling = b; return *this;  }
    bool                     IsCulling() const                                         { return culling; }
    
    Sculptor&                Wireframe(bool b = true)                                  { wireframe = b; return *this; }
    bool                     IsWireFrame() const                                       { return wireframe; }

    Sculptor&                WireframeOverlay(bool b = true)                           { wireframeoverlay = b; return *this; }
    bool                     IsWireframeOverlay() const                                { return wireframeoverlay; }

    Sculptor&                EdgeColor(const RGBA& c = RGBAZero())                     { edgecolor = c; return *this; }
    RGBA                     GetEdgeColor() const                                      { return edgecolor; }
    
    Sculptor&                Shading(bool b = true)                                    { shading = b; return *this; }
    bool                     IsShading() const                                         { return shading; }
    
    Sculptor&                AlphaBlend(bool b = true)                                 { alphablend = b; return *this; }
    bool                     IsAlphaBlending() const                                   { return alphablend; }

    Sculptor&                Opacity(float alpha)                                      { opacity = clamp(alpha, 0.0f, 1.0f); return *this; }
    
    Sculptor&                Bilinear(bool b = true)                                   { bilinear = b; return *this; }
    bool                     IsBilinear() const                                        { return bilinear; }
    
    Sculptor&                MipMap(bool b = true)                                     { mipmap = b; return *this; }
    bool                     IsMipMapping() const                                      { return mipmap; }

    Sculptor&                FlipV(bool b = true)                                      { flipv = b; return *this; }
    bool                     IsFlipV() const                                           { return flipv; }
    
    Sculptor&                AmbientLight(const RGBA& c)                               { ambientlight = c; return *this; }
    
    Sculptor&                Scissor(const Rect& r)                                    { scissor = r; return *this; }
 
    void                     SetCanvas(Size sz, const RGBA& paper);
    void                     ClearCanvas(const RGBA& paper);
    void                     ClearColorBuffer(const RGBA& paper);
    void                     ClearDepthBuffer();
    
    void                     Perspective(float fov, float aspectratio, float znear, float zfar);
    void                     Orthographic(const Rectf& view, float znear, float zfar);
    void                     Frustum(const Rectf& view, float fnear, float ffar);
    void                     Isometric(const Rectf& view, float fnear, float ffar);
    void                     Isometric(float zoom, float aspectratio, float fnear, float ffar);

    void                     LookAt(const Point3D& eye, const Point3D& center, const Point3D& up);
    
    void                     PushMatrix();
    void                     PopMatrix();
    Sculptor&                Identity();
    Sculptor&                Translate(float x, float y, float z);
    Sculptor&                Translate(const Point3D& p)                               { return Translate(p.x, p.y, p.z); }
    Sculptor&                Rotate(float rx, float ry, float rz);
    Sculptor&                Rotate(const Point3D& p)                                  { return Rotate(p.x, p.y, p.z); }
    Sculptor&                Rotate(const Quaternion& q);
    Sculptor&                Scale(float sx, float sy, float sz);
    Sculptor&                Scale(const Point3D& p)                                   { return Scale(p.x, p.y, p.z); }
    Sculptor&                Scale(float scale)                                        { return Scale(scale, scale, scale); }
                             
    void                     SetLight(const Point3D& dir, const RGBA& color);
    Sculptor&                AddLight(const Point3D& dir, const RGBA& color);
    void                     ClearLights();

    void                     SetNDCConverter(Function<Pointf(const Point3D&)> fn);
    
    void                     SetTextureSampler(Function<RGBA(const Fragment&)> fn);
    void                     SetPixelShader(Function<RGBA(const Fragment&, RGBA base)> fn);
    Sculptor&                AddPostFilter(Event<ImageBuffer&, Buffer<float>&, Size> fn);
    void                     ClearPostFilters();
                           
    const Vector<Primitive>& GetPrimitives() const;
    int                      GetMaterialCount() const                                  { return materials.GetCount(); }

    void                     Render(const Model3D& model);
    void                     ClearScene();

    Sculptor&                AddOverlay(const Point& pos, const Image& img, Overlay align = Overlay::TopLeft, float z = -1e9f);
    Sculptor&                AddOverlay(int x, int y, const Image& img, Overlay align = Overlay::TopLeft, float z = -1e9f);
    Sculptor&                AddOverlay(const Point3D& pos, Size viewsize, const Image& img, Overlay align = Overlay::Center, bool ztest = true);
    Sculptor&                AddOverlay(float x, float y, float z, Size viewsize, const Image& img, Overlay align = Overlay::Center, bool ztest = true);
    void                     ClearOverlays();

    static Ray3D             ScreenToRay(Point p, Size viewsize, const Matrix4D& projection, const Matrix4D& modelview);
    Ray3D                    ScreenToRay(Point p, Size viewsize) const;
    Ray3D::Hit               Pick(Point p, Size viewsize, const Model3D& model, bool backface = false) const;
    Ray3D::Hit               Pick(Point p, Size viewsize, const Model3D& model, const Matrix4D& transform, bool backface = false) const;
    bool                     HitTest(Point p, Size viewsize, const Model3D& model, bool backface = false) const;
    bool                     HitTest(Point p, Size viewsize, const Model3D& model, const Matrix4D& transform, bool backface = false) const;
    void                     Rasterize();
    
    Image                    GetImage();
    operator                 Image()                                                   { return colorbuffer; }
    
    void                     Clear();

    // For convenience
    class Scope : NoCopy {
        Sculptor& scl;
    public:
        Scope(Sculptor& s) : scl(s)                                                    { scl.PushMatrix(); }
        ~Scope()                                                                       { scl.PopMatrix();  }
    };

   
private:
    struct LightSource : Moveable<LightSource> {
        Point3D dir;
        RGBA    color;
    };

    // Deferred fragments are composited after opaque depth is known.
    struct BlendFragment : Moveable<BlendFragment> {
        Point position;
        float depth;
        RGBA color;
    };

    Size                            size;
    Rect                            scissor;
    ImageBuffer                     colorbuffer;
    Buffer<float>                   zbuffer;
    Vector<Matrix4D>                matrixstack;
    Matrix4D                        projection;
    Matrix4D                        view;
    Vector<Primitive>               primitives;
    Vector<LinePrimitive>           lineprimitives;
    Vector<Model3D::Material>       materials;
    ArrayMap<int64, Image>          textures;
    ArrayMap<int64, Vector<Image>>  mipmaps;
    VectorMap<int64, TexAlphaKind>  texalphakinds;
    Vector<OverlayItem>             overlays;
    Function<Pointf(const Point3D&)> toscreen;
    Vector<LightSource>             lights;
    RGBA                            ambientlight;
    RGBA                            edgecolor;
    float                           opacity;

    Function<RGBA(const Fragment&)>  texturesampler;
    Function<RGBA(const Fragment&, RGBA)> pixelshader;
    Vector<Event<ImageBuffer&, Buffer<float>&, Size>> postfilters;

    bool                     parallel:1;
    bool                     culling:1;
    bool                     wireframe:1;
    bool                     wireframeoverlay:1;
    bool                     shading:1;
    bool                     alphablend:1;
    bool                     bilinear:1;
    bool                     mipmap:1;
    bool                     flipv:1;

    const Image*             StoreTexture(const Image& img, const Vector<Image>* mips, const Vector<Image>*& outmips);
    void                     RasterizeTriangle(const Primitive& p, Size size, int miny, int maxy, Vector<BlendFragment>* blendfragments);
    void                     RasterizeLine(Size size, const Pointf& p0, float z0, const Pointf& p1, float z1, RGBA c0, RGBA c1);
};

}


#ifdef _Upp_Sculpture_h_
#include <Sculpture/Bridge3D.h>
#endif

#endif
