topic "GLSL Reference";
[ $$0,0#00000000000000000000000000000000:Default]
[{_} 
[s0;b20;a20;pht300; [*G5 SculptorCtrl GLSL Shader `& Pipeline Technical 
Reference]&]
[s0;b20;a20;pht300; [*G4 Architectural Overview]&]
[s0;b20;t300; [G^topic`:`/`/SculptorCtrl`/src`/Upp`_SculptorCtrl`_en`-us`#Upp`:`:SculptorCtrl^2 S
culptorCtrl][G2  and its underlying engine (][G^topic`:`/`/SculptorCtrl`/src`/Upp`_SculptorCtrl`_GLScene`_en`-us`#Upp`:`:GLScene^2 G
LScene][G2 ) provide a state`-managed, high`-performance OpenGL 
rendering widget. The shader execution pipeline operates by consuming 
vertex arrays from ][G^topic`:`/`/SculptorCtrl`/src`/Upp`_SculptorCtrl`_ModelGL`_en`-us`#Upp`:`:ModelGL^2 M
odelGL][G2 , binding built`-in geometric, lighting, and material 
uniforms automatically, passing custom user uniforms, and managing 
multi`-pass rendering states (such as wireframe`-on`-shaded visualization 
and Order`-Independent Transparency). The complete specification 
of vertex attributes, built`-in uniforms, and user uniform containers 
is detailed below.]&]
[s0;H1;h(220)G2 &]
[s0;b20;a20;pht300; [*G4 1. Vertex Attributes]&]
[s0;b20;t300; [G2 The engine explicitly binds attribute locations 
(`0 through 3) during shader compilation, supporting both short 
and long attribute names:]&]
[ {{3333:3333:3334B20;A20;G(220)@(220.225.230) [s0; [G2 Name]]
:: [s0; [G2 Type]]
:: [s0; [G2 Description]]
::@2 [s0; [C@5$(245)2 aPos / position]]
:: [s0; [C@5$(245)2 vec3]]
:: [s0; [G2 Local object`-space vertex coordinate position (location 0).]]
:: [s0; [C@5$(245)2 aNorm / normal]]
:: [s0; [C@5$(245)2 vec3]]
:: [s0; [G2 Surface normal vector used for lighting and shading computations 
(location 1).]]
:: [s0; [C@5$(245)2 aTex / texcoord]]
:: [s0; [C@5$(245)2 vec2]]
:: [s0; [G2 Texture coordinate UV mapping values (location 2).]]
:: [s0; [C@5$(245)2 aCol / color]]
:: [s0; [C@5$(245)2 vec4]]
:: [s0; [G2 Per`-vertex normalized RGBA color data (location 3).]]}}&]
[s0;H1;h(220)G2 &]
[s0;b20;a20;pht300; [*G4 2. Built`-in Uniforms]&]
[s0;b20;t300; [G2 The engine automatically populates and binds the 
following uniform variables during every frame`'s ][G^topic`:`/`/SculptorCtrl`/src`/Upp`_SculptorCtrl`_en`-us`#Upp`:`:SculptorCtrl`:`:Render`(GLScene`&`)^2 R
ender()][G2  loop without requiring manual application intervention.]&]
[ {{3333:3333:3334B20;A20;G(220)@(220.225.230) [s0; [G2 Name]]
:: [s0; [G2 Type]]
:: [s0; [G2 Description]]
::@2 [s0; [C@5$(245)2 uModelView]]
:: [s0; [C@5$(245)2 mat4]]
:: [s0; [G2 Combined model transformation and camera view matrix.]]
:: [s0; [C@5$(245)2 uProjection]]
:: [s0; [C@5$(245)2 mat4]]
:: [s0; [G2 Camera projection matrix (perspective, orthographic, frustum, 
or isometric).]]
:: [s0; [C@5$(245)2 uNormalMatrix]]
:: [s0; [C@5$(245)2 mat4]]
:: [s0; [G2 Inverse`-transpose of the modelview matrix for accurate non`-uniform 
scale normal transformation.]]
:: [s0; [C@5$(245)2 uLightCount]]
:: [s0; [C@5$(245)2 int]]
:: [s0; [G2 Total number of active light sources currently registered 
in the scene (max 32).]]
:: [s0; [C@5$(245)2 uLightDir]]
:: [s0; [C@5$(245)2 vec3`[32`]]]
:: [s0; [G2 Array of normalized view`-space directional light vectors.]]
:: [s0; [C@5$(245)2 uLightCol]]
:: [s0; [C@5$(245)2 vec4`[32`]]]
:: [s0; [G2 Array of normalized RGBA light colors.]]
:: [s0; [C@5$(245)2 uUseTex]]
:: [s0; [C@5$(245)2 int]]
:: [s0; [G2 Flag indicating whether the active mesh batch has a bound 
texture (][C@5$(245)2 1][G2  or ][C@5$(245)2 0][G2 ).]]
:: [s0; [C@5$(245)2 uDrawWire]]
:: [s0; [C@5$(245)2 int]]
:: [s0; [G2 Pass indicator flag: ][C@5$(245)2 0][G2  for solid fill shading 
pass, ][C@5$(245)2 1][G2  for wireframe edge rendering pass.]]
:: [s0; [C@5$(245)2 uTex]]
:: [s0; [C@5$(245)2 sampler2D]]
:: [s0; [G2 Active 2D texture sampler used for model texturing, post`-processing, 
and HUD overlays.]]
:: [s0; [C@5$(245)2 uHasMaterial]]
:: [s0; [C@5$(245)2 int]]
:: [s0; [G2 Flag indicating whether the active batch references a valid 
][G^topic`:`/`/SculptorCtrl`/src`/Upp`_SculptorCtrl`_ModelGL`_en`-us`#Upp`:`:ModelGL`:`:Material^2 M
odelGL`::Material][G2  (][C@5$(245)2 1][G2  or ][C@5$(245)2 0][G2 ).]]
:: [s0; [C@5$(245)2 uMatAmbient]]
:: [s0; [C@5$(245)2 vec3]]
:: [s0; [G2 Normalized RGB ambient reflectance of the active material 
(defaults to ][C@5$(245)2 vec3(0.2, 0.2, 0.2)][G2 ).]]
:: [s0; [C@5$(245)2 uMatDiffuse]]
:: [s0; [C@5$(245)2 vec4]]
:: [s0; [G2 Normalized RGBA diffuse color and opacity of the active material 
(defaults to ][C@5$(245)2 vec4(1.0, 1.0, 1.0, 1.0)][G2 ).]]
:: [s0; [C@5$(245)2 uMatSpecular]]
:: [s0; [C@5$(245)2 vec3]]
:: [s0; [G2 Normalized RGB specular reflectance of the active material 
(defaults to ][C@5$(245)2 vec3(0.0, 0.0, 0.0)][G2 ).]]
:: [s0; [C@5$(245)2 uMatShininess]]
:: [s0; [C@5$(245)2 float]]
:: [s0; [G2 Specular exponent of the active material (defaults to ][C@5$(245)2 0.0][G2 ).]]
:: [s0; [C@5$(245)2 uMatAlpha]]
:: [s0; [C@5$(245)2 float]]
:: [s0; [G2 Opacity factor of the active material in range 0.0 to 1.0 
(defaults to ][C@5$(245)2 1.0][G2 ).]]
:: [s0; [C@5$(245)2 uMatIllum]]
:: [s0; [C@5$(245)2 int]]
:: [s0; [G2 Wavefront illumination model of the active material (][C@5$(245)2 0][G2  
unlit, ][C@5$(245)2 1][G2  diffuse`-only, ][C@5$(245)2 2][G2  Blinn`-Phong 
specular; defaults to ][C@5$(245)2 2][G2 ).]]}}&]
[s0;H1;h(220)G2 &]
[s0;b20;a20;pht300; [*G4 3. User Uniform Containers `& Post`-Processing]&]
[s0;b20;t300; [G2 Application developers can pass custom parameters 
from the application layer into active scene shaders and post`-processing 
shaders dynamically using ][G^topic`:`/`/SculptorCtrl`/src`/Upp`_SculptorCtrl`_GLScene`_en`-us`#Upp`:`:GLScene`:`:Uniform`(const String`&`,float`)^2 G
LScene`::Uniform()][G2  methods. In post`-processing fragment shaders 
registered via ][G^topic`:`/`/SculptorCtrl`/src`/Upp`_SculptorCtrl`_en`-us`#Upp`:`:SculptorCtrl`:`:SetPostProcess`(const String`&`)^2 S
culptorCtrl`::SetPostProcess()][G2 , the engine provides ][C@5$(245)2 in 
vec2 vTex][G2  (screen UV coordinates in `[0, 1`]) and binds the 
rendered scene framebuffer to ][C@5$(245)2 uTex][G2 .]&]
[ {{3333:3333:3334B20;A20;G(220)@(220.225.230) [s0; [G2 Name]]
:: [s0; [G2 Type]]
:: [s0; [G2 Description]]
::@2 [s0; [C@5$(245)2 `[User Float`]]]
:: [s0; [C@5$(245)2 float]]
:: [s0; [G2 Custom scalar floating`-point values passed via ][G^topic`:`/`/SculptorCtrl`/src`/Upp`_SculptorCtrl`_GLScene`_en`-us`#Upp`:`:GLScene`:`:Uniform`(const String`&`,float`)^2 G
LScene`::Uniform()][G2 .]]
:: [s0; [C@5$(245)2 `[User Vec3`]]]
:: [s0; [C@5$(245)2 vec3]]
:: [s0; [G2 Custom 3D vector values passed via ][G^topic`:`/`/SculptorCtrl`/src`/Upp`_SculptorCtrl`_GLScene`_en`-us`#Upp`:`:GLScene`:`:Uniform`(const String`&`,const Point3D`&`)^2 G
LScene`::Uniform()][G2  overload.]]
:: [s0; [C@5$(245)2 `[User RGBA`]]]
:: [s0; [C@5$(245)2 vec4]]
:: [s0; [G2 U`+`+ color values passed via ][G^topic`:`/`/SculptorCtrl`/src`/Upp`_SculptorCtrl`_GLScene`_en`-us`#Upp`:`:GLScene`:`:Uniform`(const String`&`,const RGBA`&`)^2 G
LScene`::Uniform()][G2  overload and automatically normalized to 
range 0.0 to 1.0.]]}}&]
[s0;G2 ]]
