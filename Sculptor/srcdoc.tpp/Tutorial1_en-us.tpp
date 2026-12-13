topic "Tutorial 1: U++ Box";
[l288;i1120;a17;O9;~~~.1408;2 $$1,0#10431211400427159095818037425705:param]
[a83;*R6 $$2,5#31310162474203024125188417583966:caption]
[H4;b83;*4 $$3,5#07864147445237544204411237157677:title]
[i288;O9;C2 $$4,6#40027414424643823182269349404212:item]
[b42;a42;ph2 $$5,5#45413000475342174754091244180557:text]
[l288;b17;a17;2 $$6,6#27521748481378242620020725143825:desc]
[l321;C@5+75 $$7,7#20902679421464641399138805415013:code]
[b2503;2 $$8,0#65142375456100023862071332075487:separator]
[*@(0.0.255)2 $$9,0#83433469410354161042741608181528:base]
[C2 $$10,0#37138531426314131251341829483380:class]
[l288;a17;*1 $$11,11#70004532496200323422659154056402:requirement]
[i417;b42;a42;O9;~~~.416;2 $$12,12#10566046415157235020018451313112:tparam]
[b167;C2 $$13,13#92430459443460461911108080531343:item1]
[i288;a42;O9;C2 $$14,14#77422149456609303542238260500223:item2]
[*@2$(0.128.128)2 $$15,15#34511555403152284025741354420178:NewsDate]
[l321;*C$7;2 $$16,16#03451589433145915344929335295360:result]
[l321;b83;a83;*C$7;2 $$17,17#07531550463529505371228428965313:result`-line]
[l160;*C+117 $$18,5#88603949442205825958800053222425:package`-title]
[2 $$19,0#53580023442335529039900623488521:gap]
[C2 $$20,20#70211524482531209251820423858195:class`-nested]
[b50;2 $$21,21#03324558446220344731010354752573:Par]
[b83;* $$22,22#78EB85B566C7E078B53494D0FD53D992:subtitle]
[2 $$23,23#1BDAF836AD481778AD91861722C13AB2:toc]
[2 $$0,0#00000000000000000000000000000000:Default]
[{_}%EN-US 
[s2;= Tutorial: U`+`+ Box&]
[s5;%- While modern 3D model renderers or game engines rely heavily 
on hardware`-accelerated APIs like OpenGL or Vulkan, understanding 
the fundamentals of 3D graphics often begins with software rasterization. 
With [C^topic`:`/`/Sculptor`/src`/Upp`_Sculptor`_en`-us`#Upp`:`:Sculptor^ Sculptor],
 you can render fully textured, lit, and transformed 3D geometry 
entirely on the CPU using a lightweight software rasterizer designed 
specifically for the U`+`+ development framework.&]
[s5;%- In this tutorial, we will explore [C^topic`:`/`/Sculptor`/src`/Upp`_Sculptor`_en`-us`#Upp`:`:Sculptor^ S
culptor]`'s CPU`-based architecture, examine how textures and 
geometry are managed on the host side, and assemble a complete 
U`+`+ application featuring a rotating, lit 3D cube.&]
[s3; Table of Contents&]
[s23; &]
[s23; [^topic`:`/`/Sculptor`/srcdoc`/Tutorial1`_en`-us`#1^ 1. Sculptor`'s 
Architecture]&]
[s23;     [^topic`:`/`/Sculptor`/srcdoc`/Tutorial1`_en`-us`#1`.1^ 1.1. 
CPU`-Based Software Rasterization]&]
[s23;     [^topic`:`/`/Sculptor`/srcdoc`/Tutorial1`_en`-us`#1`.2^ 1.2. 
The Canvas and Frame Buffer Management]&]
[s23;     [^topic`:`/`/Sculptor`/srcdoc`/Tutorial1`_en`-us`#1`.3^ 1.3. 
Matrix Stack and Transformations]&]
[s23; [^topic`:`/`/Sculptor`/srcdoc`/Tutorial1`_en`-us`#2^ 2. Core Concepts 
and Usage Principles]&]
[s23;     [^topic`:`/`/Sculptor`/srcdoc`/Tutorial1`_en`-us`#2`.1^ 2.1. 
Model Containers and Geometry Management]&]
[s23;     [^topic`:`/`/Sculptor`/srcdoc`/Tutorial1`_en`-us`#2`.2^ 2.2. 
Texture Mapping and Stream Rasterization]&]
[s23;     [^topic`:`/`/Sculptor`/srcdoc`/Tutorial1`_en`-us`#2`.3^ 2.3. 
Lighting and Shading Pipeline]&]
[s23; [^topic`:`/`/Sculptor`/srcdoc`/Tutorial1`_en`-us`#3^ 3. Assembling 
the Demo]&]
[s23;     [^topic`:`/`/Sculptor`/srcdoc`/Tutorial1`_en`-us`#3`.1^ 3.1. 
Initialize the Window and Setup Assets]&]
[s23;     [^topic`:`/`/Sculptor`/srcdoc`/Tutorial1`_en`-us`#3`.2^ 3.2. 
Configure the Camera and Projection]&]
[s23;     [^topic`:`/`/Sculptor`/srcdoc`/Tutorial1`_en`-us`#3`.3^ 3.3. 
Illuminate the Scene with Lights]&]
[s23;     [^topic`:`/`/Sculptor`/srcdoc`/Tutorial1`_en`-us`#3`.4^ 3.4. 
Transform, Rasterize, and Blit]&]
[s23;     [^topic`:`/`/Sculptor`/srcdoc`/Tutorial1`_en`-us`#3`.5^ 3.5. 
Launch the Application]&]
[s23; &]
[s3;:1: 1. Sculptor`'s Architecture&]
[s5; Before diving into code, it is important to understand how Sculptor 
operates compared to traditional GPU wrappers:&]
[s22;:1`.1: 1.1. CPU`-Based Software Rasterization&]
[s5; Unlike frameworks that interface directly with OS`-level GPU 
contexts and external shader programs, a software renderer such 
as [^topic`:`/`/Sculptor`/src`/Upp`_Sculptor`_en`-us`#Upp`:`:Sculptor^ Sculptor 
]computes all geometry clipping, perspective projection, triangle 
setup, and texturing directly on the host CPU. This architecture 
eliminates the need for graphics context initialization boilerplate, 
making it ideal for lightweight utility windows, offline rendering 
tools, or educational applications where hardware acceleration 
is either unavailable or unnecessary.&]
[s22;:1`.2: 1.2. The Canvas and Frame Buffer Management&]
[s5;%- Software rendering requires an allocated memory space to act 
as a digital canvas. The [%%^topic`:`/`/Sculptor`/src`/Upp`_Sculptor`_en`-us`#Upp`:`:Sculptor^ S
culptor ]engine manages this by creating an internal pixel color 
buffer and a depth (Z) buffer sized dynamically to match the 
host window. Throughout a rendering pass, individual triangles 
are rasterized pixel`-by`-pixel into this memory space. Once 
rasterization completes, the buffer is packaged into a standard 
GUI [C Image] object ready for immediate blitting onto the UI canvas.&]
[s22;:1`.3:%- 1.3. Matrix Stack and Transformations&]
[s5;%- Similar to fixed`-function graphics pipelines, the engine 
maintains an internal matrix stack to handle spatial transformations. 
Operations such as [^topic`:`/`/Sculptor`/src`/Upp`_Sculptor`_en`-us`#Upp`:`:Sculptor`:`:Translate`(const Point3D`&`)^ t
ranslation], [^topic`:`/`/Sculptor`/src`/Upp`_Sculptor`_en`-us`#Upp`:`:Sculptor`:`:Scale`(const Point3D`&`)^ s
caling], and [^topic`:`/`/Sculptor`/src`/Upp`_Sculptor`_en`-us`#Upp`:`:Sculptor`:`:Rotate`(const Point3D`&`)^ r
otation] modify the active matrix state at the top of the stack. 
This transformed state is then applied uniformly to any subsequent 
geometry [^topic`:`/`/Sculptor`/src`/Upp`_Sculptor`_en`-us`#Upp`:`:Sculptor`:`:Render`(const Model3D`&`)^ r
endered] during that pipeline cycle.&]
[s3;:2:%- 2. Core Concepts and Usage Principles&]
[s5;%- Building a functional 3D scene relies on three primary data 
management components.&]
[s22;:2`.1:%- 2.1. Model Containers and Geometry Management&]
[s5;%- Geometry is stored and organized within dedicated 3D mesh 
containers ([C^topic`:`/`/Sculptor`/src`/Upp`_Sculptor`_Model3D`_en`-us`#Upp`:`:Model3D^ M
odel3D]). These containers hold all vertex data, including spatial 
positions, surface normals, texture coordinates, and vertex colors, 
as well as index lists defining the triangular topology of the 
3D objects, alongside procedural builders such as [C AddBox()] 
and [C AddSphere()].&]
[s22;:2`.2:%- 2.2. Texture Mapping and Stream Rasterization&]
[s5;%- Surface detailing is achieved by binding bitmap textures to 
the model containers. The engine integrates with native stream 
rasterization utilities ([C StreamRaster]) to load common image 
formats from package data files into memory, returning a unique 
[C int64] identifier that binds primitives to their texture data 
during the rasterization phase.&]
[s22;:2`.3:%- 2.3. Lighting and Shading Pipeline&]
[s5;%- To provide volumetric depth, the renderer accepts directional 
light sources into its scene environment. During the rasterization 
phase, the engine evaluates the dot product between the light 
vector and each interpolated surface normal, applying smooth 
diffuse shading directly across the rasterized fragments to simulate 
physical illumination.&]
[s3;:3:%- 3. Assembling the Demo&]
[s5;%- With the architectural principles established, let`'s assemble 
the U`+`+ application step`-by`-step using the core [C@5 UppBox] 
structure.&]
[s22;:3`.1:%- 3.1. Initialize the Window and Setup Assets&]
[s5;%- We include the [C CtrlLib] and [C Sculptor] headers and subclass 
[C^topic`:`/`/CtrlCore`/src`/TopWindow`_en`-us`#TopWindow`:`:class^ TopWindow] 
to manage the UI loop. Inside the constructor, we set up the 
window dimensions, load our texture file into the [C^topic`:`/`/Sculptor`/src`/Upp`_Sculptor`_Model3D`_en`-us`#Upp`:`:Model3D^ M
odel3D] container, generate the box mesh, and start a ~60 FPS 
animation timer.&]
[s7;%- #include[@0  ][@(0.0.255) `<][@0 CtrlLib][@(0.0.255) `/][@0 CtrlLib][@(0.0.255) .][@0 h][@(0.0.255) `>]&]
[s7;%- #include[@0  ][@(0.0.255) `<][@0 Sculptor][@(0.0.255) `/][@0 Sculptor][@(0.0.255) .][@0 h][@(0.0.255) `>]&]
[s7;%- &]
[s7;%- using[@0  ]namespace[@0  Upp;]&]
[s7;%- &]
[s7;%- struct[@0  UppBox ]:[@0  TopWindow `{]&]
[s7;%-     Model3D box;       [/@4 // Container for our 3D geometry 
and textures]&]
[s7;%-     [*@(0.0.255) float][@0    angle ][@(0.0.255) `=][@0  ][@3 0][@0 ; 
][/@4 // Tracks the current rotation angle for animation]&]
[s7;%- &]
[s7;%-     UppBox()&]
[s7;%-     `{&]
[s7;%-         Title([@3 `"Sculptor Basic Example`"][@0 );]&]
[s7;%-         SetRect([@3 0][@0 , ][@3 0][@0 , ][@3 600][@0 , ][@3 600][@0 );]&]
[s7;%-         Sizeable()[@(0.0.255) .][@0 Zoomable();]&]
[s7;%- &]
[s7;%-         [/@4 // Load an external texture file into memory and 
retrieve its unique ID]&]
[s7;%-         [@(0.128.128) int64][@0  tid ][@(0.0.255) `=][@0  box][@(0.0.255) .][@0 AddTexture
(StreamRaster][@(0.0.255) `::][@0 LoadFileAny(GetDataFile(][@3 `"Upp.png`"][@0 )));]&]
[s7;%- &]
[s7;%-         [/@4 // Procedurally generate a 3D box and apply the 
loaded texture to its faces]&]
[s7;%-         box[@(0.0.255) .][@0 AddBox(Box3D(Point3D(][@(0.0.255) `-][@3 1][@0 , 
][@(0.0.255) `-][@3 1][@0 , ][@(0.0.255) `-][@3 1][@0 ), Point3D(][@3 1][@0 , 
][@3 1][@0 , ][@3 1][@0 )), tid);]&]
[s7;%- &]
[s7;%-         [/@4 // Schedule a timer callback (`~60 FPS) to increment 
the angle and trigger a repaint]&]
[s7;%-         SetTimeCallback([@(0.0.255) `-][@3 16][@0 , ][@(0.0.255) `[][*@(0.0.255) this][@(0.0.255) `]
][@0  `{ angle ][@(0.0.255) `+`=][@0  ][@(128.0.255) 0.02][@0 f; Refresh(); 
`});]&]
[s7;%-     `}&]
[s22;:3`.2:%- 3.2. Configure the Camera and Projection&]
[s5;%- Inside the [C^topic`:`/`/CtrlCore`/src`/Ctrl`_en`-us`#Ctrl`:`:Paint`(Draw`&`)^ P
aint()] override, we initialize the [^topic`:`/`/Sculptor`/src`/Upp`_Sculptor`_en`-us`#Upp`:`:Sculptor^ S
culptor] renderer matching the current window dimensions. We 
configure the lens using [^topic`:`/`/Sculptor`/src`/Upp`_Sculptor`_en`-us`#Upp`:`:Sculptor`:`:Perspective`(float`,float`,float`,float`)^ P
erspective()] and position the virtual camera looking toward 
the origin using [^topic`:`/`/Sculptor`/src`/Upp`_Sculptor`_en`-us`#Upp`:`:Sculptor`:`:LookAt`(const Point3D`&`,const Point3D`&`,const Point3D`&`)^ L
ookAt()].&]
[s7;%-     void[@0  Paint(Draw]`&[@0  w) ]override&]
[s7;%-     `{&]
[s7;%-         Sizef sz [@(0.0.255) `=][@0  GetSize();]&]
[s7;%- &]
[s7;%-         [/@4 // Initialize the software renderer with the current 
window dimensions and a black background]&]
[s7;%-         Sculptor renderer(sz, Black());&]
[s7;%- &]
[s7;%-         [/@4 // Configure the camera lens (60`-degree FOV, aspect 
ratio, near/far clipping planes)]&]
[s7;%-         renderer[@(0.0.255) .][@0 Perspective(M`_PI ][@(0.0.255) /][@0  
][@(128.0.255) 3.0][@0 f, sz][@(0.0.255) .][@0 cx ][@(0.0.255) /][@0  sz][@(0.0.255) .][@0 cy, 
][@(128.0.255) 0.1][@0 , ][@(128.0.255) 100.0][@0 );]&]
[s7;%- &]
[s7;%-         [/@4 // Position the camera in 3D space, looking towards 
the origin]&]
[s7;%-         renderer[@(0.0.255) .]LookAt(Point3D([@3 0], [@3 0], [@3 5]), 
Point3D([@3 0], [@3 0], [@3 0]), Point3D([@3 0], [@3 1], [@3 0]));&]
[s22;:3`.3:%- 3.3. Illuminate the Scene with Lights&]
[s5;%- To give the box a volumetric appearance, we add two directional 
light sources into the renderer: a standard white light and a 
blue`-tinted secondary light.&]
[s7;%-         [/@4 // Add directional lights for volumetric diffuse 
shading]&]
[s7;%-         renderer[@(0.0.255) .][@0 AddLight(Point3D(][@(0.0.255) `-][@3 1][@0 , 
][@(0.0.255) `-][@3 1][@0 , ][@3 1][@0 ), White());]&]
[s7;%-         renderer[@(0.0.255) .][@0 AddLight(Point3D(][@3 1][@0 , ][@3 1][@0 , 
][@3 1][@0 ),  `{ ][@3 100][@0 , ][@3 100][@0 , ][@3 255][@0 , ][@3 255][@0  `}); 
][/@4 // Blue`-tinted secondary light]&]
[s22;:3`.4:%- 3.4. Transform, Rasterize, and Blit&]
[s5;%- We apply the incrementing [C@5 angle ]variable to the transformation 
matrix stack to create a continuous spin. Then, we execute the 
rendering pipeline ([^topic`:`/`/Sculptor`/src`/Upp`_Sculptor`_en`-us`#Upp`:`:Sculptor`:`:Render`(const Model3D`&`)^ R
ender()] and [^topic`:`/`/Sculptor`/src`/Upp`_Sculptor`_en`-us`#Upp`:`:Sculptor`:`:Rasterize`(`)^ R
asterize()]) and blit the completed software pixel buffer onto 
the window canvas.&]
[s7;%-         [/@4 // Apply a continuous multi`-axis rotation to the 
global matrix stack]&]
[s7;%-         renderer[@(0.0.255) .][@0 Rotate(angle ][@(0.0.255) `*][@0  
][@(128.0.255) 0.7][@0 f, angle, angle ][@(0.0.255) `*][@0  ][@(128.0.255) 1.3][@0 f);]&]
[s7;%- &]
[s7;%-         [/@4 // Transform the geometry and enqueue it for drawing]&]
[s7;%-         renderer[@(0.0.255) .][@0 Render(box);]&]
[s7;%- &]
[s7;%-         [/@4 // Execute the software rasterization pipeline (call 
renderer.Co() first to parallelize)]&]
[s7;%-         renderer[@(0.0.255) .][@0 Rasterize();]&]
[s7;%- &]
[s7;%-         [/@4 // Extract the final pixel buffer and blit it onto 
the window canvas]&]
[s7;%-         w[@(0.0.255) .][@0 DrawImage(][@3 0][@0 , ][@3 0][@0 , renderer][@(0.0.255) .][@0 GetI
mage());]&]
[s7;%-     `}&]
[s7;%- `};&]
[s22;:3`.5:%- 3.5. Launch the Application&]
[s5;%- Finally, we implement [C@5 GUI`_APP`_MAIN] to instantiate our 
custom window and start the main application event loop.&]
[s7;%- GUI`_APP`_MAIN&]
[s7;%- `{&]
[s7;%-     UppBox()[@(0.0.255) .][@0 Run();]&]
[s7;%- `}]]
