#include "SculptorCtrl.h"

namespace Upp {

const char *scgl_def_vertex_shader = R"(
	#version 150 core

	in vec3 aPos;
	in vec3 aNorm;
	in vec2 aTex;
	in vec4 aCol;

	uniform mat4 uModelView;
	uniform mat4 uProjection;
	uniform mat4 uNormalMatrix;

	out vec3 vNormal;
	out vec3 vViewPos;
	out vec2 vTex;
	out vec4 vCol;

	void main()
	{
		vec4 vp = uModelView * vec4(aPos, 1.0);
		vViewPos = vp.xyz;
		vNormal = mat3(uNormalMatrix) * aNorm;
		vTex = aTex;
		vCol = aCol;
		gl_Position = uProjection * vp;
	}
)";

const char *scgl_def_fragment_shader = R"(
	#version 150 core

	in vec3 vNormal;
	in vec3 vViewPos;
	in vec2 vTex;
	in vec4 vCol;

	out vec4 FragColor;

	uniform sampler2D uTex;
	uniform int       uUseTex;
	uniform int       uDrawWire;
	uniform int       uLightCount;
	uniform vec3      uLightDir[32];
	uniform vec4      uLightCol[32];

	uniform int       uHasMaterial;
	uniform vec3      uMatAmbient;
	uniform vec3      uMatSpecular;
	uniform float     uMatShininess;
	uniform int       uMatIllum;

	void main()
	{
		if(uDrawWire != 0) {
			FragColor = vec4(0.0, 0.0, 0.0, vCol.a);
			return;
		}

		vec4 base = vCol;
		if(uUseTex != 0)
			base *= texture(uTex, vTex);

		vec3 N = normalize(vNormal);
		if(!gl_FrontFacing)
			N = -N;
		vec3 V = normalize(-vViewPos);

		if(uHasMaterial != 0 && uMatIllum == 0) {
			FragColor = base;
			return;
		}

		if(uLightCount <= 0) {
			float hd = max(dot(N, V), 0.0);
			FragColor = vec4(base.rgb * (0.22 + 0.72 * hd), base.a);
			return;
		}

		vec3 amb = (uHasMaterial != 0) ? min(uMatAmbient, vec3(0.32)) : vec3(0.20);
		vec3 lit = base.rgb * amb;

		int cnt = min(uLightCount, 32);
		for(int i = 0; i < cnt; i++) {
			vec3 L = normalize(uLightDir[i]);
			vec3 lc = uLightCol[i].rgb;
			float diff = max(dot(N, L), 0.0);
			lit += base.rgb * lc * diff;

			if(uHasMaterial != 0 && uMatIllum >= 2 && uMatShininess > 0.0 && diff > 0.0) {
				vec3 H = normalize(L + V);
				float spec = pow(max(dot(N, H), 0.0), uMatShininess);
				lit += uMatSpecular * lc * spec;
			}
		}

		vec3 over = max(lit - vec3(0.85), vec3(0.0));
		lit = lit - over + over / (vec3(1.0) + over * 1.5);

		FragColor = vec4(clamp(lit, 0.0, 1.0), base.a);
	}
)";

}