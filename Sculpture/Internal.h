#ifndef _Upp_Sculpture_Internal_h_
#define _Upp_Sculpture_Internal_h_

#include "Sculpture.h"

#define LLOG(x) // RLOG("SculptorObject: " << x)

namespace Upp {

String ReadLineRest(CParser& p);

bool IsBinaryStl(const String& data);
bool LoadBinaryStl(Function<bool(const String& name, MeshTarget& target)> gettarget, const String& data);
bool LoadAsciiStl(Function<bool(const String& name, MeshTarget& target)> gettarget, const String& src);
bool LoadObjData(Function<bool(const String& name, MeshTarget& target)> gettarget, const String& src, const VectorMap<String, ObjMaterial>& mats);

}

#endif