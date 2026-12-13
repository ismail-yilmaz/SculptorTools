class ModelGL {
public:
	struct Vertex : Moveable<Vertex> {
		Point3D position;
		Point3D normal;
		Pointf  texcoord;
		RGBA    color;
		int64   textureid;
		int     materialid;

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

	struct Batch : Moveable<Batch> {
		int64 textureid  = 0;
		int   materialid = -1;
		int   offset     = 0;
		int   count      = 0;
		bool  alpha      = false;
	};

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

	struct Bvh3 {
		struct Node : Moveable<Node> {
			Box3D bounds;
			int   left  = -1;
			int   right = -1;
			int   first = -1;
			int   count = 0;
		};

		Vector<Node> nodes;
		Vector<int>  indices;
		int          vertexcount   = 0;
		int          trianglecount = 0;
		bool         dirty         = true;

		void Clear();
		void Build(const ModelGL& model);
		void Invalidate()           { dirty = true; }
		bool IsEmpty() const        { return nodes.IsEmpty(); }
	};
	
	Vector<Vertex>           vertices;
	Vector<Triangle>         triangles;
	Vector<Edge>             edges;
	Index<uint64>            edgemap;
	Vector<Material>         materials;
	VectorMap<int64, Image>  textures;
	Vector<Batch>            batches;

	RGBA                     defaultcolor;
	bool                     hasalpha;
	bool                     compiled;

	GLuint                   vertexbuffer;
	GLuint                   indexbuffer;
	GLuint                   edgebuffer;
	int                      edgecount;
	VectorMap<int64, GLuint> vaos;
	VectorMap<int64, GLuint> edgevaos;

	mutable Bvh3             bvh;
	mutable Box3D            bounds;
	mutable bool             boundsdirty;

	ModelGL();
	~ModelGL();

	void       Clear();
	void       ClearEdges();

	bool       IsEmpty() const                  { return vertices.IsEmpty(); }
	bool       HasEdges() const                 { return edgecount > 0 || !edges.IsEmpty(); }
	bool       HasTransparency() const          { return hasalpha; }
	bool       HasAlpha() const                 { return hasalpha; }
	bool       IsCompiled() const               { return compiled; }

	int        GetVertexCount() const           { return vertices.GetCount(); }
	int        GetTriangleCount() const         { return triangles.GetCount(); }
	int        GetEdgeCount() const             { return edgecount > 0 ? edgecount / 2 : edges.GetCount(); }
	int        GetMaterialCount() const         { return materials.GetCount(); }
	int        GetBatchCount() const            { return batches.GetCount(); }

	ModelGL&   SetDefaultColor(RGBA c)          { defaultcolor = c; return *this; }

	ModelGL&   AddVertex(const Vertex& v);
	ModelGL&   AddTriangle(int a, int b, int c);
	ModelGL&   AddEdge(int a, int b);
	ModelGL&   AddQuad(int a, int b, int c, int d);
	ModelGL&   AddQuad(const Vertex& a, const Vertex& b, const Vertex& c, const Vertex& d);
	ModelGL&   AddQuad(const Point3D& a, const Point3D& b, const Point3D& c, const Point3D& d, int64 tid = 0, int mid = -1);
	int64      AddTexture(const Image& img);
	int        AddMaterial(const Material& m);

	ModelGL&   AddPlane(const Rectf& r, int64 tid = 0);
	ModelGL&   AddBox(const Box3D& box, int64 tid = 0);
	ModelGL&   AddSphere(float radius, int slices = 32, int stacks = 16, int64 tid = 0);

	Box3D      ComputeBounds() const;
	void       SyncBvh() const;
	void       InvalidateBvh()                  { bvh.Invalidate(); boundsdirty = true; }
	Ray3D::Hit Intersect(const Ray3D& ray, bool backface = false) const;
	Ray3D::Hit Intersect(const Ray3D& ray, const MatrixGL& transform, bool backface = false) const;
	bool       HitTest(const Ray3D& ray, bool backface = false) const;
	bool       HitTest(const Ray3D& ray, const MatrixGL& transform, bool backface = false) const;

	void       Normalize(float target = 1.0f);

	GLuint     GetVAO();
	GLuint     GetEdgeVAO();
	void       Compile();
};