#pragma once

class File;
struct MtlMaterial;
struct TextureMap;

class MtlParser
{
public:
	MtlParser(const String& filePath);
	~MtlParser();
	uint16 materialCount = 0;
	UnOrderedMap<String, MtlMaterial> Parse();
private:
	File* m_file;
	String m_baseDirectory;

	UnOrderedMap<String, MtlMaterial> m_materialMap;
	String m_currentMaterial;
	void LoadNewMtl(Vector<String> _line);
	void LoadNS(Vector<String> _line);
	void LoadKA(Vector<String> _line);
	void LoadKD(Vector<String> _line);
	void LoadKS(Vector<String> _line);
	void LoadKE(Vector<String> _line);
	void LoadNI(Vector<String> _line);
	void LoadD(Vector<String> _line);
	void LoadIllum(Vector<String> _line);
	void LoadMap_KA(Vector<String> _line);
	void LoadMap_KD(Vector<String> _line);
	void LoadMap_KS(Vector<String> _line);
	void LoadMap_NS(Vector<String> _line);
	void LoadMap_D(Vector<String> _line);
	void LoadMap_TR(Vector<String> _line);        // map_Tr
	void LoadMap_BUMP(Vector<String> _line);      // map_bump / bump
	void LoadMap_DISP(Vector<String> _line);      // disp
	void LoadMap_DECAL(Vector<String> _line);     // decal
	void LoadMap_REFL(Vector<String> _line);      // refl
	void LoadMap_KE(Vector<String> _line);        // map_Ke

	//head must be removed before loading data
	TextureMap LoadMapData(Vector<String> _line, TextureMap _textureMap);
};

