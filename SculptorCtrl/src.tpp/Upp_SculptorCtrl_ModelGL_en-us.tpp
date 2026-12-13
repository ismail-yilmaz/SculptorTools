topic "ModelGL";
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
[ {{10000@(113.42.0) [s0;%% [*@7;4 ModelGL]]}}&]
[s3; &]
[s1;:Upp`:`:ModelGL: [@(0.0.255)3 struct][3  ][*3 ModelGL]&]
[s2;%% This structure acts as a hardware`-accelerated container for 
3D meshes, holding vertices, triangles, polygon edges, materials, 
and textures, and managing their compilation into OpenGL Vertex 
Array Objects (VAOs) and Vertex Buffer Objects (VBOs/EBOs) as 
well as a Bounding Volume Hierarchy (BVH) for accelerated ray 
intersection.&]
[s3;%% &]
[ {{10000F(128)G(128)@1 [s0;%% [* Nested Structures and Members]]}}&]
[s3; &]
[s1;:Upp`:`:ModelGL`:`:Vertex: [@(0.0.255)3 struct][3  ][*3 Vertex][3  ][@(0.0.255)3 :][3  
Moveable<][*3 Vertex][3 >]&]
[s2;%% Represents a single point in 3D space, storing its position 
([C@5 position]), normal vector ([C@5 normal]), 2D texture coordinates 
([C@5 texcoord]), vertex color ([C@5 color]), bound texture identifier 
([C@5 textureid]), and material index ([C@5 materialid]).&]
[s3; &]
[s4; &]
[s1;:Upp`:`:ModelGL`:`:Triangle: [@(0.0.255)3 struct][3  ][*3 Triangle][3  
][@(0.0.255)3 :][3  Moveable<][*3 Triangle][3 >]&]
[s2;%% Defines a primitive polygon by storing indices ([C@5 a], [C@5 b], 
[C@5 c]) pointing to entries in the model`'s [C@5 vertices] vector.&]
[s3; &]
[s4; &]
[s1;:Upp`:`:ModelGL`:`:Edge: [@(0.0.255)3 struct][3  ][*3 Edge][3  ][@(0.0.255)3 :][3  
Moveable<][*3 Edge][3 >]&]
[s2;%% Defines a wireframe edge segment by storing two vertex indices 
([C@5 a], [C@5 b]) pointing to entries in the model`'s [C@5 vertices] 
vector. Used to render clean quad and polygon outlines without 
internal triangulation diagonals.&]
[s3; &]
[s4; &]
[s1;:Upp`:`:ModelGL`:`:Batch: [@(0.0.255)3 struct][3  ][*3 Batch][3  ][@(0.0.255)3 :][3  
Moveable<][*3 Batch][3 >]&]
[s2;%% Defines a contiguous sequence of triangles sharing the same 
texture, material, and transparency state. Stores the texture 
identifier ([C@5 textureid]), material index ([C@5 materialid]), 
starting offset in the index buffer ([C@5 offset]), number of indices 
([C@5 count]), and whether the batch contains translucent geometry 
([C@5 alpha]) to be rendered in a single OpenGL draw call.&]
[s3; &]
[s4; &]
[s1;:Upp`:`:ModelGL`:`:Material: [@(0.0.255)3 struct][3  ][*3 Material][3  
][@(0.0.255)3 :][3  Moveable<][*3 Material][3 >]&]
[s2;%% Represents surface material properties, storing material [C@5 name], 
[C@5 ambient], [C@5 diffuse], and [C@5 specular] colors, specular exponent 
([C@5 shininess]), opacity ([C@5 alpha]), illumination model ([C@5 illum]), 
diffuse [C@5 texture], [C@5 specularmap], [C@5 bumpmap], [C@5 alphamask], 
and resolved texture identifiers ([C@5 textureid], [C@5 specularid], 
[C@5 bumpid]). Provides [C@5 GetColor()] to compute the effective 
RGBA diffuse color and opacity.&]
[s3; &]
[s4; &]
[s1;:Upp`:`:ModelGL`:`:Bvh3: [@(0.0.255)3 struct][3  ][*3 Bvh3]&]
[s2;%% Surface`-Area`-Heuristic (SAH) binned Axis`-Aligned Bounding 
Box (AABB) tree ([C@5 nodes], [C@5 indices]) used to accelerate [C^topic`:`/`/SculptorCtrl`/src`/Upp`_SculptorCtrl`_ModelGL`_en`-us`#Upp`:`:ModelGL`:`:Intersect`(const Ray3D`&`,bool`)const^ I
ntersect()] and [C^topic`:`/`/SculptorCtrl`/src`/Upp`_SculptorCtrl`_ModelGL`_en`-us`#Upp`:`:ModelGL`:`:HitTest`(const Ray3D`&`,bool`)const^ H
itTest()] queries against the mesh. Contains nested [C struct Node] 
([C@5 bounds], [C@5 left], [C@5 right], [C@5 first], [C@5 count]), cached 
geometry counts ([C@5 vertexcount], [C@5 trianglecount]), a [C@5 dirty] 
flag, and [C@5 Clear()], [C@5 Build()], [C@5 Invalidate()], and [C@5 IsEmpty()] 
helper methods.&]
[s3; &]
[s4; &]
[s5;:Upp`:`:ModelGL`:`:vertices: Vector<Vertex> [* vertices]&]
[s2;%% Stores the raw vertex data (position, normal, texture coordinates, 
color, texture ID, and material ID) defining the physical geometry 
of the model.&]
[s3; &]
[s4; &]
[s5;:Upp`:`:ModelGL`:`:triangles: Vector<Triangle> [* triangles]&]
[s2;%% Stores the indexed triangle primitives. Each Triangle contains 
three indices that point to elements within the [^topic`:`/`/SculptorCtrl`/src`/Upp`_SculptorCtrl`_ModelGL`_en`-us`#Upp`:`:ModelGL`:`:vertices^ v
ertices] array, defining the mesh faces.&]
[s3; &]
[s4; &]
[s5;:Upp`:`:ModelGL`:`:edges: Vector<Edge> [* edges]&]
[s2;%% Stores the indexed wireframe edge segments used when quad/polygon 
wireframe rendering is active.&]
[s3; &]
[s4; &]
[s5;:Upp`:`:ModelGL`:`:edgemap: Index<uint64> [* edgemap]&]
[s2;%% Deduplication index storing packed undirected vertex`-pair 
keys used by [^topic`:`/`/SculptorCtrl`/src`/Upp`_SculptorCtrl`_ModelGL`_en`-us`#Upp`:`:ModelGL`:`:AddEdge`(int`,int`)^ A
ddEdge()] to prevent duplicate edge entries.&]
[s3; &]
[s4; &]
[s5;:Upp`:`:ModelGL`:`:materials: Vector<Material> [* materials]&]
[s2;%% Stores the surface material definitions ([C^topic`:`/`/SculptorCtrl`/src`/Upp`_SculptorCtrl`_ModelGL`_en`-us`#Upp`:`:ModelGL`:`:Material^ M
aterial]) referenced by vertex and batch material indices.&]
[s3; &]
[s4; &]
[s5;:Upp`:`:ModelGL`:`:textures: VectorMap<[@(0.128.128) int64], Image> 
[* textures]&]
[s2;%% A mapping of 64`-bit integer texture identifiers to their 
corresponding base image data, held in CPU memory until compiled 
to the GPU.&]
[s3; &]
[s4; &]
[s5;:Upp`:`:ModelGL`:`:batches: Vector<Batch> [* batches]&]
[s2;%% A collection of rendering batches grouping contiguous triangles 
by opacity, material ID, and texture ID to minimize OpenGL state 
changes during drawing operations.&]
[s3; &]
[s4; &]
[s5;:Upp`:`:ModelGL`:`:defaultcolor: RGBA [* defaultcolor]&]
[s2;%% The fallback color applied to newly added vertices, procedurally 
generated shapes, or models loaded without explicit vertex color 
data.&]
[s3; &]
[s4; &]
[s5;:Upp`:`:ModelGL`:`:hasalpha: [@(0.0.255) bool] [* hasalpha]&]
[s2;%% A boolean flag indicating whether any vertex, material, or 
texture in the model has translucency (requiring a blended transparency 
pass during rendering).&]
[s3; &]
[s4; &]
[s5;:Upp`:`:ModelGL`:`:compiled: [@(0.0.255) bool] [* compiled]&]
[s2;%% A boolean flag indicating whether the model`'s geometry has 
been successfully compiled into hardware`-accelerated OpenGL 
buffers.&]
[s3; &]
[s4; &]
[s5;:Upp`:`:ModelGL`:`:vertexbuffer: GLuint [* vertexbuffer]&]
[s2;%% The OpenGL handle for the Vertex Buffer Object (VBO) storing 
the uploaded vertex data in GPU memory.&]
[s3; &]
[s4; &]
[s5;:Upp`:`:ModelGL`:`:indexbuffer: GLuint [* indexbuffer]&]
[s2;%% The OpenGL handle for the Element Array Buffer (EBO/index 
buffer) storing the uploaded triangle indices in GPU memory.&]
[s3; &]
[s4; &]
[s5;:Upp`:`:ModelGL`:`:edgebuffer: GLuint [* edgebuffer]&]
[s2;%% The OpenGL handle for the Element Array Buffer (EBO) storing 
the uploaded wireframe edge indices in GPU memory.&]
[s3; &]
[s4; &]
[s5;:Upp`:`:ModelGL`:`:edgecount: [@(0.0.255) int] [* edgecount]&]
[s2;%% The total number of indices uploaded to [C@5 edgebuffer] ([C@5 edges.GetCount() 
`* 2]).&]
[s3; &]
[s4; &]
[s5;:Upp`:`:ModelGL`:`:vaos: VectorMap<[@(0.128.128) int64], GLuint> 
[* vaos]&]
[s2;%% A mapping of OpenGL context identifiers to their compiled 
per`-context triangle Vertex Array Object (VAO) handles.&]
[s3; &]
[s4; &]
[s5;:Upp`:`:ModelGL`:`:edgevaos: VectorMap<[@(0.128.128) int64], GLuint> 
[* edgevaos]&]
[s2;%% A mapping of OpenGL context identifiers to their compiled 
per`-context wireframe edge Vertex Array Object (VAO) handles.&]
[s3; &]
[s4; &]
[s5;:Upp`:`:ModelGL`:`:bvh: [@(0.0.255) mutable] Bvh3 [* bvh]&]
[s2;%% The lazily constructed Bounding Volume Hierarchy acceleration 
structure for local`-space and transformed ray queries.&]
[s3; &]
[s4; &]
[s5;:Upp`:`:ModelGL`:`:bounds: [@(0.0.255) mutable] Box3D [* bounds]&]
[s2;%% Cached local`-space axis`-aligned bounding box computed by 
[^topic`:`/`/SculptorCtrl`/src`/Upp`_SculptorCtrl`_ModelGL`_en`-us`#Upp`:`:ModelGL`:`:ComputeBounds`(`)const^ C
omputeBounds()].&]
[s3; &]
[s4; &]
[s5;:Upp`:`:ModelGL`:`:boundsdirty: [@(0.0.255) mutable] [@(0.0.255) bool] 
[* boundsdirty]&]
[s2;%% Flag indicating whether [C@5 bounds] must be recalculated on 
the next call to [^topic`:`/`/SculptorCtrl`/src`/Upp`_SculptorCtrl`_ModelGL`_en`-us`#Upp`:`:ModelGL`:`:ComputeBounds`(`)const^ C
omputeBounds()].&]
[s3; &]
[ {{10000F(128)G(128)@1 [s0;%% [* Constructor detail]]}}&]
[s3; &]
[s5;:Upp`:`:ModelGL`:`:ModelGL`(`): [* ModelGL]()&]
[s2;%% Default constructor.&]
[s3; &]
[ {{10000F(128)G(128)@1 [s0;%% [* Method List]]}}&]
[s3; &]
[s5;:Upp`:`:ModelGL`:`:Clear`(`): [@(0.0.255) void] [* Clear]()&]
[s2;%% Resets the model by clearing all vertices, triangles, edges, 
edgemap, materials, textures, batches, and BVH data, and retiring 
any compiled OpenGL VAOs and buffers. Does not evict shared textures 
from the global texture cache.&]
[s3; &]
[s4; &]
[s5;:Upp`:`:ModelGL`:`:ClearEdges`(`): [@(0.0.255) void] [* ClearEdges]()&]
[s2;%% Clears all stored wireframe edge segments ([C@5 edges], [C@5 edgemap], 
[C@5 edgecount]) and marks the model for recompilation without 
modifying vertices, triangles, materials, or textures.&]
[s3; &]
[s4; &]
[s5;:Upp`:`:ModelGL`:`:IsEmpty`(`)const: [@(0.0.255) bool] [* IsEmpty]() 
[@(0.0.255) const]&]
[s2;%% Returns true if the model contains no vertices ([C@5 vertices.IsEmpty()]).&]
[s3; &]
[s4; &]
[s5;:Upp`:`:ModelGL`:`:HasEdges`(`)const: [@(0.0.255) bool] [* HasEdges]() 
[@(0.0.255) const]&]
[s2;%% Returns true if the model contains wireframe edge segments 
([C@5 edgecount > 0 `|`| !edges.IsEmpty()]).&]
[s3; &]
[s4; &]
[s5;:Upp`:`:ModelGL`:`:HasTransparency`(`)const: [@(0.0.255) bool] 
[* HasTransparency]() [@(0.0.255) const]&]
[s2;%% Returns true if the model contains any translucent vertices, 
materials, or textures.&]
[s3; &]
[s4; &]
[s5;:Upp`:`:ModelGL`:`:HasAlpha`(`)const: [@(0.0.255) bool] [* HasAlpha]() 
[@(0.0.255) const]&]
[s2;%% Alias for [^topic`:`/`/SculptorCtrl`/src`/Upp`_SculptorCtrl`_ModelGL`_en`-us`#Upp`:`:ModelGL`:`:HasTransparency`(`)const^ H
asTransparency()]. Returns true if the model contains translucent 
geometry or materials.&]
[s3; &]
[s4; &]
[s5;:Upp`:`:ModelGL`:`:IsCompiled`(`)const: [@(0.0.255) bool] [* IsCompiled]() 
[@(0.0.255) const]&]
[s2;%% Returns true if the model`'s GPU buffers and batches are compiled 
and up to date.&]
[s3; &]
[s4; &]
[s5;:Upp`:`:ModelGL`:`:GetVertexCount`(`)const: [@(0.0.255) int] [* GetVertexCount]() 
[@(0.0.255) const]&]
[s2;%% Returns the total number of vertices in [C@5 vertices].&]
[s3; &]
[s4; &]
[s5;:Upp`:`:ModelGL`:`:GetTriangleCount`(`)const: [@(0.0.255) int] 
[* GetTriangleCount]() [@(0.0.255) const]&]
[s2;%% Returns the total number of triangles in [C@5 triangles].&]
[s3; &]
[s4; &]
[s5;:Upp`:`:ModelGL`:`:GetEdgeCount`(`)const: [@(0.0.255) int] [* GetEdgeCount]() 
[@(0.0.255) const]&]
[s2;%% Returns the number of wireframe edge segments ([C@5 edgecount 
> 0 ? edgecount / 2 : edges.GetCount()]).&]
[s3; &]
[s4; &]
[s5;:Upp`:`:ModelGL`:`:GetMaterialCount`(`)const: [@(0.0.255) int] 
[* GetMaterialCount]() [@(0.0.255) const]&]
[s2;%% Returns the total number of materials in [C@5 materials].&]
[s3; &]
[s4; &]
[s5;:Upp`:`:ModelGL`:`:GetBatchCount`(`)const: [@(0.0.255) int] [* GetBatchCount]() 
[@(0.0.255) const]&]
[s2;%% Returns the total number of compiled draw batches in [C@5 batches].&]
[s3; &]
[s4; &]
[s5;:Upp`:`:ModelGL`:`:SetDefaultColor`(RGBA`): ModelGL[@(0.0.255) `&] 
[* SetDefaultColor](RGBA [*@3 c])&]
[s2;%% Assigns [%-*@3 c] as the fallback vertex color applied when 
building procedural shapes or adding geometry without explicit 
vertex colors. Returns `*this for method chaining.&]
[s3; &]
[s4; &]
[s5;:Upp`:`:ModelGL`:`:AddVertex`(const Vertex`&`): ModelGL[@(0.0.255) `&] 
[* AddVertex]([@(0.0.255) const] Vertex[@(0.0.255) `&] [*@3 v])&]
[s2;%% Appends vertex [%-*@3 v] to the model`'s vertex buffer. Returns 
`*this for method chaining.&]
[s3; &]
[s4; &]
[s5;:Upp`:`:ModelGL`:`:AddTriangle`(int`,int`,int`): ModelGL[@(0.0.255) `&] 
[* AddTriangle]([@(0.0.255) int] [*@3 a], [@(0.0.255) int] [*@3 b], [@(0.0.255) int] 
[*@3 c])&]
[s2;%% Appends a triangle referencing vertex indices [%-*@3 a], [%-*@3 b], 
and [%-*@3 c]. Returns `*this for method chaining.&]
[s3; &]
[s4; &]
[s5;:Upp`:`:ModelGL`:`:AddEdge`(int`,int`): ModelGL[@(0.0.255) `&] 
[* AddEdge]([@(0.0.255) int] [*@3 a], [@(0.0.255) int] [*@3 b])&]
[s2;%% Appends a deduplicated wireframe edge segment referencing 
vertex indices [%-*@3 a] and [%-*@3 b] and marks the model for recompilation. 
Returns `*this for method chaining.&]
[s3; &]
[s4; &]
[s5;:Upp`:`:ModelGL`:`:AddQuad`(int`,int`,int`,int`): ModelGL[@(0.0.255) `&] 
[* AddQuad]([@(0.0.255) int] [*@3 a], [@(0.0.255) int] [*@3 b], [@(0.0.255) int] 
[*@3 c], [@(0.0.255) int] [*@3 d])&]
[s5;:Upp`:`:ModelGL`:`:AddQuad`(const Vertex`&`,const Vertex`&`,const Vertex`&`,const Vertex`&`): M
odelGL[@(0.0.255) `&] [* AddQuad]([@(0.0.255) const] Vertex[@(0.0.255) `&] 
[*@3 a], [@(0.0.255) const] Vertex[@(0.0.255) `&] [*@3 b], [@(0.0.255) const] 
Vertex[@(0.0.255) `&] [*@3 c], [@(0.0.255) const] Vertex[@(0.0.255) `&] 
[*@3 d])&]
[s5;:Upp`:`:ModelGL`:`:AddQuad`(const Point3D`&`,const Point3D`&`,const Point3D`&`,const Point3D`&`,int64`,int`): M
odelGL[@(0.0.255) `&] [* AddQuad]([@(0.0.255) const] Point3D[@(0.0.255) `&] 
[*@3 a], [@(0.0.255) const] Point3D[@(0.0.255) `&] [*@3 b], [@(0.0.255) const] 
Point3D[@(0.0.255) `&] [*@3 c], [@(0.0.255) const] Point3D[@(0.0.255) `&] 
[*@3 d], [@(0.128.128) int64] [*@3 tid] [@(0.0.255) `=] [@3 0], [@(0.0.255) int] 
[*@3 mid] [@(0.0.255) `=] [@(0.0.255) `-][@3 1])&]
[s2;%% Appends a quadrilateral face split into two triangles (([%-*@3 a], 
[%-*@3 b], [%-*@3 c]) and ([%-*@3 a], [%-*@3 c], [%-*@3 d])) along with 
four perimeter wireframe edges (([%-*@3 a], [%-*@3 b]), ([%-*@3 b], 
[%-*@3 c]), ([%-*@3 c], [%-*@3 d]), ([%-*@3 d], [%-*@3 a])) for clean quad 
wireframe rendering. Overloads accept existing vertex indices, 
pre`-populated [C^topic`:`/`/SculptorCtrl`/src`/Upp`_SculptorCtrl`_ModelGL`_en`-us`#Upp`:`:ModelGL`:`:Vertex^ V
ertex] structures, or 3D corner positions (computing the face 
normal, standard `[0, 1`] UV coordinates, [C@5 defaultcolor], texture 
[%-*@3 tid], and material [%-*@3 mid] automatically). Returns `*this 
for method chaining.&]
[s3; &]
[s4; &]
[s5;:Upp`:`:ModelGL`:`:AddTexture`(const Image`&`): [@(0.128.128) int64] 
[* AddTexture]([@(0.0.255) const] Image[@(0.0.255) `&] [*@3 img])&]
[s2;%% Adds texture [%-*@3 img] to the model`'s internal map, ready 
to be uploaded to the GPU during compilation. Returns its serial 
texture identifier, or [C 0] if [%-*@3 img] is Null.&]
[s3; &]
[s4; &]
[s5;:Upp`:`:ModelGL`:`:AddMaterial`(const Material`&`): [@(0.0.255) int] 
[* AddMaterial]([@(0.0.255) const] Material[@(0.0.255) `&] [*@3 m])&]
[s2;%% Appends surface material [%-*@3 m] to [C@5 materials], registering 
any embedded [C@5 texture], [C@5 specularmap], or [C@5 bumpmap] images 
via [^topic`:`/`/SculptorCtrl`/src`/Upp`_SculptorCtrl`_ModelGL`_en`-us`#Upp`:`:ModelGL`:`:AddTexture`(const Image`&`)^ A
ddTexture()] if their IDs are [C 0], updating [C@5 hasalpha] if the 
material or diffuse texture is translucent, and marking the model 
for recompilation. Returns the assigned material index.&]
[s3; &]
[s4; &]
[s5;:Upp`:`:ModelGL`:`:AddPlane`(const Rectf`&`,int64`): ModelGL[@(0.0.255) `&] 
[* AddPlane]([@(0.0.255) const] Rectf[@(0.0.255) `&] [*@3 r], [@(0.128.128) int64] 
[*@3 tid] [@(0.0.255) `=] [@3 0])&]
[s2;%% Procedurally generates and appends a flat 2D rectangular plane 
directly to the 3D model geometry using the specified rectangle 
[%-*@3 r] and optional texture identifier [%-*@3 tid]. Returns `*this 
for method chaining.&]
[s3; &]
[s4; &]
[s5;:Upp`:`:ModelGL`:`:AddBox`(const Box3D`&`,int64`): ModelGL[@(0.0.255) `&] 
[* AddBox]([@(0.0.255) const] Box3D[@(0.0.255) `&] [*@3 box], [@(0.128.128) int64] 
[*@3 tid] [@(0.0.255) `=] [@3 0])&]
[s2;%% Procedurally generates and appends a 3D box defined by spatial 
bounds [%-*@3 box], optionally mapping it to texture identifier 
[%-*@3 tid]. Returns `*this for method chaining.&]
[s3; &]
[s4; &]
[s5;:Upp`:`:ModelGL`:`:AddSphere`(float`,int`,int`,int64`): ModelGL[@(0.0.255) `&] 
[* AddSphere]([@(0.0.255) float] [*@3 radius], [@(0.0.255) int] [*@3 slices] 
[@(0.0.255) `=] [@3 32], [@(0.0.255) int] [*@3 stacks] [@(0.0.255) `=] 
[@3 16], [@(0.128.128) int64] [*@3 tid] [@(0.0.255) `=] [@3 0])&]
[s2;%% Procedurally generates and appends a sphere of given [%-*@3 radius] 
tessellated into horizontal [%-*@3 stacks] and vertical [%-*@3 slices], 
mapped to texture [%-*@3 tid]. Returns `*this for method chaining.&]
[s3; &]
[s4; &]
[s5;:Upp`:`:ModelGL`:`:ComputeBounds`(`)const: Box3D [* ComputeBounds]() 
[@(0.0.255) const]&]
[s2;%% Calculates, caches, and returns the axis`-aligned bounding 
box that tightly encloses all vertices in the model (or Null 
if empty).&]
[s3; &]
[s4; &]
[s5;:Upp`:`:ModelGL`:`:SyncBvh`(`)const: [@(0.0.255) void] [* SyncBvh]() 
[@(0.0.255) const]&]
[s2;%% Ensures the internal [^topic`:`/`/SculptorCtrl`/src`/Upp`_SculptorCtrl`_ModelGL`_en`-us`#Upp`:`:ModelGL`:`:bvh^ b
vh] acceleration structure is up to date with [^topic`:`/`/SculptorCtrl`/src`/Upp`_SculptorCtrl`_ModelGL`_en`-us`#Upp`:`:ModelGL`:`:vertices^ v
ertices] and [^topic`:`/`/SculptorCtrl`/src`/Upp`_SculptorCtrl`_ModelGL`_en`-us`#Upp`:`:ModelGL`:`:triangles^ t
riangles], rebuilding it if dirty or out of sync.&]
[s3; &]
[s4; &]
[s5;:Upp`:`:ModelGL`:`:InvalidateBvh`(`): [@(0.0.255) void] [* InvalidateBvh]()&]
[s2;%% Marks the internal [^topic`:`/`/SculptorCtrl`/src`/Upp`_SculptorCtrl`_ModelGL`_en`-us`#Upp`:`:ModelGL`:`:bvh^ b
vh] acceleration structure and cached [C@5 bounds] as dirty so 
they will be rebuilt prior to the next query.&]
[s3; &]
[s4; &]
[s5;:Upp`:`:ModelGL`:`:Intersect`(const Ray3D`&`,bool`)const: Hit 
[* Intersect]([@(0.0.255) const] Ray3D[@(0.0.255) `&] [*@3 ray], [@(0.0.255) bool] 
[*@3 backface] [@(0.0.255) `=] [@(0.0.255) false]) [@(0.0.255) const]&]
[s2;%% Tests intersection of [%-*@3 ray] against the model`'s triangles 
in local space. Culls back`-facing triangles when [%-*@3 backface] 
is false. Returns the closest [^topic`:`/`/Xform3D`/src`/Upp`_Ray3D`_en`-us`#Upp`:`:Ray3`_`:`:Hit^ R
ay3D`::Hit] (with interpolated surface normal and triangle index), 
or Null if ray is Null, the mesh is empty, or no triangle is 
hit.&]
[s3; &]
[s4; &]
[s5;:Upp`:`:ModelGL`:`:Intersect`(const Ray3D`&`,const MatrixGL`&`,bool`)const: Hit 
[* Intersect]([@(0.0.255) const] Ray3D[@(0.0.255) `&] [*@3 ray], [@(0.0.255) const] 
MatrixGL[@(0.0.255) `&] [*@3 transform], [@(0.0.255) bool] [*@3 backface] 
[@(0.0.255) `=] [@(0.0.255) false]) [@(0.0.255) const]&]
[s2;%% Tests intersection of [%-*@3 ray] against the model transformed 
by [%-*@3 transform]. Culls back`-facing triangles when [%-*@3 backface] 
is false. Returns the closest [^topic`:`/`/Xform3D`/src`/Upp`_Ray3D`_en`-us`#Upp`:`:Ray3`_`:`:Hit^ R
ay3D`::Hit] in world space, or Null if ray is Null, transform 
is non`-invertible, the mesh is empty, or no triangle is hit.&]
[s3; &]
[s4; &]
[s5;:Upp`:`:ModelGL`:`:HitTest`(const Ray3D`&`,bool`)const: [@(0.0.255) bool] 
[* HitTest]([@(0.0.255) const] Ray3D[@(0.0.255) `&] [*@3 ray], [@(0.0.255) bool] 
[*@3 backface] [@(0.0.255) `=] [@(0.0.255) false]) [@(0.0.255) const]&]
[s2;%% Checks whether [%-*@3 ray] intersects any triangle of the model 
in local space, respecting [%-*@3 backface] culling. Returns true 
on hit, or false if ray is Null, the mesh is empty, or no triangle 
is hit.&]
[s3; &]
[s4; &]
[s5;:Upp`:`:ModelGL`:`:HitTest`(const Ray3D`&`,const MatrixGL`&`,bool`)const: [@(0.0.255) b
ool] [* HitTest]([@(0.0.255) const] Ray3D[@(0.0.255) `&] [*@3 ray], [@(0.0.255) const] 
MatrixGL[@(0.0.255) `&] [*@3 transform], [@(0.0.255) bool] [*@3 backface] 
[@(0.0.255) `=] [@(0.0.255) false]) [@(0.0.255) const]&]
[s2;%% Checks whether [%-*@3 ray] intersects any triangle of the model 
transformed by [%-*@3 transform], respecting [%-*@3 backface] culling. 
Returns true on hit, or false if ray is Null, transform is non`-invertible, 
the mesh is empty, or no triangle is hit.&]
[s3; &]
[s4; &]
[s5;:Upp`:`:ModelGL`:`:Normalize`(float`): [@(0.0.255) void] [* Normalize]([@(0.0.255) floa
t] [*@3 target] [@(0.0.255) `=] [@3 1.0f])&]
[s2;%% Centers the entire mesh geometry around the origin (0, 0, 
0) and scales it uniformly so that its bounding sphere radius 
matches [%-*@3 target].&]
[s3; &]
[s4; &]
[s5;:Upp`:`:ModelGL`:`:GetVAO`(`): GLuint [* GetVAO]()&]
[s2;%% Returns the OpenGL Vertex Array Object (VAO) handle for rendering 
the model`'s triangles in the currently active OpenGL context, 
creating and caching it on demand.&]
[s3; &]
[s4; &]
[s5;:Upp`:`:ModelGL`:`:GetEdgeVAO`(`): GLuint [* GetEdgeVAO]()&]
[s2;%% Returns the OpenGL Vertex Array Object (VAO) handle for rendering 
the model`'s wireframe edges in the currently active OpenGL context, 
creating and caching it on demand.&]
[s3; &]
[s4; &]
[s5;:Upp`:`:ModelGL`:`:Compile`(`): [@(0.0.255) void] [* Compile]()&]
[s2;%% Uploads any pending textures to the GPU texture cache (unpremultiplying 
translucent alpha textures automatically), sorts triangles into 
opaque and transparent material/texture batches, and uploads 
vertex, triangle index, and edge index buffers ([C^topic`:`/`/SculptorCtrl`/src`/Upp`_SculptorCtrl`_ModelGL`_en`-us`#Upp`:`:ModelGL`:`:vertexbuffer^ v
ertexbuffer], [C^topic`:`/`/SculptorCtrl`/src`/Upp`_SculptorCtrl`_ModelGL`_en`-us`#Upp`:`:ModelGL`:`:indexbuffer^ i
ndexbuffer], [C^topic`:`/`/SculptorCtrl`/src`/Upp`_SculptorCtrl`_ModelGL`_en`-us`#Upp`:`:ModelGL`:`:edgebuffer^ e
dgebuffer]).&]
[s3; &]
[s3; ]]