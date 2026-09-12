#pragma once	

Vector<Vector2f> ProjectToPlane(Vector<Vector3f> const& _points);

	
Vector<uint32> Triangulate(Vector<Vector2f> const& _pos);

	
Vector<String> SplitString(String const& _toSplit, char _separator);
Vector<String> SplitString(String const& _toSplit);

	
Vector<String> EmptyRemover(Vector<String> _vect);

bool IsStringANumber(String _check);



struct Vertex
{
	Vector3f pos;
	Vector3f normal;
	Vector2f tex;
	Vector4f color;
};

struct IMFChan
{


};
struct	VaryRange //mm
{
	float min;//base
	float max;//gain
};
struct TextureMap
{
	enum mapType
	{
		KA,        // map_Ka
		KD,        // map_Kd
		KS,        // map_Ks
		NS,        // map_Ns
		D,         // map_d
		TR,        // map_Tr
		BUMP,      // map_bump / bump
		DISP,      // disp
		DECAL,     // decal
		REFL,      // refl
		KE,        // map_Ke (optional)
		UNKNOWN
	};

	enum refl
	{
		SPHERE,
		CUBETOP,
		CUBEBOTTOM,
		CUBEFRONT,
		CUBEBACK,
		CUBELEFT,
		CUBERIGHT,
		UNSPECIFIED
	};

	mapType type;

	bool blendu = true;
	bool blendv = true;
	bool clamp = false;

	char imfchan = 'l';
	//red //r
	//green //g
	//blue //b
	//matte //m
	//luminance //l
	//depth //z

	VaryRange mm;

	Vector3f offset = { 0, 0, 0 }; //-o
	Vector3f scale = { 1, 1, 1 }; //-s
	Vector3f turbulence = { 0, 0, 0 }; //-t

	float bumpMultiplier = 1.0f;

	int32 textureResolution = 512;

	String path; //texture path

	refl reflection = UNSPECIFIED;
};

struct MtlMaterial
{
	float specularExponent = 0; // Ns
	Vector3f ambientColor = { 0,0,0 }; // Ka
	Vector3f diffuseColor = { 0,0,0 }; // Kd
	Vector3f specularColor = { 0,0,0 }; // Ks
	Vector3f emissiveColor = { 0,0,0 }; // Ke
	float indexOfRefraction = 0; // Ni
	float dissolve = 0; // d
	uint8 illuminationModel = 0; // illum
	Vector<TextureMap> texturemaps;
};