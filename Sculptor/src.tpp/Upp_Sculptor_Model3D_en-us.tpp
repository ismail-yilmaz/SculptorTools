topic "Model3D";
[i448;a25;kKO9;2 $$1,0#37138531426314131252341829483380:class]
[l288;2 $$2,2#27521748481378242620020725143825:desc]
[0 $$3,0#96390100711032703541132217272105:end]
[H6;0 $$4,0#05600065144404261032431302351956:begin]
[i448;a25;kKO9;2 $$5,0#37138531426314131252341829483370:item]
[l288;a4;*@5;1 $$6,6#70004532496200323422659154056402:requirement]
[l288;i1121;b17;O9;~~~.1408;2 $$7,0#10431211400427159095818037425705:param]
[i448;b42;O9;2 $$8,8#61672508125594000341940100500538:tparam]
[b42;2 $$9,9#13035079074754324216151401829390:normal]
[2 $$0,0#00000000000000000000000000000000:Default]
[{_} 
[ {{10000@(113.42.0) [s0;%% [*@7;4 Model3D]]}}&]
[s3; &]
[s1;:Upp`:`:Model3D: [@(0.0.255)3 struct][3  ][*3 Model3D][3  ][@(0.0.255)3 :][3  
Moveable<][*3 Model3D][3 >]&]
[s2;%% This structure acts as a self`-contained container for 3D 
meshes, holding vertices, triangles, explicit edges, materials, 
embedded textures, lazy mipmap chains, and an SAH`-binned Bounding 
Volume Hierarchy (BVH) for ray intersection queries.&]
[s3; &]
[ {{10000F(128)G(128)@1 [s0;%% [* Nested Structures and Members]]}}&]
[s3; &]
[s1;:Upp`:`:Model3D`:`:Material: [@(0.0.255)3 struct][3  ][*3 Material][3  
][@(0.0.255)3 :][3  Moveable<][*3 Material][3 >]&]
[s2;%% Encapsulates surface shading parameters and texture maps: 
[C@5 name], [C@5 ambient], [C@5 diffuse], [C@5 specular], [C@5 shininess], 
[C@5 alpha], illumination model [C@5 illum], embedded images ([C@5 texture], 
[C@5 specularmap], [C@5 bumpmap], [C@5 alphamask]), and texture 
identifiers ([C@5 textureid], [C@5 specularid], [C@5 bumpid]). Provides 
[C@5 GetColor()] to resolve the effective RGBA base color.&]
[s3; &]
[s4; &]
[s1;:Upp`:`:Model3D`:`:Vertex: [@(0.0.255)3 struct][3  ][*3 Vertex][3  ][@(0.0.255)3 :][3  
Moveable<][*3 Vertex][3 >]&]
[s2;%% Represents a single point in 3D space, storing its position 
([C@5 position]), normal vector ([C@5 normal]), 2D texture coordinates 
([C@5 texcoord]), vertex color ([C@5 color]), bound texture index 
([C@5 textureid]), and material index ([C@5 materialid]).&]
[s3; &]
[s4; &]
[s1;:Upp`:`:Model3D`:`:Triangle: [@(0.0.255)3 struct][3  ][*3 Triangle][3  
][@(0.0.255)3 :][3  Moveable<][*3 Triangle][3 >]&]
[s2;%% Defines a primitive polygon by storing indices ([C@5 a], [C@5 b], 
[C@5 c]) pointing to entries in the model`'s vertex vector.&]
[s3; &]
[s4; &]
[s1;:Upp`:`:Model3D`:`:Edge: [@(0.0.255)3 struct][3  ][*3 Edge][3  ][@(0.0.255)3 :][3  
Moveable<][*3 Edge][3 >]&]
[s2;%% Defines a wireframe or feature line segment by storing two 
vertex indices ([C@5 a], [C@5 b]) pointing to entries in the model`'s 
vertex vector.&]
[s3; &]
[s4; &]
[s1;:Upp`:`:Model3D`:`:Bvh3: [@(0.0.255)3 struct][3  ][*3 Bvh3][3  ][@(0.0.255)3 :][3  
Moveable<][*3 Bvh3][3 >]&]
[s2;%% Surface Area Heuristic (SAH) Bounding Volume Hierarchy used 
to accelerate ray intersection and hit`-testing queries. Contains 
bounding nodes ([C@5 nodes]), reordered triangle indices ([C@5 indices]), 
cached geometry counts ([C@5 vertexcount], [C@5 trianglecount]), 
and a [C@5 dirty] flag, with [C@5 Clear()], [C@5 Invalidate()], 
[C@5 IsEmpty()], and [C@5 Build()] helpers.&]
[s3; &]
[s4; &]
[s5;:Upp`:`:Model3D`:`:vertices: Vector<Vertex> [* vertices]&]
[s2;%% Stores the raw vertex data (position, normal, texture coordinates, 
color, texture ID, and material ID) defining the physical geometry 
of the model.&]
[s3; &]
[s4; &]
[s5;:Upp`:`:Model3D`:`:triangles: Vector<Triangle> [* triangles]&]
[s2;%% Stores the indexed triangle primitives. Each Triangle contains 
three indices that point to elements within the [^topic`:`/`/Sculptor`/src`/Upp`_Sculptor`_Model3D`_en`-us`#Upp`:`:Model3D`:`:vertices^ v
ertices ]array, defining the mesh faces.&]
[s3; &]
[s4; &]
[s5;:Upp`:`:Model3D`:`:edges: Vector<Edge> [* edges]&]
[s2;%% Stores explicit indexed line`-segment primitives rendered 
during wireframe or edge`-overlay passes.&]
[s3; &]
[s4; &]
[s5;:Upp`:`:Model3D`:`:edgemap: Index<[@(0.128.128) uint64]> [* edgemap]&]
[s2;%% Deduplication lookup table of packed undirected endpoint index 
pairs maintained by [^topic`:`/`/Sculptor`/src`/Upp`_Sculptor`_Model3D`_en`-us`#Upp`:`:Model3D`:`:AddEdge`(int`,int`)^ A
ddEdge()].&]
[s3; &]
[s4; &]
[s5;:Upp`:`:Model3D`:`:materials: Vector<Material> [* materials]&]
[s2;%% Stores the material definitions referenced by vertex [C@5 materialid] 
indices.&]
[s3; &]
[s4; &]
[s5;:Upp`:`:Model3D`:`:textures: VectorMap<[@(0.128.128) int64], Image> [* textures]&]
[s2;%% A mapping of 64`-bit integer texture identifiers to their 
corresponding base image data.&]
[s3; &]
[s4; &]
[s5;:Upp`:`:Model3D`:`:mipmaps: [@(0.0.255) mutable] VectorMap<[@(0.128.128) int64], 
Vector<Image>> [* mipmaps]&]
[s2;%% A mapping of texture identifiers to their respective pre`-computed 
mipmap chains. Each vector contains progressively downscaled, 
half`-resolution versions of the base texture generated on demand 
by [^topic`:`/`/Sculptor`/src`/Upp`_Sculptor`_Model3D`_en`-us`#Upp`:`:Model3D`:`:GetMipMaps`(int64`)const^ G
etMipMaps()].&]
[s3; &]
[s4; &]
[s5;:Upp`:`:Model3D`:`:defaultcolor: RGBA [* defaultcolor]&]
[s2;%% The fallback color applied to newly added vertices, procedurally 
generated shapes, or models loaded without explicit vertex color 
data.&]
[s3; &]
[s4; &]
[s5;:Upp`:`:Model3D`:`:hasalpha: [@(0.0.255) bool] [* hasalpha]&]
[s2;%% Cached flag indicating whether any vertex, material, or texture 
in the model contains non`-opaque alpha.&]
[s3; &]
[s4; &]
[s5;:Upp`:`:Model3D`:`:bvh: [@(0.0.255) mutable] Bvh3 [* bvh]&]
[s2;%% Lazily built acceleration structure used by [^topic`:`/`/Sculptor`/src`/Upp`_Sculptor`_Model3D`_en`-us`#Upp`:`:Model3D`:`:Intersect`(const Ray3D`&`,bool`)const^ I
ntersect()] and [^topic`:`/`/Sculptor`/src`/Upp`_Sculptor`_Model3D`_en`-us`#Upp`:`:Model3D`:`:HitTest`(const Ray3D`&`,bool`)const^ H
itTest()].&]
[s3; &]
[s4; &]
[s5;:Upp`:`:Model3D`:`:bounds: [@(0.0.255) mutable] Box3D [* bounds]&]
[s2;%% Cached axis`-aligned bounding box computed by [^topic`:`/`/Sculptor`/src`/Upp`_Sculptor`_Model3D`_en`-us`#Upp`:`:Model3D`:`:ComputeBounds`(`)const^ C
omputeBounds()].&]
[s3; &]
[s4; &]
[s5;:Upp`:`:Model3D`:`:boundsdirty: [@(0.0.255) mutable] [@(0.0.255) bool] [* boundsdirty]&]
[s2;%% Flag indicating whether [C@5 bounds] must be recomputed on 
the next bounding`-box query.&]
[s3; &]
[ {{10000F(128)G(128)@1 [s0;%% [* Constructor]]}}&]
[s3; &]
[s5;:Upp`:`:Model3D`:`:Model3D`(`): [* Model3D]()&]
[s2;%% Default constructor.&]
[s3; &]
[ {{10000F(128)G(128)@1 [s0;%% [* Method List]]}}&]
[s3; &]
[s5;:Upp`:`:Model3D`:`:Clear`(`): [@(0.0.255) void] [* Clear]()&]
[s2;%% Resets the model by clearing all stored vertices, triangles, 
edges, materials, raw textures, generated mipmap arrays, BVH nodes, 
and cached bounds.&]
[s3; &]
[s4; &]
[s5;:Upp`:`:Model3D`:`:ClearEdges`(`): [@(0.0.255) void] [* ClearEdges]()&]
[s2;%% Clears all explicit edge segments and resets the edge deduplication 
table without modifying vertices or triangles.&]
[s3; &]
[s4; &]
[s5;:Upp`:`:Model3D`:`:IsEmpty`(`)const: [@(0.0.255) bool] [* IsEmpty]() 
[@(0.0.255) const]&]
[s2;%% Returns true if the model contains no vertices.&]
[s3; &]
[s4; &]
[s5;:Upp`:`:Model3D`:`:HasEdges`(`)const: [@(0.0.255) bool] [* HasEdges]() 
[@(0.0.255) const]&]
[s2;%% Returns true if the model contains any explicit edge segments 
in [^topic`:`/`/Sculptor`/src`/Upp`_Sculptor`_Model3D`_en`-us`#Upp`:`:Model3D`:`:edges^ e
dges].&]
[s3; &]
[s4; &]
[s5;:Upp`:`:Model3D`:`:HasTransparency`(`)const: [@(0.0.255) bool] [* HasTransparency]() 
[@(0.0.255) const]&]
[s2;%% Returns true if the model contains transparent or translucent 
vertices, materials, or textures.&]
[s3; &]
[s4; &]
[s5;:Upp`:`:Model3D`:`:HasAlpha`(`)const: [@(0.0.255) bool] [* HasAlpha]() 
[@(0.0.255) const]&]
[s2;%% Returns true if any vertex, material, or texture in the model 
carries non`-opaque alpha.&]
[s3; &]
[s4; &]
[s5;:Upp`:`:Model3D`:`:GetVertexCount`(`)const: [@(0.0.255) int] [* GetVertexCount]() 
[@(0.0.255) const]&]
[s2;%% Returns the number of vertices in the model.&]
[s3; &]
[s4; &]
[s5;:Upp`:`:Model3D`:`:GetTriangleCount`(`)const: [@(0.0.255) int] 
[* GetTriangleCount]() [@(0.0.255) const]&]
[s2;%% Returns the number of triangles in the model.&]
[s3; &]
[s4; &]
[s5;:Upp`:`:Model3D`:`:GetEdgeCount`(`)const: [@(0.0.255) int] [* GetEdgeCount]() 
[@(0.0.255) const]&]
[s2;%% Returns the number of explicit edge segments in the model.&]
[s3; &]
[s4; &]
[s5;:Upp`:`:Model3D`:`:GetMaterialCount`(`)const: [@(0.0.255) int] 
[* GetMaterialCount]() [@(0.0.255) const]&]
[s2;%% Returns the number of materials defined in the model.&]
[s3; &]
[s4; &]
[s5;:Upp`:`:Model3D`:`:SetDefaultColor`(const RGBA`&`): Model3D[@(0.0.255) `&] 
[* SetDefaultColor]([@(0.0.255) const] RGBA[@(0.0.255) `&] [*@3 c])&]
[s2;%% Assigns [%-*@3 c] as the fallback vertex color applied when 
building procedural shapes or parsing models without explicit 
vertex colors. Returns `*this for method chaining.&]
[s3; &]
[s4; &]
[s5;:Upp`:`:Model3D`:`:Normalize`(float`): [@(0.0.255) void] [* Normalize]([@(0.0.255) floa
t] [*@3 radius] [@(0.0.255) `=] [@3 1.0f])&]
[s2;%% Centers the entire mesh geometry around the origin (0,0,0) 
and scales it uniformly so that it fits neatly within a bounding 
sphere of the specified target [%-*@3 radius]. This is essential 
for standardizing raw OBJ models before rendering.&]
[s3; &]
[s4; &]
[s5;:Upp`:`:Model3D`:`:AddVertex`(const Vertex`&`): Model3D[@(0.0.255) `&] 
[* AddVertex]([@(0.0.255) const] Vertex[@(0.0.255) `&] [*@3 v])&]
[s2;%% Appends vertex [%-*@3 v] to the model`'s vertex buffer and invalidates 
cached bounds and BVH state. Returns `*this for method chaining.&]
[s3; &]
[s4; &]
[s5;:Upp`:`:Model3D`:`:AddTriangle`(int`,int`,int`): Model3D[@(0.0.255) `&] 
[* AddTriangle]([@(0.0.255) int] [*@3 a], [@(0.0.255) int] [*@3 b], [@(0.0.255) int] 
[*@3 c])&]
[s2;%% Appends a triangle referencing vertex indices [%-*@3 a], [%-*@3 b], 
and [%-*@3 c] and invalidates the BVH. Returns `*this for method 
chaining.&]
[s3; &]
[s4; &]
[s5;:Upp`:`:Model3D`:`:AddEdge`(int`,int`): Model3D[@(0.0.255) `&] 
[* AddEdge]([@(0.0.255) int] [*@3 a], [@(0.0.255) int] [*@3 b])&]
[s2;%% Appends an undirected edge segment between vertex indices 
[%-*@3 a] and [%-*@3 b] if valid and not already present in [C@5 edgemap]. 
Returns `*this for method chaining.&]
[s3; &]
[s4; &]
[s5;:Upp`:`:Model3D`:`:AddQuad`(int`,int`,int`,int`): Model3D[@(0.0.255) `&] 
[* AddQuad]([@(0.0.255) int] [*@3 a], [@(0.0.255) int] [*@3 b], [@(0.0.255) int] 
[*@3 c], [@(0.0.255) int] [*@3 d])&]
[s2;%% Appends a quadrilateral face referencing vertex indices [%-*@3 a], 
[%-*@3 b], [%-*@3 c], and [%-*@3 d] as two triangles plus its four 
perimeter edges. Returns `*this for method chaining.&]
[s3; &]
[s4; &]
[s5;:Upp`:`:Model3D`:`:AddQuad`(const Vertex`&`,const Vertex`&`,const Vertex`&`,const Vertex`&`): M
odel3D[@(0.0.255) `&] [* AddQuad]([@(0.0.255) const] Vertex[@(0.0.255) `&] 
[*@3 a], [@(0.0.255) const] Vertex[@(0.0.255) `&] [*@3 b], [@(0.0.255) const] 
Vertex[@(0.0.255) `&] [*@3 c], [@(0.0.255) const] Vertex[@(0.0.255) `&] 
[*@3 d])&]
[s2;%% Appends four vertices [%-*@3 a], [%-*@3 b], [%-*@3 c], and [%-*@3 d] 
and connects them as a triangulated quad with perimeter edges. 
Returns `*this for method chaining.&]
[s3; &]
[s4; &]
[s5;:Upp`:`:Model3D`:`:AddQuad`(const Point3D`&`,const Point3D`&`,const Point3D`&`,const Point3D`&`,int64`,int`): M
odel3D[@(0.0.255) `&] [* AddQuad]([@(0.0.255) const] Point3D[@(0.0.255) `&] 
[*@3 a], [@(0.0.255) const] Point3D[@(0.0.255) `&] [*@3 b], [@(0.0.255) const] 
Point3D[@(0.0.255) `&] [*@3 c], [@(0.0.255) const] Point3D[@(0.0.255) `&] 
[*@3 d], [@(0.128.128) int64] [*@3 tid] [@(0.0.255) `=] [@3 0], [@(0.0.255) int] 
[*@3 mid] [@(0.0.255) `=] [@3 `-1])&]
[s2;%% Builds a planar quad from 3D corner positions [%-*@3 a], [%-*@3 b], 
[%-*@3 c], and [%-*@3 d] with computed face normal, unit UVs, [C@5 defaultcolor], 
optional texture ID [%-*@3 tid], and optional material index [%-*@3 mid]. 
Returns `*this for method chaining.&]
[s3; &]
[s4; &]
[s5;:Upp`:`:Model3D`:`:AddTexture`(const Image`&`): [@(0.128.128) int64 
][* AddTexture]([@(0.0.255) const] Image[@(0.0.255) `&] [*@3 img])&]
[s2;%% Registers texture [%-*@3 img] in the model by its serial ID 
(or returns [C@5 0] if null) and updates alpha classification. 
Mipmap chains are generated on demand when queried via [^topic`:`/`/Sculptor`/src`/Upp`_Sculptor`_Model3D`_en`-us`#Upp`:`:Model3D`:`:GetMipMaps`(int64`)const^ G
etMipMaps()]. Returns its texture identifier.&]
[s3; &]
[s4; &]
[s5;:Upp`:`:Model3D`:`:GetMipMaps`(int64`)const: [@(0.0.255) const] 
Vector<Image>[@(0.0.255) `* ] [* GetMipMaps]([@(0.128.128) int64] [*@3 id]) 
[@(0.0.255) const]&]
[s2;%% Returns a read`-only pointer to the downscaled mipmap chain 
associated with texture identifier [%-*@3 id], computing and caching 
it lazily if not yet built, or [C@5 nullptr] if [%-*@3 id] is not 
found.&]
[s3; &]
[s4; &]
[s5;:Upp`:`:Model3D`:`:AddMaterial`(const Material`&`): [@(0.0.255) int] 
[* AddMaterial]([@(0.0.255) const] Material[@(0.0.255) `&] [*@3 m])&]
[s2;%% Appends material [%-*@3 m] to [^topic`:`/`/Sculptor`/src`/Upp`_Sculptor`_Model3D`_en`-us`#Upp`:`:Model3D`:`:materials^ m
aterials], registers any embedded diffuse, specular, or bump images 
into [C@5 textures] if not already indexed, updates [C@5 hasalpha], 
and returns its zero`-based material index.&]
[s3; &]
[s4; &]
[s5;:Upp`:`:Model3D`:`:AddPlane`(const Rectf`&`,int64`): Model3D[@(0.0.255) `&] 
[* AddPlane]([@(0.0.255) const] Rectf[@(0.0.255) `&] [*@3 r], [@(0.128.128) int64] 
[*@3 tid] [@(0.0.255) `=] [@3 0])&]
[s2;%% Procedurally generates and appends a flat 2D rectangular plane 
directly to the 3D model geometry using the specified rectangle 
[%-*@3 r] and optional texture identifier [%-*@3 tid]. Returns `*this 
for method chaining.&]
[s3; &]
[s4; &]
[s5;:Upp`:`:Model3D`:`:AddBox`(const Box3D`&`,int64`): Model3D[@(0.0.255) `&] 
[* AddBox]([@(0.0.255) const] Box3D[@(0.0.255) `&] [*@3 box], [@(0.128.128) int64 
][*@3 tid] [@(0.0.255) `=] [@3 0])&]
[s2;%% Procedurally generates and appends a 3D box defined by spatial 
bounds [%-*@3 box] with deduplicated perimeter edges, optionally 
mapping it to texture index [%-*@3 tid]. Returns `*this for method 
chaining.&]
[s3; &]
[s4; &]
[s5;:Upp`:`:Model3D`:`:AddSphere`(float`,int`,int`,int64`): Model3D[@(0.0.255) `&] 
[* AddSphere]([@(0.0.255) float] [*@3 radius], [@(0.0.255) int] [*@3 slices] 
[@(0.0.255) `=] [@3 32], [@(0.0.255) int] [*@3 stacks] [@(0.0.255) `=] 
[@3 16], [@(0.128.128) int64 ][*@3 tid] [@(0.0.255) `=] [@3 0])&]
[s2;%% Procedurally generates and appends a sphere of given [%-*@3 radius], 
tessellated into horizontal [%-*@3 stacks] and vertical [%-*@3 slices], 
mapped to texture [%-*@3 tid]. Returns `*this for method chaining.&]
[s3; &]
[s4; &]
[s5;:Upp`:`:Model3D`:`:ComputeBounds`(`)const: Box3D [* ComputeBounds]() 
[@(0.0.255) const]&]
[s2;%% Calculates, caches, and returns the axis`-aligned bounding 
box that tightly encloses all vertices in the model.&]
[s3; &]
[s4; &]
[s5;:Upp`:`:Model3D`:`:GetCenter`(`)const: Point3D [* GetCenter]() 
[@(0.0.255) const]&]
[s2;%% Computes and returns the exact 3D center point of the model`'s 
bounding box.&]
[s3; &]
[s4; &]
[s5;:Upp`:`:Model3D`:`:InvalidateBvh`(`): [@(0.0.255) void] [* InvalidateBvh]()&]
[s2;%% Marks both the internal BVH acceleration structure and cached 
bounding box as dirty so they will be rebuilt on the next query.&]
[s3; &]
[s4; &]
[s5;:Upp`:`:Model3D`:`:SyncBvh`(`)const: [@(0.0.255) void] [* SyncBvh]() 
[@(0.0.255) const]&]
[s2;%% Rebuilds the internal SAH BVH acceleration tree if it is dirty 
or out of sync with the current vertex or triangle counts.&]
[s3; &]
[s4; &]
[s5;:Upp`:`:Model3D`:`:Intersect`(const Ray3D`&`,bool`)const: Ray3D`::Hit 
[* Intersect]([@(0.0.255) const] Ray3D[@(0.0.255) `&] [*@3 ray], [@(0.0.255) bool] 
[*@3 backface] [@(0.0.255) `=] [@(0.0.255) false]) [@(0.0.255) const]&]
[s5;:Upp`:`:Model3D`:`:Intersect`(const Ray3D`&`,const Matrix4D`&`,bool`)const: R
ay3D`::Hit [* Intersect]([@(0.0.255) const] Ray3D[@(0.0.255) `&] [*@3 ray], 
[@(0.0.255) const] Matrix4D[@(0.0.255) `&] [*@3 transform], [@(0.0.255) bool] 
[*@3 backface] [@(0.0.255) `=] [@(0.0.255) false]) [@(0.0.255) const]&]
[s2;%% Traverses the model`'s BVH to test [%-*@3 ray] against all 
triangles (optionally transforming the ray into local model space 
via [%-*@3 transform]) and returns the closest [C@5 Ray3D`::Hit] 
intersection record with barycentrically interpolated normal. 
Back`-facing triangles are tested when [%-*@3 backface] is true.&]
[s3; &]
[s4; &]
[s5;:Upp`:`:Model3D`:`:HitTest`(const Ray3D`&`,bool`)const: [@(0.0.255) bool] 
[* HitTest]([@(0.0.255) const] Ray3D[@(0.0.255) `&] [*@3 ray], [@(0.0.255) bool] 
[*@3 backface] [@(0.0.255) `=] [@(0.0.255) false]) [@(0.0.255) const]&]
[s5;:Upp`:`:Model3D`:`:HitTest`(const Ray3D`&`,const Matrix4D`&`,bool`)const: [@(0.0.255) b
ool] [* HitTest]([@(0.0.255) const] Ray3D[@(0.0.255) `&] [*@3 ray], 
[@(0.0.255) const] Matrix4D[@(0.0.255) `&] [*@3 transform], [@(0.0.255) bool] 
[*@3 backface] [@(0.0.255) `=] [@(0.0.255) false]) [@(0.0.255) const]&]
[s2;%% Performs an early`-exit BVH ray intersection test against 
the model (optionally transformed by [%-*@3 transform]), returning 
true as soon as any triangle is hit.&]
[s3; &]
[ {{10000F(128)G(128)@1 [s0;%% [* Function List]]}}&]
[s3; &]
[s5;:Upp`:`:LoadModel`(Model3D`&`,const String`&`): [@(0.0.255) bool] 
[* LoadModel](Model3D[@(0.0.255) `&] [*@3 model], [@(0.0.255) const] 
String[@(0.0.255) `&] [*@3 data])&]
[s2;%% Parses a Wavefront [C@(0.0.255) .obj ]ASCII string from [%-*@3 data] 
and populates [%-*@3 model]. Note that external [C@(0.0.255) .mtl 
]material files are ignored; textures must be bound programmatically 
after loading. Returns true on success.&]
[s3; &]
[s4; &]
[s5;:Upp`:`:LoadModelFromFile`(Model3D`&`,const String`&`): [@(0.0.255) bool] 
[* LoadModelFromFile](Model3D[@(0.0.255) `&] [*@3 model], [@(0.0.255) const] 
String[@(0.0.255) `&] [*@3 path])&]
[s2;%% Loads a Wavefront [C@(0.0.255) .obj ] at [%-*@3 path] and populates 
[%-*@3 model]. Note that external [C@(0.0.255) .mtl ]material files 
are ignored; textures must be bound programmatically after loading. 
Returns true on success.]]
