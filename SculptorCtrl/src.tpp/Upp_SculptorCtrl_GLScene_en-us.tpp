topic "GLScene";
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
[ {{10000@(113.42.0) [s0;%% [*@7;4 GLScene]]}}&]
[s3; &]
[s1;:Upp`:`:GLScene: [@(0.0.255)3 class][3  ][*3 GLScene]&]
[s2;%% This class manages the active OpenGL rendering context, state 
machine, and command submission pipeline. Passed directly into 
the [^topic`:`/`/SculptorCtrl`/src`/Upp`_SculptorCtrl`_en`-us`#Upp`:`:SculptorCtrl`:`:Render`(GLScene`&`)^ R
ender()] hook, GLScene provides methods for camera projections, 
transformation matrices, lighting configuration, ray picking, 
and drawing operations.&]
[s0; &]
[ {{10000F(128)G(128)@1 [s0; [* Enumerators]]}}&]
[s3; &]
[s5;:Upp`:`:GLScene`:`:Overlay: [@(0.0.255) enum class] [* Overlay]&]
[s2;%% This scoped enumeration defines the anchoring behavior for 
image overlays. It determines which point of the provided 2D 
image aligns with the specified target coordinate, allowing for 
flexible positioning of UI elements and dynamic 3D tags. Available 
enumerators are as follows: [*C@5 Overlay`::TopLeft, Overlay`::TopCenter, 
Overlay`::TopRight, Overlay`::Center, Overlay`::BottomLeft, Overlay`::BottomCenter, 
Overlay`::BottomRight]&]
[s0; &]
[ {{10000F(128)G(128)@1 [s0;%% [* Constructor detail]]}}&]
[s3; &]
[s5;:Upp`:`:GLScene`:`:GLScene`(GLPipeline`&`): [* GLScene](GLPipeline[@(0.0.255) `&] 
[*@3 pipeline])&]
[s2;%% Initializes a new GLScene instance bound to the provided underlying 
GLPipeline.&]
[s3; &]
[ {{10000F(128)G(128)@1 [s0;%% [* Public Method List]]}}&]
[s3; &]
[s5;:Upp`:`:GLScene`:`:GetSize`(`)const: Size [* GetSize]() [@(0.0.255) const]&]
[s2;%% Returns the active viewport dimensions in pixels, matching 
[C^topic`:`/`/CtrlCore`/src`/Ctrl`_en`-us`#Ctrl`:`:GetSize`(`)const^ Ctrl`::GetSize()] 
in GUI mode and the offscreen target size during [C^topic`:`/`/SculptorCtrl`/src`/Upp`_SculptorCtrl`_en`-us`#Upp`:`:SculptorCtrl`:`:RenderToImage`(Size`,bool`,int`,int`)^ R
enderToImage()] / [C^topic`:`/`/SculptorCtrl`/src`/Upp`_SculptorCtrl`_en`-us`#Upp`:`:SculptorCtrl`:`:RenderToPrintImage`(double`,double`,int`,bool`,int`,int`)^ R
enderToPrintImage()].&]
[s3; &]
[s4; &]
[s5;:Upp`:`:GLScene`:`:Cull`(bool`): GLScene[@(0.0.255) `&] [* Cull]([@(0.0.255) bool] 
[*@3 b] [@(0.0.255) `=] [@(0.0.255) true])&]
[s2;%% Toggles backface culling to skip triangles facing away from 
the camera. Enabled by default. Returns `*this for method chaining.&]
[s3; &]
[s4; &]
[s5;:Upp`:`:GLScene`:`:IsCulling`(`)const: [@(0.0.255) bool] [* IsCulling]() 
[@(0.0.255) const]&]
[s2;%% Returns true if backface culling is enabled.&]
[s3; &]
[s4; &]
[s5;:Upp`:`:GLScene`:`:Wireframe`(bool`): GLScene[@(0.0.255) `&] [* Wireframe]([@(0.0.255) b
ool] [*@3 b] [@(0.0.255) `=] [@(0.0.255) true])&]
[s2;%% Toggles wireframe overlay rendering mode. Disabled by default. 
Returns `*this for method chaining.&]
[s3; &]
[s4; &]
[s5;:Upp`:`:GLScene`:`:IsWireFrame`(`)const: [@(0.0.255) bool] [* IsWireFrame]() 
[@(0.0.255) const]&]
[s2;%% Returns true if wireframe overlay rendering mode is enabled.&]
[s3; &]
[s4; &]
[s5;:Upp`:`:GLScene`:`:QuadWireframe`(bool`): GLScene[@(0.0.255) `&] 
[* QuadWireframe]([@(0.0.255) bool] [*@3 b] [@(0.0.255) `=] [@(0.0.255) true])&]
[s2;%% Toggles polygon/quad edge wireframe mode. When enabled alongside 
[^topic`:`/`/SculptorCtrl`/src`/Upp`_SculptorCtrl`_GLScene`_en`-us`#Upp`:`:GLScene`:`:Wireframe`(bool`)^ W
ireframe(true)] on a [^topic`:`/`/SculptorCtrl`/src`/Upp`_SculptorCtrl`_ModelGL`_en`-us`#Upp`:`:ModelGL^ M
odelGL] with stored edges ([^topic`:`/`/SculptorCtrl`/src`/Upp`_SculptorCtrl`_ModelGL`_en`-us`#Upp`:`:ModelGL`:`:HasEdges`(`)const^ M
odelGL`::HasEdges()]), draws clean quad and polygon outlines from 
the model`'s edge buffer instead of internal triangulation diagonals. 
Disabled by default. Returns `*this for method chaining.&]
[s3; &]
[s4; &]
[s5;:Upp`:`:GLScene`:`:IsQuadWireframe`(`)const: [@(0.0.255) bool] 
[* IsQuadWireframe]() [@(0.0.255) const]&]
[s2;%% Returns true if polygon/quad edge wireframe rendering mode 
is enabled.&]
[s3; &]
[s4; &]
[s5;:Upp`:`:GLScene`:`:Shading`(bool`): GLScene[@(0.0.255) `&] [* Shading]([@(0.0.255) bool
] [*@3 b] [@(0.0.255) `=] [@(0.0.255) true])&]
[s2;%% Toggles standard normal`-based directional lighting calculations. 
Enabled by default. Returns `*this for method chaining.&]
[s3; &]
[s4; &]
[s5;:Upp`:`:GLScene`:`:IsShading`(`)const: [@(0.0.255) bool] [* IsShading]() 
[@(0.0.255) const]&]
[s2;%% Returns true if standard normal`-based directional lighting 
calculations are enabled.&]
[s3; &]
[s4; &]
[s5;:Upp`:`:GLScene`:`:AlphaBlend`(bool`): GLScene[@(0.0.255) `&] [* AlphaBlend]([@(0.0.255) b
ool] [*@3 b] [@(0.0.255) `=] [@(0.0.255) true])&]
[s2;%% Toggles two`-pass Order`-Independent Transparency (OIT) blending 
mode for translucent surfaces. Disabled by default. Returns `*this 
for method chaining.&]
[s3; &]
[s4; &]
[s5;:Upp`:`:GLScene`:`:IsAlphaBlending`(`)const: [@(0.0.255) bool] 
[* IsAlphaBlending]() [@(0.0.255) const]&]
[s2;%% Returns true if translucent alpha blending mode for transparent 
or semi`-transparent surfaces is enabled.&]
[s3; &]
[s4; &]
[s5;:Upp`:`:GLScene`:`:Bilinear`(bool`): GLScene[@(0.0.255) `&] [* Bilinear]([@(0.0.255) bo
ol] [*@3 b] [@(0.0.255) `=] [@(0.0.255) true])&]
[s2;%% Toggles bilinear texture filtering for smooth texture magnification 
and minification. Disabled by default. Returns `*this for method 
chaining.&]
[s3; &]
[s4; &]
[s5;:Upp`:`:GLScene`:`:IsBilinear`(`)const: [@(0.0.255) bool] [* IsBilinear]() 
[@(0.0.255) const]&]
[s2;%% Returns true if bilinear texture filtering for smooth texture 
magnification and minification is enabled.&]
[s3; &]
[s4; &]
[s5;:Upp`:`:GLScene`:`:MipMap`(bool`): GLScene[@(0.0.255) `&] [* MipMap]([@(0.0.255) bool] 
[*@3 b] [@(0.0.255) `=] [@(0.0.255) true])&]
[s2;%% Toggles mipmap`-based texture minification filtering ([C@5 GL`_LINEAR`_MIPMAP`_LINEAR]). 
Disabled by default. Returns `*this for method chaining.&]
[s3; &]
[s4; &]
[s5;:Upp`:`:GLScene`:`:IsMipMapping`(`)const: [@(0.0.255) bool] [* IsMipMapping]() 
[@(0.0.255) const]&]
[s2;%% Returns true if mipmapping is enabled.&]
[s3; &]
[s4; &]
[s5;:Upp`:`:GLScene`:`:Perspective`(float`,float`,float`,float`): [@(0.0.255) void] 
[* Perspective]([@(0.0.255) float] [*@3 fov], [@(0.0.255) float] [*@3 aspectratio], 
[@(0.0.255) float] [*@3 znear], [@(0.0.255) float] [*@3 zfar])&]
[s2;%% Configures a perspective projection matrix. The field`-of`-view 
[%-*@3 fov] is specified in radians, [%-*@3 aspectratio] represents 
the viewport aspect ratio width`-to`-height, and [%-*@3 znear]/[%-*@3 zfar] 
define the depth clipping planes.&]
[s3; &]
[s4; &]
[s5;:Upp`:`:GLScene`:`:Orthographic`(const Rectf`&`,float`,float`): [@(0.0.255) void] 
[* Orthographic]([@(0.0.255) const] Rectf[@(0.0.255) `&] [*@3 view], 
[@(0.0.255) float] [*@3 znear], [@(0.0.255) float] [*@3 zfar])&]
[s2;%% Configures an orthographic projection matrix using view rectangle 
bounds [%-*@3 view] along with [%-*@3 znear] and [%-*@3 zfar] clipping 
planes.&]
[s3; &]
[s4; &]
[s5;:Upp`:`:GLScene`:`:Frustum`(const Rectf`&`,float`,float`): [@(0.0.255) void] 
[* Frustum]([@(0.0.255) const] Rectf[@(0.0.255) `&] [*@3 view], [@(0.0.255) float] 
[*@3 fnear], [@(0.0.255) float] [*@3 ffar])&]
[s2;%% Configures a perspective projection matrix using an asymmetric 
viewing frustum. The [%-*@3 view] rectangle defines the left, right, 
top, and bottom coordinates at the near clipping plane ([%-*@3 fnear]), 
while [%-*@3 ffar] defines the far depth clipping plane.&]
[s3; &]
[s4; &]
[s5;:Upp`:`:GLScene`:`:Isometric`(const Rectf`&`,float`,float`): [@(0.0.255) void] 
[* Isometric]([@(0.0.255) const] Rectf[@(0.0.255) `&] [*@3 view], [@(0.0.255) float] 
[*@3 fnear], [@(0.0.255) float] [*@3 ffar])&]
[s2;%% Configures a true isometric projection matrix. It establishes 
an orthographic viewing volume defined by [%-*@3 view], [%-*@3 fnear], 
and [%-*@3 ffar], and then automatically applies the precise mathematical 
rotations (45° around the Y`-axis and 35.264° around the X`-axis) 
required to achieve a classic 2.5D isometric perspective.&]
[s3;%% &]
[s4; &]
[s5;:Upp`:`:GLScene`:`:Isometric`(float`,float`,float`,float`): [@(0.0.255) void] 
[* Isometric]([@(0.0.255) float] [*@3 zoom], [@(0.0.255) float] [*@3 aspectratio], 
[@(0.0.255) float] [*@3 fnear], [@(0.0.255) float] [*@3 ffar])&]
[s2;%% A convenience overload for configuring an isometric projection 
matrix. It automatically calculates the orthographic view bounds 
using the provided [%-*@3 zoom] scale and viewport [%-*@3 aspectratio], 
alongside the [%-*@3 fnear] and [%-*@3 ffar] depth clipping planes.&]
[s3; &]
[s4; &]
[s5;:Upp`:`:GLScene`:`:LookAt`(const Point3D`&`,const Point3D`&`,const Point3D`&`): [@(0.0.255) v
oid] [* LookAt]([@(0.0.255) const] Point3D[@(0.0.255) `&] [*@3 eye], 
[@(0.0.255) const] Point3D[@(0.0.255) `&] [*@3 center], [@(0.0.255) const] 
Point3D[@(0.0.255) `&] [*@3 up])&]
[s2;%% Configures the camera view matrix, positioning the camera 
at [%-*@3 eye], aiming it toward [%-*@3 center], and orienting its 
upward vertical axis along vector [%-*@3 up].&]
[s3; &]
[s4; &]
[s5;:Upp`:`:GLScene`:`:PushMatrix`(`): [@(0.0.255) void] [* PushMatrix]()&]
[s2;%% Duplicates the top matrix on the internal matrix stack and 
pushes it to the top.&]
[s3; &]
[s4; &]
[s5;:Upp`:`:GLScene`:`:PopMatrix`(`): [@(0.0.255) void] [* PopMatrix]()&]
[s2;%% Removes the top transformation matrix from the stack, restoring 
the previous state.&]
[s3; &]
[s4; &]
[s5;:Upp`:`:GLScene`:`:Identity`(`): GLScene[@(0.0.255) `&] [* Identity]()&]
[s2;%% Resets the active modelview and view matrices to identity 
matrices. Returns `*this for method chaining.&]
[s3; &]
[s4; &]
[s5;:Upp`:`:GLScene`:`:Translate`(float`,float`,float`): GLScene[@(0.0.255) `&] 
[* Translate]([@(0.0.255) float] [*@3 x], [@(0.0.255) float] [*@3 y], [@(0.0.255) float] 
[*@3 z])&]
[s5;:Upp`:`:GLScene`:`:Translate`(const Point3D`&`): GLScene[@(0.0.255) `&] 
[* Translate]([@(0.0.255) const] Point3D[@(0.0.255) `&] [*@3 p])&]
[s2;%% Shifts the geometry along the active coordinate axes by [%-*@3 x], 
[%-*@3 y], and [%-*@3 z], or by [%-*@3 p]. If called after a Rotate, 
the translation occurs along the newly rotated local axes. Returns 
`*this for method chaining.&]
[s3; &]
[s4; &]
[s5;:Upp`:`:GLScene`:`:Rotate`(float`,float`,float`): GLScene[@(0.0.255) `&] 
[* Rotate]([@(0.0.255) float] [*@3 rx], [@(0.0.255) float] [*@3 ry], [@(0.0.255) float] 
[*@3 rz])&]
[s5;:Upp`:`:GLScene`:`:Rotate`(const Point3D`&`): GLScene[@(0.0.255) `&] 
[* Rotate]([@(0.0.255) const] Point3D[@(0.0.255) `&] [*@3 p])&]
[s2;%% Applies a 3D Euler rotation to the geometry. The angles [%-*@3 rx], 
[%-*@3 ry], and [%-*@3 rz], or [%-*@3 p], must be provided in radians 
and are applied in Z`-Y`-X order. To achieve custom rotation 
orders, apply separate sequential Rotate() calls. Returns `*this 
for method chaining.&]
[s3; &]
[s4; &]
[s5;:Upp`:`:GLScene`:`:Rotate`(const Quaternion`&`): GLScene[@(0.0.255) `&] 
[* Rotate]([@(0.0.255) const] Quaternion[@(0.0.255) `&] [*@3 q])&]
[s2;%% Applies a 3D rotation to the geometry. The quaternion [%-*@3 q] 
must be normalized. Unlike sequential axis rotations, this applies 
a single, direct transformation around an arbitrary 3D axis, 
completely avoiding gimbal lock. Returns `*this for method chaining.&]
[s3; &]
[s4; &]
[s5;:Upp`:`:GLScene`:`:Scale`(float`,float`,float`): GLScene[@(0.0.255) `&] 
[* Scale]([@(0.0.255) float] [*@3 sx], [@(0.0.255) float] [*@3 sy], [@(0.0.255) float] 
[*@3 sz])&]
[s5;:Upp`:`:GLScene`:`:Scale`(const Point3D`&`): GLScene[@(0.0.255) `&] 
[* Scale]([@(0.0.255) const] Point3D[@(0.0.255) `&] [*@3 p])&]
[s2;%% Applies non`-uniform scaling to stretch or shrink geometry 
independently along the local X, Y, and Z axes. Returns `*this 
for method chaining.&]
[s3; &]
[s4; &]
[s5;:Upp`:`:GLScene`:`:Scale`(float`): GLScene[@(0.0.255) `&] [* Scale]([@(0.0.255) float] 
[*@3 scale])&]
[s2;%% Uniform scaling overload applying scalar [%-*@3 scale] equally 
across all three axes to resize an object without distorting 
its proportions. Returns `*this for method chaining.&]
[s3; &]
[s4; &]
[s5;:Upp`:`:GLScene`:`:SetLight`(const Point3D`&`,const RGBA`&`): [@(0.0.255) void] 
[* SetLight]([@(0.0.255) const] Point3D[@(0.0.255) `&] [*@3 dir], [@(0.0.255) const] 
RGBA[@(0.0.255) `&] [*@3 color])&]
[s2;%% Clears all existing light sources and establishes a single 
directional light with normalized [%-*@3 dir] vector and light 
[%-*@3 color].&]
[s3; &]
[s4; &]
[s5;:Upp`:`:GLScene`:`:AddLight`(const Point3D`&`,const RGBA`&`): GLScene[@(0.0.255) `&
] [* AddLight]([@(0.0.255) const] Point3D[@(0.0.255) `&] [*@3 dir], [@(0.0.255) const] 
RGBA[@(0.0.255) `&] [*@3 color])&]
[s2;%% Appends an additional directional light source (up to 32 active 
lights) with [%-*@3 dir] and [%-*@3 color]. Returns `*this for method 
chaining.&]
[s3; &]
[s4; &]
[s5;:Upp`:`:GLScene`:`:ClearLights`(`): [@(0.0.255) void] [* ClearLights]()&]
[s2;%% Removes all registered directional light sources from the 
scene.&]
[s3; &]
[s4; &]
[s5;:Upp`:`:GLScene`:`:AddOverlay`(const Point`&`,const Image`&`,Overlay`,float`): GL
Scene[@(0.0.255) `&] [* AddOverlay]([@(0.0.255) const] Point[@(0.0.255) `&] 
[*@3 pos], [@(0.0.255) const] Image[@(0.0.255) `&] [*@3 img], Overlay 
[*@3 align] [@(0.0.255) `=] Overlay`::TopLeft, [@(0.0.255) float] [*@3 z] 
[@(0.0.255) `=] [@(0.0.255) `-][@3 1e9f])&]
[s5;:Upp`:`:GLScene`:`:AddOverlay`(int`,int`,const Image`&`,Overlay`,float`): GLScene
[@(0.0.255) `&] [* AddOverlay]([@(0.0.255) int] [*@3 x], [@(0.0.255) int] 
[*@3 y], [@(0.0.255) const] Image[@(0.0.255) `&] [*@3 img], Overlay [*@3 align] 
[@(0.0.255) `=] Overlay`::TopLeft, [@(0.0.255) float] [*@3 z] [@(0.0.255) `=] 
[@(0.0.255) `-][@3 1e9f])&]
[s2;%% Appends a 2D image overlay to the rendering pipeline at the 
specified screen`-space pixel coordinates ([%-*@3 pos] or [%-*@3 x], 
[%-*@3 y]). The [%-*@3 align] parameter dictates how [%-*@3 img] is anchored 
relative to that coordinate, defaulting to [C@5 Overlay`::TopLeft]. 
The [%-*@3 z] depth parameter is clamped to `[`-1.0f, 1.0f`] in normalized 
device coordinates; its default value of [C@5 `-1e9f] maps to the 
near`-clip plane ([C@5 `-1.0f]), ensuring HUD elements draw on 
top of the 3D scene. Queued overlays are depth`-sorted back`-to`-front 
before rendering. Returns `*this for method chaining. See also 
[^topic`:`/`/SculptorCtrl`/src`/Upp`_SculptorCtrl`_GLScene`_en`-us`#Upp`:`:GLScene`:`:Overlay^ O
verlay] enumerators.&]
[s3; &]
[s4; &]
[s5;:Upp`:`:GLScene`:`:AddOverlay`(const Point3D`&`,Size`,const Image`&`,Overlay`,bool`): G
LScene[@(0.0.255) `&] [* AddOverlay]([@(0.0.255) const] Point3D[@(0.0.255) `&] 
[*@3 pos], Size [*@3 viewsize], [@(0.0.255) const] Image[@(0.0.255) `&] 
[*@3 img], Overlay [*@3 align] [@(0.0.255) `=] Overlay`::Center, [@(0.0.255) bool] 
[*@3 ztest] [@(0.0.255) `=] [@(0.0.255) true])&]
[s5;:Upp`:`:GLScene`:`:AddOverlay`(float`,float`,float`,Size`,const Image`&`,Overlay`,bool`): G
LScene[@(0.0.255) `&] [* AddOverlay]([@(0.0.255) float] [*@3 x], [@(0.0.255) float] 
[*@3 y], [@(0.0.255) float] [*@3 z], Size [*@3 viewsize], [@(0.0.255) const] 
Image[@(0.0.255) `&] [*@3 img], Overlay [*@3 align] [@(0.0.255) `=] Overlay`::Center, 
[@(0.0.255) bool] [*@3 ztest] [@(0.0.255) `=] [@(0.0.255) true])&]
[s5;:Upp`:`:GLScene`:`:AddOverlay`(const Point3D`&`,const Image`&`,Overlay`,bool`): GL
Scene[@(0.0.255) `&] [* AddOverlay]([@(0.0.255) const] Point3D[@(0.0.255) `&] 
[*@3 pos], [@(0.0.255) const] Image[@(0.0.255) `&] [*@3 img], Overlay 
[*@3 align] [@(0.0.255) `=] Overlay`::Center, [@(0.0.255) bool] [*@3 ztest] 
[@(0.0.255) `=] [@(0.0.255) true])&]
[s2;%% Projects a 3D local`-space coordinate ([%-*@3 pos] or [%-*@3 x], 
[%-*@3 y], [%-*@3 z]) into 2D screen space using the active modelview 
and projection matrices and anchors [%-*@3 img] to that position. 
The third overload automatically uses the scene`'s current viewport 
size ([^topic`:`/`/SculptorCtrl`/src`/Upp`_SculptorCtrl`_GLScene`_en`-us`#Upp`:`:GLScene`:`:GetSize`(`)const^ G
etSize()]). Points outside the view frustum or behind the camera 
are discarded. When [%-*@3 ztest] is true, the overlay is depth`-tested 
against 3D scene geometry with a slight forward bias to prevent 
z`-fighting; when false, it is placed on the near plane so it 
always draws on top. Returns `*this for method chaining. See also 
[^topic`:`/`/SculptorCtrl`/src`/Upp`_SculptorCtrl`_GLScene`_en`-us`#Upp`:`:GLScene`:`:Overlay^ O
verlay] enumerators.&]
[s3; &]
[s4; &]
[s5;:Upp`:`:GLScene`:`:ClearOverlays`(`): [@(0.0.255) void] [* ClearOverlays]()&]
[s2;%% Removes all queued overlays.&]
[s3; &]
[s4; &]
[s5;:Upp`:`:GLScene`:`:ScreenToRay`(Point`,Size`,const MatrixGL`&`,const MatrixGL`&`): [@(0.0.255) s
tatic] Ray3D [* ScreenToRay](Point [*@3 p], Size [*@3 viewsize], [@(0.0.255) const] 
MatrixGL[@(0.0.255) `&] [*@3 projection], [@(0.0.255) const] MatrixGL[@(0.0.255) `&] 
[*@3 modelview])&]
[s2;%% Unprojects 2D viewport coordinates [%-*@3 p] within [%-*@3 viewsize] 
into a normalized 3D [^topic`:`/`/Xform3D`/src`/Upp`_Ray3D`_en`-us`#Upp`:`:Ray3`_^ R
ay3D] using the given [%-*@3 projection] and [%-*@3 modelview] matrices. 
Returns Null if [%-*@3 viewsize] is empty or the combined matrix 
is non`-invertible.&]
[s3; &]
[s4; &]
[s5;:Upp`:`:GLScene`:`:ScreenToRay`(Point`,Size`)const: Ray3D [* ScreenToRay](Point 
[*@3 p], Size [*@3 viewsize]) [@(0.0.255) const]&]
[s2;%% Unprojects 2D viewport coordinates [%-*@3 p] within [%-*@3 viewsize] 
into a normalized 3D [^topic`:`/`/Xform3D`/src`/Upp`_Ray3D`_en`-us`#Upp`:`:Ray3`_^ R
ay3D] using the scene`'s current projection and modelview matrices. 
Returns Null if [%-*@3 viewsize] is empty or the combined matrix 
is non`-invertible.&]
[s3; &]
[s4; &]
[s5;:Upp`:`:GLScene`:`:Pick`(Point`,Size`,const ModelGL`&`,bool`)const: Hit 
[* Pick](Point [*@3 p], Size [*@3 viewsize], [@(0.0.255) const] ModelGL[@(0.0.255) `&] 
[*@3 model], [@(0.0.255) bool] [*@3 backface] [@(0.0.255) `=] [@(0.0.255) false]) 
[@(0.0.255) const]&]
[s2;%% Tests intersection of a ray cast from viewport coordinates 
[%-*@3 p] (within [%-*@3 viewsize]) against [%-*@3 model] in its current 
coordinate space. Culls back`-facing triangles when [%-*@3 backface] 
is false. Returns the closest [^topic`:`/`/Xform3D`/src`/Upp`_Ray3D`_en`-us`#Upp`:`:Ray3`_`:`:Hit^ R
ay3D`::Hit], or Null on miss.&]
[s3; &]
[s4; &]
[s5;:Upp`:`:GLScene`:`:Pick`(Point`,Size`,const ModelGL`&`,const MatrixGL`&`,bool`)const: H
it [* Pick](Point [*@3 p], Size [*@3 viewsize], [@(0.0.255) const] ModelGL[@(0.0.255) `&] 
[*@3 model], [@(0.0.255) const] MatrixGL[@(0.0.255) `&] [*@3 transform], 
[@(0.0.255) bool] [*@3 backface] [@(0.0.255) `=] [@(0.0.255) false]) 
[@(0.0.255) const]&]
[s2;%% Tests intersection of a ray cast from viewport coordinates 
[%-*@3 p] (within [%-*@3 viewsize]) against [%-*@3 model] transformed 
by [%-*@3 transform]. Culls back`-facing triangles when [%-*@3 backface] 
is false. Returns the closest [^topic`:`/`/Xform3D`/src`/Upp`_Ray3D`_en`-us`#Upp`:`:Ray3`_`:`:Hit^ R
ay3D`::Hit] in world space, or Null if transform is non`-invertible 
or no triangle is hit.&]
[s3; &]
[s4; &]
[s5;:Upp`:`:GLScene`:`:HitTest`(Point`,Size`,const ModelGL`&`,bool`)const: [@(0.0.255) b
ool] [* HitTest](Point [*@3 p], Size [*@3 viewsize], [@(0.0.255) const] 
ModelGL[@(0.0.255) `&] [*@3 model], [@(0.0.255) bool] [*@3 backface] 
[@(0.0.255) `=] [@(0.0.255) false]) [@(0.0.255) const]&]
[s2;%% Checks whether a ray cast from viewport coordinates [%-*@3 p] 
(within [%-*@3 viewsize]) intersects any triangle of [%-*@3 model], 
respecting [%-*@3 backface] culling. Returns true on hit, or false 
on miss.&]
[s3; &]
[s4; &]
[s5;:Upp`:`:GLScene`:`:HitTest`(Point`,Size`,const ModelGL`&`,const MatrixGL`&`,bool`)const: [@(0.0.255) b
ool] [* HitTest](Point [*@3 p], Size [*@3 viewsize], [@(0.0.255) const] 
ModelGL[@(0.0.255) `&] [*@3 model], [@(0.0.255) const] MatrixGL[@(0.0.255) `&] 
[*@3 transform], [@(0.0.255) bool] [*@3 backface] [@(0.0.255) `=] [@(0.0.255) false]) 
[@(0.0.255) const]&]
[s2;%% Checks whether a ray cast from viewport coordinates [%-*@3 p] 
(within [%-*@3 viewsize]) intersects any triangle of [%-*@3 model] 
transformed by [%-*@3 transform], respecting [%-*@3 backface] culling. 
Returns true on hit, or false if transform is non`-invertible 
or no triangle is hit.&]
[s3; &]
[s4; &]
[s5;:Upp`:`:GLScene`:`:Uniform`(const String`&`,float`): [@(0.0.255) void] 
[* Uniform]([@(0.0.255) const] String[@(0.0.255) `&] [*@3 name], [@(0.0.255) float] 
[*@3 v])&]
[s2;%% Passes a floating`-point uniform value [%-*@3 v] to the currently 
active custom shader (and post`-processing shader) under the 
specified uniform [%-*@3 name].&]
[s3; &]
[s4; &]
[s5;:Upp`:`:GLScene`:`:Uniform`(const String`&`,const Point3D`&`): [@(0.0.255) void] 
[* Uniform]([@(0.0.255) const] String[@(0.0.255) `&] [*@3 name], [@(0.0.255) const] 
Point3D[@(0.0.255) `&] [*@3 v])&]
[s2;%% Passes a 3D vector uniform value [%-*@3 v] to the currently 
active custom shader (and post`-processing shader) under the 
specified uniform [%-*@3 name].&]
[s3; &]
[s4; &]
[s5;:Upp`:`:GLScene`:`:Uniform`(const String`&`,const RGBA`&`): [@(0.0.255) void] 
[* Uniform]([@(0.0.255) const] String[@(0.0.255) `&] [*@3 name], [@(0.0.255) const] 
RGBA[@(0.0.255) `&] [*@3 v])&]
[s2;%% Passes an RGBA color uniform value [%-*@3 v] (converted to a 
normalized [C@5 vec4]) to the currently active custom shader (and 
post`-processing shader) under the specified uniform [%-*@3 name].&]
[s3; &]
[s4; &]
[s5;:Upp`:`:GLScene`:`:UseShader`(const String`&`): [@(0.0.255) void] 
[* UseShader]([@(0.0.255) const] String[@(0.0.255) `&] [*@3 name])&]
[s2;%% Binds the registered custom shader program identified by [%-*@3 name] 
for subsequent rendering calls. Pass a Null or empty string to 
revert to the default shader pipeline.&]
[s3; &]
[s4; &]
[s5;:Upp`:`:GLScene`:`:DepthBias`(int`): GLScene[@(0.0.255) `&] [* DepthBias]([@(0.0.255) i
nt] [*@3 bias] [@(0.0.255) `=] [@3 1])&]
[s2;%% Sets a non`-negative depth bias level ([%-*@3 bias], clamped to 
at least [C 0]) applied during solid and wireframe passes via 
[C glPolygonOffset] and [C glDepthRange] to prevent z`-fighting 
on coplanar geometry or overlays. Returns `*this for method chaining.&]
[s3; &]
[s4; &]
[s5;:Upp`:`:GLScene`:`:GetDepthBias`(`)const: [@(0.0.255) int] [* GetDepthBias]() 
[@(0.0.255) const]&]
[s2;%% Returns the active depth bias level.&]
[s3; &]
[s4; &]
[s5;:Upp`:`:GLScene`:`:ClearBuffer`(const RGBA`&`): [@(0.0.255) void] 
[* ClearBuffer]([@(0.0.255) const] RGBA[@(0.0.255) `&] [*@3 paper] [@(0.0.255) `=] 
RGBAZero())&]
[s2;%% Clears the active color, depth, and stencil buffers, setting 
the background clear color to [%-*@3 paper].&]
[s3; &]
[s4; &]
[s5;:Upp`:`:GLScene`:`:Render`(ModelGL`&`): [@(0.0.255) void] [* Render](ModelGL[@(0.0.255) `&
] [*@3 model])&]
[s2;%% Compiles [%-*@3 model] if necessary and submits its batches for 
rendering using the current transformation matrices, lighting 
states, material properties, and active shader.&]
[s3; &]
[s4; &]
[s5;:Upp`:`:GLScene`:`:GetImage`(Size`): Image [* GetImage](Size [*@3 sz])&]
[s2;%% Captures a [%-*@3 sz]`-sized region starting at `(0, 0) from the 
currently bound OpenGL framebuffer via [C glReadPixels], flips 
rows vertically to U`+`+ top`-left orientation, sets alpha to [C 255], 
and returns the resulting [C Image] (or an empty [C Image] on OpenGL 
error).&]
[s3; &]
[s4; &]
[s5;:Upp`:`:GLScene`:`:Clear`(`): [@(0.0.255) void] [* Clear]()&]
[s2;%% Resets all scene transformation matrices, lights, overlays, 
custom uniform containers, depth bias, active shader, and state 
flags back to their default values.&]
[s3; &]
[s4; &]
[s5;:Upp`:`:GLScene`:`:Reset`(`): [@(0.0.255) void] [* Reset]()&]
[s2;%% Clears transient per`-frame containers (overlays, draw layers, 
matrix stack, and custom uniform values) while preserving registered 
lights, current matrices, and pipeline state flags.&]
[s3; &]
[ {{10000@(113.42.0) [s0;%% [*@7;4 GLScene`::Scope]]}}&]
[s3; &]
[s1;:Upp`:`:GLScene`:`:Scope: [@(0.0.255)3 class][3  ][*3 GLScene`::Scope][3  
][@(0.0.255)3 :][3  NoCopy]&]
[s2;%% RAII guard for [^topic`:`/`/SculptorCtrl`/src`/Upp`_SculptorCtrl`_GLScene`_en`-us`#Upp`:`:GLScene`:`:PushMatrix`(`)^ G
LScene`::PushMatrix()] and [^topic`:`/`/SculptorCtrl`/src`/Upp`_SculptorCtrl`_GLScene`_en`-us`#Upp`:`:GLScene`:`:PopMatrix`(`)^ G
LScene`::PopMatrix()] methods; pushes a matrix stack frame on 
construction (`Scope(GLScene`&)`), pops it on destruction so a 
frame`'s lifetime is scoped to the Scope object regardless of 
early return, break/continue, or exception.&]
[s3; &]
[s3; ]]
